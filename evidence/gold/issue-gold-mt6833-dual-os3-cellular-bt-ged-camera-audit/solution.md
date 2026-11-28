# #361 Redmi Note 13 5G 国行双版本（`redmi/gold` / 天玑 6080 `MT6833` / HyperOS 3 `OS3.0.10` & `OS3.0.11`）GED 映射穿透根除、纯蜂窝 `ccmni1` 外网、`IATMs` 相机秒开、蓝牙首启防竞态与原生相机编解码全链路闭环

- **设备/机型**：Redmi Note 13 5G 国行版（`redmi/gold`，型号 `2312DRAABC`，天玑 6080 / `MT6833`，Android 15 / Xiaomi HyperOS 3）
- **基线版本**：
  - `#30`：`15-OS3.0.10.0.VNQCNXM`（`lineage-22.2` + `kernel 6.6.127-4k-cdh`，`8GB+256GB` SKU）
  - `#31`：`15-OS3.0.11.0.VNQCNXM`（`lineage-22.2` + `kernel 6.6.127-4k-cdh`，`12GB+256GB` SKU）
- **状态**：已闭环（2026-11-27，双版本全新干净实例全维度实测通过）
- **最终产物**：
  - `15-OS3.0.10.0.VNQCNXM`：
    - `out/devices/dist/redmi/gold/15-OS3.0.10.0.VNQCNXM/patch.img`（`sha256: b39c84cbee9414993cc0a27d03ef90521cae4f67ae9886f03a4bf1373b9edc72`）
    - `out/devices/dist/redmi/gold/15-OS3.0.10.0.VNQCNXM/vda.img`（`sha256: 8df91094c2fe26f82cdeaef9fb953c7347973717276913809bec098220641e5b`）
    - `out/devices/dist/redmi/gold/15-OS3.0.10.0.VNQCNXM/device.json`（`sha256: eb4ea45e246680917e63e2bd4aed7a40479bfe163ebf0a1cf8c18781adb56c76`）
  - `15-OS3.0.11.0.VNQCNXM`：
    - `out/devices/dist/redmi/gold/15-OS3.0.11.0.VNQCNXM/patch.img`（`sha256: a5a949966afb0f0fc823ed942d8c1b3abeba240c1c6568efc7dae8cc9581b359`）
    - `out/devices/dist/redmi/gold/15-OS3.0.11.0.VNQCNXM/vda.img`（`sha256: 1147739075831bb3458830efb461710333daa2f3fcd5e631a45302a4802b12c3`）
    - `out/devices/dist/redmi/gold/15-OS3.0.11.0.VNQCNXM/device.json`（`sha256: 79a9c86a962c70c0a278e81ce14025b05cf9bfeffde31044a7eaaf1b3404f490`）

---

## 一、问题

在对镜像库 `#30 gold_15-OS3.0.10.0.VNQCNXM` 与 `#31 gold_15-OS3.0.11.0.VNQCNXM` 执行全维度修前审计与实机交互验证时，定位出 7 项问题（详见同目录 [`log-fail.txt`](log-fail.txt) 与 [`home-before.png`](home-before.png)）：

