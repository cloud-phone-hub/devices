# VILLAON V671NP / X50（`villaon/VILLAON-V671NP` / Unisoc UMS9621 GRF Android 16）全栈对齐：跨代 `cdh-mediaserver` `ResourceManager` 子进程隔离、`srmi_proxyd` 收敛、蓝牙/纯蜂窝打通与真彩色相机 `V4L2` 硬编硬解闭环（#370）

- **设备 / 机型**：VILLAON V671NP / VILLAON X50（`villaon/VILLAON-V671NP`，基线 `16-TP1A.220624.014-20260713`，Unisoc T760 `UMS9621`，GRF `system=Android 16` + `vendor=Android 13`，`lineage-20.0` + 内核 `5.15`）
- **关联条目**：[../../a6612l/issue-a6612l-boot-gralloc-prepare-align-and-subsystems/](../../a6612l/issue-a6612l-boot-gralloc-prepare-align-and-subsystems/)（#348）、[../../max10/issue-max10-sp9863a-ddr6g-gralloc-mediaserver64-camera-audit/](../../max10/issue-max10-sp9863a-ddr6g-gralloc-mediaserver64-camera-audit/)（#364）、[../../g1130/issue-g1130-camera-video-mediaserver/](../../g1130/issue-g1130-camera-video-mediaserver/)（#337）

---

## 1. 问题

对存量盘集 `VILLAON-V671NP_16-TP1A.220624.014-20260713`（SKU `8GB+256GB`）执行冷启动全维度真机对齐审计时，暴露以下 5 项缺陷与阻塞（见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)）：

1. **宿主相机通道缺失、调试模块残留与 `ddrsize` 错配**：`VILLAON-V671NP.json` 的 `hostHvc` 漏配 `"host-hvc-camera": "hvc12"`；`module/config.json` 仍加载调试态 `kernelsu.ko` 且 `cpufreq.scaling-readable=false`；`vendor_boot/config.json` 写死 `androidboot.ddrsize=4096M`（与顶配 `8GB+256GB` 不符）；`/proc/swaps` 在开机早期未显式挂载 6 GiB `lz4` `zram0`。
2. **后台 `srmi_proxyd` 持续 `[restarting]` 循环**：`[init.svc.srmi_proxyd]: [restarting]` 每 5 秒拉起失败，伴随展锐后台日志守护冗余唤醒。
3. **Android 16 蓝牙开机即被回退关闭（`state: OFF`）**：`dumpsys bluetooth_manager` 记录 `07-13 19:41:00.338 Package [android] requested to [Enable]` 后仅 1.9 秒即触发 `requested to [Disable]`，蓝牙落入 `enabled: false, state: OFF`。
4. **电池与编解码参数偏差**：`battery_config.xml` 误配 `full_uah="5000"`、`ac="1"`、`level="100"` 插电满电状态；`media_config.xml` 中 14 个厂商空壳 `c2.unisoc.*` / `c2.mtk.*` / `c2.dolby.*` 组件均设 `rank="1"` 抢占 `V4L2` 编解码优先级。
5. **GRF `vendor=A13` + `system=A16` 下 `MediaCodec` 全系报错 `err=-32` 瘫痪**：将 32 位 `/system/bin/mediaserver` 重定向至 64 位 `cdh-mediaserver` 后，相机录像与相册视频硬解回放均触发 `E system_server: associateClass: Expecting binder to have class 'android.media.IResourceManagerService' but descriptor is actually ''` → `E MediaCodec: Fatal error: failed to initialize ResourceManager (err=-32)`；而若在同一 `cdh-mediaserver` 进程内直接注册 `IResourceManagerService`，父进程调用 `AMediaCodec` 创建录像编码器时又因命中同进程 Local `AIBinder*` 触发 `Class descriptors 'android.media.IResourceManagerService' match during associateClass, but they are different class objects`。

---

## 2. 根因

