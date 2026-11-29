# #378 RK3588（OrangePi 5 Plus）接入 `libv4l-rkmpp` 硬件编解码全链路打通与 KVM `VM_PFNMAP` `memfd` 影子映射

- **编号**：#378
- **分组**：`common/`（跨平台 `daemon` 宿主媒体探测 + `vhost-device-media` Rockchip `libv4l-rkmpp` 协议与 KVM 兼容）
- **日期**：2026-11-29
- **验证机型 / 节点**：`google/oriole` Android 14（`arm64+arm32` 镜像）运行于 `192.168.31.207`（OrangePi 5 Plus / RK3588，Linux `6.1.99-rockchip-rk3588 aarch64`，工作路径 `/home/orangepi/cloud-phone-hub`）

---

## 一、问题

在 `192.168.31.207`（RK3588）上执行 `scrcpy -s 192.168.31.207:5911 --no-audio --video-encoder=c2.v4l2.avc.encoder --max-fps=60`（或不带 `--video-encoder` 默认选择 `c2.v4l2.avc.encoder`）时，连续抛出 `android.media.MediaCodec$CodecException` 并在 `MediaCodec.native_start()` 失败退出；根本原因是 `daemon` 原先只扫描内核 `/sys/class/video4linux/video*`，未发现 RK3588 的 Rockchip MPP 硬件编解码接口，且即使挂通后 `libv4l-rkmpp` 与 `v4l2r` / Rockchip 6.1 KVM 存在 5 处协议与内存映射差异。

---

## 二、根因

逐层联调定位到 6 个串联根因：

1. **宿主自动探测缺失**：RK3588 媒体硬件以 `/dev/mpp_service` + `/usr/lib/aarch64-linux-gnu/libv4l/plugins/libv4l-rkmpp.so` + 普通配置文件节点 `/dev/video-dec0`、`/dev/video-enc0` 形式提供，需通过 `LD_PRELOAD=/usr/lib/aarch64-linux-gnu/libv4l/v4l2convert.so` 拦截 `open/ioctl/mmap/close/dup` 转发至 `libv4l-rkmpp`，原 `daemon/backend/media.go` 未做探测与 `LD_PRELOAD` 注入。
2. **默认编码分辨率上限过低**：`/dev/video-enc0` 原仅含 `enc` 一行，导致 `libv4l-rkmpp` 默认将 `max-width/max-height` 钳制为 `1920×1080`，无法承载 `1080×2400` 竖屏分辨率（写为 `type=enc / codecs=H.264:VP8 / max-width=4096 / max-height=4096` 后协商通过 `1088×2400`）。
3. **未实现 `VIDIOC_TRY_ENCODER_CMD` / `VIDIOC_ENCODER_CMD(STOP)` / `SUBSCRIBE_EVENT(EOS)`**：`libv4l-rkmpp` 对这三个 ioctl 均返回 `ENOTTY`，且 `S_FMT` 对压缩格式要求 `plane_fmt[0].sizeimage > 0`；Guest `V4L2Encoder::initialize()` 在 `S_FMT` 之前先调 `VIDIOC_TRY_ENCODER_CMD(STOP)` 被拒导致创建失败。
4. **`VIDIOC_QUERYBUF` / `VIDIOC_DQBUF` 严格平面数与 `memory` 字段校验**：`v4l2r` 默认传 `v4l2_buffer.length = VIDEO_MAX_PLANES (8)` 且 `memory = 0`；而 `libv4l-rkmpp` 的 `rkmpp_to_v4l2_buffer` 严格要求 `length == num_planes`（报 `wrong buffer planes: 8(expected: 2)`），且依赖调用方传入 `memory`（否则返回 `memory=0` 令 `V4l2Buffer::try_from` 报 `EINVAL`）。
5. **非页对齐 `mem_offset` 与 `NM12` 空 `plane[1]`**：`libv4l-rkmpp` 返回 `0x90000/0x90001/0x90002`（`(queue << 16) | index`，非 4096 对齐，会被 Guest 内核 `sys_mmap` 拒绝），且 `NM12` `plane[1].length == 0`。
6. **Rockchip 6.1 KVM 无法对 `dma_heap` `VM_PFNMAP` VMA 建 Stage-2 页表**：`libv4l-rkmpp` 经 `EXPBUF` 导出的 `/dev/dma_heap/system-uncached` DMA-BUF fd 直接交给 QEMU `VHOST_USER_BACKEND_SHMEM_MAP` 后，Guest 首帧 `memcpy` 读取 RK3588 VPU 编码出的 73,936 B（`0x120d0`）H.264 关键帧时，KVM 立即返回 `-EFAULT`（`error: kvm run failed Bad address`）挂起虚拟机。

---

## 三、证据

- 失败日志见同目录 [log-fail.txt](log-fail.txt)（覆盖上述全部 6 层报错日志：`Device does not support flushing`、`wrong buffer planes: 8(expected: 2)`、`rkmpp_querybuf memory=0`、`error: kvm run failed Bad address`、`rkmpp_dqbuf(624): ERR: failed to convert buffer`）。
- 通过日志见同目录 [log-pass.txt](log-pass.txt) 与从 RK3588 硬件编码 MP4 流中抽出的实机帧截图 [rkmpp-hw-encode-frame.png](rkmpp-hw-encode-frame.png)。

---

## 四、改动

