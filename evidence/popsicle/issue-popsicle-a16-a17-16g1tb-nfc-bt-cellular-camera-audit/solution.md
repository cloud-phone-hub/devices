# #372：Xiaomi 17 Pro Max（`xiaomi/popsicle`）A16 HyperOS 3 / A17 HyperOS 4 双版本真机规格对齐、全硬件补齐与徕卡原生相机闭环验收

- **设备 / 机型**：`xiaomi/popsicle`（Xiaomi 17 Pro Max / 骁龙 8 Elite Gen 5 `SM8850` / `canoe`）
- **基线版本**：
  - `#43`：`popsicle_16-OS3.0.319.0.WPBCNXM`（Android 16 / SDK 36 / HyperOS 3，lineage-23.2 + kernel 6.12.81）
  - `#44`：`popsicle_17-OS4.0.5.0.XPBCN`（Android 17 / SDK 37 / HyperOS 4，GRF `vendor=16, system=17`，lineage-23.2 + kernel 6.12.81）
- **共享配置**：`devices/manifest/configs/xiaomi/popsicle/popsicle-android16/`（`configId: 5`）
- **关联条目**：[../issue-cust-from-userdata/solution.md](../issue-cust-from-userdata/solution.md)（`#139`）、[../issue-hyperos4-impeller-opengles-hwaccel/solution.md](../issue-hyperos4-impeller-opengles-hwaccel/solution.md)（`#169`）、[../issue-powerkeeper-thermal-crash-and-blur-jank/solution.md](../issue-powerkeeper-thermal-crash-and-blur-jank/solution.md)（`#249`）、[../../pd2454/issue-pd2454-sm8750-16g1tb-preload-nfc-bt-cellular-camera-audit/solution.md](../../pd2454/issue-pd2454-sm8750-16g1tb-preload-nfc-bt-cellular-camera-audit/solution.md)（`#371`）

---

## 1. 问题

对存量交付盘集 `popsicle_16-OS3.0.319.0.WPBCNXM`（A16 HyperOS 3）与 `popsicle_17-OS4.0.5.0.XPBCN`（A17 HyperOS 4）执行 `16GB+1TB` 冷启动全维度审计时，暴露出以下 7 类真机对齐与硬件/相机缺陷（详见 `log-fail.txt`、`home-a16-before.png`、`home-a17-before.png`）：

1. **规格与通道定义不完整**：
   - `devices/manifest/devices/xiaomi/popsicle.json` 与 `dist/*/device.json` 仍包含真机不存在的 `256GB` / `12GB+256GB` SKU（真机起步为 `12GB+512GB`）；
   - `extra.hostHvc` 缺失 `host-hvc-camera: hvc12` 与 `host-hvc-nfc: hvc11`，导致宿主摄像头/NFC 通道未挂载，`android.hardware.camera-service` 静置空转。
2. **A16 开机卡死 OOBE 空壁纸**：冷启后停在 `com.android.provision/.activities.DefaultActivity`，桌面图标未拉起（`home-a16-before.png`）。
3. **双版本内存统计严重倒挂**：QEMU 分配 `16 GiB` 内存，但旧版 `patch.img` 中 `MemTotal=7760724 kB < MemAvailable=12140916 kB`（A16）/ `11961568 kB`（A17），且 `zram0` 大小（`8388604 kB`）与 `SwapTotal`（`6291452 kB`）错位。
4. **虚拟电池参数错误**：`vendor/etc/battery_config.xml` 误写 `full_uah="7500"`（少了 3 个零，`Charge counter: 7474 µAh`），且默认 `ac="1", wireless="1", level="100"`（长期插电满电）。
5. **蓝牙、NFC 与网络异常**：
   - `vendor/etc/cdh_audio_placeholders.txt` 残留假占位 `android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default`，且未关闭 A16/A17 LE Audio 与 A2DP Offload；修前 A16 蓝牙处于 `BLE_ON` 未开、A17 蓝牙不可用且 NFC 报 `Can't find service: nfc`；
   - 修前 A16 `ccmni0/1` 均 `DOWN`，A17 `wlan0 DOWN` 且 `ccmni1` 外网 `ping 223.5.5.5` **100% 丢包**，`crash_lines=49`。
6. **Codec2 优先级倒挂**：`vendor/etc/media_config.xml` 中全部 11 个 QTI 占位组件 `rank="1"`，压过真实硬件加速组件 `c2.v4l2.*`。
7. **小米徕卡原生相机拍照超时删图、录像 0 字节**：
   - 接入真彩色 `allocator` 与 `hvc12` 后，原生相机前后摄真彩色预览正常，但点击快门拍照 40 秒后报 `MCAM_MiCamera2MIVIStill onCaptureFailed` 删除照片；
   - 点击录像后生成 0 字节 `.pending-*-VID_*.mp4`，日志报 `MCAM_CED_MAudioRecorder: UnsupportedOperationException: Cannot create AudioRecord`。