1. **展锐 Android 16 专有守护迁移至 `/product/bin`**：用 `dump.erofs` 实测原厂 `super/product_a.img` 与 `super/system_ext_a.img` 确认，`srmi_proxyd`、`ylog`、`tool_service` 位于 `/product/bin/`（仅 `slogmodem`、`linkturbonative` 位于 `/system_ext/bin/`）。旧清单误写 `/system_ext/bin/srmi_proxyd -> /mnt/vendorpatch/nonexistent` 既未命中真实路径，又未在 `init` 阶段 `stop` 常驻服务。
2. **Android 16 LE Audio Profile 与假 `IBluetoothAudioProviderFactory` 占位冲突**：`cdh_audio_placeholders.txt` 注册的空壳 `IBluetoothAudioProviderFactory/default` 叠加未关闭的 10 项 A16 LE Audio Profile 与 `a2dp_offload`，导致蓝牙协议栈初始化音频会话失败并自动回退关闭。
3. **Android 16 将 `media.resource_manager` 升级为 `MediaCodec::init()` 硬性门控 + 同进程 `AIBinder_Class*` 指针校验**：
   - 该机 `system.img` 仅含 32 位 `/system/bin/mediaserver` 与 `/system/lib/libmediaplayerservice.so`（无 64 位版），必须通过 `cdh_redirect` 重定向至 64 位 `/vendor/bin/hw/cdh-mediaserver`；
   - 原 `mediaserver_64_service.cpp` 仅注册了 `"media.player"`，未注册 `"media.resource_manager"`（`android.media.IResourceManagerService`）与 `"media.resource_observer"`（`android.media.IResourceObserverService`）。Android 16 的 `libstagefright` 在 `MediaCodec::init()` 中将 `ResourceManager` 连接升级为 Fatal 门控（且 Android 16 在 `IResourceManagerService` 第 3 号事务新增 `updateResource`、第 15 号新增 `getMediaResourceUsageReport`）；
   - 此外，`libbinder_ndk.so` 的 `AIBinder_associateClass` 对同进程 Local `AIBinder*` 直接比对 `AIBinder_Class*` 结构体指针（跨进程 `BpBinder` 才走 `INTERFACE_TRANSACTION` 字符串比对）。若 `cdh-mediaserver` 主进程自行托管 `media.resource_manager`，其内部经 `libmediandk.so` → `libstagefright.so` 创建录像编码器时会因指针不等被拒绝。

---

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`、`AC powered: true, level: 100, Charge counter: 4958`、蓝牙 `enabled: false, state: OFF`、`[init.svc.srmi_proxyd]: [restarting]`。
- **修后全维度实测日志与亲眼审阅截图/样张**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[camera-front-preview.png](camera-front-preview.png)、[camera-video-recording.png](camera-video-recording.png)、[video-playback.png](video-playback.png)、[IMG_20261128_161057.jpg](IMG_20261128_161057.jpg)（后摄样张）、[IMG_20261128_160849.jpg](IMG_20261128_160849.jpg)（前摄样张）、[VID_20261128_163435.mp4](VID_20261128_163435.mp4)（`1920×1080` H.264 实录视频）。

---

## 4. 改动

严守 `AGENTS.md §8`（官方 `super.img` 原样直通零修改）：

1. **跨机型底座增强 `devices/hardware/android.hardware.media/src/mediaserver_64_service.cpp`**：
   - 在 `main()` 打开 `/dev/binder`（调用 `ABinderProcess_*`）之前，先 `fork()` 派生带 `prctl(PR_SET_PDEATHSIG, SIGTERM)` 生命周期绑定的受管子进程，独立打开 `/dev/binder` 并以 `ADD_SERVICE_ALLOW_ISOLATED` 注册 `"media.resource_manager"`（`android.media.IResourceManagerService`）与 `"media.resource_observer"`（`android.media.IResourceObserverService` v1，hash `7e198281434e9c679b02265e95c51ea25ed180d3`）；
   - 运行期按 `ro.build.version.sdk` 自动自适应 Android 13~15（`sdk < 36`，`reclaimResource` 位于 `+4`）与 Android 16~17（`sdk >= 36`，`reclaimResource` 位于 `+5`、`getMediaResourceUsageReport` 位于 `+14`）的事务编码契约，彻底消除 `MediaCodec` `err=-32` 与同进程 `AIBinder_Class*` 指针冲突。
2. **设备清单与配置收口（`devices/manifest/{devices,configs}/villaon/VILLAON-V671NP/`）**：
   - `VILLAON-V671NP.json`：`hostHvc` 补齐 `"host-hvc-camera": "hvc12"`（真机无物理 NFC，不加 `hvc11`）；
   - `vendor_boot/config.json`：`androidboot.ddrsize` 对齐为 `8192M`；
   - `module/config.json`：移除 `"kernelsu"`，开启 `"scaling-readable": true`；将 `file /system/bin/mediaserver -> /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` 置于 `dir /vendor/bin` 之前，并补齐 `/system_ext/bin/{slogmodem,linkturbonative}` 与 `/product/bin/{srmi_proxyd,ylog,tool_service}` 重定向（共 20/32 条）；
   - `vendor/config.json`：补齐 10 项 `bluetooth.profile.*.enabled="false"`、`"ro.bluetooth.a2dp_offload.supported": "false"`、`"ro.camera.enableLazyHal": "false"`、`"debug.stagefright.c2inputsurface": "-1"`、`"gsm.version.ril-impl": "sprd-ril"`，登记 `"bin/cph_v671np_setup.sh": "u:object_r:vendor_file:s0"`；
   - `vendor/etc/{cdh_audio_placeholders.txt,battery_config.xml,media_config.xml}`：清空音频假占位；电池修正为 `5000000 µAh`、`level="84"`、`ac="0"` 未插电自然放电；14 项厂商 C2 组件全部降权为 `rank="512"`；
   - 新建 `vendor/bin/cph_v671np_setup.sh` 与 `vendor/etc/init/cph_v671np_setup.rc`：`post-fs-data` / `boot` / `boot_completed` 停用 `srmi_proxyd/ylog/tool_service/slogmodem/linkturbonative`，创建 `/data/vendor/watermark`，幂等挂载 6 GiB `lz4` `/dev/block/zram0`，跳过 OOBE 并稳态启用蓝牙与移动数据。
3. **发布盘集更新**：
   - `out/devices/dist/villaon/VILLAON-V671NP/16-TP1A.220624.014-20260713/patch.img`：`sha256: 9f684078f56af5f5690c9d01c8ff9c72332da1260e982da61426f9494a21d450`
   - `out/devices/dist/villaon/VILLAON-V671NP/16-TP1A.220624.014-20260713/vda.img`：`sha256: 67a80b10210f8eff14ac4a030b4b2230c0d0cb490acd457825f98b8a7bf1e857`

---

## 5. 验证

基于最新盘集全新冷启动 `VILLAON-V671NP_16-TP1A.220624.014-20260713 #1`（SKU `8GB+256GB`，ADB `127.0.0.1:5911`），全维度实测通过（详见 [log-pass.txt](log-pass.txt)）：

