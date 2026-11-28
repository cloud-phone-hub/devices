# TCL 60 SE NXTPAPER 5G / T614SP（`tcl/asterpro` / MT6835 Android 15）全栈对齐：Linux `#BOOTCONFIG` 根治 `tct_property_service` `unknown` 身份、A13 MTK 纯蜂窝 `ccmni1`、`libtctcameraalgo.so` 真彩色相机与全硬件实测（#365）

- **设备 / 机型**：TCL 60 SE NXTPAPER 5G / TCL T614SP（`tcl/asterpro`，基线 `15-TP1A.220624.014-20251217`，联发科天玑 6300 `MT6835V/ZA`，GRF `system=Android 15` + `vendor=Android 13`，`lineage-20.0` + 内核 `5.15`）
- **关联条目**：[../../rmx5112/issue-rmx5112-mt6835-grf-cellular-bt-opluscamera-audit/](../../rmx5112/issue-rmx5112-mt6835-grf-cellular-bt-opluscamera-audit/)（#358）、[../../max10/issue-max10-sp9863a-ddr6g-gralloc-mediaserver64-camera-audit/](../../max10/issue-max10-sp9863a-ddr6g-gralloc-mediaserver64-camera-audit/)（#364）

## 1. 问题

对存量盘集 `asterpro_15-TP1A.220624.014-20251217` 执行冷启动全维度真机对齐验收时，暴露出 5 类核心缺陷（见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)）：

1. **全系身份属性与指纹被锁死为 `unknown`**：运行态 `ro.product.{brand,model,device,name,publicname,ui_style}`、`ro.product.system_ext.*` 全部为 `unknown`，`ro.build.fingerprint` 退化为 `unknown/unknown/unknown:15/AP3A.240905.015.A2/5KFP:user/release-keys`，蓝牙设备名显示为 `unknown`。
2. **调试态 `kernelsu.ko` 残留、6 GiB ZRAM 未挂载、虚拟电池常插满电**：`lsmod` 含 `kernelsu`（`233472 B`）；`/proc/swaps` 为空；`dumpsys battery` 为 `AC powered: true, status: 2, level: 100, Charge counter: 4969`（误将 mAh 填给 µAh）。
3. **关闭 Wi-Fi 后纯蜂窝 `ccmni1` 100% 丢包**：`ccmni1` 虽拿到 `100.64.155.15/24`，但 `ping -c 3 223.5.5.5` 为 `3 packets transmitted, 0 received, 100% packet loss`。
4. **蓝牙开启即触发 `FetchAudioProvider` `SIGABRT` 崩溃并回落 `OFF`**：存量盘集残留 MTK 蓝牙音频假占位且未关闭 A2DP offload，导致 `Bluetooth crashed 1 time`、`state: OFF`。
5. **TCL 原生相机 `com.tcl.camera`（`TctCamera`）无法加载算法库且缺真彩色预览与硬解闭环**：普通应用 UID 下 `TctCamera` 通过 `sphal` 命名空间 `dlopen("/vendor/lib64/libtctcameraalgo.so")`，原厂闭源库强依赖 MTK 私有 ISP/APU 符号，未重定向放行时导致拍照管线异常。

## 2. 根因

1. **TCL 定制 `/system/bin/init`（`system/core/init/tct_property_service.cpp`）早于 `.prop` 装载的硬编码映射表**：
   - 反汇编 `system_a/system/bin/init`（虚拟地址 `0x3427d0..0x3428d0` 及 `0x16940c..0x16bc8c`）证实：TCL 修改了 `export_kernel_boot_props()`，在读取任何 `.prop` 文件**之前**，将 `ro.boot.{brand,ui_style,model,product,name,cu,publicname,manufacturer}` 无条件写入 `ro.product.*` 与 `ro.build.product`，且缺省回退值硬编码为字符串 `"unknown"`（而非 AOSP 原生跳过空值）。由于 `ro.*` 属性只允许首次写入生效，一旦未传入上述 `androidboot.*` 引导参数，`ro.product.*` 即被锁死为 `"unknown"`，随后 `tct_property_service.cpp` 据此拼出 `unknown/unknown/unknown:...` 指纹并写入 `ro.product.system_ext.*`。
   - 同时真机型号 `"TCL T614SP"` 与上市名 `"TCL 60 SE NXTPAPER 5G"` 含空格，不能写入禁止空白与引号的 GRUB/rEFInd 内核 `cmdline`，必须通过全系内核已开启的 `CONFIG_BOOT_CONFIG=y`（`vendor_boot v4` `bootconfig` 段 + `lineage-20.0` rEFInd `::/combined-ramdisk.img` 尾部 `#BOOTCONFIG\n` XBC trailer）传入带双引号的 `androidboot.* = "..."`，并配合 `system-build-prop-patch`（`append-missing: true`）补齐系统静态键值。