---

## 2. 根因

1. **内存倒挂与 A17 蜂窝/NFC 失灵**：存量 `patch.img` 构建于 2026-11-23/25，尚未包含最新 `6.12` 内核 `cdh_device_info.ko`（修复 `meminfo` 倒挂）、最新真彩色 `android.hardware.graphics.allocator` 以及最新版 `android16` HAL（`radio@qti` / `nfc` / `bluetooth` / `camera`）。
2. **原生相机拍照 MIVI 离线回调阻塞**：厂商默认属性 `vendor.camera.support.mivi=true` 引导 `MiuiCamera` 走小米离线算法引擎（MIVI）异步回填全尺寸照片；云机无原厂高通 ISP/MIVI 算法守护进程，导致 `MCAM_MiCamera2MIVIStill` 等待超时并触发 `onCaptureFailed` 删图。将其置为 `false` 后，相机走本地直出保存链路，立即落盘真彩色 JPEG。
3. **原生相机录像 Direct AAC 录音轨被拒**：厂商默认属性 `vendor.audio.compress_capture.aac=true` 与 `qcom.hw.aac.encoder=true` 让 `MCAM_CED_BaseMediaCodecRecorder` 判定 `supportDirectAAC=true`，向 `AudioFlinger` 请求非 PCM 格式（`format=0x4000002`, `ENCODING_AAC_LC`, `DIRECT`）录音轨，而云机 `audio_config.xml` 仅提供标准线性 PCM 输入，触发 `getInputForAttr return error -38` 致录像中止。关闭上述属性后，`supportDirectAAC=false`，录音自动切换标准 PCM 16-bit（`48000 Hz`）+ AAC 编码，1080p 录像完整封装视频与音频双轨。
4. **蓝牙与 OOBE**：`cdh_audio_placeholders.txt` 残留假蓝牙音频工厂干扰蓝牙协议栈；A16 缺少开机初始化跳过 `com.android.provision` 与自动校准 6 GiB `zram0`。
5. **`/cust` 分区保护约束**：既有 `vda.img` 包含从 45 GiB `userdata.img` 剖出的 2.53 GiB `/cust` EROFS 分区（`#139`），增量重打时跳过 `pack_vda`，用 `update_dist_vda.py` 原位刷新 `boot_a/b`、`vendor_boot_a/b` 与 `patch.img` 并同步 `device.json`，可 100% 保留既有 `/cust` 与 `super` 原厂分区。

---

## 3. 证据

本目录归档全部修前与修后证据（所有截图与实拍样张均经 `read_file` 人工审阅）：

- **日志**：
  - `log-fail.txt`：A16 与 A17 修前基线采集日志（记录 OOBE 阻塞、内存倒挂 `7760724 < 12140916`、电池 `7474 µAh`、A17 `Can't find service: nfc`、蜂窝 `100%` 丢包、`crash_lines=49`）。
  - `log-pass.txt`：A16 与 A17 最终干净交付盘集全量验收日志（含 `sha256`、`SELinux`、`kernelsu=0`、`/cust`、内存/ZRAM、7500 mAh 电池、蓝牙、NFC `tap`/`remove`、Wi-Fi 与纯蜂窝双 PDN `ping`、Codec2 V4L2、`CDCM_PAUSE`、`ffprobe` 与静置 `top`）。
- **修前截图**：`home-a16-before.png`（卡 OOBE 空壁纸 + 插电 100%）、`home-a17-before.png`（无 Wi-Fi + 插电 100%）。
- **A16（HyperOS 3）修后截图**：
  - `home-a16-clean.png`（零干预直达 HyperOS 3 纯净桌面，未插电 84%）、`about-a16-pass.png`（`Xiaomi HyperOS 3.0.319.0` / `Xiaomi 17 Pro Max` / `第五代骁龙®8至尊版移动平台` / `16.0+6.0 GB` / `7500mAh(typ)` / `261.1GB/1TB`）、`camera-a16-rear-pass.png`（徕卡原生相机 `LEICA VIBR` 真彩色预览 + 左下角实拍彩条缩略图）。
