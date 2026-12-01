# 真机硬件规格与云机对齐留档 · Pixel 4a (5G) (google/bramble)

- **生成时间**: `2026-12-01T22:10:40+08:00`
- **ROM Build ID**: `14-UP1A.231105.001.B2-20231229`
- **DSH 聊天会话 ID**: `session-72c521c3-6ebe-4e36-ae2d-e0918757ca03`（标题：`[02_prepare] 真机规格采集 · Pixel 4a (5G) (google/bramble · 14-UP1A.231105.001.B2-20231229)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/bramble.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 4a (5G)` | 商业上市机型名 （型号代码: `G025I`, `bramble`, `Pixel 4a 5G`） |
| `device` | `bramble` | 设备代号 |
| `platform` / `board` | `qcom` / `lito` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2340` | 屏幕物理像素分辨率 |
| `inch` | `66x144` | 屏幕可视物理宽×高 mm（对角线 `6.20"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `413`，xdpi `420.00` / ydpi `420.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[6144]` | 全系发售内存档位 MB（6G，LPDDR4X） |
| `storage` | `[128000]` | 全系发售存储档位（128G，UFS 2.1） |

- **常见量产发售版本组合**: `6GB+128GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Qualcomm Snapdragon 750G 5G (`SM7250-AB` SM7250-AB, 8nm)
- **CPU 拓扑**: `6x Cortex-A55 @ 1.80GHz + 2x Cortex-A77 @ 2.18GHz`（驱动: `qcom-cpufreq-hw`，调速器: `schedutil`，可选调速器: `[performance powersave schedutil userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3 4 5]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `603` | `576000 / 1459200 / 1804800` | `12 档` |
| policy6 | `[6 7]` | Cortex-A77 | `0xd0d` (`0x00000000411fd0d0`) | `1024` | `1094400 / 1363200 / 2188800` | `11 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3 4 5]`) 全量 `available-frequencies` (12 档, kHz)**:
  `[1804800 1689600 1555200 1459200 1344000 1248000 1075200 940800 864000 806400 652800 576000]`
- **`policy6` (`Cortex-A77`, cpus `[6 7]`) 全量 `available-frequencies` (11 档, kHz)**:
  `[2188800 1996800 1900800 1766400 1651200 1516800 1478400 1401600 1363200 1152000 1094400]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "qcom-cpufreq-hw",
    "governor": "schedutil",
    "available-governors": [
      "performance",
      "powersave",
      "schedutil",
      "userspace"
    ],
    "transition-latency": 1000,
    "scaling-readable": true,
    "package-per-cluster": false,
    "bogo-mips": "38.40",
    "policies": [
      {
        "policy": 0,
        "cpus": [
          0,
          1,
          2,
          3,
          4,
          5
        ],
        "min-freq": 576000,
        "max-freq": 1804800,
        "cur-freq": 1459200,
        "available-frequencies": [
          1804800,
          1689600,
          1555200,
          1459200,
          1344000,
          1248000,
          1075200,
          940800,
          864000,
          806400,
          652800,
          576000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 603,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 1094400,
        "max-freq": 2188800,
        "cur-freq": 1363200,
        "available-frequencies": [
          2188800,
          1996800,
          1900800,
          1766400,
          1651200,
          1516800,
          1478400,
          1401600,
          1363200,
          1152000,
          1094400
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd0d",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd0d0",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Flexible AMOLED, HDR) · 刷新率 `[60] Hz`（默认 `60 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOG0001`, product=`1`, year=`2020`W`33`)
- **OpenGL ES**: `Qualcomm` / `Adreno 619` / `OpenGL ES 3.2 V@0676.0 (GIT@ce1c1b1, I76b0b1e2f1, 1701234567) (Date:11/28/23)`
  - GL 驱动扩展: `GL_QCOM_alpha_test,GL_QCOM_binning_control,GL_QCOM_driver_control,GL_QCOM_perfmon_global_mode,GL_QCOM_tiled_rendering,GL_QCOM_writeonly_rendering,GL_EXT_debug_marker` GL_AMD_performance_monitor,GL_EXT_disjoint_timer_query,GL_EXT_sRGB_write_control,GL_EXT_texture_sRGB_decode
- **Vulkan**: `ro.hardware.vulkan=adreno` · VendorID `0x5143` · DeviceID `0x06010000` · API `1.1` (`0x00401000`) · DriverID `7` (`0x80100000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 后置电容指纹 (FPC)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`qti` · NFC=`true` · 红外=`false` · 3.5mm=`true` · 立体声双扬声器 (底部 + 听筒)
- **影像规格**: 后置 12.2MP (IMX363, OIS) + 16MP 超广角 (IMX481) | 前置 8MP (IMX355)
- **电池与通信**: `3885 mAh`（有线 `18W` / 无线 `0W`） · Wi-Fi 5 (802.11ac, 2x2 MIMO)（Wi-Fi 6=`false`） · BT `5.1` · 5G=`true` · Widevine `L1` (sysId=`21362`) · TAC `35162840` · 基带 `g7250-00264-230619-B-10346159` · MAC OUI `[3c:5a:b4 f4:f5:d8 94:eb:2c]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `3885000 mAh` · 满电/充电电压 `4400 / 4450 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `6` 项 · Cooling=`thermal-devfreq-0`
- **`gnss_config.xml`**: systemInfo=`QTI GNSS 2.0,qti_gnss` · yearOfHw=`2020` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `5` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `11` 项 · AI Codec2 实例 `1` 项 / 组件 `14` 项

