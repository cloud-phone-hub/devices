# TCL 505 Pro / TCL 60 NXTPAPER（`tcl/ericanppro` / MT6768 Android 15）全栈对齐：Linux `#BOOTCONFIG` 根治 `unknown` 身份、`RGB_888` 纹理与 `hwc_repaint_fmt` 崩溃黑屏根治、虚拟 NFC 与 `TctCamera` 前后摄真彩色闭环（#366）

- **设备 / 机型**：TCL 505 Pro / `Erica_NP_Pro`（`tcl/ericanppro`，基线 `15-AP3A.240905.015.A2-20250702`，联发科 Helio G92 `MT6768V/CAZA`，Android 15，`lineage-22.2` + 内核 `6.6`）
- **关联条目**：[../../asterpro/issue-asterpro-mt6835-identity-cellular-bt-tclcamera-audit/](../../asterpro/issue-asterpro-mt6835-identity-cellular-bt-tclcamera-audit/)（#365）

## 1. 问题

对存量盘集 `ericanppro_15-AP3A.240905.015.A2-20250702` 执行冷启动全维度真机对齐验收时，暴露出 5 类核心缺陷（见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)）：

1. **`SurfaceFlinger` `RenderEngine` 在 `RGB_888` 纹理创建处循环 `SIGABRT` 致系统无法进桌面，且相册浮层 Client Composition 黑屏**：
   - 存量盘集启动 28s 即触发 `Fatal signal 6 (SIGABRT) in tid RenderEngine, pid surfaceflinger`，断言信息为 `Abort message: 'Failed to create a valid texture. [1080,2400] isProtected:0 isWriteable:1 format:3'`（`GaneshBackendTexture`），导致 `system_server` 连带无法就绪（`Can't find service: battery / bluetooth_manager / nfc`，见 [home-before.png](home-before.png) 全黑）；
   - 修复 `GaneshBackendTexture` 崩溃进桌面后，在打开 Google 相册浮层或系统弹窗触发 `SurfaceFlinger` Client Composition 时，`FramebufferSurface` 报 `Failed to allocate (1080 x 2400) format 3 usage 1b00`，导致合成跳帧黑屏。
2. **全系身份属性与指纹被锁死为 `unknown`**：运行态 `ro.product.{brand,model,device,name,publicname}` 全为 `unknown`，`ro.build.fingerprint` 退化为 `unknown/unknown/unknown:15/AP3A.240905.015.A2/3LCM:user/release-keys`。
3. **调试态 `kernelsu.ko` 残留、6 GiB ZRAM 未挂载、虚拟电池常插满电、蓝牙未默认开启**。
4. **真机具备物理 NFC，但存量 `ericanppro.json` 未挂载 `host-hvc-nfc` 通道且缺虚拟 NFC 全栈闭环**。
5. **TCL 原生相机 `TctCamera` 前摄默认美颜路径实拍 `.jpg` 全黑**：后摄拍照正常，但切至前摄（默认启用 `磨皮 20 / 美白 20`）实拍产出的 `2304×1728` JPEG（`64,402 B`）全黑，且日志报 `BeautyfaceProxy: process failed`。

## 2. 根因

1. **`CdhAllocator` 伪造 24-bit `RGB_888` 纯 CPU 缓冲 + MTK 原厂 `vendor.sf.hwc_repaint_fmt=3` 双重图形缺陷**：
   - Android 15 `SurfaceFlinger` 启动期通过 `Allocator::isSupported / allocate2` 探测 `HAL_PIXEL_FORMAT_RGB_888 (3)` 纹理/渲染缓冲；旧版 `CdhAllocator` 在 VirGL 拒绝 24-bit `DRM_FOURCC_BG24` 后退回 `0x33`（纯 CPU 缓冲）返回成功，随后 `SkiaRenderEngine` 调用 `GaneshBackendTexture` 导入 GL 纹理时直接 `abort`；
   - 修正 `CdhAllocator::AllowCpuOnlyFallback` 拒绝为带 `GPU_RENDER_TARGET / GPU_SAMPLED_IMAGE / COMPOSER_OVERLAY` 的 RGB 格式伪造 CPU 缓冲后，原厂 `/vendor/build.prop` 第 651 行硬编码的 `vendor.sf.hwc_repaint_fmt=3`（强制 `FramebufferSurface` 使用 `RGB_888`）又会导致 Client Composition 分配失败。将 `vendor.sf.hwc_repaint_fmt` 收口为 `1`（`RGBA_8888`）即可彻底消除两处问题。