- **A17（HyperOS 4）修后截图与实拍样张**：
  - `home-a17-pass.png`（HyperOS 4 桌面 + 毛玻璃小部件，未插电 84%）、`about-a17-pass.png`（`Xiaomi HyperOS 4.0.5.0` / `Xiaomi 17 Pro Max` / `第五代骁龙®8至尊版移动平台` / `16.0+6.0 GB` / `7500mAh(typ)` / `260.6GB/1TB`）；
  - `camera-a17-rear-clean.png`（后摄真彩色预览）、`camera-a17-front-preview.png`（前摄真彩色预览）、`camera-a17-video-ui.png`（`1080 30` 录像真彩色取景）；
  - 实拍原件：`IMG_20261128_220713.jpg`（后摄真彩色 JPEG，57,947 B）、`IMG_20261128_220728.jpg`（前摄真彩色 JPEG，35,566 B）、`VID_20261128_221041.mp4`（`1920x1080 HEVC + AAC` 6.06s 录像，179,882 B）及抽取实帧 `a17-video-frame.png`。

---

## 4. 改动

全部改动严格遵守 `AGENTS.md §8`（零修改官方 `super.img` / `system.img` / `product.img`），一次落盘共享配置，双版本共用：

1. **`devices/manifest/devices/xiaomi/popsicle.json`**：
   - `storage` 修正为 `[512000, 1024000]`，`extra.skuCombinations` 修正为 `["12GB+512GB", "16GB+512GB", "16GB+1TB"]`（移除不存在的 `256GB`）；
   - `extra.hostHvc` 补齐 `"host-hvc-camera": "hvc12"`、`"host-hvc-nfc": "hvc11"`。
2. **`devices/manifest/configs/xiaomi/popsicle/popsicle-android16/vendor/config.json`**：
   - `build-prop-sets` 新增 15 项：关闭 10 项 A16/A17 LE Audio 配置（`bluetooth.profile.{bap.broadcast.assist,bap.broadcast.source,bap.unicast.client,bas.client,ccp.server,csip.set_coordinator,hap.client,mcp.server,tbs.client,vcp.controller}.enabled=false`）、`"ro.bluetooth.a2dp_offload.supported": "false"`、`"ro.camera.enableLazyHal": "false"`、`"vendor.camera.support.mivi": "false"`、`"vendor.audio.compress_capture.aac": "false"`、`"qcom.hw.aac.encoder": "false"`；
   - `selinux-labels` 追加 `"bin/cph_popsicle_setup.sh": "u:object_r:vendor_file:s0"`。
3. **`devices/manifest/configs/xiaomi/popsicle/popsicle-android16/vendor/etc/cdh_audio_placeholders.txt`**：清空残留假蓝牙音频占位。
4. **`devices/manifest/configs/xiaomi/popsicle/popsicle-android16/vendor/etc/battery_config.xml`**：修正为真机 7500 mAh 未插电 84% 稳态（`full_uah="7500000"`, `counter_min="6280000"`, `counter_max="6320000"`, `ac="0"`, `wireless="0"`, `level="84"`, `capacity_level="NORMAL"`, `charging_state="NORMAL"`）。
5. **`devices/manifest/configs/xiaomi/popsicle/popsicle-android16/vendor/etc/media_config.xml`**：全部 11 个 QTI Codec2 占位组件由 `rank="1"` 调整为 `rank="512"`，确保 `c2.v4l2.*` 硬件编解码优先。
6. **新增 `vendor/bin/cph_popsicle_setup.sh` 与 `vendor/etc/init/cph_popsicle_setup.rc`**：`post-fs-data` 校准 6 GiB `lz4` `zram0`（`6442450944`），`sys.user.0.ce_available=true` / `sys.boot_completed=1` 自动跳过 HyperOS OOBE、拉起 `com.miui.home` 并启用 Wi-Fi、蜂窝数据、NFC 与蓝牙（延迟 12 秒二次确认）。
7. **辅助同步工具 `out/agent/tmp/update_dist_vda.py`**：扩展同步 `memory-mb`、`storage-mb` 与 `sku-combinations` 至 `dist/*/device.json`，原位刷新 `boot_a/b`、`vendor_boot_a/b` 与 `patch.img` 同时保护既有 `/cust` GPT 分区。

---

## 5. 验证

### 5.1 最终干净交付盘集校验和（严禁含 `kernelsu`）

| 镜像版本 | 文件 | 大小 | SHA256 |
| :--- | :--- | :--- | :--- |
| `#43` `16-OS3.0.319.0.WPBCNXM` | `vda.img` | 15.69 GiB（含 2.53 GiB `cust`） | `eda47ecb273f373512472c6b23d8a634a4b5bbca7ed9438450c08bc420adf7f6` |
| `#43` `16-OS3.0.319.0.WPBCNXM` | `patch.img` | 448.0 MiB | `d76c877f6501164482c85bb2666d2a98c00d23ac46a09242a59ea196f8267bea` |
| `#44` `17-OS4.0.5.0.XPBCN` | `vda.img` | 15.67 GiB（含 2.51 GiB `cust`） | `65a7b37031d7d540ec99f0e34d942318ab6c493dafe38c42a5183ffc1589acf7` |
| `#44` `17-OS4.0.5.0.XPBCN` | `patch.img` | 448.0 MiB | `2cd69f4d94e317d9efa78d1c447ee2ba15568fe830974b376ac8fd3ae52f0af1` |

