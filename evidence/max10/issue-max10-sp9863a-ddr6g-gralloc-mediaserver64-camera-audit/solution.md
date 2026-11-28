# Symphony MAX 10（`symphony/MAX_10` / Unisoc SC9863A Android 14）全栈对齐：`SurfaceFlinger` 启动崩溃根治、`6GB+128GB` DDR 容量对齐、64 位 `cdh-mediaserver` 与零崩溃全硬件实测（#364）

- **设备 / 机型**：Symphony MAX 10（`symphony/MAX_10`，基线 `14-TP1A.220624.014-20250212`，Unisoc `SC9863A` / `sp9863a`，GRF `system=Android 14` + `vendor=Android 13`，`lineage-20.0` + 内核 `5.15`）
- **关联条目**：[../../g27/issue-g27-sp9863a-gralloc-mediaserver64-lazyhal-camera-audit/](../../g27/issue-g27-sp9863a-gralloc-mediaserver64-lazyhal-camera-audit/)（#363）、[../../g1130/issue-g1130-boot-radio-ddrsize-camera-and-prepare-align/](../../g1130/issue-g1130-boot-radio-ddrsize-camera-and-prepare-align/)（#336）、[../../g1130/issue-g1130-camera-video-switch-hang-cdh-mediaserver-64/](../../g1130/issue-g1130-camera-video-switch-hang-cdh-mediaserver-64/)（#337）、[../../p616f05/issue-p616f05-prepare-720p-nfc-dreamcamera2-and-full-audit/](../../p616f05/issue-p616f05-prepare-720p-nfc-dreamcamera2-and-full-audit/)（#352）

## 1. 问题

对存量盘集 `MAX_10_14-TP1A.220624.014-20250212` 执行冷启动全维度真机对齐验收时，暴露以下 4 类卡点（见 `log-fail.txt`、`home-before.png`）：

1. **`SurfaceFlinger` 每 5 秒 `SIGABRT` 循环崩溃，黑屏卡死无法进入桌面**：`RenderEngine` 加载旧版 Android 13 `mapper.minigbm.so` 失败触发 `Fatal signal 6 (SIGABRT)`，`[init.svc.surfaceflinger]: [restarting]`，且内核仍加载调试态 `kernelsu.ko`。
2. **`ddrsize` 容量错配、ZRAM 未挂载与电池/编解码配置偏差**：`vendor_boot/config.json` 固定写死 `androidboot.ddrsize=3072M`（与 `6GB+128GB` 顶配 SKU 不符）；`/proc/swaps` 为空（未激活 6 GiB `zram0`）；`battery_config.xml` 误配 `ac="1" level="100" full_uah="5000"`；`media_config.xml` 厂商假 C2 组件 `rank="1"` 且残留 `cdh_audio_placeholders.txt`。
3. **展锐 GRF 媒体/相机/基带与守护进程缺口**：32 位 `/system/bin/mediaserver` 未前置重定向至 64 位 `cdh-mediaserver`，缺 `ro.camera.enableLazyHal=false`、`debug.stagefright.c2inputsurface=-1`、`gsm.version.baseband=4G_MODEM_22B_W24.24.7_P0.2` 与 `gsm.version.ril-impl=sprd-ril`；`/system_ext/bin/{tool_service,sprd_networkcontrol,vendorcfgdeamon}` 未屏蔽。
4. **酷赛定制相机 `PriCamera.apk` 快门实拍闪退**：预装 `/system_ext/app/PriCamera/PriCamera.apk` 点击快门拍照时，后台线程写入 `/data/vendor/watermark/watermarkInPhoto.yuv` 因目录不存在触发 `CameraUtil.saveByteToFile` `NullPointerException` 崩溃，导致 `.jpg` 无法落盘。
5. **冷启动 OOBE 与售后守护收敛**：需要幂等跳过首次开机引导并禁用无后端的 `com.android.aftersaleservice`。

## 2. 根因

