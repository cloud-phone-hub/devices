# Ulefone Armor 28 Ultra（`ulefone/GQ5011AF1` / 天玑 9300+ `MT6989` A15 & A16 双版本）全栈对齐：16GB+1TB 规格与三簇频点补齐、10600mAh 电池、NFC、LE Audio 蓝牙收口与原生相机 VendorTag / 跨代 SELinux 闭环（#369）

- **设备 / 机型**：Ulefone Armor 28 Ultra（`ulefone/GQ5011AF1`，双版本基线 `15-GQ5011AF1_EEA_V17-20260429` 与 `16-GQ5011AF1_EEA_V13-20260825`，联发科天玑 9300+ `MT6989W/TCZA`，GRF `vendor=A14, system=A15/A16`，`lineage-21.0` + 内核 `6.1`）
- **关联条目**：[../../tecno-cm5/issue-tecnocm5-mt6789-a16-mem12g-nfc-bt-cellular-camera-audit/](../../tecno-cm5/issue-tecnocm5-mt6789-a16-mem12g-nfc-bt-cellular-camera-audit/)（#368）、[../../gold/README.md](../../gold/README.md)

## 1. 问题

对存量盘集 `#39 GQ5011AF1_15-GQ5011AF1_EEA_V17-20260429`（Android 15）与 `#40 GQ5011AF1_16-GQ5011AF1_EEA_V13-20260825`（Android 16）执行冷启动全维度真机对齐验收时，暴露出 5 类共性与跨代问题（见 [log-fail.txt](log-fail.txt)、[home-before-a15.png](home-before-a15.png)、[home-before-a16.png](home-before-a16.png)）：

1. **规格错配、残留调试态 `kernelsu.ko`、缺 6 GiB ZRAM 与 10600 mAh 未插电电池**：
   - 真机欧乐风 Armor 28 Ultra 标配 **16GB RAM + 1TB UFS 4.0**、天玑 9300+ 全大核三簇（`4×2.0GHz + 3×2.85GHz + 1×3.4GHz`）与 **10600 mAh** 双电芯大电池；存量盘集仅上报 `MemTotal: 7760724 kB`（8GB）、单簇 `policy0`、`Swap` 为空，且电池误配为 `AC powered: true, level: 100, Charge counter: 4951`（5000 mAh 漏乘 1000 倍 µAh）；
   - `lsmod` 残留 `kernelsu`（`237568 B`），首屏停留在锁屏界面且 `ro.vendor.cdh.device.market_name` 为空。
2. **真机具备多功能 NFC 与相机宿主通道，但 `GQ5011AF1.json` 缺失 `host-hvc-nfc` / `host-hvc-camera`**。
3. **蓝牙冷启动后回落 `enabled: false, state: OFF`**，且 `media_config.xml` 将空壳 `c2.mtk.*` 设为 `rank="1"` 抢占 `c2.v4l2.*`（`rank="8"`）。
4. **原生相机 `com.mediatek.camera` 启动即崩溃（`Camera has stopped`）**：
   - `YftWaterMarkCaptureRequestConfig.configCaptureRequest` 抛出 `java.lang.IllegalArgumentException: Could not find tag for key 'com.mediatek.control.capture.yftHalWatermakr'`；切录像模式 `VideoDevice2Controller` 还会构造 `com.mediatek.streamingfeature.xapiRotation`。
5. **Android 16 版本原生相机预览黑屏且快门灰显不可点**：
   - 修复崩溃后，A15 相机预览拍照录像正常，但 A16 版本打开 `com.mediatek.camera` 后取景器全黑、快门灰显且无前后摄切换图标。

## 2. 根因

1. **存量清单与静态树未按真机旗舰规格收口**：`GQ5011AF1.json` 未锁定 `16GB+1TB` SKU 且缺 `hvc11`/`hvc12`；`module/config.json` 含 `"kernelsu"` 且未补全 `MT6989` 4+3+1 三簇频点；`battery_config.xml` 沿用旧模板 `full_uah="5000"` 插电态；缺开机脚本激活 6 GiB ZRAM、跳过锁屏/OOBE 并稳态维持蓝牙与蜂窝数据在线。
2. **Ulefone（YFT）定制 `com.mediatek.camera` 私有 Vendor Tag 与三方 ISP 算法开关**：
   - 官方 `/system/build.prop` 开启 `ro.yft_hal_new_watermark_support=1`、`ro.yft.camera_pixsmart_*=1` 及物理副摄 `ro.yft_wide_angle_id=2` / `ro.yft_night_vision_id=3`，促使相机 App 构造 `yftHalWatermakr`、`xapiRotation`、`com.pixsmart.multifeature.*` 等 20 余项定制 `CaptureRequest.Key`，在虚拟 Camera HAL 未注册对应描述符时触发 `CameraMetadataNative.nativeGetTagFromKeyLocal` 抛 `IllegalArgumentException`。