1. **违规加载 `kernelsu.ko`**：`lsmod` 含 `kernelsu 200704 0`，违反合规交付红线。
2. **MTK 板级子目录原厂 Mali Mapper 穿透致 `GED` 报错刷屏**：存量 `patch.img` 未包含板级子目录 `mt6833/mapper.mediatek.so` 防穿透与最新真彩色 `allocator`，`surfaceflinger` 持续高频打印 `E GED: failed to open /proc/ged`、`[onDequeue]: ged dequeue fail`、`[onQueue]: ged queue fail`、`[onAcquire]: ged acquire fail`。
3. **蜂窝网卡 `ccmni1` 仍为 `NOARP` `dummy` 占位且 `gold.json` 缺标准 `hvc` 声明**：修前 `ccmni1` 标志为 `<BROADCAST,NOARP,UP,LOWER_UP> state UNKNOWN`，且 `devices/manifest/devices/redmi/gold.json` 的 `extra.hostHvc` 缺失 `"host-hvc-adbkey": "hvc2"` 与 `"host-hvc-wifi-data": "hvc10"`（确认国行真机 `2312DRAABC` 无物理 NFC，不应伪造 NFC）。
4. **电池容量缩小 1000 倍且常挂假充电状态**：`battery_config.xml` 将 5000 mAh 容量误写为 `full_uah="5000"`（`Charge counter: 4961` ≈ 5 mAh），且 `ac="1", level="100"` 导致状态栏常挂绿色充电闪电图标。
5. **蓝牙音频假占位隐患与首启 `PACKAGE_CHANGED` 自动关蓝牙竞态**：`cdh_audio_placeholders.txt` 残留 `android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default`；且首次开机开启蓝牙约 4s 后，`com.android.bluetooth` 动态启用子组件（`MmsFileProvider`/`BluetoothOppProvider`）触发 `PACKAGE_CHANGED` 使蓝牙被自动关闭一次。
6. **HyperOS 默认拦截 ADB 输入注入**：`persist.security.adbinput` 为空，导致 `adb shell input` 抛 `SecurityException: INJECT_EVENTS`。
7. **缺失 `IATMs` 空桩导致每次相机打开死等 `5031 ms`**：`vendor_sepolicy.cil` 虽放行了 `cameraserver` 查找 `mtk_hal_atms_service`，但 `cdh_nn_placeholders.txt` 未登记 `vendor.mediatek.hardware.camera.atms.IATMs/default`，致使官方 `cameraserver` 每次 `openCamera` 死等 `5000 ms` 超时（`Action: 2:[HAL]openCamera@0_000_0 takes 5031 ms`）。

---

## 二、根因

1. **存量载体镜像滞后于最新引擎与 `android15` 硬件模块**：
   - 存量 `patch.img` 构建于 MTK 板级子目录 `mapper` 覆盖逻辑、`radio@mtk` 真实 `virtio-net-pci` 绑 `ccmni1` 及真彩色 `allocator` 修复之前；重编 `android15` 硬件模块并重跑 `06 ~ 11` 阶段即可注入最新实现与清空 99 个基座 `.ko` 的全自建 `vendor_dlkm.img`。
2. **`IATMs` 服务未进 `cdh_nn_placeholders.txt`**：
   - 官方 `/vendor/etc/selinux/vendor_service_contexts` 已定义 `vendor.mediatek.hardware.camera.atms.IATMs/default u:object_r:mtk_hal_atms_service:s0`，但空桩列表漏配该服务且缺 `hal_neuralnetworks_default` 对 `mtk_hal_atms_service` 的 `(add find)` 授权，导致 `cameraserver` 同步等待超时 5 秒。
3. **HyperOS 首次启动蓝牙组件注册时序**：
   - 冷启动首次调用 `cmd bluetooth_manager enable` 时，`com.android.bluetooth` 进程首次初始化并调用 `PackageManager.setComponentEnabledSetting` 启用 `BluetoothOppProvider` 等组件，触发系统广播重置蓝牙开关状态；需在首启脚本等待 8 秒组件注册收敛后二次确认并重开，方可实现零干预持久 `ON`。

---

## 三、证据

