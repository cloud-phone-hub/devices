# #375 开发板 Mali 硬件 GPU 加速、Guest V4L2 硬件编解码全链路打通与 `arm64+arm32` 独立盘集构建

- **编号**：#375
- **日期**：2026-11-29
- **设备/范围**：引擎级 / 跨机型（宿主 `daemon` Linux GPU/V4L2 后端 + `pipeline` `v4l2_codec2` HIDL 变体与 `arm64+arm32` 独立盘集隔离；真机验证：`192.168.31.205` OrangePi 6 Plus CIX P1 ARM Mali-G720-Immortalis + Linlon VPU `mvxdec`/`mvxenc`，Guest 为 `google/oriole` Android 14 `14-AP2A.240905.003.F1-20240815`）
- **状态**：已闭环

---

## 一、问题

1. **开发板 `vhost-user-gpu` 退回软件渲染且持续刷报错**：
   - 在 `192.168.31.205`（OrangePi 6 Plus / CIX P1，配备 ARM Mali-G720-Immortalis GPU）上，宿主 `daemon` 启动 `vhost-user-gpu` 时误选非 3D 显示控制器 `/dev/dri/renderD128`（`linlondp`），且 `vhost-user-gpu` 包装脚本强塞 bundled Mesa 的 `GBM_BACKENDS_PATH` / `LIBGL_DRIVERS_PATH`，压掉了宿主机 `/opt/cixgpu-pro` Mali 驱动，日志狂报 `KMS: DRM_IOCTL_MODE_CREATE_DUMB failed: Permission denied` / `DRI2: failed to create screen`，退回 `llvmpipe` 软件渲染；
   - 切到 CIX 官方 `cixgpu-compat` Mesa 24.0.4 Zink on Mali Vulkan 后，因默认开启 `mesa_glthread` 与 renderpass 合并优化，在 Android 多 GL context 下会起 60+ 线程并在缺少 `VK_EXT_attachment_feedback_loop_layout` 时触发 `MESA: error: zink: DEVICE LOST!`。
2. **宿主 VPU 未透传至 Guest，且纯 Android 14 Guest 缺少 V4L2 硬件编解码器**：
   - 宿主机 `192.168.31.205` 具备 Linlon VPU 硬件解码 `/dev/video0`（`mvxdec`）与硬件编码 `/dev/video1`（`mvxenc`），但 `daemon/backend/media.go` 未自动探测 Linux `/dev/video*` 且误向 `vhost-device-media` 传入不存在的 `--role` 参数，同时远端 `device.json` 残留 `"hardware-media": false`，导致 Guest 内无 `/dev/video0` 与 `/dev/video1`；
   - 纯 Android 14（`oriole` A14）未设 `media.c2.hal.selection=aidl`、系统侧 `media.swcodec` 走 HIDL 1.2，因此硬件 `v4l2_codec2` 必须采用 HIDL 1.2 变体注册 `android.hardware.media.c2@1.2::IComponentStore/default`；
   - 首次为 `android.hardware.media.v412` 新增 `hidl` 变体编译后，`09_build_vendor` 步骤 9.3 编译完写入 `v412-runtime-libs.txt` 但未刷新内存 `build.Targets`，导致步骤 9.4 漏拷 30+ 运行期依赖 `.so`，Guest 启动 `android.hardware.media.c2@1.2-service-v4l2-64` 循环报 `library "android.hardware.media.c2@1.2.so" not found`。
3. **`--abi-mode=arm64+arm32` 缺少独立构建与盘集目录隔离**：
   - 使用 `--abi-mode=arm64+arm32` 为支持硬件 AArch32 EL0 的开发板（如 RK3588 `CPU op-mode(s): 32-bit, 64-bit`）编译盘集时，会直接覆盖 `out/devices/devices/` 与 `out/devices/dist/` 下的默认 `arm64-only` 盘集；且 `02_prepare` 后的 `reloadProfileAfterPrepare()` 会覆盖 `ctx.Profile` 导致 `ABIMode` 丢失。

---

## 二、根因