2. **Android 13 MTK RIL 网卡错绑、蓝牙音频假占位与 `cdh_redirect` 普通 App SP-HAL 门控**：
   - 存量盘集构建早于 Android 13 MTK `android.hardware.radio-service` 修复（误将 `virtio-net-pci` 绑在 `ccmni2` 而非 `ccmni1`）与真彩色 `allocator` 更新；
   - `cdh_nn_placeholders.txt` 含蓝牙音频假占位且缺 `ro.bluetooth.a2dp_offload.supported=false`；
   - `cdh_redirect.ko` 对 `uid >= 10000` 的普通 App 默认跳过 `/vendor/lib64` 目录规则，需在 `cdh_redirect` 新增 `CDH_CARRIER_TCT_CAMERA_ALGO_64`（探测 `/mnt/vendorpatch/vendor/lib64/libtctcameraalgo.so` 存在时对 64 位调用者返回 `CDH_SPHAL_TIER_B`），使 `com.tcl.camera` 顺利加载自编零非 LLNDK 依赖的 `libtctcameraalgo.so`（`android.hardware.camera@tcl`）。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`，`Swap` 为 0，电池 `AC powered: true, level: 100, Charge counter: 4969`，蓝牙 `state: OFF, name: unknown, Bluetooth crashed 1 time`，纯蜂窝 `ccmni1` `100% packet loss`。
- **修后全维度实测日志与亲眼审阅截图 / 实拍样张**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[rear-photo.jpg](rear-photo.jpg)、[camera-front-preview.png](camera-front-preview.png)、[front-photo.jpg](front-photo.jpg)、[camera-video-recording.png](camera-video-recording.png)、[video-playback.png](video-playback.png)。

## 4. 改动

严格遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改）：

1. **流水线引擎通用能力增强（含同目录单元测试）**：
   - `agent/modules/pipeline/internal/device/views.go`：新增 `BootconfigFromRecords` 读取 `vendor_boot/config.json` 的 `bootconfig` 数组。
   - `agent/modules/pipeline/internal/fsimg/{refind_boot.go,refind_boot_test.go}`：新增 `UnpackVendorBootV4Bootconfig`、`StripInitrdBootconfig` 与 `AppendInitrdBootconfig`（按 Linux `CONFIG_BOOT_CONFIG` 规范生成 4B 对齐数据 + `le32 size` + `le32 csum` + `"#BOOTCONFIG\n"` trailer）。
   - `agent/modules/pipeline/stages/06_build_vendor_boot/{plan.go,vendor.go,execute.go,modules_test.go}` & `stages/13_pack_vda/refind.go`：支持将 `vendor_boot/config.json` 的 `bootconfig` 键值写入 `vendor_boot.img`（自动纳入缓存配方并在 `cmdline` 补 `bootconfig` 标记），rEFInd 底盘同步将 `#BOOTCONFIG\n` 追加至 `::/combined-ramdisk.img`。
   - `agent/modules/pipeline/stages/09_build_vendor/{files_compat.go,sepolicy_rules_test.go}`：`system-build-prop-patch` 新增 `append-missing` 支持将原 `/system/build.prop` 未出现的键按序追加。
2. **`cdh_redirect.ko` 放行 TCL 原生相机算法桩库**：
   - `devices/modules/cdh_redirect/{include/cdh_redirect.h,hook/maps.c,core/rules.c}`：新增 `CDH_CARRIER_TCT_CAMERA_ALGO_64`（`BIT(5)`），当载体存在 `/mnt/vendorpatch/vendor/lib64/libtctcameraalgo.so` 时对 64 位进程放行 `CDH_SPHAL_TIER_B` 重定向。
3. **`tcl/asterpro` 清单与静态树对齐**（`devices/manifest/devices/tcl/asterpro.json` 及 `devices/manifest/configs/tcl/asterpro/asterpro-android13/`）：
   - `asterpro.json`：对齐 `720x1612 @ 320dpi`、SKU `4GB+128GB / 8GB+256GB`、基带 `MOLY.NR17.R1.MP5.RC.MP.V1.7.P56`，无物理 NFC 不挂 `host-hvc-nfc`。
   - `vendor_boot/config.json`：注入真机 `bootconfig`（`brand="TCL"`, `model="TCL T614SP"`, `name/product/project_name="Aster_Pro"`, `publicname="TCL 60 SE NXTPAPER 5G"`, `ui_style="TCL"`, `cu="T521D-2ALCA112"`）。
   - `module/config.json`：移除 `kernelsu`，挂载 `/system/build.prop -> /mnt/vendorpatch/vendor/etc/cdh_system_build.prop`（共 22 条 `<= 32`）。
   - `odm/config.json` & `vendor/config.json`：对齐 `MediaTek Dimensity 6300` / `MT6835V/ZA`、`Mali-G57 MC2`、`120Hz`、`debug.vendor.camera.ns=sphal`、`ro.camera.enableLazyHal=false`、`ro.bluetooth.a2dp_offload.supported=false` 及 `system-build-prop-patch`。
   - `vendor/etc/{battery_config.xml,media_config.xml,cdh_audio_placeholders.txt,cdh_nn_placeholders.txt}` & `cph_asterpro_setup.{rc,sh}`：`5200000 µAh` 未插电 84% 电池、`rank="512"`、清理蓝牙音频假占位、激活 6 GiB `zram0`、OOBE 跳过与蓝牙自动启用。