- **修前失败基线**：[`log-fail.txt`](log-fail.txt) 与 [`home-before.png`](home-before.png)（`kernelsu` 在载、`GED /proc/ged` 刷屏、`ccmni1` `NOARP`、`Charge counter=4961` + 100% 假充电闪电、蓝牙 `OFF`、`openCamera` 耗时 `5031 ms`）。
- **修后全绿实证**：[`log-pass.txt`](log-pass.txt) 及全部经人工逐张审阅的双版本实屏截图与实拍样张：
  - **桌面与关于本机**：
    - `OS3.0.10`（8GB+256GB）：[`os310-home-pass.png`](os310-home-pass.png)、[`os310-about-pass.png`](os310-about-pass.png)（`Xiaomi HyperOS 3.0.10.0`、`Redmi Note 13 5G`、`天玑 6080`、`8.0+4.0 GB`、`5000mAh(typ)`、`2400×1080`、右上角 `4G` + Wi-Fi + 未插电 `83` 电量）；
    - `OS3.0.11`（12GB+256GB）：[`os311-home-pass.png`](os311-home-pass.png)、[`os311-about-pass.png`](os311-about-pass.png)（`Xiaomi HyperOS 3.0.11.0`、`12.0+4.0 GB`、`5000mAh(typ)`、未插电 `83` 电量）；
  - **HyperOS 原生 MIUI 相机前后摄预览、拍照、1080p 录像与相册硬解回放**：
    - `OS3.0.10`：[`os310-camera-rear-preview.png`](os310-camera-rear-preview.png)、[`os310-camera-front-preview.png`](os310-camera-front-preview.png)、[`os310-camera-video-recording.png`](os310-camera-video-recording.png)、后摄样张 [`os310-capture-rear.jpg`](os310-capture-rear.jpg)、前摄样张 [`os310-capture-front.jpg`](os310-capture-front.jpg)、MIUI 相册网格 [`os310-gallery-grid.png`](os310-gallery-grid.png)（2 张照片 + 1 个 `0:04` 视频）；
    - `OS3.0.11`：[`os311-camera-rear-preview.png`](os311-camera-rear-preview.png)、[`os311-camera-front-preview.png`](os311-camera-front-preview.png)、[`os311-camera-video-recording.png`](os311-camera-video-recording.png)、后摄样张 [`os311-capture-rear.jpg`](os311-capture-rear.jpg)、前摄样张 [`os311-capture-front.jpg`](os311-capture-front.jpg)、MIUI 相册网格 [`os311-gallery-grid.png`](os311-gallery-grid.png)。

---

## 四、改动

1. **设备清单补齐（`devices/manifest/devices/redmi/gold.json`）**：
   - 在 `extra.hostHvc` 补齐 `"host-hvc-adbkey": "hvc2"` 与 `"host-hvc-wifi-data": "hvc10"`（保持无 `host-hvc-nfc`，与国行真机无物理 NFC 严格一致）。
2. **机型公共配置收口（`devices/manifest/configs/redmi/gold/gold-android15/`）**：
   - `module/config.json`：`external` 移除 `"kernelsu"`；
   - `vendor/etc/battery_config.xml`：修正为 `full_uah="5000000" counter_min="4140000" counter_max="4160000"`、未插电 `ac="0" level="83" capacity_level="NORMAL"`；
   - `vendor/etc/cdh_audio_placeholders.txt`：清空蓝牙音频假占位；
   - `vendor/etc/cdh_nn_placeholders.txt` & `vendor/sepolicy/vendor_sepolicy.cil`：新增 `vendor.mediatek.hardware.camera.atms.IATMs/default` 占位并授权 `(allow hal_neuralnetworks_default mtk_hal_atms_service (service_manager (add find)))`；
   - 新增 `vendor/etc/init/cph_gold_setup.rc` 与 `vendor/bin/cph_gold_setup.sh`（`0755`）：兜底 6 GiB `zram0`、置 `persist.security.adbinput=1`，并在首次开机 `sys.boot_completed=1` 时启用蓝牙、等待 8s 跨过首次组件注册广播后二次确认 `state: ON` 落戳。