1. **启动健康度、真机规格与静置性能**：
   - `34.9s`~`40.8s` 冷启直达 `1080×2400 @ 480dpi` 干净桌面（[home-after.png](home-after.png)，状态栏蓝牙 + Wi-Fi 满格 + 4G 满格 + 84% 电池同时点亮），设置「关于手机」显示 `VILLAON X50 / VILLAON V671NP / Android 16 / 8 + 6.00GB / 256 GB`（[about-phone.png](about-phone.png)）；
   - `SELinux=Enforcing`、`lsmod` 无 `kernelsu`、`restarting=0`（`srmi_proxyd` 彻底收敛）、`logcat -b crash` **0 行**，静置 `top` 空闲率达 **`755%idle / 800%cpu`（94.4% 空闲）**；
   - `ro.boot.ddrsize=8192M`、`MemTotal: 7760724 kB`、`/data/user/0` `237G`、`/dev/block/zram0` `6291452 kB`（6 GiB）、`cpufreq` `policy0=1586000 / policy6=2301000` 可读无倒挂；
   - `dumpsys battery`：`AC powered: false, status: 3, level: 84, Charge counter: 4216867`（5000 mAh 未插电自然放电）。
2. **蓝牙、Wi-Fi、纯蜂窝与无物理 NFC 核验**：
   - **蓝牙**：`enabled: true, state: ON, name: VILLAON V671NP, Bluetooth crashed 0 times`；
   - **Wi-Fi**：扫出周边 9+ 2.4G/5G AP，关联 5GHz `"MixC-Guest-5509"`（`192.168.20.100`），`ping -c 3 223.5.5.5` **0% packet loss**（`avg 1.406 ms`）；
   - **纯蜂窝外网**：执行 `svc wifi disable` 后双 PDN `ccmni0`（IMS IPv6）+ `ccmni1`（`100.64.155.15/24`）在线，`ping -c 4 223.5.5.5` **0% packet loss**（`avg 0.338 ms`）；
   - **NFC**：真机无物理 NFC，`pm list features | grep -i nfc` 为空、`Service nfc: not found`，零报错。
3. **原生相机 `DreamCamera2`、64 位 `cdh-mediaserver` 三服务与 `V4L2` 硬编硬解**：
   - `media.player`、`media.resource_manager`、`media.resource_observer` 三服务全部 `found`；
   - 后摄与前摄实时预览（[camera-rear-preview.png](camera-rear-preview.png)、[camera-front-preview.png](camera-front-preview.png)）及快门实拍样张（[IMG_20261128_161057.jpg](IMG_20261128_161057.jpg)、[IMG_20261128_160849.jpg](IMG_20261128_160849.jpg)）均为 100% 标准 SMPTE 真彩色；
   - 录像模式（[camera-video-recording.png](camera-video-recording.png)）实录生成 [VID_20261128_163435.mp4](VID_20261128_163435.mp4)（`263,605 B`，`1920×1080` H.264，`4.11s / 94 frames`），在 `GalleryGo` 中经 `V4L2Decoder`（`Copied USERPTR CAPTURE staging to YV12 graphic 1920x1080 format=NV12`）全屏流畅真彩色回放（[video-playback.png](video-playback.png)）；
   - 退回桌面后连续采样宿主 `/api/camera/status`，`framesSent: 755 -> 755` 严格冻结（`CDCM_PAUSE` 生效）。

---

## 6. 遗留

- 同 `#348`（[../../a6612l/issue-a6612l-boot-gralloc-prepare-align-and-subsystems/](../../a6612l/issue-a6612l-boot-gralloc-prepare-align-and-subsystems/)）全仓纯 64 位既定口径：官方 `super.img` 预装的 32 位 Trichrome `com.android.chrome` 不含 64 位 `libmonochrome.so`，遵守 `AGENTS.md §8` 不修改官方 `super.img`。
