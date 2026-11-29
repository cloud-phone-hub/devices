# #376 根治开发板硬件编码推流卡顿：`virtio_media` `poll` 死循环空转与 `vhost-device-media` 漏调 `rearm_capture_poll`

- **设备/机型**：通用（实测机型：`google/oriole` Pixel 6 Android 14 `14-AP2A.240905.003.F1-20240815`，宿主机：`192.168.31.205` OrangePi 6 Plus / CIX P1 ARM64 开发板，ARM Mali-G720-Immortalis + Linlon VPU `mvxdec`/`mvxenc`）
- **状态**：已闭环（2026-11-29）
- **关联条目**：接 [`../issue-board-mali-gpu-v4l2-hw-codec-and-arm32-image/solution.md`](../issue-board-mali-gpu-v4l2-hw-codec-and-arm32-image/solution.md)（#375）

---

## 1. 问题

在 OrangePi 6 Plus（`192.168.31.205`）打通原生 ARM Mali-G720-Immortalis OpenGL ES 3.2 硬件加速与 Linlon VPU 硬件编解码（#375）后，使用 `scrcpy -s 192.168.31.205:5919 --no-audio` 投屏操作仍然非常卡顿：

1. **静止推流时 CPU 异常飙高**：Guest 内 `android.hardware.media.c2@1.2-service-v4l2-64` 长期占据 **148%~177% CPU**（`V4L2DeviceThread` 92.5% + `EncodeComponent` 85.1%，内核态 `sys` 128%），拖累宿主机 `qemu-system-aarch64` 持续 **250% CPU**；
2. **连续滑动时画面周期性卡顿掉帧**：Settings 长列表快速滚动 9.15 秒期间，GPU 端实际渲染 662 帧（~73 fps，GPU 中位数耗时仅 3ms，Jank 仅 1.66%），但 `scrcpy` 经硬件编码 `c2.v4l2.avc.encoder` 仅收到 184 帧（**20.1 fps**），远低于软编对照（244 帧 / **27.5 fps**），且视频包 PTS 呈现精确的「**每 100ms 突发吐出 2 帧、其余 85~95ms 完全停滞**」节律。

---

## 2. 根因

实时 profiling 与全链路代码走查定位出**两个叠加缺陷**，并非未走 GPU/VPU 硬件加速：

### 根因一：Guest `virtio_media_device_poll()` 的 `EPOLLOUT` 与 `EPOLLERR` 语义错误（导致双核 177% 乒乓空转）

`devices/modules/virtio_media/virtio_media_driver.c`（及同源副本 `qemu/backend/media-device-linux/driver/virtio_media_driver.c`）中：

```c
if (req_events & (EPOLLOUT | EPOLLWRNORM)) {
    if (!output_queue->streaming)
        rc |= EPOLLERR;
    else if (output_queue->queued_bufs <
             output_queue->allocated_bufs)
        rc |= EPOLLOUT | EPOLLWRNORM;
}
```

- `queued_bufs < allocated_bufs` 是内核 `vb2_core_poll()` 仅在 `q->fileio`（`write()` 文件 I/O 模拟模式）下使用的条件；在 V4L2 streaming M2M 模式下（对照 `drivers/media/v4l2-core/v4l2-mem2mem.c` 的 `v4l2_m2m_poll_for_data()`），`EPOLLOUT | EPOLLWRNORM` 仅当 `!list_empty(&output_queue->pending_dqbufs)`（有已完成待 `DQBUF` 的输入 buffer）时才能置位；
- 编码器空闲时 `output_queue->queued_bufs == 0 < allocated_bufs (2)` 恒成立，而 CAPTURE 队列预挂着 buffer 促使 `V4L2DevicePoller` 持续监听 `POLLIN | POLLOUT` → `poll()` 0ns 立即返回 `EPOLLOUT` → `EncodeComponent::serviceDeviceTask` 对 CAPTURE 执行 `DQBUF` 得到 `EAGAIN` → `V4L2Queue::dequeueBuffer()` 再次调 `schedulePoll()` 写 `eventfd` → 双线程每秒数十万次乒乓空转吃满 2 核并塞爆 `EncodeComponent` 任务队列；
- 同时，单侧队列未流式或空时直接置 `EPOLLERR`（而非像 `v4l2_m2m_poll_for_data()` 那样仅在两侧队列均空闲时返回 `EPOLLERR`），在 `v4l2_codec2` 启动/单侧待机窗口也会引起 `poll()` 假唤醒空转；此外 `virtio_media_ioctls.c` 在 `streamon`/`qbuf` 更新 `streaming`/`queued_bufs` 时未持 `session->queues_lock`。