2. **TCL 定制 `tct_property_service.cpp` 硬编码 `"unknown"` 回退**：与 `#365 asterpro` 同源，需通过 `vendor_boot` `bootconfig` 注入含空格的 `androidboot.*` 真机身份键值，并配合 `system-build-prop-patch`（`append-missing: true`）。
3. **TCL 前摄美颜 `needEncode == 0` NV21 契约与原厂闭源 `libtclbokeh.so` 清零像素**：
   - 前摄开启美颜时，`TctAlgorithmProxy` 调用 `tctApmProcess(..., needEncode=0, ...)` 要求输出紧致 `NV21` 缓冲区（`w * h * 3 / 2` 字节），交由 `TclBokeh.beautyFaceImageProcess`（`/vendor/lib64/libtclbokeh.so`）就地美颜后再由 `TCT_JPEG_ENCODER`（`encodeJpegNV12`）编码；
   - 原厂闭源 `libtclbokeh.so` 内置虹软算法在无真机人脸的彩条画面上报 `BeautyfaceProxy failed`，仍执行 `glReadPixels` 从空 FBO 读出全 `0` 覆写 `yuvData` 致编码全黑。在 `algo_process_tcl.cpp` 补齐 `needEncode == 0` 紧致 `NV21` 打包、新增零依赖透传桩库 `libtclbokeh.so` 并由 `cdh_redirect` `CDH_CARRIER_TCT_CAMERA_ALGO_64` 放行普通 App 加载即可根治。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`，`Swap` 为空，`ro.product.*=unknown`，`surfaceflinger` 在 `GaneshBackendTexture` `format:3` 处 `SIGABRT` 致全黑无服务。
- **修后全维度实测日志与亲眼审阅截图 / 实拍样张**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[rear-photo.jpg](rear-photo.jpg)、[camera-front-preview.png](camera-front-preview.png)、[front-photo.jpg](front-photo.jpg)、[camera-video-recording.png](camera-video-recording.png)、[video-playback.png](video-playback.png)、[video-sample.mp4](video-sample.mp4)。

## 4. 改动

严格遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改）：

1. **图形分配器、构建流水线与 TCL 相机算法跨机型底座增强（含同目录单测）**：
   - `devices/hardware/android.hardware.graphics.allocator/src/CdhAllocator.h`：新增 `AllowCpuOnlyFallback(fmt, usage)`，禁止对含 `GPU_RENDER_TARGET` 或含 `GPU_SAMPLED_IMAGE / COMPOSER_OVERLAY` 的 RGB 格式伪造 `0x33` 纯 CPU 缓冲，让框架正常回退 `RGBA_8888`。
   - `agent/modules/pipeline/stages/09_build_vendor/{props.go,props_test.go}`：当原厂 `vendor/build.prop` 定义 `vendor.sf.hwc_repaint_fmt`（如 MTK `3` = `RGB_888`）且基线未显式指定时，自动收口为 `1`（`RGBA_8888`），消除 Client Composition 黑屏。
   - `devices/hardware/android.compat.libs/src/{algo_process_tcl.cpp,tcl_bokeh_stub.c}`、`stages/08_build_hardware/modules/android.compat.libs.json`、`stages/09_build_vendor/{hal.go,files_compat.go,wlan_jni_compat_test.go}` 及 `devices/modules/cdh_redirect/{hook/maps.c,core/rules.c}`：`tctApmProcess` 支持 `needEncode == 0` 导出紧致 `NV21`，新增 28 符号透传桩 `libtclbokeh.so` 并随 `CDH_CARRIER_TCT_CAMERA_ALGO_64` 对 64 位应用放行。
2. **`tcl/ericanppro` 清单与静态树对齐**（`devices/manifest/devices/tcl/ericanppro.json` 及 `devices/manifest/configs/tcl/ericanppro/ericanppro-android15/`）：
   - `ericanppro.json`：对齐 `TCL 505 Pro` / `Erica_NP_Pro`、`1080x2400 @ 480dpi`、SKU `8GB+128GB / 8GB+256GB`，`hostHvc` 挂载 `"host-hvc-nfc": "hvc11"`。
   - `vendor_boot/config.json`：通过 `bootconfig` 注入 `brand="TCL"`, `model="TCL 505 Pro"`, `name/product/project_name="Erica_NP_Pro"`, `publicname="TCL 505 Pro"`, `ui_style="TCL"`, `cu="T519H-2ALCA112"`。
   - `module/config.json` & `hardware/config.json`：移除 `kernelsu`，启用 `android.hardware.nfc@default`、`android.hardware.camera@tcl` 与 `/system/build.prop` 重定向。
   - `vendor/config.json` & 静态树：设置 `ro.board.platform.cpu.type="MediaTek Helio G92"`、`vendor.sf.hwc_repaint_fmt="1"`、`debug.vendor.camera.ns="sphal"`、`ro.bluetooth.a2dp_offload.supported="false"`、`5000000 µAh` 未插电 84% 电池、`media_config.xml` `rank="512"`、清理蓝牙音频假占位、新增 `cph_ericanppro_setup.{rc,sh}`（6 GiB `zram0` + OOBE 跳过 + 蓝牙自启）。
3. **发布盘集校验和**：
   - `out/devices/dist/tcl/ericanppro/15-AP3A.240905.015.A2-20250702/patch.img`：`017153a8a0b650df966326e369b0a7b907de1134c3beed04a0a34b0276975d39`
   - `out/devices/dist/tcl/ericanppro/15-AP3A.240905.015.A2-20250702/vda.img`：`49f810daae85f45271815c6e8ec5a7850185831c18e230eb212ec3a7b299887a`

## 5. 验证

以顶配 `8GB+256GB` 全新冷启动 `ericanppro_15-AP3A.240905.015.A2-20250702 #1`（ADB `127.0.0.1:5911`），全项指标 100% 达标（详见 [log-pass.txt](log-pass.txt)）：

