# #377 `arm64+arm32` 模式 32 位图形 SP-HAL 缺失致 `zygote` 崩溃循环与 RK3588（192.168.31.207）开发板部署闭环

- **编号**：#377
- **分组**：`common/`（跨机型 `09_build_vendor` 32 位图形 SP-HAL 对齐 + 异构 ARM64 开发板部署）
- **日期**：2026-11-29
- **验证机型 / 节点**：`google/oriole` Android 14（`14-AP2A.240905.003.F1-20240815`，`--abi-mode=arm64+arm32`）部署于 `192.168.31.207`（OrangePi 5 Plus / RK3588，Linux `6.1.99-rockchip-rk3588 aarch64`，工作路径 `/home/orangepi/cloud-phone-hub`）

---

## 一、问题

将 `--abi-mode=arm64+arm32` 构建的 `google/oriole` 镜像部署至具备原生 AArch32 EL0 硬件支持的 OrangePi 5 Plus（RK3588，`192.168.31.207`）后，连续遇到两个阻塞：

1. **RK3588 big.LITTLE 异构核运行 KVM `-cpu host` 失败**：直接启动 `daemon` 拉起 `qemu-system-aarch64` 时，QEMU 立即报 `Could not set register demuxed reg 6020000000110000 ... Failed to put registers after init: Invalid argument` 退出。
2. **Guest 32 位 `zygote` 陷入无限崩溃循环**：KVM 正常开机、32 位原生二进制（`/vendor/bin/boringssl_self_test32`）执行成功，但 32 位 `zygote` 在 `libandroid_runtime.so` 预加载 EGL 时触发 `F libEGL : couldn't find an OpenGL ES implementation, make sure one of persist.graphics.egl, ro.hardware.egl and ro.board.platform is set` 并不断重启，导致系统无法进入桌面。

---

## 二、根因

1. **异构大小核 CCSIDR 寄存器不一致**：RK3588 的 CPU 0~3 为 Cortex-A55，CPU 4~7 为 Cortex-A76。KVM `-cpu host` 在未限定同构核集合时，vCPU 线程跨大小核调度触发 `CCSIDR` 缓存描述寄存器校验失败（`EINVAL`）。
2. **`09_build_vendor` 未在 `arm64+arm32` 模式下补齐 32 位图形 SP-HAL**：
   - `alignVendorGpuConfig()` 将 `vendor/build.prop` 中的 `ro.hardware.egl` 切为 `meow`、`ro.hardware.vulkan` 切为 `mali`（对齐 64 位 GPU interposer `lib64/egl/libEGL_meow.so` / `lib64/hw/vulkan.mali.so`），但 `vendor/lib/egl/` 仅保留底包的 `lib{EGL,GLESv1_CM,GLESv2}_mesa.so`，缺少对应的 32 位 `*_meow.so` 及 `lib/hw/vulkan.mali.so`；
   - `alignVendorGrallocConfig()` 原先无条件把 32 位底包 `lib/libminigbm_gralloc*.so` 与 `lib/hw/{mapper,gralloc}.minigbm.so` 全部列入 `staleFiles` 删除，且仅重命名 64 位 `lib64/hw/mapper.minigbm.so -> mapper.<suffix>.so`，同时 `downgradeLegacyNativeMapperVintf()` 也仅在 `lib64/hw/` 建 HIDL `mapper@4.0-impl*.so` 软链，导致 32 位 `zygote` 和 32 位应用缺少 32 位 EGL/Vulkan/Mapper SP-HAL 及其 `same_process_hal_file` SELinux 标签。
3. **本机旧版 `secure_env.elf` 与 `207` 宿主机媒体硬件差异**：本机 `out/qemu/dist/linux/libexec/secure_env.elf` 曾滞后于新版 `daemon` 的 `--attestation_mode` 参数（同步新版 3.0M 二进制后消除）；此外 `207` 宿主机媒体硬件为 Rockchip `/dev/mpp_service`（非标准 V4L2 `/dev/video*` M2M），Guest 内无 `/dev/video*` 节点，故 `scrcpy` 需使用 `c2.android.avc.encoder` 软编推流。

---

## 三、证据

- 失败日志见同目录 [log-fail.txt](log-fail.txt)：
  - RK3588 未绑核启动 QEMU：`Could not set register demuxed reg 6020000000110000 ... Failed to put registers after init: Invalid argument`；
  - 32 位 `zygote` 崩溃：`F libEGL : couldn't find an OpenGL ES implementation, make sure one of persist.graphics.egl, ro.hardware.egl and ro.board.platform is set`；
  - 修复前 `vendor/lib/egl/` 仅有 `*_mesa.so`，`vendor/lib/hw/` 缺少 `mapper.pixel.so`、`android.hardware.graphics.mapper@4.0-impl*.so` 与 `vulkan.mali.so`，`vendor/lib/libminigbm_gralloc.so` 被误删。
- 修复通过日志见同目录 [log-pass.txt](log-pass.txt) 及亮屏截图 [screen-pass.png](screen-pass.png)。

---

## 四、改动