3. **GRF 跨两代（`vendor=A14, system=A16`）下 `ro.vendor.mtk_camera_app_version` 被 `vendor_default_prop` 拦截**：
   - 官方 `/vendor/build.prop` 定义 `ro.vendor.mtk_camera_app_version=3`；A15 下相机读到 `appVersion=3` 正常启用 Deferred Surface（`mNeedFinalizeOutput=true`），待 UI 线程 `SurfaceView` 就绪后调用 `finalizeOutputConfigurations` 绑定真实预览 `Surface`；
   - A16 收紧 `platform_app` 对未归类 `vendor_default_prop` 的读取权限，`com.mediatek.camera` 报 `Access denied finding property "ro.vendor.mtk_camera_app_version"` 后回退为默认值 `2`（`mNeedFinalizeOutput=false`），但 `configureSession(isFromOpen=true)` 仍以无 `Surface` 的 `OutputConfiguration(Size, SurfaceHolder.class)` 建会话，导致 `SurfaceView` 创建后永不调用 `finalizeOutputConfigurations`，预览流空转。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before-a15.png](home-before-a15.png)、[home-before-a16.png](home-before-a16.png)
- **修后双版本全维度实测日志、实拍原片与亲眼审阅截图**：
  - 综合实测日志：[log-pass.txt](log-pass.txt)
  - `#39` Android 15：[home-after-a15.png](home-after-a15.png)、[about-phone-a15.png](about-phone-a15.png)、[camera-rear-preview-a15.png](camera-rear-preview-a15.png)、[camera-front-preview-a15.png](camera-front-preview-a15.png)、[camera-after-video-a15.png](camera-after-video-a15.png)、[rear-front-capture-a15.jpg](rear-front-capture-a15.jpg)、[video-capture-a15.mp4](video-capture-a15.mp4)
  - `#40` Android 16：[home-after-a16.png](home-after-a16.png)、[about-phone-a16.png](about-phone-a16.png)、[camera-rear-preview-a16.png](camera-rear-preview-a16.png)、[camera-front-preview-a16.png](camera-front-preview-a16.png)、[camera-after-video-a16.png](camera-after-video-a16.png)、[video-play-a16.png](video-play-a16.png)

## 4. 改动

严格遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改）：

1. **相机 HAL 扩展 Vendor Tags**（`devices/hardware/android.hardware.camera/src/camera_vendor_tags.inc`）：
   - 在 `com.mediatek.streamingfeature`（`0x8008000C~0x80080010`）、`com.mediatek.control.capture`（`0x800B0030~0x800B003B`）及零冲突独立段 `0xC3000000~0xC3030000` 补齐 `xapiRotation`、`yftHalWatermakr`、`yftNewHalWatermark`、`com.pixsmart.*`、`com.yft.camera.algo.metadata.*`、`com.adups.feature.*` 描述符。
2. **机型清单、CPU 三簇频点、电池、编解码、开机脚本与跨代 SELinux 收口**：
   - `devices/manifest/devices/ulefone/GQ5011AF1.json`：收敛 `memory:[16384], storage:[1024000], skuCombinations:["16GB+1TB"]`，`hostHvc` 补齐 `"host-hvc-nfc": "hvc11"` 与 `"host-hvc-camera": "hvc12"`；
   - `GQ5011AF1-android14/module/config.json`：移除 `"kernelsu"`，对齐天玑 9300+ `policy0` `2.0GHz` / `policy4` `2.85GHz` / `policy7` `3.4GHz`；
   - `GQ5011AF1-android14/vendor/config.json`：补齐 `Immortalis-G720 MC12` GPU/Vulkan 身份、10 项 LE Audio profile 禁用、`ro.bluetooth.a2dp_offload.supported="false"`、`ro.camera.enableLazyHal="false"`，并在 `system-build-prop-patch.sets` 关闭 `ro.yft_hal_new_watermark_support`、`ro.yft.camera_pixsmart_*` 及 `ro.yft_{wide_angle,night_vision}_id="-1"`；
   - `vendor/etc/battery_config.xml`（`full_uah="10600000"`, 未插电 `84%`）、`vendor/etc/media_config.xml`（`rank="512"`）、新建 `vendor/bin/cph_gq5011af1_setup.sh` 与 `vendor/etc/init/cph_gq5011af1_setup.rc`；
   - 新建 `vendor/sepolicy/vendor_property_contexts` 与 `vendor/sepolicy/vendor_sepolicy.cil`：声明公开属性类型 `vendor_mtk_camera_prop` / `vendor_mtk_default_prop` 并向 `appdomain` 开放只读权限，同时在 `vendor_sepolicy_rules.cil` 收敛 `IMtkRadioEx` / `IMtkPower` 查找刷屏。