- **零 `unknown` 真机身份与图形/系统稳态**：`49.5s` 冷启直达桌面（[home-after.png](home-after.png)），`SELinux=Enforcing`，无 `kernelsu`，`restarting=0`；`ro.product.brand=TCL`、`ro.product.model=TCL 505 Pro`、`ro.product.device=Erica_NP_Pro`、`ro.build.fingerprint=TCL/Erica_NP_Pro/Erica_NP_Pro:15/AP3A.240905.015.A2/3LCM:user/release-keys`（`ZERO_UNKNOWN_VERIFIED`）；`vendor.sf.hwc_repaint_fmt=1` 生效，全程零 `GaneshBackendTexture` 崩溃与零 `FramebufferSurface` 报错（`ZERO_FRAMEBUFFER_ALLOC_ERROR`）；关于手机页（[about-phone.png](about-phone.png)）准确展示 `MediaTek Helio G92`、`8.0 GB+10.0 GB`、`256 GB`；静置 CPU **`754%idle / 800%cpu`（94.25% 空闲）**。
- **6 GiB ZRAM 与 5000 mAh 未插电电池**：`/dev/block/zram0` 挂载 `6291452 kB`，`MemTotal: 7760724 kB`，`/data` `235G`；电池 `AC powered: false, status: 3, level: 84, Charge counter: 4209333`（`charge_full=5000000`）。
- **蓝牙、NFC、Wi-Fi 与纯蜂窝 `ccmni1`**：
  - 蓝牙：`enabled: true, state: ON, name: TCL 505 Pro, Bluetooth crashed 0 times`；
  - NFC：`mState=on`，调用 `/api/nfc/tap` 返回 `ok: true, initialized: true, discovering: true, cardPresent: true, cardUid: "04112233445566", rxCommands: 69, txResponses: 109`；
  - Wi-Fi 与纯蜂窝：Wi-Fi 5GHz 连接正常；`svc wifi disable` 后纯蜂窝 `ccmni1`（`100.64.155.15/24`）`ping -c 4 223.5.5.5` **0% packet loss（`avg 0.454 ms`）**。
- **TCL 原生相机 `TctCamera` 前后摄真彩色拍照 / 录像 / C2 V4L2 硬解回放 / `CDCM_PAUSE`**：
  - 后摄预览（[camera-rear-preview.png](camera-rear-preview.png)）与 `4000×3000` 实拍样张（[rear-photo.jpg](rear-photo.jpg)，`281 KB`）、前摄预览（[camera-front-preview.png](camera-front-preview.png)）与默认美颜开状态下的 `2304×1728` 实拍样张（[front-photo.jpg](front-photo.jpg)，`114 KB`）均为锐利 SMPTE 真彩色；
  - 录像模式（[camera-video-recording.png](camera-video-recording.png)）经 `c2.v4l2.avc.encoder` 产出 `1920×1080` [video-sample.mp4](video-sample.mp4)（`163 KB`），Google 相册经 `c2.v4l2.avc.decoder`（`V4L2Decoder` 25 buffers）全屏真彩色硬解回放且半透明浮层叠加无黑屏（[video-playback.png](video-playback.png)）；
  - 退回桌面后宿主相机帧计数 `framesSent: 300 -> 300` 严格冻结（`CDCM_PAUSE` 生效）。

## 6. 遗留

- 无。本条沉淀的 `vendor.sf.hwc_repaint_fmt=1` 自动收口与 `libtclbokeh.so` 前摄美颜透传桩已直接覆盖同系 `#37 tcl/vinca` 及后续 MTK 机型。