4. **发布盘集校验和**：
   - `out/devices/dist/tcl/asterpro/15-TP1A.220624.014-20251217/patch.img`：`2a0b45817b82fb84791545d03c0cc74eb480ae1297d8ff155d652c71c162d066`
   - `out/devices/dist/tcl/asterpro/15-TP1A.220624.014-20251217/vda.img`：`a1040dd38b55cffc275c25e2aafc512636e5c4d306126918c56ba54e6c3d0a88`

## 5. 验证

删除旧实例后以顶配 `8GB+256GB` 全新冷启动 `asterpro_15-TP1A.220624.014-20251217 #1`（ADB `127.0.0.1:5911`），全项指标 100% 达标（详见 [log-pass.txt](log-pass.txt)）：

- **零 `unknown` 真机身份与健康稳态**：`56.6s` 冷启直达干净桌面（[home-after.png](home-after.png)），`SELinux=Enforcing`，`lsmod` 无 `kernelsu`，`restarting=0`；`ro.product.brand=TCL`、`ro.product.model=TCL T614SP`、`ro.product.device=Aster_Pro`、`ro.product.publicname=TCL 60 SE NXTPAPER 5G`、`ro.build.fingerprint=TCL/Aster_Pro/Aster_Pro:15/AP3A.240905.015.A2/5KFP:user/release-keys`（`ZERO_UNKNOWN_VERIFIED`）；设置关于本机页（[about-phone.png](about-phone.png)）准确展示 `TCL 60 SE NXTPAPER 5G`、`MediaTek Dimensity 6300`、`8.0 GB+10.0 GB`、`256 GB`、`120Hz`、`5200 mAh`；静置 CPU 空闲率 **`744%idle / 800%cpu`（93% 空闲）**。
- **6 GiB ZRAM 与 5200 mAh 未插电电池**：`/dev/block/zram0` 挂载 `6291452 kB`（6 GiB），`MemTotal: 7760724 kB`，`/data` `235G`；`dumpsys battery` 为 `AC powered: false, status: 3, level: 84, Charge counter: 4385333`（`charge_full=5200000`）。
- **蓝牙、Wi-Fi、纯蜂窝 `ccmni1` 与无 NFC 核验**：
  - 蓝牙：`enabled: true, state: ON, name: TCL 60 SE NXTPAPER 5G, Bluetooth crashed 0 times`；
  - Wi-Fi：扫描周边 2.4G/5G AP 并连接，外网 `ping 223.5.5.5` `0%` 丢包；
  - 纯蜂窝移动数据：`svc wifi disable` 后通过 `ccmni1`（`100.64.155.15/24`）执行 `ping -c 4 223.5.5.5` **0% packet loss（`avg 0.360 ms`）**；
  - 真机无物理 NFC：`pm list features | grep -i nfc` 为空且零异常日志。
- **TCL 原生相机 `TctCamera` 真彩色预览 / 拍照 / 录像 / C2 V4L2 硬解回放 / `CDCM_PAUSE`**：
  - 后摄预览（[camera-rear-preview.png](camera-rear-preview.png)）与实拍样张（[rear-photo.jpg](rear-photo.jpg)，`250 KB`）、前摄预览（[camera-front-preview.png](camera-front-preview.png)）与实拍样张（[front-photo.jpg](front-photo.jpg)，`107 KB`）均为标准 SMPTE 真彩色；
  - 录像模式（[camera-video-recording.png](camera-video-recording.png)）经 `c2.v4l2.avc.encoder` 硬件编码产出 `240 KB` `.mp4`（138 帧），回放经 `c2.v4l2.avc.decoder`（`V4L2Decoder`）全屏真彩色硬解渲染（[video-playback.png](video-playback.png)）；
  - 退回桌面后宿主相机帧计数 `framesSent: 1511 -> 1511` 严格冻结（`CDCM_PAUSE` 生效）。

## 6. 遗留

- 无。同系 `#36 tcl/ericanppro` 与 `#37 tcl/vinca` 直接复用本条 `vendor_boot` `bootconfig` + `cdh_redirect` `CDH_CARRIER_TCT_CAMERA_ALGO_64` 方案。
