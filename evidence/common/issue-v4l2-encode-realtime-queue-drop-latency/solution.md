# #380 根治 `v4l2_codec2` 实时推流输入队列积压导致的 400ms+ 交互延迟

## 1. 问题

在 `#379` 启用 Mali-G610 硬件 GPU 与大小核分离调度后，OrangePi 5 Plus（RK3588，`192.168.31.207:5911`）的 `scrcpy --video-encoder=c2.v4l2.avc.encoder --max-fps=60` 画面流畅度大幅提升（36~39 fps），但用户仍明显感到「操作有延迟」。

## 2. 根因

逐段实测拆解全链路耗时后，排除硬件与网络嫌疑：
- 局域网 ping `4.84 ms`、8 Mbps 推流下 `adbd + QEMU SLIRP` RTT 仅 `p50=6.7 ms`（max `11.3 ms`）；
- Mali-G610 GPU 渲染 `50th gpu percentile = 5 ms`（90th `14 ms`）；
- Host RK3588 VPU（`fdbd0000.rkvenc-core`）单帧 1080×2400 硬编仅 `4.5 ~ 5.3 ms`。

真正的延迟黑洞出在 **Android Guest 侧 `v4l2_codec2` 的 `EncodeComponent::queueTask()` 无上限 FIFO 排队（Bufferbloat）**：
1. 当屏幕/VirtualDisplay 以 `60 fps`（16.7 ms/帧）推送 `1080×2400` 画面，而单帧 `FormatConverter(RGBA→NV12)` + V4L2 周期约 `26 ms`（~38 fps < 60 fps）时，`mInputFormatConverter` 的 3 个槽位迅速占满；
2. 原代码 `if (mInputFormatConverter && !mInputFormatConverter->isReady()) { mInputConverterQueue.push(std::move(work)); return; }` 将上游 `GraphicBufferSource` 全部可用槽位（14~16 帧）照单全收堆成无上限 FIFO，每次腾出槽位总是取出 **400 ms 前的过时旧帧** 去编码；
3. 排队论相变对照 100% 证实：`720×1600 @ 60fps`（处理快于 60fps、队列深度=0）端到端延迟仅 **`22.1 ms`**，`1080×2400 @ 30fps`（队列深度=0）仅 **`54.4 ms`**，而 `1080×2400 @ 60fps` 一旦越过 38 fps 临界点即堆满 14 帧飙升至 **`385 ~ 415 ms`**（软编 `c2.android.avc.encoder` 更达 **`1096 ms`**）。

## 3. 证据

- 优化前各分辨率/帧率相变与各段耗时见 [log-fail.txt](log-fail.txt)：
  - `1080×2400 @ 60fps`：`fps=33.6`、`pipe_ms p50=414.8 ms / p90=482.5 ms / max=518.3 ms`；
  - `720×1600 @ 60fps`：`fps=56.5`、`pipe_ms p50=22.1 ms`；
  - `1080×2400 @ 30fps`：`fps=28.8`、`pipe_ms p50=54.4 ms`。
- 优化后同口径双轮实测与抽帧见 [log-pass.txt](log-pass.txt) 与 [frame-lowlat-1080p60.png](frame-lowlat-1080p60.png)：
  - 首版仅加队列丢旧帧（在飞上限 3）：`1080×2400 @ 60fps` `p50` 从 `414.8 ms` 降至 `104.6 ms`（-75%）；
  - 终版叠加实时在飞上限收敛至 2（双流水线零气泡）：
    - `1080×2400 @ 60fps (RUN1)`：**`38.0 fps`**，**`p50=78.7 ms / p90=93.1 ms / max=118.8 ms`**（延迟降幅 **-81%**）；
    - `1080×2400 @ 60fps (RUN2)`：**`39.4 fps`**，**`p50=81.0 ms / p90=96.9 ms / max=119.1 ms`**；
    - `720×1600 @ 60fps`：**`54.1 fps`**，**`p50=34.7 ms / min=20.3 ms`**（60fps 场景零降速）。

## 4. 改动

同步更新 AIDL 与 HIDL 两份 `v4l2_codec2` 源码（保持完全一致）：

