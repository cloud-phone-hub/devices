# #379 RK3588（OrangePi 5 Plus）Mali-G610 原生硬件 GPU 启用与大小核分离调度优化

## 1. 问题

在 `#378` 打通 OrangePi 5 Plus（RK3588，`192.168.31.207`）`libv4l-rkmpp` 硬件编码后，用户实测投屏交互仍明显卡顿，质疑是否真正走到了 GPU 硬件加速与媒体库硬件编解码。

## 2. 根因

现场逐层排查发现**两层叠加瓶颈**（媒体 VPU 确实已走硬件编码，但 GPU 仍在软件渲染且全部后端挤在大核）：

1. **GPU 退回 Mesa `llvmpipe` 软件渲染**：`daemon/backend/gpu.go` 原 `detectHostVendorGPU()` 仅识别 CIX OrangePi 6 Plus 的 `/opt/cixgpu-pro`；RK3588 宿主机虽有内核 `/dev/mali0`（Mali-G610 4 cores `r0p0` / `g25p0-00eac0` UK 1.31），但系统未安装闭源 `libmali-valhall-g610` 用户态驱动，`vhost-user-gpu` 启动后连续报 64 行 `libEGL warning: DRI2: failed to create screen` 并退回 `llvmpipe` 软渲染，稳态常驻吃掉 `44.6%~51.6%` CPU，冷启耗时 82 s；
2. **外层 `taskset -c 4-7` 导致非 KVM 后端与 8 vCPU 挤爆 4 颗大核**：`#377` 为规避 RK3588 异构核 KVM `CCSIDR` 迁移报错，在 `start-daemon.sh` 外层对整个 `daemon` 套了 `taskset -c 4-7`，导致所有非 KVM 子进程（`vhost-user-gpu`、`vhost-device-media`、`vhost-modem`、`net-host`）连同 `-smp 8` 的 QEMU 全部挤在 CPU 4~7 四颗 Cortex-A76 大核（利用率 89%~92%），而 CPU 0~3 四颗 Cortex-A55 小核几乎闲置（仅 5%~16%）；叠加上机已有其他 Android 容器争抢，Guest 内出现高达 **`196%~212%host` CPU steal time**，导致 `SurfaceFlinger` 与 `c2.v4l2` 帧提交抖动。

## 3. 证据

- 故障侧日志见 [log-fail.txt](log-fail.txt)：
  - `vhost-user-gpu.log` 64 行 `DRI2: failed to create screen`，`llvmpipe` 稳态 CPU `44.6%~51.6%`；
  - 仅开启 Mali-G610 但未拆核时，`cpu0..3` 仅 `5.1%~16.0%`、`cpu4..7` 达 `89.0%~91.8%`，Guest `196%host` steal time，10s 滚动仅 `24.8 fps`（225 帧）。
- 修复后实测与抽帧见 [log-pass.txt](log-pass.txt) 与 [frame-mali-rkmpp-settings.png](frame-mali-rkmpp-settings.png)：
  - `vhost-user-gpu --probe-gpu` 返回原生 `ARM / Mali-G610 / OpenGL ES 3.2 v1.g24p0-00eac0`（`hardware: true`）；
  - `/proc/<vhost-user-gpu>/maps` 仅加载 `/dev/mali0` + `libmali-valhall-g610-g24p0-gbm.so`（零 Mesa / `llvmpipe`），`vhost-user-gpu.log` 启动横幅后 **0 行错误**；
  - 滚动压测期间 Mali-G610 硬件频率实时拉升至 `800MHz ~ 1000MHz`（`utilisation` 最高 43%），`/proc/mpp_service/sessions-summary` 显示 RK3588 VPU `fdbd0000.rkvenc-core` 正在以 `1080×2400 H.264 8Mbps CBR` 硬件编码（瞬时 `fps_in=53 / fps_out=53`），宿主 `vhost-device-media` 仅占 `9.0%` CPU；
  - 大小核分离调度后，`cpu0..3` 分担 `37%~44%` 负载，Guest `steal time` 由 `196%~212%host` 降至 **`86%host`**（-58%），1080×2400 连续滚动录屏达 **`35.8 ~ 37.0 fps`**（`335 帧 / 9.36s`，`4.01 Mbps`，峰值 `362 帧 / 9.78s`）。

## 4. 改动