1. **`daemon/backend/gpu.go`**：未识别宿主专有闭源 ARM Mali 驱动（`/dev/mali0` + `/opt/cixgpu-pro/lib/aarch64-linux-gnu/libmali.so*`），且 `resolveRenderNode()` 仅按 `/dev/dri/renderD*` 字典序选取第一个可读节点，未过滤 `linlondp`/`rockchip-drm`/`rknpu` 等非 3D DRM 驱动。
2. **`daemon/backend/media.go`**：Linux 分支仅在显式配置路径时启动 `vhost-device-media`，未扫描 `/sys/class/video4linux/video*` 自动匹配 `mvxdec`/`mvxenc` 等硬件编解码节点，且在 Linux 命令拼装中多传了 `--role`。
3. **`09_build_vendor/hal.go`**：`buildModules()` 在编译前调用 `refreshModuleTargets()` 读取 `outDir/v412-runtime-libs.txt`；首次编译新变体（如 `out/devices/vendor/android14/hidl/`）时该文件尚不存在，编译后又以值拷贝遍历 `plan.Modules` 且未重刷 `build.Targets`，导致步骤 9.4 仅拷贝 5 个基础文件、漏掉全部运行期 `.so`。
4. **`internal/env/profile.go` 与 `internal/pipeline/pipeline.go`**：`ResolvedProfile` 未携带 `ABIMode` 来区分 `devices`/`dist` 与 `devices-arm64+arm32`/`dist-arm64+arm32`，且 `reloadProfileAfterPrepare()` 刷新 `ctx.Profile` 时未回填 `ctx.EffectiveABIMode()`。

---

## 三、证据

- 失败现场完整记录见同目录 [log-fail.txt](log-fail.txt)：
  - 宿主 `vhost-user-gpu` `DRM_IOCTL_MODE_CREATE_DUMB failed` / `llvmpipe` 回退及 Zink `VK_ERROR_DEVICE_LOST`；
  - Guest 首次跑 `android.hardware.media.v412@hidl` 报 `CANNOT LINK EXECUTABLE "/vendor/bin/hw/android.hardware.media.c2@1.2-service-v4l2-64": library "android.hardware.media.c2@1.2.so" not found`；
  - 两台开发板 `lscpu` 实测对照：`192.168.31.205` OrangePi 6 Plus CIX P1 为 `CPU op-mode(s): 64-bit`（A720+A520 无硬件 AArch32 EL0）；`192.168.31.207` OrangePi 5 Plus RK3588 为 `CPU op-mode(s): 32-bit, 64-bit`（硬件原生支持 `arm64+arm32`）。
- 修复后通过日志见同目录 [log-pass.txt](log-pass.txt)：
  - 最终原生 Mali GLES 3.2 方案：`vhost-user-gpu --virgl --headless --probe-gpu`（`CDH_VHOST_GPU_USE_GLES=1` + 仅 `40_cix.json`）返回 `EXIT=0`、`"egl_vendor": "ARM"`、`"gl_vendor": "ARM"`、`"gl_renderer": "Mali-G720-Immortalis"`、`"gl_version": "OpenGL ES 3.2 v1.r53p0-00eac0"`、`"hardware": true`、`"pixel_rgba": [255, 0, 0, 255]`；运行态 `/proc/<pid>/maps` 映射 `/dev/mali0`、`libEGL_cix.so` 与 `libmali.so.0.53.0`，进程仅 `Threads: 7`、`wchan=do_sys_poll`、`vhost-user-gpu.log` **0 行错误**（彻底消灭 Zink `VK_ERROR_DEVICE_LOST` 导致的黑屏冻结与全窗口 ANR）；
  - 宿主自动拉起双 `vhost-device-media`（`/dev/video0` `mvxdec` + `/dev/video1` `mvxenc`），Guest 内暴露 `/dev/video0`、`/dev/video1`（`media:camera u:object_r:video_device:s0`）；
  - Guest 冷启 27 秒完成，`lshal` 同时注册 `android.hardware.media.c2@1.2::IComponentStore/default`（PID 560 `c2@1.2-service-v4l2-64`）与 `software`（PID 705 `media.swcodec`）；系统启动即创建 `c2.v4l2.hevc.decoder` 硬解；
  - `scrcpy -s 192.168.31.205:5919 --list-encoders` 首项即为 `--video-codec=h264 --video-encoder=c2.v4l2.avc.encoder (hw) [vendor]`，与 `c2.android.* (sw)` 共存；
  - 连续两轮 `scrcpy --video-encoder=c2.v4l2.avc.encoder --time-limit=5` 硬件编码实录均成功产出 1080×2400 H.264 有效 MP4（第 1 轮 `1.7M` / 64 帧，第 2 轮 `1.3M` / 80 帧），录后 `screencap` 秒级正常亮屏；
  - `arm64+arm32` 完整盘集产出至 `out/devices/dist-arm64+arm32/google/oriole/14-AP2A.240905.003.F1-20240815/`，逐项校验 `boot`（`zygote64: false`）、`vendor_boot`（释放 `/system/bin/mediaserver` 替代规则）、`odm`（`abilist32=armeabi-v7a,armeabi`）、`vendor`（`ro.zygote=zygote64_32`、`ro.bionic.2nd_arch=arm`、`abilist32=armeabi-v7a,armeabi` + 41 项 `v4l2_codec2@hidl` 产物）全部符合预期。