### 根因二：宿主 `vhost-device-media` 漏调 `rearm_capture_poll()`（导致硬件编码被锁死在 100ms 定时器 × 2 帧 = 20 fps）

`qemu/backend/media-device-linux/device/src/devices/v4l2_device_proxy.rs` 仅在 `STREAMON(CAPTURE)` 且 `should_poll_capture()` 为真时调用一次 `session.rearm_capture_poll()`（通过 `EPOLL_CTL_DEL` + `EPOLL_CTL_ADD` 重新将设备挂上内核 `done_wq` 等待队列）：

- 但 `v4l2_codec2` 的启动顺序是**先 `STREAMON(CAPTURE)`（此时 `capture_num_queued == 0`，不进 `rearm_capture_poll()`），再 `QBUF(CAPTURE)`**；运行期若 2 个 CAPTURE buffer（`kOutputBufferCount = 2`）被 `drain_capture()` 同时取空（`capture_num_queued` 降为 0），`pop_capture()` 会调 `disable_event(CaptureReady)`，后续重新 `QBUF(CAPTURE)` 时第 1775 行只调了 `poller.enable_event(CaptureReady)`（底层仅 `EPOLL_CTL_MOD`），**未调用 `rearm_capture_poll()`**；
- `EPOLL_CTL_MOD` 无法补登记驱动 waitqueue：一旦某一刻 `QBUF` 时 VPU 尚未编完，接力唤醒链立即断裂，宿主彻底收不到 Linlon `mvxenc` 完成帧时的 `EPOLLIN` 中断，只能死等 `CAPTURE_WATCHDOG_INTERVAL_MS = 100ms` 兜底定时器到期后一次性强拉出积压的 2 帧（`2 帧 / 100ms = 20.0 fps`）。

---

## 3. 证据

详见证据日志 [`log-fail.txt`](log-fail.txt) 与 [`log-pass.txt`](log-pass.txt)：

- **硬件加速铁证**：
  - GPU：宿主 `vhost-user-gpu` 仅映射 `/dev/mali0`、`/opt/cixgpu-pro/lib/aarch64-linux-gnu/libEGL_cix.so.1.4.0` 与 `libmali.so.0.53.0`（零 Zink、零 llvmpipe），内核活跃 `mali-gpu` 线程；Guest `dumpsys gfxinfo com.android.settings` 实测 GPU 中位数仅 **3ms**、90 分位 **7ms**；
  - VPU：宿主 `vhost-device-media` 分别代理 `/dev/video0`（Linlon `mvxdec`）与 `/dev/video1`（Linlon `mvxenc`），Guest `scrcpy` 走 `c2.v4l2.avc.encoder`，推流 43 fps 1080×2400 H.264（4.63 Mbps）时宿主 `vhost-device-media` CPU 仅 **5.0%**。
- **修复前劣化数据（`log-fail.txt`）**：
  - Guest `top`：`PID 562 android.hardware.media.c2@1.2-service-v4l2-64` 占 **148%~177% CPU**（`V4L2DeviceThread 92.5%` + `EncodeComponent 85.1%`），`800%cpu 128%sys 572%idle`；宿主 `qemu-system-aarch64` 达 **250% CPU**；
  - 仅修 `virtio_media` poll 后，`c2` 静止 CPU 降为 0.0%，但 Settings 10s 滚动录屏（`settings_hw.mp4`）仍为 184 帧 / 9.15s = **20.1 fps**，PTS 间隔呈精确 100ms 周期成对突发（`0.681/0.695 → 0.773/0.784 → 0.861/0.876 → 0.972/0.983 → 1.072/1.083 …`）。