1. **部署 Rockchip Mali-G610 私有用户态驱动（零污染系统 `/usr/lib`）**：
   - 将官方 `libmali-valhall-g610-g24p0-gbm.so`（55 MB）部署到 `192.168.31.207:/home/orangepi/cloud-phone-hub/mali/`，配齐 `libmali.so{,.1}`、`libEGL.so{,.1}`、`libGLESv2.so{,.2}`、`libGLESv1_CM.so{,.1}`、`libgbm.so{,.1}` 软链与 `egl_vendor.d/40_mali.json`。
2. **`daemon/backend` 通用 ARM Mali 硬件 GPU 自动识别**：
   - [agent/modules/daemon/backend/gpu.go](../../../../agent/modules/daemon/backend/gpu.go)：新增 `detectGenericMaliVendorGPU()`，在非 CIX 机器上依次扫描 `CDH_MALI_LIB_DIR`、`<cwd>/mali`、`<exeDir>/../mali` 与 `/usr/lib/aarch64-linux-gnu` 的 `libmali*.so*`；扩展 `ensureVendorOnlyEGLDir()` 兼容 `40_cix.json` 与 `40_mali.json`；在 `StartVhostUserGPU()` 启动时写入带 `vendor` 标签的日志分隔横幅；
   - [agent/modules/daemon/backend/gpu_media_test.go](../../../../agent/modules/daemon/backend/gpu_media_test.go)：新增 `TestDetectGenericMaliVendorGPU` 单元测试。
3. **`daemon/run` 精细化 QEMU 绑核与 SMP 收敛**：
   - [agent/modules/daemon/run/qemu.go](../../../../agent/modules/daemon/run/qemu.go)：新增 `wrapQemuAffinity()`（Linux 环境变量 `CDH_QEMU_CPUS` 仅对 `qemu-system-aarch64` 套 `taskset -c`，释放 `daemon` 与 `vhost-user-gpu`/`vhost-device-media` 等非 KVM 后端在全核并发）与 `resolveQemuSMP()`（`CDH_QEMU_MAX_SMP` 按同构大核数收敛 vCPU 上限避免超分争抢）；
   - [agent/modules/daemon/run/qemu_affinity_test.go](../../../../agent/modules/daemon/run/qemu_affinity_test.go)：新增 `TestResolveQemuSMP`、`TestWrapQemuAffinityForOS` 同目录单测；
   - 更新 `192.168.31.207:/home/orangepi/cloud-phone-hub/start-daemon.sh`：移除外层 `taskset -c 4-7`，改为导出 `CDH_QEMU_CPUS=4-7`、`CDH_QEMU_MAX_SMP=4`、`CDH_MALI_LIB_DIR="$ROOT/mali"`。

## 5. 验证

- **单元测试**：`cd agent/modules/daemon && go test ./backend/... ./run/...` 全部通过（含 `TestDetectGenericMaliVendorGPU`、`TestResolveQemuSMP`、`TestWrapQemuAffinityForOS`）。
- **真机双硬件实测（`192.168.31.207` 实例 `#1`）**：
  - 进程亲和性：`qemu-system-aarch64` 为 `4-7` 且 `-smp 4`；`vhost-user-gpu` 与两个 `vhost-device-media` 为 `0-7`；
  - Mali-G610 GPU：`--probe-gpu` `hardware: true`，运行态 `maps` 绑定 `/dev/mali0` + `libmali-valhall-g610-g24p0-gbm.so`，滚动拉频 `800~1000 MHz`，空闲 CPU `< 1%`；
  - RK3588 VPU：`/proc/mpp_service/sessions-summary` 命中 `fdbd0000.rkvenc-core` `1080×2400 H.264`，`fps_in=53 / fps_out=53`，`vhost-device-media` 实时 CPU `9.0%`；
  - 10s Settings 连续滚动 `scrcpy --video-encoder=c2.v4l2.avc.encoder --max-fps=60` 实录 `335 帧 / 9.36s`（`35.8 fps` / `4.01 Mbps`，A/B 峰值 `37.0 fps`），抽帧 [frame-mali-rkmpp-settings.png](frame-mali-rkmpp-settings.png) 锐利清晰无偏色/花屏。

## 6. 遗留

- `192.168.31.207` 宿主机同时运行着另一套 MIUI 容器（常驻占用约 7 GiB RAM 与部分大核，导致 Swap 使用 4~5 GiB 及宿主机 `load average` 5.5~9.5），多负载共存下大核仍有约 `86%host` 的外部争抢；宿主机空载时预期可达 50+ fps。
- RK3588 `libmali-valhall-g610-g24p0-gbm.so` 当前手动落盘于 `207:/home/orangepi/cloud-phone-hub/mali/`（55 MB 二进制未入 Git 仓），后续部署新 RK3588 节点时需按同路径预置该驱动包。