1. **[agent/modules/daemon/backend/media.go](../../../../agent/modules/daemon/backend/media.go)** & **[gpu_media_test.go](../../../../agent/modules/daemon/backend/gpu_media_test.go)**：
   - 在内核 `/sys/class/video4linux/video*` 未命中时，自动回退探测 Rockchip `libv4l-rkmpp`（`/dev/mpp_service` + `/dev/video-{dec,enc}0` + `libv4l/plugins/libv4l-rkmpp.so` + `v4l2convert.so`），并在拉起 `vhost-device-media` 时自动合并注入 `LD_PRELOAD=<v4l2convert.so>`；
   - 新增同目录单元测试 `TestProbeRockchipLibv4lTarget` 与 `TestMergeLDPreloadEnv`。
2. **[qemu/backend/media-device-linux/device/src/devices/v4l2_device_proxy.rs](../../../../qemu/backend/media-device-linux/device/src/devices/v4l2_device_proxy.rs)**：
   - 新增 `ensure_coded_capture_sizeimage()`（压缩格式 `sizeimage == 0` 默认补 2 MiB）与 `device_supports_coded_capture()`；
   - `try_encoder_cmd` / `encoder_cmd` / `subscribe_event(EOS)` 在底层驱动不支持时由代理层兼容模拟（复用既有 `queue_eos_input` 排空逻辑）；
   - 新增 `host_querybuf()` / `host_dqbuf()`（在 `V4l2Session` 缓存 `output/capture_num_planes` 与 `output/capture_memory`，传入精确平面数与 `memory` 类型）；
   - 新增 `guest_mmap_offset()` 将非 4096 对齐的 `rkmpp` 伪偏移映射为唯一页对齐代理键（标准内核驱动零改动），并跳过 `length == 0` 空 plane；
   - 新增 `RkmppMmapShadow`（仅对 `driver == "rkmpp"` 启用）：`do_mmap` 创建普通匿名 `memfd` 映入 QEMU SHMEM BAR 规避 Rockchip 6.1 KVM `VM_PFNMAP` `EFAULT`，宿主侧持有 DMA-BUF + `memfd` 双映射，在 `pop_capture`（DQBUF）与 `qbuf_host`（OUTPUT MMAP QBUF）按实际 `bytesused` 做微秒级同步；
   - 新增 4 项 Rust 单元测试（`coded_capture_sizeimage_filled_when_zero`、`unchecked_buffer_uses_exact_mplane_count`、`guest_mmap_offset_aligns_unaligned_rkmpp_offsets`、`rkmpp_mmap_shadow_sync_roundtrip`，总计 30/30 全绿）。
3. **`192.168.31.207:/home/orangepi/cloud-phone-hub/`**：
   - 更新 `daemon-linux-arm64/daemon` 与 `qemu/dist/linux/libexec/vhost-device-media`；
   - 在 `start-daemon.sh` 持久化写入 `/dev/video-enc0` 4K 配置（`type=enc / codecs=H.264:VP8 / max-width=4096 / max-height=4096`），并改用 `setsid nohup taskset -c 4-7` 脱离会话运行。

---

## 五、验证

1. **自动化单元测试**：
   - Go：`cd agent/modules/daemon && go test ./backend/... ./run/...` 全部通过；
   - Rust：`cargo test --offline --lib v4l2_device_proxy` **30/30 通过**；`build/qemu/build-qemu-linux all` 发布新版 `vhost-device-media`。
2. **`192.168.31.207` 真机硬件编码实测**：
   - 启动实例 `#1` 后自动拉起双 `vhost-device-media`（`/dev/video-dec0` 解码器 + `/dev/video-enc0` 编码器），Guest 出现 `/dev/video0` 与 `/dev/video1`；
   - 执行 `scrcpy -s 192.168.31.207:5911 --no-audio --video-encoder=c2.v4l2.avc.encoder --max-fps=60 --no-window --time-limit=6` 零报错录出 **750 KB / 1080×2400 H.264 MP4（22 帧，2.33 Mbps）**，`V4L2Encoder` 稳定运行于 `OUTPUT=USERPTR + CAPTURE=MMAP(memfd shadow)`；
   - 紧接执行不指定 `--video-encoder` 的默认 `scrcpy -s 192.168.31.207:5911 --no-audio --max-fps=60 --no-window --time-limit=8` 重连成功，零报错录出 370 KB / 1080×2400 H.264 MP4；
   - 从硬编 MP4 抽帧审图（见 [rkmpp-hw-encode-frame.png](rkmpp-hw-encode-frame.png)）：1080×2400 画面清晰锐利、色彩准确、无绿边/花屏；
   - 空闲态 `android.hardware.media.c2@1.2-service-v4l2-64` CPU 占用 **`0.0%`**，`logcat` 零 `CodecException` / `IllegalStateException` / `V4L2_ENC_CMD_START` 报错。

---

## 六、遗留

- `192.168.31.207` 宿主机的 Mali-G610 硬件 GPU 仍待安装适配的闭源 `libmali-valhall-g610` 用户态库（当前走内置 Mesa `llvmpipe` 软渲染；本条目已彻底打通 RK3588 VPU 硬件编解码，不影响后续 GPU 驱动升级）。
- `rkmpp` 视频硬件解码（`c2.v4l2.avc.decoder` / `c2.v4l2.hevc.decoder`）已同步挂通 `/dev/video0` 并具备相同的 `RkmppMmapShadow` 保护，后续可补充 1080p/4K 视频播放专项压测。
