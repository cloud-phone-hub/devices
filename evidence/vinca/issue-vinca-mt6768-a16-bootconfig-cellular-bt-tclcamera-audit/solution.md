# TCL 60 SE / Vinca（`tcl/vinca` / MT6768 Android 16）全栈对齐：Linux `#BOOTCONFIG` 根治 `unknown` 身份、Android 16 `tctApmAddDualCameraImageInfoV2` 符号补齐、`vendor.sf.hwc_repaint_fmt=1` 与全硬件实测（#367）

- **设备 / 机型**：TCL 60 SE / `Vinca`（`tcl/vinca`，基线 `16-AP3A.240905.015.A2-20260512`，联发科 Helio G81 `MT6769V/CZ`，GRF `system=Android 16` + `vendor=Android 15`，`lineage-22.2` + 内核 `6.6`）
- **关联条目**：[../../asterpro/issue-asterpro-mt6835-identity-cellular-bt-tclcamera-audit/](../../asterpro/issue-asterpro-mt6835-identity-cellular-bt-tclcamera-audit/)（#365）、[../../ericanppro/issue-ericanppro-mt6768-bootconfig-rgb888-nfc-tclcamera-audit/](../../ericanppro/issue-ericanppro-mt6768-bootconfig-rgb888-nfc-tclcamera-audit/)（#366）

## 1. 问题

对存量盘集 `vinca_16-AP3A.240905.015.A2-20260512` 执行冷启动全维度真机对齐验收时，暴露出 5 类核心缺陷（见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)）：

1. **全系身份属性与指纹被锁死为 `unknown`，且卡在 `TCL UI 9.0` 开机向导**：运行态 `ro.product.{brand,model,device,name,publicname}` 全部为 `unknown`，`ro.build.fingerprint` 退化为 `unknown/unknown/unknown:16/BP2A.250605.031.A3/CTA8:user/release-keys`，冷启动停留在 `Welcome TCL UI 9.0` OOBE 引导页（[home-before.png](home-before.png)）。
2. **调试态 `kernelsu.ko` 残留、6 GiB ZRAM 未挂载、虚拟电池常插满电、蓝牙关闭**：`lsmod` 含 `kernelsu`（`200704 B`）；`/proc/swaps` 为空；`dumpsys battery` 为 `AC powered: true, status: 2, level: 100, Charge counter: 4976`；蓝牙 `enabled: false, state: OFF, name: null`。
3. **原厂 `/vendor/build.prop` 硬编码 `vendor.sf.hwc_repaint_fmt=3`（`RGB_888`）引发 Client Composition 帧缓冲分配失败隐患**。
4. **Android 16 版 TCL 原生相机 `com.tcl.camera`（`TCL UI 9.0`）启动即 `SIGSEGV` 空指针闪退**：相机打开后在 `CameraCallbackT` 线程触发 `Fatal signal 11 (SIGSEGV), fault addr 0x0, pc 0x0`，调用栈指向 `/system_ext/lib64/libtctcameraalgo_jni.tct.so (Java_com_tct_algo_TctAlgorithmInterface_previewDetect+884)`。

## 2. 根因

1. **TCL 定制 `tct_property_service.cpp` 硬编码 `"unknown"` 回退**：与 `#365` / `#366` 同源，需通过 `vendor_boot` `bootconfig` 注入含空格的 `androidboot.*` 真机身份键值，并配合 `system-build-prop-patch`（`append-missing: true`）。
2. **Android 16 版 `libtctcameraalgo_jni.tct.so` 在 `loadApmFunc` 中新增 `tctApmAddDualCameraImageInfoV2` 必填符号校验**：
   - 反汇编 `vinca` `/system_ext/lib64/libtctcameraalgo_jni.tct.so` 的 `Java_com_tct_algo_TctAlgorithmInterface_init`（`0x11190..0x11380`）证实：TCL UI 9.0 按固定顺序对 12 个 APM 符号调用 `dlsym` 填入全局函数表 `+0x170..+0x1c8`，第 5 项新增了 `dlsym(handle, "tctApmAddDualCameraImageInfoV2")`（`0x11230`）；
   - 一旦该符号返回 `NULL`，`cbz x0, 0x114d4` 立即中止后续第 6~12 项（含 `tctApmProcess` 与 `+0x1c0` `tctApmOnPerFrameResult`）的解析，导致首帧预览回调在 `0x15970: ldr x8, [x8, #0x1c0]; blr x8` 跳转到 `0x0` 崩溃。在 `algo_process_tcl.cpp` 补齐导出 `tctApmAddDualCameraImageInfoV2` 即可完整打通 12 槽函数表。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`，`Swap` 为空，`ro.product.*=unknown`，电池 `AC powered: true, level: 100, Charge counter: 4976`，蓝牙 `OFF`，卡在 `Welcome TCL UI 9.0`。
- **修后全维度实测日志与亲眼审阅截图 / 实拍样张**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[rear-photo.jpg](rear-photo.jpg)、[camera-front-preview.png](camera-front-preview.png)、[front-photo.jpg](front-photo.jpg)、[camera-video-recording.png](camera-video-recording.png)、[video-playback.png](video-playback.png)、[video-sample.mp4](video-sample.mp4)。

## 4. 改动

严格遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改）：

1. **Android 16 TCL 原生相机算法引擎兼容增强**：
   - `devices/hardware/android.compat.libs/src/algo_process_tcl.cpp`：新增导出 `tctApmAddDualCameraImageInfoV2(AHardwareBuffer* mainBuf, AHardwareBuffer* subBuf, const void* mainMeta, const void* subMeta)` 委托至 `tctApmAddImageInfo`，满足 TCL UI 9.0 / Android 16 `loadApmFunc` 全部 12 项符号校验，并复用 `#366` 的 `needEncode==0` NV21 打包与 `libtclbokeh.so` 透传桩。