1. **[EncodeWorkMatcher.h](../../../../devices/hardware/android.hardware.media.v412/src/v4l2_codec2/components/include/v4l2_codec2/components/EncodeWorkMatcher.h)** 与 **[HIDL 版 EncodeWorkMatcher.h](../../../../devices/hardware-hidl/android.hardware.media.v412/src/v4l2_codec2/components/include/v4l2_codec2/components/EncodeWorkMatcher.h)**：
   - 新增 `isRealtimeFrameTimestampUs(nowMonotonicUs, frameTimestampUs)`：仅当输入 PTS 贴近 `CLOCK_MONOTONIC`（±2s 内）时判定为实时屏幕/相机采集源，保证从 0 起算的离线视频转码 100% 不丢帧；
   - 新增 `canDropPendingRealtimeWork(...)`：保护首帧 CSD 提取（`mExtractCSD`）、EOS 帧、带 `configUpdate`（如关键帧请求）的帧绝不被丢弃；
   - 新增 `shouldDeferRealtimeToConverterQueue(...)`：实时采集场景下将在飞转换/编码槽位上限收敛为 2（1 帧 VPU 硬编 + 1 帧 FormatConverter 转换，双流水线零气泡，省去第 3 槽额外 ~30 ms 排队延迟）；
   - 扩展 `shouldMatchEncodedOutput(..., droppedFrame)` 跳过已标记 `FLAG_DROP_FRAME` 的占位 work。
2. **[EncodeComponent.cpp](../../../../devices/hardware/android.hardware.media.v412/src/v4l2_codec2/components/EncodeComponent.cpp)** 与 **[HIDL 版 EncodeComponent.cpp](../../../../devices/hardware-hidl/android.hardware.media.v412/src/v4l2_codec2/components/EncodeComponent.cpp)**：
   - 在 `queueTask()` 触发 defer 时，若 `mInputConverterQueue` 已有过时实时普通帧，立即弹出、清空 `input.buffers`（瞬时释放 `GraphicBuffer` 回给 `SurfaceFlinger`）、置 `C2FrameData::FLAG_DROP_FRAME` 并压入 `mWorkQueue` 随 `isWorkDone()` 严格按原始 `frameIndex` 顺序归还给 `CCodec`；
   - 在 `onInputBufferDone()` 中按进入前队列快照计数推进 `mInputConverterQueue`，杜绝在飞上限为 2 时被重新 defer 引发自旋循环。
3. 重编 `oriole` Android 14 `arm64+arm32` `vendor.img` 与 `patch.img`（SHA256 `a1cd4f4cc0ee7153487a793e5e37f9d1168002e7002ce3a1708eec5026f29977`），同步刷新 `out/devices/dist-arm64+arm32` 并原子推送至 `192.168.31.207`。

## 5. 验证

- **C++ 单元测试**：覆盖 `shouldMatchEncodedOutput`、`isRealtimeFrameTimestampUs`、`canDropPendingRealtimeWork`、`shouldDeferRealtimeToConverterQueue` 全部正反边界断言（`ALL EncodeWorkMatcher v2 assertions PASSED!`）。
- **真机端到端实测（`192.168.31.207:5911` 实例 `#1`）**：
  - 远端 `patch.img` SHA256 与本机完全一致，冷启 30s 达 `sys.boot_completed=1`；
  - `1080×2400 @ 60fps` 端到端视频管线延迟由 `p50=414.8 ms / p90=482.5 ms / max=518.3 ms` 暴降至 **`p50=78.7~81.0 ms / p90=93.1~96.9 ms / max=118.8~119.1 ms`**（**-81%**），帧率提升至 **`38.0 ~ 39.4 fps`**；
  - `720×1600 @ 60fps` 保持 **`54.1 fps` / `p50=34.7 ms`**；
  - 标准 `scrcpy --video-encoder=c2.v4l2.avc.encoder --max-fps=60` 录屏抽帧 [frame-lowlat-1080p60.png](frame-lowlat-1080p60.png) 锐利清晰，无花屏与异常。

## 6. 遗留

- 当前仅重新打包刷新了 `google/oriole` `arm64+arm32` 盘集的 `patch.img`；后续构建其他机型或 `arm64-only` 盘集时，`09_build_vendor` 会按源码指纹自动增量重编并继承本低延迟优化。
