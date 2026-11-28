# TECNO Camon 40 4G（`tecno/TECNO-CM5` / MT6789 HiOS 16）全栈对齐：12 GiB 内存倒挂根治、虚拟 NFC 补齐、LE Audio 蓝牙收口、纯蜂窝 `ccmni1` 与传音原生相机真彩色闭环（#368）

- **设备 / 机型**：TECNO Camon 40 4G / `TECNO CM5`（`tecno/TECNO-CM5`，基线 `16-BP2A.250605.031.A3-20260324`，联发科 Helio G100 Ultimate `MT6789V/ZA`，HiOS 16.2.0 / Android 16，`lineage-23.2` + 内核 `6.12`）
- **关联条目**：[../../x6876/issue-x6876-subsystems-audit-and-jank-fix/](../../x6876/issue-x6876-subsystems-audit-and-jank-fix/)（#345）、[../../x6876/issue-x6876-v4l2-hwdec-zram-bootprof-and-jank-fix/](../../x6876/issue-x6876-v4l2-hwdec-zram-bootprof-and-jank-fix/)（#346）

## 1. 问题

对存量盘集 `TECNO-CM5_16-BP2A.250605.031.A3-20260324`（`12GB+256GB`）执行冷启动全维度真机对齐验收时，暴露出 5 类核心缺陷（见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)）：

1. **上市机型名错写、12 GiB 物理内存倒挂、残留 `kernelsu.ko`、缺 6 GiB ZRAM 与真实未插电电池**：
   - `TECNO-CM5.json` 与 `vendor/config.json` 将型号名误写为 `"TECNO Camon 30"`，运行态 `ro.vendor.cdh.device.market_name` 为空；
   - 以 `12GB+256GB` 启动时，`/proc/meminfo` 显示 `MemTotal: 7760724 kB < MemAvailable: 9756084 kB`（内存严重倒挂）；
   - `lsmod` 含调试态 `kernelsu`（`204800 B`）；`/proc/swaps` 为空；`dumpsys battery` 为 `AC powered: true, status: 2, level: 100, Charge counter: 4946`（5000 mAh 误填 µAh）。
2. **真机具备物理 NFC，但 NFC 服务完全缺失**：运行态 `dumpsys nfc` 返回 `Can't find service: nfc`。
3. **蓝牙开启后回落 `state: OFF`**：调用 `svc bluetooth enable` 后因 Android 16 LE Audio 策略与 OOBE 初始化重置，蓝牙退回 `enabled: false, state: OFF`。
4. **原厂 `media_config.xml` 将空壳 `c2.mtk.*` 组件设为 `rank="1"`**，压过 `c2.v4l2.*`（`rank="8"`）导致硬编硬解被抢占。
5. **传音相机 `ITZService` 权限与 `/tranfs` SELinux 标签缺口**。

## 2. 根因

1. **存量盘集携带旧版 `6.12` 内核模块与未对齐机型清单**：旧版 `cdh_device_info.ko` 对未声明 `meminfo` 的机型固定上报 8 GiB `MemTotal`，叠加 12 GiB Guest 真实空闲页导致 `MemAvailable > MemTotal`；更新至最新 `6.12` 内核模块（含动态物理内存计算与 `/proc/ged` 桥接节点）即可消除内存倒挂与渲染热路径刷屏。
2. **缺 `host-hvc-nfc` 通道及独立 `odm_a.img:/etc/vconfig/NFC/` 回填**：存量构建早于 `09_build_vendor` 对传音 `vconfig/NFC` 目录的回填增强，且 `TECNO-CM5.json` 未声明 `"host-hvc-nfc": "hvc11"`。
3. **传音 HiOS 16 `/product` 默认启用 10 项 LE Audio profile 且首次开机重置蓝牙/数据开关**：需在 `vendor/config.json` 注入 10 项 `bluetooth.profile.*.enabled="false"` 与 `ro.bluetooth.a2dp_offload.supported="false"`，并在 `cph_tecnocm5_setup.{rc,sh}` 中完成 OOBE 跳过、6 GiB `lz4` ZRAM 激活及 `boot_completed` 后的蓝牙/移动数据稳态启用。

## 3. 证据

- **修前失败现场**：见 [log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)
  - `lsmod` 含 `kernelsu`，`MemTotal: 7760724 kB < MemAvailable: 9756084 kB`，`Swap` 为空，`Can't find service: nfc`，蓝牙 `state: OFF`，电池 `AC powered: true, level: 100, Charge counter: 4946`。
- **修后全维度实测日志与亲眼审阅截图**：见 [log-pass.txt](log-pass.txt)、[home-after.png](home-after.png)、[about-phone.png](about-phone.png)、[camera-rear-preview.png](camera-rear-preview.png)、[camera-front-preview.png](camera-front-preview.png)、[camera-video-recording.png](camera-video-recording.png)、[gallery-photo-view.png](gallery-photo-view.png)、[video-playback.png](video-playback.png)。

## 4. 改动

严格遵循 `AGENTS.md §8`（官方 `super.img` 原样直通零修改）：

1. **设备清单与模块配置对齐**（`devices/manifest/devices/tecno/TECNO-CM5.json` & `TECNO-CM5-android16/module/config.json`）：
   - 修正 `"model": "TECNO Camon 40 4G"`，`hostHvc` 补齐 `"host-hvc-nfc": "hvc11"` 与 `"host-hvc-camera": "hvc12"`；
   - `module/config.json` 移除 `"kernelsu"`。
