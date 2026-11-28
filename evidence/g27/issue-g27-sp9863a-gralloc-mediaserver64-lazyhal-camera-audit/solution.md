# Symphony G27（`symphony/G27` / Unisoc SC9863A Android 14 Go）全栈对齐：`SurfaceFlinger` 启动崩溃根治、`ro.camera.enableLazyHal=false` 修复 `AidlProviderInfo` 空指针、64 位 `cdh-mediaserver` 与全硬件实测（#363）

- **设备 / 机型**：Symphony G27（`symphony/G27`，基线 `14-TP1A.220624.014-20240929`，Unisoc `SC9863A` / `sp9863a`，GRF `system=Android 14 Go` + `vendor=Android 13`，`lineage-20.0` + 内核 `5.15`）
- **关联条目**：[../../g1130/issue-g1130-boot-radio-ddrsize-camera-and-prepare-align/](../../g1130/issue-g1130-boot-radio-ddrsize-camera-and-prepare-align/)（#336）、[../../g1130/issue-g1130-camera-video-switch-hang-cdh-mediaserver-64/](../../g1130/issue-g1130-camera-video-switch-hang-cdh-mediaserver-64/)（#337）、[../../a6612l/issue-a6612l-boot-gralloc-prepare-align-and-subsystems/](../../a6612l/issue-a6612l-boot-gralloc-prepare-align-and-subsystems/)（#348）、[../../p616f05/issue-p616f05-prepare-720p-nfc-dreamcamera2-and-full-audit/](../../p616f05/issue-p616f05-prepare-720p-nfc-dreamcamera2-and-full-audit/)（#352）

## 1. 问题

对存量盘集 `G27_14-TP1A.220624.014-20240929` 执行冷启动全维度真机对齐验收时，暴露以下 5 类阻塞与失真问题（见 `log-fail.txt`、`home-before.png`）：

1. **`SurfaceFlinger` 每 5 秒 `SIGABRT` 无限崩溃，系统卡死无法进入桌面**：`RenderEngine` 在加载旧版 `mapper.minigbm.so` 时失败触发 `Fatal signal 6 (SIGABRT)`，连带 `audioserver`、`netd`、`surfaceflinger`、`vendor.audio-hal`、`zygote` 全部处于 `restarting` 状态，且内核仍加载了调试态 `kernelsu.ko`。
2. **ZRAM 未挂载、虚拟电池与编解码/音频占位未对齐**：`/proc/swaps` 为空（3 GB 机型无 6 GiB `zram0` 交换空间），`battery_config.xml` 误配 `ac="1" level="100" full_uah="5000"`（应为未插电 `5000000 µAh`），`media_config.xml` 厂商假 C2 组件 `rank="1"` 抢占软硬解，且残留 `cdh_audio_placeholders.txt` 假蓝牙音频占位。
3. **展锐 GRF 媒体/基带与守护进程缺口**：32 位 `/system/bin/mediaserver` 未前置重定向至 64 位 `cdh-mediaserver`，缺 `debug.stagefright.c2inputsurface=-1`、`gsm.version.baseband=4G_MODEM_22B_W24.24.7_P0.2` 与 `gsm.version.ril-impl=sprd-ril`；`/system_ext/bin/{tool_service,sprd_networkcontrol,vendorcfgdeamon}` 狂刷 SELinux `avc: denied`。
4. **原生相机 `DreamCamera2` 打开即报「相机发生错误：无法连接到相机」且 `cameraserver` `SIGSEGV`**：修复桌面启动后，打开 `com.android.camera2` 等待 5 秒即触发 `/system/bin/cameraserver` 在 `android::AidlProviderInfo::startProviderInterface()+648` 空指针崩溃（`SEGV_MAPERR` at `0x0`）。
5. **开机 `com.android.settings` 广播接收器崩溃**：`SimCompleteBootReceiver.onReceive` 在开机收到 SIM 就绪广播时抛出 `RuntimeException: failed to set system property`。

## 2. 根因