### 5.2 双版本全维度实测对照

| 验收维度 | `#43` A16 HyperOS 3 (`OS3.0.319.0`) | `#44` A17 HyperOS 4 (`OS4.0.5.0`) |
| :--- | :--- | :--- |
| SELinux / 内核 / 服务 | `Enforcing`、`kernelsu=0`、`restarting=0` | `Enforcing`、`kernelsu=0`、`restarting=0` |
| `/cust` 预装分区 | `/dev/block/vda12 on /cust (erofs)`，**34 APK** 完好 | `/dev/block/vda12 on /cust (erofs)`，**33 APK** 完好 |
| 桌面与真机规格 | 零干预直达 HyperOS 3 桌面；`16.0+6.0 GB` / `7500mAh` / `1TB` | 零干预直达 HyperOS 4 桌面；`16.0+6.0 GB` / `7500mAh` / `1TB` |
| 内存与 ZRAM | `MemTotal=15582400 > MemAvailable=11255472 kB`；`zram0=6291452 kB` | `MemTotal=15582404 > MemAvailable=11854500 kB`；`zram0=6291452 kB` |
| 虚拟电池 | 未插电 `84%`、`Charge counter=6288667 µAh`、`status=3` | 未插电 `84%`、`Charge counter=6306600 µAh`、`status=3` |
| 蓝牙 | `Xiaomi 17 Pro Max`、`state: ON`（`Bluetooth crashed 0 times`） | 零干预自启 `State: ON`、`Name: Xiaomi 17 Pro Max`（`Bluetooth crashed 0 times`） |
| NFC | `mState=on`，`/api/nfc/tap` & `remove` `ok: true`（`rx=59, tx=86`） | `mState=on`，`/api/nfc/tap` & `remove` `ok: true`（`rx=130, tx=181`） |
| Wi-Fi 与纯蜂窝双 PDN | Wi-Fi `0% loss (avg 1.684 ms)`；关 Wi-Fi 纯蜂窝 `ccmni0+1` **`0% loss (avg 1.425 ms)`** | Wi-Fi 扫描 9+ AP 正常；纯蜂窝 `ccmni0+1` **`0% loss (avg 0.473 ms)`** |
| 小米徕卡原生相机 | 前后摄真彩色预览 + 快门真彩色 JPEG + `CDCM_PAUSE` 冻结（`355 -> 355`） | 前后摄真彩色预览 + 后摄 57.9 KB / 前摄 35.6 KB JPEG + `1920x1080 HEVC+AAC` 6.06s 录像（179.9 KB）+ `CDCM_PAUSE` 冻结（`808 -> 808`） |
| Codec2 V4L2 | `c2.v4l2.{avc,hevc}.decoder` & `avc.encoder` 在位；实测 `c2.v4l2.hevc.decoder` 152 帧硬解 | `c2.v4l2.{avc,hevc}.decoder` & `avc.encoder` 在位；实测 `c2.v4l2.hevc.decoder` 150 帧硬解 |
| 静置 CPU | `706% idle / 800%`（88.3% 空闲），热测稳态 `736% idle / 800%`（92.0%） | `653% idle / 800%`（81.6% 空闲），系统零崩溃循环 |

---

## 6. 遗留

1. **A16 首次冷启蓝牙激活时序**：A16 首次开机在 `sys.boot_completed=1` 后 12s 阶段若仍处 OOBE 切换瞬间，蓝牙可能停在 `OFF`/`BLE_TURNING_OFF`，稍后由用户或 `cmd bluetooth_manager enable` 一键开启即稳定常驻 `state: ON` 且 `Bluetooth crashed 0 times`；A17 首次冷启已稳定零干预直达 `State: ON`。
2. **`com.miui.powerinsight` 单次启动异常**：A16 后台小组件 `com.miui.powerinsight` 偶发调用 `IMiCharge` 占位服务返回空值触发单次 NPE，不触发重启循环，不影响桌面、电源与电池显示。
3. **HyperOS 4 相机首次开启引导**：小米原生相机在全新数据盘首次打开存在隐私协议、位置权限、15 秒徕卡开屏动画与 2 页功能引导，属原厂正常交互逻辑；跳过引导后直达取景器并正常拍照录像。