2. **`tcl/vinca` 清单与静态树对齐**（`devices/manifest/devices/tcl/vinca.json` 及 `devices/manifest/configs/tcl/vinca/vinca-android15/`）：
   - `vinca.json`：对齐 `TCL 60 SE` / `Vinca`、`720x1600 @ 320dpi`、SKU `8GB+256GB`、基带 `MOLY.LR12A.R3.MP.V390.P15`，真机无物理 NFC 不挂 `host-hvc-nfc`。
   - `vendor_boot/config.json`：通过 `bootconfig` 注入 `brand="TCL"`, `model="TCL 60 SE"`, `name/product/project_name="Vinca"`, `publicname="TCL 60 SE"`, `ui_style="TCL"`, `cu="T517D-2ALCA112"`。
   - `module/config.json` & `hardware/config.json`：移除 `kernelsu`，启用 `android.hardware.camera@tcl` 与 `/system/build.prop` 重定向。
   - `vendor/config.json` & 静态树：设置 `ro.board.platform.cpu.type="MediaTek Helio G81"`、`vendor.sf.hwc_repaint_fmt="1"`、`debug.vendor.camera.ns="sphal"`、`ro.bluetooth.a2dp_offload.supported="false"`、`5010000 µAh` 未插电 84% 电池、`media_config.xml` `rank="512"`、清理蓝牙音频假占位、新增 `cph_vinca_setup.{rc,sh}`（6 GiB `zram0` + OOBE 跳过 + 蓝牙启用）。
3. **发布盘集校验和**：
   - `out/devices/dist/tcl/vinca/16-AP3A.240905.015.A2-20260512/patch.img`：`67bc01148d6a11c399e7af80f1f7ea7174605e70ac0d60576e2a18ac1a14c457`
   - `out/devices/dist/tcl/vinca/16-AP3A.240905.015.A2-20260512/vda.img`：`0d98795b3749d85096560a04f475ee56959dbe7a9c578af3a8a2d0a7cc66f538`

## 5. 验证

以 `8GB+256GB` 全新冷启动 `vinca_16-AP3A.240905.015.A2-20260512 #1`（ADB `127.0.0.1:5911`），全项指标 100% 达标（详见 [log-pass.txt](log-pass.txt)）：

- **零 `unknown` 真机身份与系统稳态**：`73.4s` 冷启直达桌面（[home-after.png](home-after.png)），`SELinux=Enforcing`，无 `kernelsu`，`restarting=0`；`ro.product.brand=TCL`、`ro.product.model=TCL 60 SE`、`ro.product.device=Vinca`、`ro.build.fingerprint=TCL/Vinca/Vinca:16/BP2A.250605.031.A3/CTA8:user/release-keys`（`ZERO_UNKNOWN_VERIFIED`）；`vendor.sf.hwc_repaint_fmt=1` 生效，全程零帧缓冲合成错误（`ZERO_FRAMEBUFFER_ALLOC_ERROR`）；关于手机页（[about-phone.png](about-phone.png)）准确展示 `TCL UI 9.0`、`TCL 60 SE`、`8GB+10GB`、`256 GB`、`90Hz 720×1600`、`MediaTek Helio G81`；静置 CPU **`789%idle / 800%cpu`（98.6% 空闲）**。
- **6 GiB ZRAM 与 5010 mAh 未插电电池**：`/dev/block/zram0` 挂载 `6291452 kB`，`MemTotal: 7760724 kB`，`/data` `235G`；电池 `AC powered: false, status: 3, level: 84, Charge counter: 4231533`（`charge_full=5010000`）。
- **蓝牙、Wi-Fi、纯蜂窝 `ccmni1` 与无 NFC 核验**：
  - 蓝牙：`enabled: true, state: ON, name: TCL 60 SE, Bluetooth crashed 0 times`；
  - Wi-Fi 与纯蜂窝：扫描周边 2.4G/5G AP 并连接，外网 `ping 223.5.5.5` `0%` 丢包；`svc wifi disable` 后纯蜂窝 `ccmni1`（`100.64.155.15/24`）`ping -c 4 223.5.5.5` **0% packet loss（`avg 0.326 ms`）**；
  - 真机无物理 NFC：`pm list features | grep -i nfc` 为空（`NO_NFC_FEATURE_AS_EXPECTED`）且零异常日志。
- **TCL 原生相机 `TctCamera`（TCL UI 9.0）真彩色预览 / 拍照 / 录像 / C2 V4L2 硬解回放 / `CDCM_PAUSE`**：
  - 后摄预览（[camera-rear-preview.png](camera-rear-preview.png)）与实拍样张（[rear-photo.jpg](rear-photo.jpg)，`279 KB`）、前摄预览（[camera-front-preview.png](camera-front-preview.png)）与实拍样张（[front-photo.jpg](front-photo.jpg)，`110 KB`，`2304×1728`）均为锐利 SMPTE 真彩色；
  - 录像模式（[camera-video-recording.png](camera-video-recording.png)）产出 [video-sample.mp4](video-sample.mp4)（`120 KB`），Google 相册经 `c2.v4l2.avc.decoder`（`V4L2Decoder` 25 buffers）全屏真彩色硬解回放（[video-playback.png](video-playback.png)）；
  - 退回桌面后宿主相机帧计数 `framesSent: 1118 -> 1118` 严格冻结（`CDCM_PAUSE` 生效）。

## 6. 遗留

- 无。TCL 三款机型（`#35 asterpro`、`#36 ericanppro`、`#37 vinca`）已全部闭环。