---

## 4. 改动

1. **修复 Guest `virtio_media` 驱动 `poll()` 语义与队列锁**（同步两处源码）：
   - [`devices/modules/virtio_media/virtio_media_driver.c`](../../../../modules/virtio_media/virtio_media_driver.c)
   - [`qemu/backend/media-device-linux/driver/virtio_media_driver.c`](../../../../qemu/backend/media-device-linux/driver/virtio_media_driver.c)
     - 严格对齐 Linux `v4l2_m2m_poll_for_data()`：`EPOLLOUT | EPOLLWRNORM` 仅在 `!list_empty(&output_queue->pending_dqbufs)` 时置位；`EPOLLIN | EPOLLRDNORM` 在 `!list_empty(&capture_queue->pending_dqbufs) || capture_queue->is_capture_last` 时置位；M2M 同时监听 IN/OUT 时仅当双队列均 `idle` 才返回 `EPOLLERR`。
   - [`devices/modules/virtio_media/virtio_media_ioctls.c`](../../../../modules/virtio_media/virtio_media_ioctls.c)
     - `virtio_media_streamon()` 与 `virtio_media_qbuf()` 修改 `streaming` / `queued_bufs` 时加 `session->queues_lock` 保护，消除与 `virtio_media_device_poll()` 的并发竞争。
2. **修复宿主 `vhost-device-media` 漏调 `rearm_capture_poll()` 与排空后 `V4L2_ENC_CMD_START` 兼容**：
   - [`qemu/backend/media-device-linux/device/src/devices/v4l2_device_proxy.rs`](../../../../qemu/backend/media-device-linux/device/src/devices/v4l2_device_proxy.rs)
     - 在 `qbuf(CAPTURE)` 使 `should_poll_capture()` 从 `false -> true` 时调用 `session.rearm_capture_poll()`；
     - 在 `streamon(OUTPUT)`（且 CAPTURE 已就绪）、`queue_eos_input()` 及 `encoder_cmd(V4L2_ENC_CMD_START)` 重新启用 CAPTURE 监听时同步调用 `session.rearm_capture_poll()`；
     - 当 `V4L2_ENC_CMD_STOP` 经 `queue_eos_input()` 模拟排空后、驱动（如 Linlon `mvxenc`）对随后的 `V4L2_ENC_CMD_START` 返回错误时，降级复位代理侧 `capture_reached_last` / `eos_out_index` 并返回 `Ok(cmd)`，避免 Guest `V4L2Encoder` 报 `0xe (C2_CORRUPTED)` 导致 `scrcpy` 释放编码器时触发 `IllegalStateException: releaseOutputBuffer() is valid only at Executing states`。
3. **优化 `v4l2_codec2` 编码热路径消除单帧 36~44 ms 串行阻塞与队列积压**（同步修改 `devices/hardware-hidl/android.hardware.media.v412/src/v4l2_codec2/` 与 `devices/hardware/android.hardware.media.v412/src/v4l2_codec2/`）：
   - `common/{include/v4l2_codec2/common/FormatConverter.h,FormatConverter.cpp}`：内建 3 线程持久化条带工作池（+调用线程共 4 路偶数行并行 `libyuv::ABGRToI420 + MergeUVPlane`），让每条带临时 U/V 留在核心 L2 缓存；
   - `v4l2/{include/v4l2_codec2/v4l2/V4L2Encoder.h,V4L2Encoder.cpp}`：缓存 `mCachedInputFormat` / `mCachedOutputFormat`，消灭热路径每帧 3 次跨 VM `VIDIOC_G_FMT` ioctl（及对 `virtio_media` `vv->vlock` 的争用），步幅一致时改用单次整块 `memcpy`；
   - `components/{include/v4l2_codec2/components/EncodeComponent.h,EncodeComponent.cpp}`：`adjustFramerate()` 改为 EMA 平滑 + 500 ms 节流窗口，消灭每帧因帧间隔抖动触发跨 VM `VIDIOC_S_PARM` ioctl（3.8 ms → 0.02 ms）；
   - `components/include/v4l2_codec2/components/VideoEncoder.h`：`kInputBufferCount` / `kOutputBufferCount` 从 2 调至 3，消除双缓冲流水线气泡。