1. **旧盘集 HAL 符号与 `lineage-20.0` EFI 引导未刷新**：存量盘集早于 Android 13 全量 HAL 重编（新版 `mapper.minigbm.so` 与真彩色 `allocator`），且 `lineage-20.0` 由 `13_pack_vda` 将 `boot.img` + `vendor_boot.img` 合成写入 EFI 分区的 `::/kernel` 与 `::/combined-ramdisk.img`，必须重跑 `pack_super` + `pack_vda` 才能更新 first-stage 模块（移除 `kernelsu`、生效新 `cdh_redirect.rules`）。同时注意清理构建树后重打 `patch.img` 必须包含 `build_boot` + `build_vendor_boot`，否则 `09_build_vendor` 缺少 `fstab.sp9863a`。
2. **`ro.camera.enableLazyHal=true` 触发早期 Android 14 `AidlProviderInfo::startProviderInterface()` 服务名缺前缀 Bug（`cameraserver` 崩溃根因）**：
   - `G27` 为 3 GB Android Go 固件，原厂 `/system/build.prop` 默认设置 `ro.camera.enableLazyHal=true`，导致 `initializeAidlProvider()` 不将 `ICameraProvider` 强引用存入 `mSavedInterface`（`[this + 0x1c0] == nullptr`）；
   - 反汇编 `G27` 的 `/system/lib64/libcameraservice.so`（`0x16eba4..0x16ee00`）证实：当 `mSavedInterface == nullptr` 且 `mActiveInterface.lock()` 为空时，`0x16ec14` 与 `0x16ed18` 直接读取 `[this + 0x8]`（即无接口描述符前缀的 `mProviderName = "internal/0"`，漏拼 `"android.hardware.camera.provider.ICameraProvider/"`）传给 `AServiceManager_checkService` / `AServiceManager_getService`；
   - `servicemanager` 查找 `"internal/0"` 命中 `tcontext=u:object_r:default_android_service:s0` 被 SELinux 连续拒绝 5 次后返回 `nullptr`，`0x16edf8`（`ldr x23, [x22]`）解引用空指针直接崩溃；
   - `init` 在 `property_load_boot_defaults` 阶段按 `system -> system_ext -> product -> vendor -> odm` 顺序加载并允许后层 `Overriding previous property 'ro.*'`，在 `vendor/config.json` 注入 `"ro.camera.enableLazyHal": "false"` 即可使 `cameraserver` 常驻持有 `mSavedInterface`，彻底绕开该缺陷。
3. **缺少原厂 `set-dcw` oneshot 服务定义**：`qemu.log` 实测记录 `init: Control message: Could not find 'set-dcw' for ctl.start from pid: 5060 (com.android.settings)`，原厂展锐 Go 版 `init.s9863a1h10_go.rc` 定义了 oneshot 服务 `set-dcw`，补齐空桩 oneshot 服务即可消除异常。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`，`/proc/swaps` 为空，`surfaceflinger` / `zygote` / `audioserver` / `netd` 集体 `restarting`，`RenderEngine` 每 5s `SIGABRT`；
  - 未覆盖 `ro.camera.enableLazyHal` 时 `dmesg` 报 `SELinux: avc: denied { find } for name=internal/0 scontext=u:r:cameraserver:s0 tcontext=u:object_r:default_android_service:s0`，`cameraserver` `SIGSEGV` 于 `AidlProviderInfo::startProviderInterface()+648`。
- **修后全维度实测日志与审阅截图/样张**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[camera-front-preview.png](camera-front-preview.png)、[camera-video-recording.png](camera-video-recording.png)、[video-playback.png](video-playback.png)、[IMG_20261128_090821.jpg](IMG_20261128_090821.jpg)、[IMG_20261128_090828.jpg](IMG_20261128_090828.jpg)。

## 4. 改动

遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改），全部定制收敛于 `devices/manifest/configs/symphony/G27/G27-android13/`：

1. **`module/config.json`**：移除 `"kernelsu"`；将 `file /system/bin/mediaserver -> /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` 置于 `dir /vendor/bin` 之前；追加重定向屏蔽 `/system_ext/bin/{tool_service,sprd_networkcontrol,vendorcfgdeamon}`（共 21 条 `<= 32`）。
2. **`vendor/config.json`**：`build-prop-sets` 新增 `"ro.camera.enableLazyHal": "false"`、`"debug.stagefright.c2inputsurface": "-1"`、`"gsm.version.baseband": "4G_MODEM_22B_W24.24.7_P0.2"`、`"gsm.version.ril-impl": "sprd-ril"`，并登记 `"bin/cph_g27_setup.sh": "u:object_r:vendor_file:s0"`。
3. **`vendor/etc/{battery_config.xml,media_config.xml,cdh_audio_placeholders.txt}`**：电池修正为 `5000000 µAh`、`level="84"`、`ac="0"` 未插电自然放电；`media_config.xml` 厂商组件全部降权为 `rank="512"`；清空 `cdh_audio_placeholders.txt`。
4. **`vendor/etc/init/cph_g27_setup.rc` & `vendor/bin/cph_g27_setup.sh`**：新增 `service set-dcw /system/bin/true` 空桩服务，开机 `post-fs-data` 挂载 6 GiB `/dev/block/zram0`，并在 `ce_available=true` 时幂等完成 OOBE 跳过与 `com.android.aftersaleservice` 禁用。
5. **构建发布**：重打 `vda.img`（`sha256: 1bb4b95da7f54bf238a1708f74dcd861584802913ecac995205b5f0a2f8c5d7b`）与 `patch.img`（`sha256: 4036eb0b1cb0af21905eea62907b047f3bdeff1fc794176f0354f9bfbef34352`）。

## 5. 验证

删除旧实例后基于新盘集全新冷启动 `G27_14-TP1A.220624.014-20240929 #1`（SKU `3GB+32GB`，ADB `127.0.0.1:5911`），实测全项达标（详见 [log-pass.txt](log-pass.txt)）：

