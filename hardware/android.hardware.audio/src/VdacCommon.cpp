/*
 * Copyright (C) 2026 cloud-phone-hub
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "VdacCommon.h"

#include <fcntl.h>
#include <poll.h>
#include <termios.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <chrono>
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

VoiceBridge::VoiceBridge(std::string devicePath, std::shared_ptr<VirtualDac> speaker)
    : mDevicePath(std::move(devicePath)), mSpeaker(std::move(speaker)) {}

VoiceBridge::~VoiceBridge() {
    setInCall(false);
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

// setInCall：通话态切换时启停下行泵线程。泵线程独立于音频流存在——
// framework 在 MODE_IN_CALL 下不会为通话声音开 AudioTrack/AudioRecord，靠流驱动
// 去打开 /dev/hvcN 会导致一侧永远没有通道（实测被叫侧 0 字节）。
void VoiceBridge::setInCall(bool inCall) {
    if (mInCall.exchange(inCall) == inCall) return;
    if (inCall) {
        ensureOpen();
        startPump();
    } else {
        stopPump();
    }
}

void VoiceBridge::startPump() {
    std::lock_guard<std::mutex> lock(mPumpMutex);
    if (mPump.joinable()) return;
    mPumpStop.store(false, std::memory_order_relaxed);
    mPump = std::thread(&VoiceBridge::pumpLoop, this);
}

void VoiceBridge::stopPump() {
    std::lock_guard<std::mutex> lock(mPumpMutex);
    mPumpStop.store(true, std::memory_order_relaxed);
    if (mPump.joinable()) mPump.join();
    mDownlink.flush();
}

// pumpLoop：独占读 /dev/hvcN 的下行 PCM，一路写扬声器缓冲（REMOTE_SUBMIX/录音/推流
// 捕获），一路写下行环形缓冲（供输入流在通话态读取）。poll 超时 20ms，便于及时响应
// 停泵；设备异常时关 fd 重开，绝不让线程静默退出。
void VoiceBridge::pumpLoop() {
    std::vector<uint8_t> scratch(4096);
    while (!mPumpStop.load(std::memory_order_relaxed)) {
        ensureOpen();
        const int fd = mFd.load(std::memory_order_acquire);
        if (fd < 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }
        struct pollfd pfd{};
        pfd.fd = fd;
        pfd.events = POLLIN;
        const int ready = ::poll(&pfd, 1, 20);
        if (ready <= 0) continue;
        const ssize_t n = ::read(fd, scratch.data(), scratch.size());
        if (n <= 0) {
            if (n < 0 && (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)) continue;
            if (n < 0) {
                // 设备异常：丢弃旧 fd，下轮循环重开，避免泵线程无声退出。
                const int stale = mFd.exchange(-1, std::memory_order_acq_rel);
                if (stale >= 0) ::close(stale);
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            continue;
        }
        const size_t bytes = static_cast<size_t>(n);
        if (mSpeaker) mSpeaker->write(scratch.data(), bytes);
        mDownlink.write(scratch.data(), bytes);
    }
}

// readDownlink：从下行环形缓冲取对端 PCM（泵线程已把 /dev/hvcN 的数据搬进来），
// 非阻塞、不补零，由 AudioFlinger 对不足部分补静音。
size_t VoiceBridge::readDownlink(void* out, size_t bytes) {
    if (bytes == 0) return 0;
    return mDownlink.read(out, bytes);
}

}  // namespace cdh::audio