3. **双版本增量构建与盘集原位更新**：
   - 重编 `android15` 27 个 HAL 模块后，对 `15-OS3.0.10.0.VNQCNXM` 与 `15-OS3.0.11.0.VNQCNXM` 依次执行 `unpack` → `prepare` → `build_vendor_boot` → `build_odm` → `build_vendor` → `build_vendor_dlkm`（清空 99 个基座 `.ko`、回读复核 0 残留、11 个模块依赖闭包成立、全量重建五份索引）→ `build_patch`，按 GPT 原位更新 `dist/.../vda.img` 的 `vendor_boot_a`/`vendor_boot_b` 并同步 `patch.img` 与 `device.json`。

---

## 五、验证

对 `gold_15-OS3.0.10.0.VNQCNXM`（`8GB+256GB`）与 `gold_15-OS3.0.11.0.VNQCNXM`（`12GB+256GB`）全新干净实例逐项实测全绿（详见 [`log-pass.txt`](log-pass.txt)）：

- **安全、模块、GED 根除与静置负载**：双版本 `getenforce=Enforcing`、`restarting=0`、`lsmod` 无 `kernelsu`、`ged_errors=0`（原厂 Mali GED `/proc/ged` 报错彻底归零）；桌面静置 `top` 空闲率达 **`787%idle / 800%cpu`（98.38% 空闲）**。
- **内存、6 GiB ZRAM 与 5000 mAh 电池**：
  - `OS3.0.10`（8GB SKU）：`MemTotal=7760724 kB > MemAvailable=5011168 kB`，`/dev/block/zram0` `6291452 kB`（6 GiB）；
  - `OS3.0.11`（12GB SKU）：`MemTotal=11661124 kB > MemAvailable=8711100 kB`（12 GiB 无倒挂），`SwapTotal=6291452 kB`；
  - 双版本 `dumpsys battery` 均为 `AC/USB/Wireless=false, status=3, level=83, Charge counter=4145533~4148900`（5000 mAh 未插电自然放电态）。
- **国行无 NFC 复核、蓝牙自启、Wi-Fi 与纯蜂窝外网**：
  - `no_nfc_feature` 且 `Service nfc: not found`，零伪造零报错；
  - 全新冷启动零人工干预验证蓝牙自动处于 `enabled: true, state: ON`（持续运行 `18+ min`, `Bluetooth crashed 0 times`）；
  - Wi-Fi 扫描与外网 `ping 223.5.5.5` 0% 丢包；关闭 Wi-Fi（`Wifi is disabled`）后经纯蜂窝 `ccmni1`（`<BROADCAST,MULTICAST,UP,LOWER_UP> state UP`, `100.64.155.15/24`）`ping -c 4 223.5.5.5` 双版本均 **4 发 4 收，0% packet loss（`OS3.0.10` `avg 0.315 ms`、`OS3.0.11` `avg 0.363 ms`）**。
- **`IATMs` 相机秒开、原生 MIUI 相机全链路与 `CDCM_PAUSE`**：
  - `IATMs/default: found` 后，`[HAL]openCamera@0_000_0` 耗时由修前 `5031 ms` 降至 **`19 ms ~ 213 ms`**；
  - 双版本 MIUI 原生相机（`com.android.camera`）后摄拍照、前摄自拍及 1080p 30fps 视频录制全部呈满屏真彩色预览并正常落盘 `.jpg`（30~31 KB）与 `.mp4`（705~723 KB, `1920x1080`, `c2.v4l2.avc.encoder` 107 帧）；视频解码命中 `c2.v4l2.avc.decoder`（`1920x1080`）；
  - 退回桌面相机 Session 释放后触发 `CDCM_PAUSE`，宿主 `framesSent` 严格冻结（`OS3.0.10`: `48 -> 48`，`OS3.0.11`: `1687 -> 1687`）。

---

## 六、遗留

无遗留问题。MIUI 相机默认启用并行后处理（`SESSION_OPERATION_MODE_ALGO_UP_NORMAL`），在无厂商私有 MIVI DSP 时拍照落盘有约 30s 超时回退保存原图（录像实时秒存），功能与成片画质完全正常。