---

## 四、改动

1. **`vhost-user-gpu` 与 `daemon` 原生 ARM Mali GLES 3.2 硬件加速 + V4L2 编解码自动探测**：
   - [context.c](../../../../qemu/source/contrib/vhost-user-gpu/context.c) 与 [virgl.c](../../../../qemu/source/contrib/vhost-user-gpu/virgl.c)：`vg_render_flags()` 新增环境变量 `CDH_VHOST_GPU_USE_GLES=1` 开关开启 `VIRGL_RENDERER_USE_GLES`，`vg_gpu_probe()` 按 `epoxy_is_desktop_gl()` 兼容 GLES `glDrawBuffers()`，使 `vhost-user-gpu` 可直接运行在 ARM Mali 闭源原生 OpenGL ES 3.2 驱动上，彻底绕开 Mesa 24.0.4 Zink；
   - [gpu.go](../../../../agent/modules/daemon/backend/gpu.go)：新增 `detectHostVendorGPU()` / `buildVhostGPUCommand()` / `ensureVendorOnlyEGLDir()` / `isNon3DDRMDriver()`，检测到 `/dev/mali0` + `/opt/cixgpu-pro/lib/aarch64-linux-gnu/libmali.so*` 时直调 `runtime-glibc/ld-linux-aarch64.so.1` 前置宿主 Mali 库、跳过非 3D `render-node`，并在实例 `runtime/gpu/egl_vendor.d/` 仅暴露 `40_cix.json` + 注入 `CDH_VHOST_GPU_USE_GLES=1`（支持 `CDH_GPU_USE_GLES=0` 显式关闭）；
   - [media.go](../../../../agent/modules/daemon/backend/media.go)：修复 Linux `vhost-device-media` 误传 `--role`，新增 `resolveLinuxV4L2Device()` / `probeLinuxV4L2Device()` 自动探测 `/sys/class/video4linux/video*` 的硬件 decoder/encoder 节点并过滤 ISP/camera 节点；
   - [gpu_media_test.go](../../../../agent/modules/daemon/backend/gpu_media_test.go)：新增同目录单测覆盖 Mali 检测、纯 `40_cix.json` + `CDH_VHOST_GPU_USE_GLES=1` 命令拼装、非 3D DRM 驱动过滤及 V4L2 节点探测。
2. **纯 Android 14 `v4l2_codec2` HIDL 1.2 变体接入与 `09_build_vendor` 首次编译运行期库刷新修复**：
   - [android.hardware.media.v412.json](../../../../agent/modules/pipeline/stages/08_build_hardware/modules/android.hardware.media.v412.json)：新增 `"variants": {"hidl": {"sourceRoot": "hardware-hidl", ...}}`；
   - [hardware/config.json](../../../../devices/manifest/configs/google/oriole/oriole-android14/hardware/config.json)：将 `oriole-android14` 的 `android.hardware.media.v412` 切换为 `"variant": "hidl"`；
   - [hal.go](../../../../agent/modules/pipeline/stages/09_build_vendor/hal.go) 与 [hal_test.go](../../../../agent/modules/pipeline/stages/09_build_vendor/hal_test.go)：新增 `refreshSingleModuleTargets()`，在步骤 9.3 完成 `v412` 编译后立即重读 `v412-runtime-libs.txt` 刷回 `plan.Modules[i].Targets`，并新增单测 `TestRefreshSingleModuleTargetsV412`。