1. **[agent/modules/pipeline/stages/09_build_vendor/files_compat.go](../../../../agent/modules/pipeline/stages/09_build_vendor/files_compat.go)**：
   - `alignVendorGrallocConfig()`：在 `plan.SupportsArm32()` 为真时，保留 32 位 `lib/libminigbm_gralloc.so`、`lib/libminigbm_gralloc4_utils.so`、`lib/hw/mapper.minigbm.so`、`lib/hw/gralloc.minigbm.so`，并将 `lib/hw/mapper.minigbm.so` 重命名为 `lib/hw/mapper.<suffix>.so`、`lib/hw/gralloc.minigbm.so` 重命名为 `lib/hw/gralloc.<grallocSuffix>.so`；在 `vendor_file_contexts` 补齐 `/(vendor|system/vendor)/lib/libminigbm_gralloc.*\.so u:object_r:same_process_hal_file:s0`；
   - `downgradeLegacyNativeMapperVintf()`：在 `plan.SupportsArm32()` 且 `lib/hw/mapper.<suffix>.so` 存在时，同步为 32 位 `lib/hw/` 及板级子目录（如 `gs101/`）创建 `android.hardware.graphics.mapper@4.0-impl*.so -> mapper.<suffix>.so` 相对软链接；
   - `alignVendorGpuConfig()`：在 `plan.SupportsArm32()` 时，为 32 位 `lib/egl/lib{EGL,GLESv1_CM,GLESv2}_meow.so` 建立指向 `*_mesa.so` 的相对软链接，并为 `lib/hw/vulkan.mali.so` 建立指向 `vulkan.virtio.so`（回退 `vulkan.pastel.so`）的相对软链接；`arm64-only` 模式行为保持零变化。
2. **[agent/modules/pipeline/stages/09_build_vendor/abi_mode_test.go](../../../../agent/modules/pipeline/stages/09_build_vendor/abi_mode_test.go)**：
   - 新增同目录单元测试 `TestAlignVendorArm32GraphicsSphal`，覆盖 `arm64+arm32` 全部 32 位图形 SP-HAL 保留、重命名、软链接、SELinux 标签与 `arm64-only` 对照清理。
3. **`192.168.31.207:/home/orangepi/cloud-phone-hub/` 部署配置**：
   - 将 `orangepi` 加入 `kvm`、`render` 组；部署 `daemon-linux-arm64/{daemon,firmware}`、`qemu/dist/linux/`（含同步后的新版 `secure_env.elf`）、`adbkey.pub` 以及 `arm64+arm32` 版 `images/google/oriole/14-AP2A.240905.003.F1-20240815/`；
   - 固化 `/home/orangepi/cloud-phone-hub/start-daemon.sh`，通过 `taskset -c 4-7` 将 `daemon` 与其子进程（`qemu-system-aarch64`）绑定至 4 颗同构 Cortex-A76 大核。

---

## 五、验证

1. **单元测试**：
   - `go test -v -run TestAlignVendorArm32GraphicsSphal ./stages/09_build_vendor/...` 与 `go test ./stages/09_build_vendor/...` 全部通过。
2. **镜像重建与产物校验**：
   - 重编 `out/agent/bin/pipeline`，执行 `--abi-mode=arm64+arm32 --only build_vendor --refresh` 与 `build_patch --refresh`，确认 `vendor/lib/libminigbm_gralloc.so`、`vendor/lib/egl/*_meow.so -> *_mesa.so`、`vendor/lib/hw/{mapper.pixel.so,android.hardware.graphics.mapper@4.0-impl*.so,vulkan.mali.so}` 及 `gs101/` 板级软链全部就位；同步更新 `out/devices/dist-arm64+arm32/.../patch.img`（SHA256 `9e48ef8b61f502d42f20f778f5bcfb486c69e9ac956d155c7f7031c3b77eb1ef`）。
3. **`192.168.31.207` 真机开机与 ARM32/投屏验收**：
   - 推送新版 `patch.img` 并启动实例 `#1`（PID `1438495`，亲和性 `4-7`，ADB `192.168.31.207:5911`），冷启动 **82 秒**直达 `sys.boot_completed=1`；
   - `ro.zygote=zygote64_32`、`ro.product.cpu.abilist=arm64-v8a,armeabi-v7a,armeabi`、`ro.product.cpu.abilist32=armeabi-v7a,armeabi`；
   - 32 位 `zygote`（PID `1122`）与 64 位 `zygote64`（PID `1123`）双进程持续稳定在线不重启，成功派生 `1783 webview_zygote`，`logcat` 中 0 条 `libEGL` fatal、0 条 `zygote` 崩溃、0 条 32 位图形库 SELinux `avc: denied`；
   - `/vendor/bin/boringssl_self_test32` 返回 0；
   - 亮屏 `screencap` 清晰呈现 1080×2400「欢迎使用 Pixel」中文开机向导（见 [screen-pass.png](screen-pass.png)）；
   - `scrcpy -s 192.168.31.207:5911 --no-audio --video-encoder=c2.android.avc.encoder` 成功录制 H.264 1080×2400 MP4（64 KB）。

---

## 六、遗留

1. **`207` 宿主机 GPU 用户态驱动**：`192.168.31.207`（Debian 12 / Rockchip 6.1.99）内核已暴露 `/dev/mali0`（Mali-G610），但系统未预装闭源 `libmali-valhall-g610` 用户态库，当前 `vhost-user-gpu` 走自带 `runtime-glibc` Mesa 26.0.3 `llvmpipe` 软渲染；后续如在 `207` 安装适配的 Mali-G610 用户态驱动即可直接切为硬件 GPU 加速。
2. **无 V4L2 宿主机自动降级编码器**：当前 `arm64+arm32` 镜像同时包含 `c2.v4l2.avc.encoder`（供带 V4L2 M2M 的板子如 OrangePi 6 Plus 硬编），在无 `/dev/video*` 的 RK3588（`/dev/mpp_service`）上默认 `scrcpy` 会优先尝试 `c2.v4l2.avc.encoder` 并抛 `CodecException`，需显式传 `--video-encoder=c2.android.avc.encoder`；后续可在 `android.hardware.media.c2@1.2-service-v4l2` 增加 `/dev/video*` 存在性探针，无设备时跳过注册以实现全自动回退。
