/*
 * Copyright (C) 2026 cloud-phone-hub
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * virtual DAC：进程内 PCM 环形缓冲（"虚拟扬声器"）。
 *
 * 语义对应真实器件中的 DAC+扬声器：
 *  - 输出流（AudioFlinger 混音结果）通过 write() 把 PCM 灌进来；
 *  - 无人消费时丢弃最旧帧（等价于扬声器把声音"播掉"，避免阻塞写端）；
 *  - 输入流（REMOTE_SUBMIX / MIC 回声）通过 read() 读到这些 PCM。
 *
 * 固定参数：PCM16 / 48kHz / 立体声（与端口 profile 一致）。
 */

#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace cdh::audio {

// 帧参数（与 ModuleImpl.cpp 端口 profile 一致）
constexpr int kSampleRateHz = 48000;
constexpr int kChannelCount = 2;
constexpr int kFrameSizeBytes = kChannelCount * sizeof(int16_t);  // 4

// 环形缓冲容量：1 MiB ≈ 250ms @48k stereo，足够消费侧调度抖动。
constexpr size_t kDacBufferBytes = 1u << 20;

class VirtualDac {
  public:
    VirtualDac();

    // 输出端写入（阻塞写端：空间不足时丢弃最旧数据腾出空间）。
    // 返回实际写入字节数（正常情况下等于 bytes）。
    size_t write(const void* data, size_t bytes);

    // 消费端读取：至多读取 bytes；不足时返回实际读到的字节数（不补零，
    // 由调用方决定补零策略）。缓冲为空返回 0。
    size_t read(void* out, size_t bytes);

    // 当前可读字节数。
    size_t available() const;

    // 丢弃全部缓冲内容。
    void flush();

    // 累计写入帧数（输出流的 presentation position 用）。
    uint64_t framesWritten() const;

  private:
    void writeLocked(const uint8_t* src, size_t bytes);

    mutable std::mutex mMutex;
    std::vector<uint8_t> mBuf;
    size_t mHead = 0;  // 读位置
    size_t mTail = 0;  // 写位置
    size_t mCount = 0;
    uint64_t mFramesWritten = 0;
};

// 通话语音 PCM 桥：Guest 音频 HAL 在 MODE_IN_CALL / MODE_IN_COMMUNICATION 时启用，
// 通过 virtio-console 字符设备（/dev/hvcN）与宿主 daemon 中继交换原始 PCM16/48k/stereo 字节：
//  - writeUplink：把输出流（扬声器）PCM 写给宿主（本端"说话"，由中继送到对端扬声器）；
//  - 下行泵线程：通话态由 VoiceBridge 自己独占读 /dev/hvcN（不再依赖"是否有活跃音频流"），
//    把对端 PCM 写入扬声器缓冲（VirtualDac，供 REMOTE_SUBMIX/录音/推流捕获）与下行环形缓冲；
//  - readDownlink：从下行环形缓冲非阻塞取对端 PCM（本端"听到"），由输入流在通话态读取。
//
// 为什么要有泵线程：SIM 通话不经过 AP 的音频流（framework 在 MODE_IN_CALL 下不会为通话
// 声音开 AudioTrack/AudioRecord），此前 open/read 只挂在流的 transfer 上，导致被叫侧
// 的 audio HAL 从不打开 /dev/hvcN，语音桥两端只有一端在动（实测一端 4.7 MB、另一端 0 B）。
class VoiceBridge {
  public:
    explicit VoiceBridge(std::string devicePath = "/dev/hvc13",
                         std::shared_ptr<VirtualDac> speaker = nullptr);
    ~VoiceBridge();

    // 通话态切换：进入时打开设备并启动下行泵线程，退出时停泵并清空下行缓冲。
    void setInCall(bool inCall);
    bool inCall() const { return mInCall.load(std::memory_order_relaxed); }

    // 非阻塞写：把本端输出 PCM 送给宿主（上行）。
    void writeUplink(const void* data, size_t bytes);
    // 非阻塞读：从下行环形缓冲取对端 PCM；返回实际读到字节数，0 表示暂无数据。
    size_t readDownlink(void* out, size_t bytes);

  private:
    void ensureOpen();
    void startPump();
    void stopPump();
    void pumpLoop();

    std::string mDevicePath;
    std::atomic<bool> mInCall{false};
    std::atomic<int> mFd{-1};
    std::mutex mMutex;
    // 扬声器缓冲：下行 PCM 与本地播放共用同一个 VirtualDac（REMOTE_SUBMIX 捕获出口）。
    std::shared_ptr<VirtualDac> mSpeaker;
    // 下行环形缓冲：泵线程写、输入流读，二者不争抢 /dev/hvcN。
    VirtualDac mDownlink;
    std::thread mPump;
    std::atomic<bool> mPumpStop{false};
    std::mutex mPumpMutex;  // 保护泵线程启停（setInCall 与析构并发安全）
};

}  // namespace cdh::audio