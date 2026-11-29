// Copyright 2026 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef ANDROID_V4L2_CODEC2_COMPONENTS_ENCODE_WORK_MATCHER_H
#define ANDROID_V4L2_CODEC2_COMPONENTS_ENCODE_WORK_MATCHER_H

#include <stddef.h>
#include <stdint.h>

namespace android {

inline bool shouldMatchEncodedOutput(bool endOfStream, bool hasInputBuffer,
                                     bool droppedFrame = false) {
    if (droppedFrame) {
        return false;
    }
    return !endOfStream || hasInputBuffer;
}

// 仅当输入时间戳贴近系统 CLOCK_MONOTONIC（±2s 内）时判定为实时屏幕/相机采集源，
// 避免对从 0 开始计时的离线视频转码任务误丢帧。
inline bool isRealtimeFrameTimestampUs(int64_t nowMonotonicUs, int64_t frameTimestampUs) {
    if (frameTimestampUs <= 0 || nowMonotonicUs <= 0) {
        return false;
    }
    int64_t diff = nowMonotonicUs - frameTimestampUs;
    if (diff < 0) {
        diff = -diff;
    }
    return diff <= 2000000LL;
}

// 判定排队中的旧帧是否可以安全丢弃（避免实时推流在编码器吞吐略低于屏幕刷新率时
// mInputConverterQueue 堆满 10+ 帧造成 300~500ms 互动延迟）。
inline bool canDropPendingRealtimeWork(bool extractingCSD, bool pendingHasInput,
                                       bool pendingIsEOS, bool pendingHasConfigUpdate,
                                       bool incomingIsEOS, bool incomingIsRealtime) {
    if (extractingCSD || incomingIsEOS || !incomingIsRealtime) {
        return false;
    }
    return pendingHasInput && !pendingIsEOS && !pendingHasConfigUpdate;
}

// 实时采集场景下将同时在飞转换/编码帧数收敛为 2（1 帧在 VPU 硬编 + 1 帧在做格式转换，
// 足以 100% 隐藏硬件 VPU 耗时，同时避免第 3 个在飞槽位额外引入一帧排队延迟）。
inline bool shouldDeferRealtimeToConverterQueue(bool converterReady, bool extractingCSD,
                                                bool incomingIsEOS, bool incomingIsRealtime,
                                                size_t inFlightInputCount) {
    if (!converterReady) {
        return true;
    }
    if (!extractingCSD && !incomingIsEOS && incomingIsRealtime && inFlightInputCount >= 2u) {
        return true;
    }
    return false;
}

}  // namespace android

#endif  // ANDROID_V4L2_CODEC2_COMPONENTS_ENCODE_WORK_MATCHER_H