3. **`arm64+arm32` 独立构建目录与盘集目录隔离**：
   - [profile.go](../../../../agent/modules/pipeline/internal/env/profile.go) 与 [env_test.go](../../../../agent/modules/pipeline/internal/env/env_test.go)：为 `ResolvedProfile` 新增 `ABIMode` 字段与 `DistSubdir()` 方法，`arm64+arm32` 自动隔离至 `out/devices/devices-arm64+arm32/` 与 `out/devices/dist-arm64+arm32/`，不覆盖默认 `arm64-only` 盘集；
   - [cli_device.go](../../../../agent/modules/pipeline/cli/cli_device.go)、[pipeline.go](../../../../agent/modules/pipeline/internal/pipeline/pipeline.go)、[13_pack_vda/plan.go](../../../../agent/modules/pipeline/stages/13_pack_vda/plan.go)：贯通 `prof.ABIMode`、`prof.DistSubdir()`，并在 `reloadProfileAfterPrepare()` 刷新档案时保留 `refreshed.ABIMode = ctx.EffectiveABIMode()`。

---

## 五、验证

1. **单元测试**：
   - `cd agent/modules/pipeline && go test ./...`：全部 32 个包全绿通过（含新增 `TestRefreshSingleModuleTargetsV412` 与 `env_test.go` 隔离目录校验）；
   - `cd agent/modules/daemon && go test ./backend/... ./run/...`：全部通过（含 `TestDetectHostVendorGPUAndBuildCmd`、`TestIsNon3DDRMDriver`、`TestProbeLinuxV4L2Device`）。
2. **`192.168.31.205`（OrangePi 6 Plus）真机端到端验证**：
   - 新版 `daemon` 部署并拉起 `oriole` Android 14 实例 `#6`（ADB `192.168.31.205:5919`），冷启 27s 完成；
   - 宿主 `vhost-user-gpu` 实测使用 ARM Mali-G720-Immortalis（`/dev/mali0` + `libmali.so.0.53.0` + `zink Vulkan 1.3`），`--probe-gpu` 返回 `hardware: true`；
   - 宿主双 `vhost-device-media` 自动挂载 `/dev/video0`（`mvxdec`）与 `/dev/video1`（`mvxenc`），Guest `lshal` 同时注册 `c2@1.2/default`（硬件 V4L2）与 `c2@1.2/software`（软编兜底），`scrcpy --video-encoder=c2.v4l2.avc.encoder` 实录产出 1080×2400 H.264 有效 MP4（`367K` / 16 帧）。
3. **`arm64+arm32` 完整开发板盘集构建与逐项验收**：
   - `pipeline device build oriole --manifest 14-AP2A.240905.003.F1-20240815 --abi-mode=arm64+arm32` 13 阶段全通过，产出 `out/devices/dist-arm64+arm32/google/oriole/14-AP2A.240905.003.F1-20240815/{vda.img,patch.img,data.qcow2,device.json}`；
   - 逐项核验 `boot`、`vendor_boot`、`odm`、`vendor`、`patch`、`vda` 全部保留 32 位架构支持与 `c2.v4l2@1.2` 硬件编解码产物，同时 `out/devices/dist/...` 下的 `arm64-only` 盘集保持完整无损。
4. **源码同步**：已通过 `POST /api/nodes/rom-main/sync-sources` 同步 7 项源码与清单至 `rom-main`。

---

## 六、遗留

1. **`arm64+arm32` 盘集真机实测**：`192.168.31.205` CPU 仅支持 `64-bit`（ARMv9 A720+A520 无硬件 AArch32 EL0），`192.168.31.207`（RK3588 `32-bit, 64-bit`）当前正运行独立 `terra` 实验环境未触碰；待具备空闲 RK3588/AArch32 开发板时，可直接部署 `out/devices/dist-arm64+arm32/google/oriole/14-AP2A.240905.003.F1-20240815/` 做真机 32 位应用启动验证。
2. **`agent/modules/daemon/config/device_gold_test.go`**：历史遗留断言仍期望 gold HVC 通道数为 7（当前已增至 9，含 `wifi`/`wifi-data`），本轮未擅自改动无关测试。