3. **发布盘集校验和**：
   - `#39` A15（`out/devices/dist/ulefone/GQ5011AF1/15-GQ5011AF1_EEA_V17-20260429/`）：
     - `patch.img`：`696b77071a2510a4fd01cb1e2ee2906a18e710194bee73428d0e75dca12e8e1c`
     - `vda.img`：`43d0a7a354f75ed67d42a9cf4100d8ed047f3cc1828b0e66d4807b71df6d1c15`
   - `#40` A16（`out/devices/dist/ulefone/GQ5011AF1/16-GQ5011AF1_EEA_V13-20260825/`）：
     - `patch.img`：`525ba380cc5527a08490976c19e74b576847d4b169eafe1673ba9e531223df7e`
     - `vda.img`：`336a55148457e0edc9cd8e8658a3aaaa806ce74c2c3adfb54a24a0e3b8cf8823`

## 5. 验证

分别以 `16GB+1TB` 冷启动 `#39` A15（`38.8s` 就绪）与 `#40` A16（`40.8s` 就绪），全项指标 100% 达标（详见 [log-pass.txt](log-pass.txt)）：

- **真机身份、16GB+1TB 规格与超低静置负载**：
  - A15（[home-after-a15.png](home-after-a15.png)、[about-phone-a15.png](about-phone-a15.png)）与 A16（[home-after-a16.png](home-after-a16.png)、[about-phone-a16.png](about-phone-a16.png)）均直达干净桌面，关于手机展示 `Ulefone Armor 28 Ultra`、`Dimensity 9300+ 8 Core 3.4GHz`、`15.0 GB +16.0 GB`、`1.00TB/1.1TB`、`1080x2400`；
  - `SELinux=Enforcing`，`lsmod` 无 `kernelsu`，`restarting=0`；`MemTotal: 15595332 kB` 零倒挂，`/dev/block/zram0` `6291452 kB`（6 GiB），`policy0/4/7` 频点 `2000000 / 2850000 / 3400000 kHz`；
  - 静置 CPU 空闲率：A15 **`781%idle / 800%cpu`（97.6% 空闲）**，A16 **`787%idle / 800%cpu`（98.4% 空闲）**。
- **10600 mAh 未插电电池、蓝牙、NFC、Wi-Fi 与纯蜂窝 `ccmni1`**：
  - 电池：双版本均为 `AC powered: false, status: 3, level: 84, Charge counter: ~8928733`（`full_uah=10600000`）；
  - 蓝牙：双版本冷启零干预下 `enabled: true, state: ON, name: Ulefone Armor 28 Ultra`；
  - NFC：双版本 `mState=on`，`/api/nfc/tap` 均返回 `ok: true, initialized: true, discovering: true, cardPresent: true, cardUid: "04112233445566"`（A15 `rx=26/tx=39`，A16 `rx=52/tx=79`）；
  - 纯蜂窝：关闭 Wi-Fi 后双版本 `ccmni1`（`100.64.155.15/24`）`ping -c 4 223.5.5.5` **0% packet loss**（A15 `avg 0.562 ms`，A16 `avg 0.615 ms`）。
- **原生相机 `com.mediatek.camera` 真彩色预览 / 拍照 / 录像 / C2 V4L2 硬解回放 / `CDCM_PAUSE`**：
  - `getprop -Z ro.vendor.mtk_camera_app_version` 为 `u:object_r:vendor_mtk_camera_prop:s0`，A15 与 A16 前后摄预览（[camera-rear-preview-a15.png](camera-rear-preview-a15.png)、[camera-front-preview-a15.png](camera-front-preview-a15.png)、[camera-rear-preview-a16.png](camera-rear-preview-a16.png)、[camera-front-preview-a16.png](camera-front-preview-a16.png)）及实拍原片（[rear-front-capture-a15.jpg](rear-front-capture-a15.jpg)）均为锐利八色真彩色条；
  - 录像经 `c2.v4l2.avc.encoder` 落盘 `484 KB` [video-capture-a15.mp4](video-capture-a15.mp4)（[camera-after-video-a15.png](camera-after-video-a15.png)、[camera-after-video-a16.png](camera-after-video-a16.png)），Google Photos 经 `c2.v4l2.avc.decoder` 全屏真彩色硬解回放（[video-play-a16.png](video-play-a16.png)）；
  - 退回桌面后双版本均触发 `sent CDCM_PAUSE on /dev/hvc12`，宿主相机帧计数严格冻结（A15 `930 -> 930`，A16 `239 -> 239`）。

## 6. 遗留

- 无。
