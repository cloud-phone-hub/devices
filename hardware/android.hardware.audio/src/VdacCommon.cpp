/*
 * Copyright (C) 2026 cloud-phone-hub
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "VdacCommon.h"

#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <utility>

namespace cdh::audio {

VirtualDac::VirtualDac() : mBuf(kDacBufferBytes) {}

void VirtualDac::writeLocked(const uint8_t* src, size_t bytes) {
    if (bytes == 0) return;
    // 空间不足时丢弃最旧数据，保证当前写入不阻塞（等价于扬声器消费）。
    // 因调用方已保证 bytes <= 容量，drop 量必然 < mCount。
    while (mCount + bytes > mBuf.size()) {
        const size_t toDrop = mCount + bytes - mBuf.size();
        mHead = (mHead + toDrop) % mBuf.size();
        mCount -= toDrop;
    }

    const size_t first = std::min(bytes, mBuf.size() - mTail);
    std::memcpy(mBuf.data() + mTail, src, first);
    if (first < bytes) {
        std::memcpy(mBuf.data(), src + first, bytes - first);
    }
    mTail = (mTail + bytes) % mBuf.size();
    mCount += bytes;
    mFramesWritten += bytes / kFrameSizeBytes;
}

size_t VirtualDac::write(const void* data, size_t bytes) {
    // 按帧对齐裁剪（HAL 侧总是写整帧）。
    bytes -= bytes % kFrameSizeBytes;
    if (bytes == 0) return 0;
    std::lock_guard<std::mutex> lock(mMutex);
    const size_t capacity = mBuf.size();
    // 若单次写入超过容量，只保留最新 capacity 大小的尾部。
    if (bytes > capacity) {
        data = static_cast<const uint8_t*>(data) + (bytes - capacity);
        bytes = capacity;
    }
    writeLocked(static_cast<const uint8_t*>(data), bytes);
    return bytes;
}

size_t VirtualDac::read(void* out, size_t bytes) {
    bytes -= bytes % kFrameSizeBytes;
    if (bytes == 0) return 0;
    std::lock_guard<std::mutex> lock(mMutex);
    const size_t n = std::min(bytes, mCount);
    if (n == 0) return 0;
    auto* dst = static_cast<uint8_t*>(out);
    const size_t first = std::min(n, mBuf.size() - mHead);
    std::memcpy(dst, mBuf.data() + mHead, first);
    if (first < n) {
        std::memcpy(dst + first, mBuf.data(), n - first);
    }
    mHead = (mHead + n) % mBuf.size();
    mCount -= n;
    return n;
}

size_t VirtualDac::available() const {
    std::lock_guard<std::mutex> lock(mMutex);
    return mCount;
}

void VirtualDac::flush() {
    std::lock_guard<std::mutex> lock(mMutex);
    mHead = mTail = mCount = 0;
}

uint64_t VirtualDac::framesWritten() const {
    std::lock_guard<std::mutex> lock(mMutex);
    return mFramesWritten;
}

// ---------------- VoiceBridge（通话语音 PCM 桥） ----------------

VoiceBridge::VoiceBridge(std::string devicePath) : mDevicePath(std::move(devicePath)) {}

VoiceBridge::~VoiceBridge() {
    int fd = mFd.exchange(-1);
    if (fd >= 0) ::close(fd);
}

// ensureOpen 惰性以 O_RDWR|O_NONBLOCK 打开 virtio-console 设备并切 raw；失败时静默返回，
// 下次调用再重试（通话中设备节点一定已存在；未挂 voice 通道则一直跳过）。
void VoiceBridge::ensureOpen() {
    if (mFd.load(std::memory_order_acquire) >= 0) return;
    std::lock_guard<std::mutex> lock(mMutex);
    if (mFd.load(std::memory_order_relaxed) >= 0) return;
    int fd = ::open(mDevicePath.c_str(), O_RDWR | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return;
    // /dev/hvcN 是 tty（N_TTY 行规程）：不切 raw 会有三处致命污染——
    //  1) OPOST 把 0x0a 扩成 0x0d 0x0a，PCM 字节流长度与内容全错；
    //  2) ICANON 行缓冲让下行数据「没有换行就永远不可读」；
    //  3) IXON/IXOFF 把 PCM 里必然出现的 0x11/0x13 当流控字符，直接卡死收发。
    struct termios t;
    if (tcgetattr(fd, &t) == 0) {
        cfmakeraw(&t);
        t.c_iflag &= ~(IXON | IXOFF | IXANY);
        t.c_cflag &= ~CRTSCTS;
        tcsetattr(fd, TCSANOW, &t);
    }
    mFd.store(fd, std::memory_order_release);
}

void VoiceBridge::writeUplink(const void* data, size_t bytes) {
    if (bytes == 0) return;
    ensureOpen();
    const int fd = mFd.load(std::memory_order_acquire);
    if (fd < 0) return;
    // 非阻塞：virtio 环满时丢弃当前 burst，绝不阻塞音频线程。
    const uint8_t* p = static_cast<const uint8_t*>(data);
    size_t remaining = bytes;
    while (remaining > 0) {
        ssize_t n = ::write(fd, p, remaining);
        if (n > 0) {
            p += n;
            remaining -= static_cast<size_t>(n);
            continue;
        }
        if (n < 0 && errno == EINTR) continue;
        break;  // EAGAIN/EPIPE 等：丢弃剩余字节
    }
}

size_t VoiceBridge::readDownlink(void* out, size_t bytes) {
    if (bytes == 0) return 0;
    ensureOpen();
    const int fd = mFd.load(std::memory_order_acquire);
    if (fd < 0) return 0;
    size_t total = 0;
    uint8_t* p = static_cast<uint8_t*>(out);
    while (total < bytes) {
        ssize_t n = ::read(fd, p + total, bytes - total);
        if (n > 0) {
            total += static_cast<size_t>(n);
            continue;
        }
        if (n < 0 && errno == EINTR) continue;
        break;  // EAGAIN：暂无对端数据
    }
    return total;
}

}  // namespace cdh::audio