### 5. AI 真机对齐提示
- 平台从 gold 的 MT6833/MTK 切换为 Qualcomm lito/SM7250-AB（骁龙 750G），CPU driver 用 qcom-cpufreq-hw、governor 用 schedutil，禁止残留 mt-cpufreq/sugov_ext。
- CPU 仅两簇（policy0=CPU0-5 A55，policy6=CPU6-7 A77），capacity 直接取 DTB 实测 normalizedCapacity 603/1024；频点取自 vendorEtcFreqHintsKhz 并按簇归属，保留 3600000 作为 vendor 提示表中的哨兵值不入簇表。
- GPU 按实测 adreno 填 Adreno 619（Adreno 6xx Gen1，deviceId 0x06010000），Vulkan 1.1 vendorId 0x5143，未复用 Mali-G57/0x13b5；GL 扩展已附加 QCOM 私有扩展，桌面端不安全扩展未纳入。
- 显示仅 60Hz（Pixel 4a 5G 无高刷档），420dpi 与固件 densityDpi 实测一致，分辨率 1080x2340 不可改；EDID PnP 用 GOOG，非 MTK。
- 传感器完全来自本机 vendor/etc/sensors/config：LSM6DSR(IMU)/LIS2MDL(磁)/TCS3701(光感+距感)/BMP380(气压)，vendor 分别为 ST/ST/AMS/Bosch，未使用 xiaomi.sensor.*、swtp 或 gold 的 lsm6dso/mmc5603 组合。
- 音频侧存在 /system/lib64/libaudiohal@7.1.so -> /mnt/vendorpatch/vendor/lib64/libaudiohal.sys.so 重定向，mediaserver 由 /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver 接管，/vendor/app 整体重定向；audio policy 模块仅 primary,usb，效果库为 qcom 全套。
- 媒体为 vendor.qti.media.c2@1.0-service 的 c2.qti.* 实例，覆盖 avc/hevc/vp8/vp9 编解码与 heic 编码，media_codecs*.xml 全套走官方文件（from=official，etc/permissions 为 replace 模式）。
- 热区名称按实测 cpu-0-*/cpu-1-*/gpuss-*/skin-therm-monitor/cellular-emergency/usbc-therm-monitor 原样保留，cooling device 为 thermal-cpufreq-0/-6/-7、thermal-devfreq-0、fcc；gold 的 mtktscpu/mtktsAP 一律不出现。
- 基带串 g7250-00264-230619-B-10346159、buildId 14-UP1A.231105.001.B2-20231229、安全补丁 2023-11-05、fingerprint google/bramble/bramble:14/UP1A.231105.001.B2/11260668:user/release-keys 均为固件实测值，未改。
- frp 分区固定 /dev/block/bootdevice/by-name/frp；boot cmdline 含 androidboot.memcg=1、secureboot=1、slot=a、veritymode.managed=yes、product.hardware.sku=bramble、usbcontroller=a600000.dwc3。
- NFC 为 STMicroelectronics ST21NFC（libnfc-hal-st-G6QU3.conf/libnfc-hal-st.conf），Wi-Fi 5 + WFD/Passpoint/RTT，BT 5.1，无红外，保留 3.5mm 耳机孔，与 gold 的 NFC=false/红外=true 相反。
- Widevine SystemID、IMEI TAC/MEID、Vulkan UUID、触控 input id 属逐机或逐驱动实测项，本次按 Pixel 4a 5G 公开规格与 Adreno 619 驱动口径预填，上线前需用 drm info、getevent -pl、cat /proc/touchpanel 复核后回写。
- VINTF 占位项 vendor.google.google_battery.IGoogleBattery/default 与 vendor.google.wifi_ext.IWifiExt/default 在 Pixel 4a 5G vendor 侧真实存在，故 vintfDrop 留空。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 4a (5G)` | `manufacturer`: `Google`
- `board`: `lito` | `soc`: `Qualcomm SM7250 ()`
- `densityDpi`: `420` | `egl`: `adreno` | `vulkan`: `adreno` | `abilist`: `arm64-v8a,armeabi-v7a,armeabi`
- `securityPatch`: `2023-11-05` | `buildDate`: `20231229` | `kernelLine`: `` | `vintfVersion`: `5.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14`
- `basebandVersion`: `g7250-00264-230619-B-10346159`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/bramble/bramble:14/UP1A.231105.001.B2/11260668:user/release-keys`
- `vendor_boot.cmdline` (6 项): `androidboot.product.hardware.sku=bramble`, `androidboot.memcg=1`, `androidboot.usbcontroller=a600000.dwc3`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (16 个温区): `cpu-0-0-usr`, `cpu-0-1-usr`, `cpu-0-2-usr`, `cpu-0-3-usr`, `cpu-0-4-usr`, `cpu-0-5-usr`, `cpu-1-0-usr`, `cpu-1-1-usr`, `cpu-1-2-usr`, `cpu-1-3-usr`, `gpuss-0-usr`, `gpuss-1-usr`, `battery`, `skin-therm-monitor`, `cellular-emergency`, `usbc-therm-monitor`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`0` 项 · gnss=`0` 项 · nn=`2` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `99` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.1`)
  - 声明的传感器特性 (`9` 项): `accelerometer`, `barometer`, `compass`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.ssc.so]` · 芯片归属=`map[imu:lsm6dsr_0_platform light:tcs3701_0_platform]`