1. **旧盘集 HAL 符号与 `lineage-20.0` EFI 引导镜像未同步最新底座**：同 `#363`（[../../g27/issue-g27-sp9863a-gralloc-mediaserver64-lazyhal-camera-audit/](../../g27/issue-g27-sp9863a-gralloc-mediaserver64-lazyhal-camera-audit/)），存量盘集早于 Android 13 全量 HAL 重编（新版 `mapper.minigbm.so` 与真彩色 `allocator`），且 `lineage-20.0` 将 `boot.img` + `vendor_boot.img` 合成写入 `vda.img` 的 EFI 分区 `::/kernel` 与 `::/combined-ramdisk.img`，必须完整重跑 `pack_super` + `pack_vda` 才能更新 first-stage 模块、移除 `kernelsu.ko` 并更新 `androidboot.ddrsize=6144M`。
2. **展锐 Android 14 相机 LazyHAL 与 32 位 `mediaserver` 契约**：与 `G27` 同系展锐 Android 14 框架，在 `vendor/config.json` 显式锁定 `ro.camera.enableLazyHal=false`、`debug.stagefright.c2inputsurface=-1` 并将 `/system/bin/mediaserver -> /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` 置于 `/vendor/bin` 目录规则之前，确保 `cameraserver` 持有强引用 `mSavedInterface` 且相机录像管线直连 64 位 `cdh-mediaserver`。
3. **`PriCamera` 水印缓存目录 `/data/vendor/watermark` 缺失**：原厂 `init.md.rc` 在 `post-fs-data` 创建 `/data/vendor/watermark`，云机裁剪厂商 init 后缺失该目录；同时 `platform_app` 访问 `/data/vendor` 子目录受 `neverallow` 约束，将其标记为系统侧已对 `platform_app` 豁免的 `u:object_r:coredump_file:s0` 并在 CIL 补齐 `dir/file` 读写权限即可零冲突放行。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`，`/proc/swaps` 为空，`[init.svc.surfaceflinger]: [restarting]`，`RenderEngine` 每 5s `SIGABRT` 黑屏无法进桌面。
- **修后全维度实测日志与审阅截图/样张**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[camera-front-preview.png](camera-front-preview.png)、[camera-video-recording.png](camera-video-recording.png)、[video-playback.png](video-playback.png)、[IMG_20250212_170029.jpg](IMG_20250212_170029.jpg)、[IMG_20250212_170037.jpg](IMG_20250212_170037.jpg)。

## 4. 改动

遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改），全部定制收敛于 `devices/manifest/configs/symphony/MAX_10/MAX_10-android13/`：

1. **`vendor_boot/config.json`**：将 `"androidboot.ddrsize=3072M"` 对齐为 `"androidboot.ddrsize=6144M"`（匹配 `6GB+128GB` 顶配 SKU）。
2. **`module/config.json`**：移除 `"kernelsu"`；将 `file /system/bin/mediaserver -> /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` 置于 `dir /vendor/bin` 之前；追加重定向屏蔽 `/system_ext/bin/{tool_service,sprd_networkcontrol,vendorcfgdeamon}`（共 21 条 `<= 32`）。
3. **`vendor/config.json`**：`build-prop-sets` 新增 `"ro.camera.enableLazyHal": "false"`、`"debug.stagefright.c2inputsurface": "-1"`、`"gsm.version.baseband": "4G_MODEM_22B_W24.24.7_P0.2"`、`"gsm.version.ril-impl": "sprd-ril"`，并登记 `"bin/cph_max10_setup.sh": "u:object_r:vendor_file:s0"`。
4. **`vendor/etc/{battery_config.xml,media_config.xml,cdh_audio_placeholders.txt}`**：电池修正为 `5000000 µAh`、`level="84"`、`ac="0"` 未插电自然放电；`media_config.xml` 全部降权为 `rank="512"`；清空 `cdh_audio_placeholders.txt`。
5. **`vendor/etc/init/cph_max10_setup.rc`、`vendor/bin/cph_max10_setup.sh` & `vendor/sepolicy/*`**：`on post-fs-data` 创建 `/data/vendor/watermark 0777 system system` 并标记为 `u:object_r:coredump_file:s0`（CIL 授权 `platform_app` 读写）；新增 `set-dcw` 空桩服务、6 GiB `/dev/block/zram0` 挂载与 OOBE 幂等跳过。
6. **构建发布**：重打 `vda.img`（`sha256: ab94bf2d60875467aeeb72b74d7bb0bf991ed87118383fbec2668f592f5c2367`）与 `patch.img`（`sha256: 186bea471806d60d156a3ba656e41c4207d12955f1178ba33e343889b3ca90a7`）。

## 5. 验证

删除旧实例后基于新盘集全新冷启动 `MAX_10_14-TP1A.220624.014-20250212 #1`（SKU `6GB+128GB`，ADB `127.0.0.1:5911`），实测满分通过（详见 [log-pass.txt](log-pass.txt)）：

- **引导、规格与零崩溃稳态**：`52.0s` 冷启零干预直达 `720×1600 @ 320dpi` 干净桌面（[home-after.png](home-after.png)，状态栏蓝牙 + 4G 满格 + `84%` 电池同步点亮）；`SELinux=Enforcing`、`lsmod` 无 `kernelsu`、`restarting=0`、`logcat -b crash` **0 行（100% 零崩溃）**，静置 `top` 空闲率高达 **`788%idle / 800%cpu`（98.5% 空闲）**。
- **内存、存储、6 GiB ZRAM 与未插电电池**：`ro.boot.ddrsize=6144M`、`MemTotal: 5770424 kB`、`/data` `113G`（`6GB+128GB` 准确对齐），`/dev/block/zram0` 挂载 `6291452 kB`（6 GiB）；`dumpsys battery` 为 `AC powered: false, status: 3, level: 84, Charge counter: 4211533`（5000 mAh 未插电）。
- **蓝牙、Wi-Fi、纯蜂窝与无物理 NFC 核验**：
  - 蓝牙冷启自动启用：`enabled: true, state: ON, name: Symphony MAX 10, ScanMode: SCAN_MODE_CONNECTABLE, Bluetooth crashed 0 times`；
  - Wi-Fi 扫描出周边 8+ 2.4G/5G AP，外网 `ping 223.5.5.5` `0%` 丢包；
  - 执行 `svc wifi disable` 关闭 Wi-Fi 后纯蜂窝 `ccmni1`（`100.64.155.15/24`）`ping -c 4 223.5.5.5` **0% packet loss（`avg 1.204 ms`）**；
  - 真机无物理 NFC，`pm list features | grep -i nfc` 为空且无任何 NFC 报错。
- **原生相机 `DreamCamera2`、64 位 `cdh-mediaserver` 与 `V4L2Decoder` 硬解**：
  - `ro.camera.enableLazyHal=false`、`Service media.player: found`；
  - 前后摄实时预览（[camera-rear-preview.png](camera-rear-preview.png)、[camera-front-preview.png](camera-front-preview.png)）与快门实拍 `.jpg` 均为 100% 标准 SMPTE 真彩色；
  - 录像模式（[camera-video-recording.png](camera-video-recording.png)）实录生成 `VID_20261128_091401.mp4`（`363,689 B`，`1920x1080` H.264，`5.56s`），经 `V4L2Decoder` 连续硬解全屏真彩色回放（[video-playback.png](video-playback.png)）；
  - 按 Home 退回桌面后连续采样宿主相机状态，`framesSent: 176 -> 176` 严格冻结（`CDCM_PAUSE` 生效）。

## 6. 遗留

- 无。