- **引导、规格与系统健康**：`52.4s` 冷启直达 `720×1612 @ 280dpi` 干净桌面（[home-after.png](home-after.png)），关于手机准确显示 `Symphony G27` 与 `中国联通` SIM 状态（[about-phone.png](about-phone.png)）；`SELinux=Enforcing`、`lsmod` 无 `kernelsu`、`restarting=0`、`SimCompleteBootReceiver` 崩溃为 `0`，静置 `top` 空闲率 **`746%idle / 800%cpu`**。
- **内存、6 GiB ZRAM 与未插电电池**：`MemTotal: 2889724 kB`，`/dev/block/zram0` 挂载 `6291452 kB`（6 GiB）；`dumpsys battery` 显示 `AC powered: false, status: 3, level: 84, Charge counter: 4213600`（5000 mAh 未插电）。
- **蓝牙、Wi-Fi、纯蜂窝与无物理 NFC 核验**：
  - 蓝牙开启后稳定保持 `enabled: true, state: ON, name: Symphony G27, Bluetooth crashed 0 times`；
  - Wi-Fi 扫描出周边 8+ 2.4G/5G AP，外网 `ping 223.5.5.5` `0%` 丢包（`avg 0.280 ms`）；
  - 执行 `svc wifi disable` 关闭 Wi-Fi 后纯蜂窝 `ccmni1`（`100.64.155.15/24`）`ping -c 4 223.5.5.5` **0% packet loss（`avg 0.242 ms`）**；
  - 真机无物理 NFC，`pm list features | grep -i nfc` 为空且无任何 NFC 报错。
- **原生相机 `DreamCamera2`、64 位 `cdh-mediaserver` 与 `V4L2Decoder` 硬解**：
  - `ro.camera.enableLazyHal=false`、`Service media.player: found`；
  - 后摄实时预览（[camera-rear-preview.png](camera-rear-preview.png)）与前摄实时预览（[camera-front-preview.png](camera-front-preview.png)）均为 100% 标准 SMPTE 真彩色，快门实拍落盘 [IMG_20261128_090821.jpg](IMG_20261128_090821.jpg)（`12,656 B`）与 [IMG_20261128_090828.jpg](IMG_20261128_090828.jpg)（`8,602 B`）；
  - 录像模式（[camera-video-recording.png](camera-video-recording.png)）实录生成 `VID_20261128_090845.mp4`（`226,457 B`，`1920x1080` H.264 @ `30fps`），通过 `GalleryGo` 回放时 `V4L2Decoder` 连续硬解输出 `1920x1080 YV12` 真彩色画面（[video-playback.png](video-playback.png)）；
  - 按 Home 退回桌面后连续采样宿主相机状态，`framesSent: 257 -> 257` 严格冻结（`CDCM_PAUSE` 生效）。

## 6. 遗留

- 同 `#304` / `#348` / `#352` 展锐入门机型既定口径：官方 `super.img` 预装的 `com.android.chrome` 仅含 32 位 `libmonochrome.so`，在纯 64 位 ARM64 云机后台自启探针时报 `UnsatisfiedLinkError`，遵守 `AGENTS.md §8` 不改动官方 `super.img`，不影响系统桌面与其他功能。