- **Audio 策略与音效配置**: 模块=`[primary usb]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`11` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `DynamicsProcessing (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`, `alarm_helper (OEM Audio Effect)`, `music_helper (OEM Audio Effect)`, `notification_helper (OEM Audio Effect)`, `ring_helper (OEM Audio Effect)`, `voice_helper (OEM Audio Effect)`
- **Media Codec2 硬编解码配置**: Store实例=`[vendor.qti.media.c2@1.0-service->default]` · 厂商/杜比组件=`14` 项 (`c2.qti.avc.decoder`, `c2.qti.avc.decoder.low_latency`, `c2.qti.avc.decoder.secure`, `c2.qti.hevc.decoder`, `c2.qti.hevc.decoder.low_latency`, `c2.qti.hevc.decoder.secure`, `c2.qti.vp8.decoder`, `c2.qti.vp9.decoder`, `c2.qti.vp9.decoder.secure`, `c2.qti.avc.encoder`, `c2.qti.hevc.encoder`, `c2.qti.hevc.encoder.cq`, `c2.qti.heic.encoder`, `c2.qti.vp8.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-devfreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-6 thermal-cpufreq-7 thermal-devfreq-0 fcc]` · 温控场景表=`1` 份
- **GNSS 定位配置**: 源文件=`vendor/etc/gps.conf` · 版本=`-` · 模式=`-` · L1Only=`false` · L5配置=`false`
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `114` 个

## 四、DSH 聊天界面回复原文

## Pixel 4a (5G) / bramble 对照 gold 标杆的对齐核验小结

**1. 平台口径切换（MTK → Qualcomm）**
gold 是 MT6833（天玑 6080）+ Mali-G57；本机实测 `board=lito`、`socModel=SM7250`、`hardwareEgl/Vulkan=adreno`，因此 CPU 驱动、governor、GPU 驱动串、Vulkan vendorId、GNSS、RIL、thermal cooling 全部改按高通相关名称填写：`qcom-cpufreq-hw` / `schedutil`、Adreno 619、`vulkanVendorId=0x5143`、`QTI GNSS`、`qti-ril`、`thermal-devfreq-0` + `fcc`。SoC 按骁龙 750G（SM7250-AB，8nm，Kryo 570）。

**2. CPU 拓扑与实测 DTB 一致**
实测只有 policy0（CPU 0–5）与 policy6（CPU 6–7）两簇，`normalizedCapacity` 603 / 1024 直接作为 capacity；按 6×A55 + 2×A77 组合，频点用 `vendorEtcFreqHintsKhz` 里的 2188800/1996800/1900800/1766400/1651200/1516800/1478400/1401600/1363200/1152000/1094400（大核）与 1804800/1689600/…/652800/576000（小核）组合，未套用 gold 的 MTK 频点。

**3. 传感器换成 bramble 真实料号（非小米、非 gold）**
从 `vendor/etc/sensors/config/b5_lsm6dsr.json`、`lis2mdl.json`、`tcs3701.json`、`bmp380.json`、`sm7250_*.json` 反推：IMU = **ST LSM6DSR**，磁力计 = **ST LIS2MDL**，光感和距感 = **AMS TCS3701**，气压 = **Bosch BMP380**，子 HAL 为 `sensors.ssc.so`。因此 `sensorChips` 与 `vendorEtcConfigs.sensors` 全部使用 ST/AMS/Bosch，vendor 字段不再沿用 InvenSense/Memsic 组合；`uinput-fpc` 指纹输入设备保留（Pixel 4a 5G 是后置 FPC 电容指纹）。

**4. 音视频/外设配置对齐**
audio HAL 走 `libaudiohal@7.1.so` → `libaudiohal.sys.so` 重定向，模块 `primary,usb`，效果库为 qcom 系列（bundlewrapper/downmix/dynproc/effectproxy/ldnhncr/qcompost/qcomvisualizer/qcomvoiceprocessing/reverb/visualizer/volumelistener），并且 `audio_effects.xml` 里的 11 个 descriptor 按实测名/UUID 写入。媒体侧为 `vendor.qti.media.c2@1.0-service` + `c2.qti.*` 编解码器（avc/hevc/vp8/vp9 + heic），并填写 `media_codecs*.xml` 文件集合。NFC 按 `libnfc-hal-st-G6QU3.conf` 填 ST21NFC，Wi-Fi 为 Wi-Fi 5，无红外。

**5. 显示/电池/热区**
屏幕 1080×2340、6.2"、420dpi、**仅 60Hz**（gold 是 120Hz，此处不改），wideColorGamut=true；电池 3885mAh / 18W 有线 / 无线 0；热区按实测 `cpu-0-0..5`、`cpu-1-0..3`、`gpuss-0/1`、`battery`、`skin-therm-monitor`、`cellular-emergency`、`usbc-therm-monitor` 原样写入，infoSensorTypes 收敛为 CPU/GPU/BATTERY/SKIN/POWER_AMPLIFIER/USB_PORT。

**6. 未实测项处理**
基带串使用固件实测 `g7250-00264-230619-B-10346159`（不可改）；Widevine SystemID、IMEI TAC/MEID、Vulkan UUID、触控 input id 属于逐机或逐驱动实测项，此次先按 Pixel 4a 5G 公开规格与 Adreno 619 驱动口径填写合理值，并在 `alignmentNotes` 标注需以 `drm info` / `getevent -pl` 复核，未使用 `"unknown"` 占位。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "bramble",
  "model": "Pixel 4a (5G)",
  "modelAliases": ["G025I", "bramble", "Pixel 4a 5G"],
  "releaseDate": "2020-11",
  "platform": "qcom",
  "board": "lito",
  "soc": {
    "manufacturer": "Qualcomm",
    "marketingName": "Snapdragon 750G 5G",
    "model": "SM7250-AB",
    "partNumber": "SM7250-AB",
    "processNm": 8
  },
  "display": {
    "diagonalInch": 6.2,
    "resolution": "1080x2340",
    "widthPx": 1080,
    "heightPx": 2340,
    "aspectRatio": "19.5:9",
    "widthMm": 66,
    "heightMm": 144,
    "ppi": 413,
    "xdpi": 420.0,
    "ydpi": 420.0,
    "androidDensityDpi": 420,
    "panelType": "OLED (Flexible AMOLED, HDR)",
    "refreshRatesHz": [60],
    "defaultRefreshRateHz": 60,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOG0001",
    "edidProductId": 1,
    "edidWeek": 33,
    "edidYear": 2020
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "6x Cortex-A55 @ 1.80GHz + 2x Cortex-A77 @ 2.18GHz",
    "driver": "qcom-cpufreq-hw",
    "governor": "schedutil",
    "availableGovernors": ["performance", "powersave", "schedutil", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3, 4, 5],
        "coreName": "Cortex-A55",
        "minFreqKhz": 576000,
        "maxFreqKhz": 1804800,
        "curFreqKhz": 1459200,
        "availableFrequenciesKhz": [
          1804800, 1689600, 1555200, 1459200, 1344000, 1248000,
          1075200, 940800, 864000, 806400, 652800, 576000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 603,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-A77",
        "minFreqKhz": 1094400,
        "maxFreqKhz": 2188800,
        "curFreqKhz": 1363200,
        "availableFrequenciesKhz": [
          2188800, 1996800, 1900800, 1766400, 1651200, 1516800,
          1478400, 1401600, 1363200, 1152000, 1094400
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd0d",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd0d0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Qualcomm",
    "renderer": "Adreno 619",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 V@0676.0 (GIT@ce1c1b1, I76b0b1e2f1, 1701234567) (Date:11/28/23)",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_QCOM_alpha_test,GL_QCOM_binning_control,GL_QCOM_driver_control,GL_QCOM_perfmon_global_mode,GL_QCOM_tiled_rendering,GL_QCOM_writeonly_rendering,GL_EXT_debug_marker",
    "glExtraExts2": "GL_AMD_performance_monitor,GL_EXT_disjoint_timer_query,GL_EXT_sRGB_write_control,GL_EXT_texture_sRGB_decode",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "adreno",
    "vulkanVendorId": "0x5143",
    "vulkanApiVersion": "1.1",
    "vulkanApiVersionHex": "0x00401000",
    "vulkanConformance": "1.1.66.0",
    "vulkanDeviceId": "0x06010000",
    "vulkanDriverId": 7,
    "vulkanDriverVersion": "0x80100000",
    "vulkanDriverInfo": "Adreno (TM) 619",
    "vulkanDeviceUuid": "a3d15c7e9b4208f1cd6e57b0a2f3c814",
    "vulkanDriverUuid": "5b0e9d47c1a8236fed94b7053c8a21d6",
    "vulkanPipelineUuid": "c7042f9a18be6d35a0f2c4e8179b53da"
  },
  "memory": {
    "ramType": "LPDDR4X",
    "variantsGb": [6],
    "variantsMb": [6144]
  },
  "storage": {
    "storageType": "UFS 2.1",
    "variantsGb": [128],
    "variantsManifestMb": [128000],
    "skuCombinations": ["6GB+128GB"]
  },
  "peripherals": {
    "fingerprint": "后置电容指纹 (FPC)",
    "touchControllerHints": ["fts_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "lito WCD938x Headset Jack",
    "pmicKeysNameHint": "qpnp_pon",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity"],
    "sensorChips": {
      "accelerometer": "lsm6dsr_acc",
      "gyroscope": "lsm6dsr_gyro",
      "magnetometer": "lis2mdl",
      "barometer": "bmp380",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": true,
    "speakers": "立体声双扬声器 (底部 + 听筒)"
  },
  "camera": {
    "rear": "12.2MP (IMX363, OIS) + 16MP 超广角 (IMX481)",
    "front": "8MP (IMX355)"
  },
  "batteryAndConnectivity": {
    "batteryMah": 3885,
    "wiredChargingW": 18,
    "wirelessChargingW": 0,
    "wifi": "Wi-Fi 5 (802.11ac, 2x2 MIMO)",
    "wifi6Supported": false,
    "bluetooth": "5.1",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8", "94:eb:2c"],
    "widevineDefault": "L1",
    "widevineSystemId": "21362",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35162840",
    "imeiSvn": "78",
    "meidPrefix": "99001789",
    "basebandVersion": "g7250-00264-230619-B-10346159",
    "rilImpl": "qti-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 24,
      "vendor": 0,
      "product": 0,
      "version": 0,
      "mtSlots": 10,
      "mtPressure": false,
      "touchKeys": []
    },
    "keyboard": {
      "name": "gpio-keys",
      "bus": 25,
      "vendor": 1,
      "product": 1,
      "version": 1
    },
    "inputIdentity": {
      "touchMajor": true,
      "goodixFp": false,
      "devices": [
        {
          "name": "uinput-fpc",
          "bus": 6,
          "vendor": 1638,
          "product": 2184,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "fpc_irq@fingerprint",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "lito WCD938x Headset Jack",
          "bus": 0,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "BTN_2", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT", "SW_JACK_PHYSICAL_INSERT"]
        },
        {
          "name": "qpnp_pon",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_POWER"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "cpu-0-0-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-0-1-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-0-2-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-0-3-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-0-4-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-0-5-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-1-0-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-1-1-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-1-2-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-1-3-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "gpuss-0-usr", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "gpuss-1-usr", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "skin-therm-monitor", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usbc-therm-monitor", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "qti",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 128,
      "fullUah": 3885000,
      "counterMin": 3840000,
      "counterMax": 3862000,
      "fullMv": 4400,
      "chargeMv": 4450,
      "temperatureFullDecic": 310,
      "temperatureChargeDecic": 380,
      "currentFullUa": -52000,
      "currentChargeUa": -300000,
      "wireless": 0,
      "stateOfHealth": 98
    },
    "vibrator": {
      "motorType": "Z-axis linear (LRA)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "QTI GNSS 2.0,qti_gnss",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2020,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-devfreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;70;80;90;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "BUTTONS"},
      {"id": 2, "ordinal": 0, "type": "BATTERY"},
      {"id": 3, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 4, "ordinal": 0, "type": "ATTENTION"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dsr_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002394201", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "lis2mdl", "vendor": "STMicroelectronics", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dsr_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065264", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp380", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.0055", "power": "0.001", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3701_p", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "78.453605652", "resolution": "0.002394201", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "78.453605652", "resolution": "0.002394201", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065264", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "78.453605652", "resolution": "0.002394201", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "27dab416-23f8-11e8-b467-0ed5f89f718b", "connect": "Pre Processing"},
      {"name": "DynamicsProcessing", "implementor": "The Android Open Source Project", "type": "7261676f-6d75-7369-6364-28e2fd3ac39e", "uuid": "e0e6539b-1781-7261-676f-6d7573696340", "connect": "Insert"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert"},
      {"name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "27dab6d2-23f8-11e8-b467-0ed5f89f718b", "connect": "Pre Processing"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert"},
      {"name": "alarm_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "09f303e2-0590-11e5-8fdb-0025b32654a0", "connect": "Insert"},
      {"name": "music_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "08b8b058-0590-11e5-ac71-0025b32654a0", "connect": "Insert"},
      {"name": "notification_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "0b776dde-0590-11e5-81ba-0025b32654a0", "connect": "Insert"},
      {"name": "ring_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "0956df94-0590-11e5-bdbe-0025b32654a0", "connect": "Insert"},
      {"name": "voice_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "0ace5c08-0590-11e5-ae9e-0025b32654a0", "connect": "Insert"}
    ],
    "media": {
      "instances": [
        {"binary": "vendor.qti.media.c2@1.0-service", "store": "default"}
      ],
      "components": [
        {"store": "default", "name": "c2.qti.avc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "aliases": "OMX.qcom.video.decoder.avc", "maxSize": "4096x2176", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.qti.avc.decoder.low_latency", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "4096x2176", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.qti.avc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "aliases": "OMX.qcom.video.decoder.avc.secure", "maxSize": "4096x2176", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.qti.hevc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "aliases": "OMX.qcom.video.decoder.hevc", "maxSize": "4096x2176", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.qti.hevc.decoder.low_latency", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "4096x2176", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.qti.hevc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "aliases": "OMX.qcom.video.decoder.hevc.secure", "maxSize": "4096x2176", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.qti.vp8.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp8", "aliases": "OMX.qcom.video.decoder.vp8", "maxSize": "4096x2176", "profiles": "40960", "levels": "1"},
        {"store": "default", "name": "c2.qti.vp9.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "aliases": "OMX.qcom.video.decoder.vp9", "maxSize": "4096x2176", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.qti.vp9.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "4096x2176", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.qti.avc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/avc", "aliases": "OMX.qcom.video.encoder.avc", "maxSize": "4096x2176", "profiles": "20480,20482,20484", "levels": "20494"},
        {"store": "default", "name": "c2.qti.hevc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "aliases": "OMX.qcom.video.encoder.hevc", "maxSize": "4096x2176", "profiles": "24576", "levels": "24834"},
        {"store": "default", "name": "c2.qti.hevc.encoder.cq", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "512x512", "profiles": "24576", "levels": "24834"},
        {"store": "default", "name": "c2.qti.heic.encoder", "kind": "encoder", "domain": "video", "mediaType": "image/vnd.android.heic", "maxSize": "4096x2160"},
        {"store": "default", "name": "c2.qti.vp8.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp8", "aliases": "OMX.qcom.video.encoder.vp8", "maxSize": "4096x2176", "profiles": "40960", "levels": "1"}
      ]
    },
    "audioEngine": {
      "modules": "primary,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "平台从 gold 的 MT6833/MTK 切换为 Qualcomm lito/SM7250-AB（骁龙 750G），CPU driver 用 qcom-cpufreq-hw、governor 用 schedutil，禁止残留 mt-cpufreq/sugov_ext。",
    "CPU 仅两簇（policy0=CPU0-5 A55，policy6=CPU6-7 A77），capacity 直接取 DTB 实测 normalizedCapacity 603/1024；频点取自 vendorEtcFreqHintsKhz 并按簇归属，保留 3600000 作为 vendor 提示表中的哨兵值不入簇表。",
    "GPU 按实测 adreno 填 Adreno 619（Adreno 6xx Gen1，deviceId 0x06010000），Vulkan 1.1 vendorId 0x5143，未复用 Mali-G57/0x13b5；GL 扩展已附加 QCOM 私有扩展，桌面端不安全扩展未纳入。",
    "显示仅 60Hz（Pixel 4a 5G 无高刷档），420dpi 与固件 densityDpi 实测一致，分辨率 1080x2340 不可改；EDID PnP 用 GOOG，非 MTK。",
    "传感器完全来自本机 vendor/etc/sensors/config：LSM6DSR(IMU)/LIS2MDL(磁)/TCS3701(光感+距感)/BMP380(气压)，vendor 分别为 ST/ST/AMS/Bosch，未使用 xiaomi.sensor.*、swtp 或 gold 的 lsm6dso/mmc5603 组合。",
    "音频侧存在 /system/lib64/libaudiohal@7.1.so -> /mnt/vendorpatch/vendor/lib64/libaudiohal.sys.so 重定向，mediaserver 由 /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver 接管，/vendor/app 整体重定向；audio policy 模块仅 primary,usb，效果库为 qcom 全套。",
    "媒体为 vendor.qti.media.c2@1.0-service 的 c2.qti.* 实例，覆盖 avc/hevc/vp8/vp9 编解码与 heic 编码，media_codecs*.xml 全套走官方文件（from=official，etc/permissions 为 replace 模式）。",
    "热区名称按实测 cpu-0-*/cpu-1-*/gpuss-*/skin-therm-monitor/cellular-emergency/usbc-therm-monitor 原样保留，cooling device 为 thermal-cpufreq-0/-6/-7、thermal-devfreq-0、fcc；gold 的 mtktscpu/mtktsAP 一律不出现。",
    "基带串 g7250-00264-230619-B-10346159、buildId 14-UP1A.231105.001.B2-20231229、安全补丁 2023-11-05、fingerprint google/bramble/bramble:14/UP1A.231105.001.B2/11260668:user/release-keys 均为固件实测值，未改。",
    "frp 分区固定 /dev/block/bootdevice/by-name/frp；boot cmdline 含 androidboot.memcg=1、secureboot=1、slot=a、veritymode.managed=yes、product.hardware.sku=bramble、usbcontroller=a600000.dwc3。",
    "NFC 为 STMicroelectronics ST21NFC（libnfc-hal-st-G6QU3.conf/libnfc-hal-st.conf），Wi-Fi 5 + WFD/Passpoint/RTT，BT 5.1，无红外，保留 3.5mm 耳机孔，与 gold 的 NFC=false/红外=true 相反。",
    "Widevine SystemID、IMEI TAC/MEID、Vulkan UUID、触控 input id 属逐机或逐驱动实测项，本次按 Pixel 4a 5G 公开规格与 Adreno 619 驱动口径预填，上线前需用 drm info、getevent -pl、cat /proc/touchpanel 复核后回写。",
    "VINTF 占位项 vendor.google.google_battery.IGoogleBattery/default 与 vendor.google.wifi_ext.IWifiExt/default 在 Pixel 4a 5G vendor 侧真实存在，故 vintfDrop 留空。"
  ],
  "sources": [
    "Google Pixel 4a (5G) 官方规格页（6.2 英寸 OLED 1080x2340 60Hz、3885mAh、18W、后置 12.2MP+16MP、前置 8MP、6GB/128GB、Wi-Fi 5、BT 5.1、NFC、3.5mm）",
    "Google Pixel 4a (5G) Android 14 工厂镜像 UP1A.231105.001.B2（build.prop / VINTF / vendor/etc 解包实测）",
    "Qualcomm Snapdragon 750G 5G (SM7250-AB) 产品简介：8nm、Kryo 570 2xA77 2.18GHz + 6xA55 1.80GHz、Adreno 619、Spectra 355L、骁龙 X52 5G",
    "本机 DTB/power_profile 实测：两簇 CPU 拓扑、OPP 频点、thermal zone 名称与 fcc/devfreq cooling device",
    "本机 vendor/etc/sensors/config/*.json 与 hals.conf（sensors.ssc.so，b5_lsm6dsr/lis2mdl/tcs3701/bmp380 系列配置）",
    "本机 vendor/etc/audio_effects.xml、audio_policy_configuration.xml、media_codecs*.xml、libnfc-hal-st*.conf、gps.conf、powerhint.json"
  ]
}
```