2. **Vendor 属性、SELinux、电池、编解码与开机服务收口**（`devices/manifest/configs/tecno/TECNO-CM5/TECNO-CM5-android16/vendor/`）：
   - `config.json`：修正 `ro.vendor.cdh.device.market_name="TECNO Camon 40 4G"`，新增 10 项 `bluetooth.profile.*.enabled="false"`、`ro.bluetooth.a2dp_offload.supported="false"`、`ro.camera.enableLazyHal="false"`、`persist.vendor.{vilte,viwifi}_support="0"`、`ro.vendor.magt.mtk_magt_support="0"`，登记 `bin/cph_tecnocm5_setup.sh`；
   - `etc/battery_config.xml`：对齐真机 **5200 mAh**（`full_uah="5200000"`, `ac="0"`, `level="84"`, `charging_state="NORMAL"`）；
   - `etc/media_config.xml`：将原厂空壳 `c2.mtk.*` / `c2.dolby.*` 全部降级为 `rank="512"`；
   - `sepolicy/vendor_sepolicy_rules.cil`：合入传音 `tran_tzservice_binder_service`、`tranfs_file`、`mtk_hal_nvramagent_service` 授权与高频探测 `dontaudit`；
   - 新增 `bin/cph_tecnocm5_setup.sh` 与 `etc/init/cph_tecnocm5_setup.rc`（6 GiB `lz4` ZRAM + OOBE 跳过 + 蓝牙/移动数据稳态启用）。
3. **发布盘集校验和**：
   - `out/devices/dist/tecno/TECNO-CM5/16-BP2A.250605.031.A3-20260324/patch.img`：`5db662d1da7378825c499bf31c0924e3b697db9bf70df1214c8aae1e67e69d1f`
   - `out/devices/dist/tecno/TECNO-CM5/16-BP2A.250605.031.A3-20260324/vda.img`：`35c72672d51336fda955136e69bfff41eecd54802880598552cab395e8e44124`

## 5. 验证

以顶配 `12GB+256GB` 冷启动 `TECNO-CM5_16-BP2A.250605.031.A3-20260324 #1`（ADB `127.0.0.1:5911`），全项指标 100% 达标（详见 [log-pass.txt](log-pass.txt)）：

- **真机身份、12 GiB 内存零倒挂与稳态健康**：进入 `QuickstepLauncher` 桌面（[home-after.png](home-after.png)），`SELinux=Enforcing`，无 `kernelsu`，`restarting=0`，`/proc/ged` 就绪；关于手机 `My Phone` 页（[about-phone.png](about-phone.png)）准确展示 `HiOS 16.2.0`、`TECNO Camon 40 4G`、`TECNO CM5`、`Helio G100 Ultimate`、`12.00 GB`、`256 GB`、`5200mAh`、`1080x2436`；`MemTotal: 11649276 kB > MemAvailable: 8779864 kB` 零倒挂；`/dev/block/zram0` 挂载 `6291452 kB`（6 GiB）；静置 CPU 空闲率 **`755%idle / 800%cpu`（94.4% 空闲）**。
- **5200 mAh 未插电电池、蓝牙、NFC、Wi-Fi 与纯蜂窝 `ccmni1`**：
  - 电池：`AC powered: false, status: 3, level: 84, Charge counter: 4379960`（`charge_full=5200000`）；
  - 蓝牙：`enabled: true, state: ON, name: TECNO Camon 40 4G, Bluetooth crashed 0 times`（持续在线 `09m25s+`）；
  - NFC：`mState=on`，`pm list features` 含 `android.hardware.nfc/.any/.hce`，`/api/nfc/tap` 返回 `ok: true, initialized: true, discovering: true, cardPresent: true, cardUid: "04112233445566", rxCommands: 51, txResponses: 78`；
  - Wi-Fi 与纯蜂窝：扫描周边 2.4G/5G AP 且外网 `0%` 丢包；`svc wifi disable` 后纯蜂窝 `ccmni1`（`100.64.155.15/24` + IPv6，`ccmni0` IMS 就位）`ping -c 4 223.5.5.5` **0% packet loss（`avg 0.326 ms`）**。
- **传音原生相机 `com.transsion.camera` 真彩色预览 / 拍照 / 录像 / C2 V4L2 硬解回放 / `CDCM_PAUSE`**：
  - 后摄预览（[camera-rear-preview.png](camera-rear-preview.png)）、前摄预览（[camera-front-preview.png](camera-front-preview.png)）与 `AI Gallery` 内展示的前后摄实拍照片及视频缩略图（[gallery-photo-view.png](gallery-photo-view.png)）均为锐利 SMPTE 真彩色；
  - 录像模式（[camera-video-recording.png](camera-video-recording.png)）经 `c2.v4l2.avc.encoder`（`V4L2Encoder` MMAP）产出 `481 KB` `VID_20261128_140251.mp4`，`AI Gallery` 内置播放器经 `c2.v4l2.avc.decoder`（`V4L2Decoder` 25 buffers）全屏真彩色硬解回放（[video-playback.png](video-playback.png)）；
  - 退回桌面后宿主相机帧计数 `framesSent: 599 -> 599` 严格冻结（`CDCM_PAUSE` 生效）。

## 6. 遗留

- 无。