4. **重编并同步产物**：
   - 重编 `cdh_media.ko`（`04_build_modules`）与 `android.hardware.media.v412@hidl`（`08_build_hardware`），按 `AGENTS.md §6` 重打 `arm64-only` 与 `arm64+arm32` 两套盘集的 `vendor.img`、`vendor_dlkm.img`、`patch.img` 及 `vda` 盘集；
   - 增量重编 Linux ARM64 `out/qemu/dist/linux/libexec/vhost-device-media` 并部署到 `192.168.31.205`。

---

## 5. 验证

1. **OrangePi 6 Plus (`192.168.31.205`) 实例 `#6`（`192.168.31.205:5919`）前后实测对比（`log-pass.txt`）**：
   - **静止推流 CPU**：`android.hardware.media.c2@1.2-service-v4l2-64` 从 **177%** 降至 **0.0%**（`V4L2DeviceThread 0.0%`、`EncodeComponent 0.0%`），Guest 空闲率 `572%idle → 711%idle`；
   - **稳态宿主 CPU**：宿主机整机空闲率达 **95.2% idle**，`qemu-system-aarch64` 从 **250%** 降至 **25.7%**；
   - **Settings 10s 连续滚动硬编推流（1080×2400 H.264，`c2.v4l2.avc.encoder`）**：
     - 不限帧率：从最初 **20.1 fps**（100 ms 周期停顿）→ 修 `rearm_capture_poll` 后 **43.0 fps** → 再优化 `v4l2_codec2` 热路径后飙升至 **530 帧 / 9.64s = 55.0 fps（8.38 Mbps，软编 27.5 fps 的 2.0 倍）**；`updateEncodingParameters` `3.8 ms → 0.02 ms`、`encodeLinear` `0.63 ms → 0.04 ms`、`convertBlock` `12.86 ms → 8.90 ms`，最大尾延迟 `258 ms → 87.9 ms`、`Missed Vsync = 0`；
     - 配合 `--max-fps=60`：输出 **376 帧 / 6.96s = 54.1 fps（10.1 Mbps）**，`convertBlock` 中位数降至 **`7.86 ms`**（`lock` 3.47 ms），硬件 VPU 编码往返中位数降至 **`9.90 ms`**，完整编码输出中位数降至 **`22.61 ms`**（最大 `59.42 ms`，相比最初 `258 ms` 降低 77%）；
     - 满载滚动期宿主 `vhost-device-media` 仅占 **5.0% CPU**、`vhost-user-gpu` 占 27.7%、`mali-gpu` 占 3.0%，整机仍有 **66.6% idle**。
2. **自动化测试**：
   - Rust：`cargo test --lib v4l2_device_proxy` **26 passed, 0 failed**；
   - Go：`daemon/backend/...` 与 `pipeline/stages/{10_build_vendor_dlkm,11_build_patch,13_pack_vda}/...` 全绿；
   - `arm64-only` 与 `arm64+arm32` 两套 `pack_vda` 盘集重打通过。

---

## 6. 遗留

- `gralloc lock` 同步读回 1080×2400 RGBA（10.37 MB）占 ~3.5~4.4 ms，受限于 virtio-gpu 不支持 YUV graphic buffer 的既有架构；如需更极致低延迟，客户端 `scrcpy` 可配合 `--max-fps=60`（或 `--max-size=1600`）避免 90 Hz 屏产出超过编码上限形成队列积压；
- Guest 内 `drm` / `android-hardware-media-c2-hal` / `vendor-dolby-media-c2-hal` 三个厂商无关服务每 5s 触发一次 `flags_health_check` 退出重启（导致稳态 `init second_stage` 间歇占 ~20% CPU），可后续按机型清单屏蔽清理以进一步压低空载功耗。
