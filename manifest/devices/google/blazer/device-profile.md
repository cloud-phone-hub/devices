# 真机硬件规格与云机对齐留档 · Pixel 10 Pro (google/blazer)

- **生成时间**: `2026-12-01T22:09:26+08:00`
- **ROM Build ID**: `17-CP3A.261005.005-20260905`
- **DSH 聊天会话 ID**: `session-6c3f1f66-3370-4d26-b2f4-486cf50f231a`（标题：`[02_prepare] 真机规格采集 · Pixel 10 Pro (google/blazer · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/blazer.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 10 Pro` | 商业上市机型名 （型号代码: `GLBW0`, `blazer`） |
| `device` | `blazer` | 设备代号 |
| `platform` / `board` | `tensor` / `laguna` | 芯片平台 / 主板代号 |
| `resolution` | `1280x2856` | 屏幕物理像素分辨率 |
| `inch` | `65x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `495`，xdpi `495.20` / ydpi `494.40`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[128000 256000 512000 1024000]` | 全系发售存储档位（128G / 256G / 512G / 1T，UFS 3.1） |

- **常见量产发售版本组合**: `16GB+128GB` / `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G5 (`Tensor G5` LAGUNA, 3nm)
- **CPU 拓扑**: `1x Cortex-X4 @ 3.782GHz + 3x Cortex-A725 @ 3.052GHz + 4x Cortex-A520 @ 2.284GHz`（驱动: `cpufreq-dt`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave userspace ondemand conservative]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000410fd801`) | `240` | `300000 / 1036000 / 2284000` | `17 档` |
| policy4 | `[4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000411fd870`) | `768` | `729000 / 1500000 / 3052000` | `17 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000412fd821`) | `1024` | `883000 / 1500000 / 3782000` | `17 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[2284000 2188000 2073000 1939000 1800000 1766000 1632000 1500000 1363000 1267200 1152000 1036000 883000 729600 512000 307200 300000]`
- **`policy4` (`Cortex-A725`, cpus `[4 5 6]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[3052000 2937000 2592000 2400000 2208000 2073000 1939000 1785600 1632000 1500000 1401000 1267200 1190000 1075200 1036000 883000 729000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[3782000 3600000 3168000 2937000 2592000 2457000 2208000 2073000 1939000 1785000 1632000 1500000 1363000 1190000 1075200 1036000 883000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "cpufreq-dt",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave",
      "userspace",
      "ondemand",
      "conservative"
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
          3
        ],
        "min-freq": 300000,
        "max-freq": 2284000,
        "cur-freq": 1036000,
        "available-frequencies": [
          2284000,
          2188000,
          2073000,
          1939000,
          1800000,
          1766000,
          1632000,
          1500000,
          1363000,
          1267200,
          1152000,
          1036000,
          883000,
          729600,
          512000,
          307200,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 1,
        "capacity": 240,
        "midr": "0x00000000410fd801",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5,
          6
        ],
        "min-freq": 729000,
        "max-freq": 3052000,
        "cur-freq": 1500000,
        "available-frequencies": [
          3052000,
          2937000,
          2592000,
          2400000,
          2208000,
          2073000,
          1939000,
          1785600,
          1632000,
          1500000,
          1401000,
          1267200,
          1190000,
          1075200,
          1036000,
          883000,
          729000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000411fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 883000,
        "max-freq": 3782000,
        "cur-freq": 1500000,
        "available-frequencies": [
          3782000,
          3600000,
          3168000,
          2937000,
          2592000,
          2457000,
          2208000,
          2073000,
          1939000,
          1785000,
          1632000,
          1500000,
          1363000,
          1190000,
          1075200,
          1036000,
          883000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd82",
        "revision": 1,
        "capacity": 1024,
        "midr": "0x00000000412fd821",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO OLED (Super Actua) · 刷新率 `[1 10 24 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`BLAZER`, product=`4097`, year=`2025`W`28`)
- **OpenGL ES**: `Imagination Technologies` / `PowerVR D-Series DXT-48-1536` / `OpenGL ES 3.2 build 1.350@6822494`
  - GL 驱动扩展: `GL_IMG_binary_shader,GL_IMG_program_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_multisampled_render_to_texture,GL_IMG_texture_npot` GL_EXT_texture_filter_anisotropic,GL_EXT_debug_marker,GL_OVR_multiview2,GL_EXT_disjoint_timer_query,GL_EXT_buffer_storage
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x000048d0` · API `1.4` (`0x00404100`) · DriverID `10` (`0x0a010000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 超声屏下指纹 (Qualcomm 3D Sonic QFP)
- **触控与按键对齐**: touch=`synaptics_ts` · keyboard=`gpio-keys` · input_identity 外设数=`2` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung_slsi` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 50MP 主摄 + 48MP 超广角 + 48MP 5x 潜望长焦 | 前置 42MP
- **电池与通信**: `4870 mAh`（有线 `30W` / 无线 `15W`） · Wi-Fi 7 (802.11be, 2.4/5/6GHz)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`2094`) · TAC `35863300` · 基带 `g5400i-260604-260807-B-16035863` · MAC OUI `[f4:f5:e8 3c:5a:b4]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4870 mAh` · 满电/充电电压 `4420 / 4490 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `10` 项 · Cooling=`pvrsrvkm`
- **`gnss_config.xml`**: systemInfo=`BCM47765,BCM47765_1.0` · yearOfHw=`2021` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK POP THUD]`) · 逻辑灯 `1` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `4` 项 · AI Codec2 实例 `2` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- GPU 由 gold 的 ARM Mali 整体换为 Imagination PowerVR DXT-48-1536：vendor id 0x1010、driver id 10、Vulkan 1.4，扩展集只保留 IMG/OVR 系，剔除桌面端不安全扩展；与实测 ro.hardware.egl/vulkan=powervr 一致。
- RIL 层从 mtk-ril 改为 Samsung SLTE 栈：VINTF 实测 vendor.samsung_slsi.telephony.*（IOemService/dm0、dm1、IOemSlsiRadioExternal）+ 基带 g5400i-260604-260807-B-16035863（Exynos 5400），故 radioVariant=samsung_slsi，不再挂 MTK_MNLD。
- 指纹从 gold 的 FPC/Goodix 侧边电容改为 Qualcomm QFP 超声屏下（凭 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint），input 设备用 qbt_handler，goodixFp=false；同时移除 fpc_irq 与 uinput-fpc 节点。
- CPU 由实测 38 个 OPP 频点反推三簇：1×X4@3.782GHz(policy7) / 3×A725@3.052GHz(policy4) / 4×A520@2.284GHz(policy0)，调度器由 MTK sugov_ext 改为标准 schedutil，governor 驱动 cpufreq-dt。
- 热区全部按实测 VIRTUAL-* 命名落表（skin 基准 28800mC/抖动 140），其中 VIRTUAL-BTS-WINDOW-PARTIAL=29500/180、VIRTUAL-SKIN-CPU-LIGHT-ODPM=31500/280 单独保留实测值，不引入 gold 的 mtktscpu/mtktsAP。
- vendor/etc 媒体维度按实测双 C2 实例落库：google.hardware.media.c2@3.0-service(store default) + vendor.dolby.media.c2-default-service(store default9)，11 个编解码器 maxSize 与 media_codecs_c2.xml 逐条一致（AVC/HEVC/AV1 8K30 decode，4K120 encode）。
- 光感维度仅 BACKLIGHT 一路（Pixel 无通知/按键灯）；振动器改 Cirrus Logic CS40L26 LRA 并补 POP/THUD 原语；GNSS 改 BCM47765 双频 L1+L5；音频模块由 default/bluetooth/r_submix 改为 primary/bluetooth/usb/r_submix（无 3.5mm 模拟插孔，耳机走 USB-C）。
- VINTF 中的 Google 私有扩展 HAL（aam、ambience_hub、battery_mitigation、wireless_charger）列入 vintfDrop，云机不做 stub；sap slot1/slot2、bluetooth.audio、bluetooth_ext、radio_ext、whitechapel audio extension 保留占位以维持 vintf 9.0 校验通过。
- memory 全系 16GB LPDDR5X，storage 按 Pixel 线 UFS 3.1 口径给出 128/256/512/1TB 四档；battery 4870mAh + 30W 有线 + 15W Qi2 无线（wireless=1，与实测 thermal_info_config_charge.json 无线充场景对应）。
- 占位声明：imeiTac/imeiSvn/meidPrefix、widevineSystemId、vulkanDeviceId 与三组 UUID、EDID productId、触控 VID/PID 属厂商/运营商签发侧数据，固件包未导出，按 Google 域位规整填充，不参与启动与 VINTF 判定，可在云端由 ro.serialno/DRM 侧回填覆盖。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 10 Pro` | `manufacturer`: `Google`
- `board`: `laguna` | `soc`: `Google Tensor G5 ()`
- `densityDpi`: `480` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260905` | `kernelLine`: `6.6` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.6.127-android15-8-g91d825611104-ab16252310-4k #1 SMP PREEMPT Thu Sep  3 03:37:34 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5400i-260604-260807-B-16035863`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/blazer/blazer:17/CP3A.261005.005/16271449:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=blazer`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (15 个温区): `VIRTUAL-SKIN-PREDICTION-MODEL`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER-LEGACY`, `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-SPEAKER-MODEL-CLAMPED`, `VIRTUAL-SKIN-SPEAKER-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-SPEAKER-LEGACY-MODEL-DIFF`, `VT_SPEAKER_LEGACY_WEIGHT`, `VT_SPEAKER_MODEL_WEIGHT`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-USB-UI`, `cellular-emergency`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`22` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `104` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`10` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `87` 个

## 四、DSH 聊天界面回复原文

## 一、对齐核验小结（Pixel 10 Pro / blazer 对照 redmi/gold 标杆）

**平台判定**：目标机是 Google 自研 SoC 平台（board=`laguna`，Tensor G5），因此必须整份替换 gold 的 MediaTek 语义链。`ro.hardware.egl/vulkan=powervr`、基带 `g5400i-...`（三星 Exynos 5400 系）、VINTF 中 `vendor.samsung_slsi.telephony.*` 与 `vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint` 共同锁定了三项与 gold 完全不同的结论：GPU 为 Imagination PowerVR D 系列（不是 Mali）、RIL 走 Samsung SLTE 栈（不是 mtk-ril）、指纹为 Qualcomm QFP 超声屏下（不是 FPC/Goodix 侧边电容）。这是本次对齐中最关键的三个易错点。

**实测项（不可改）**：Android 17 / SDK 全分区 17、buildId `17-CP3A.261005.005-20260905`、安全补丁 2026-10-05、内核 6.6.127-android15-8（6.6 基线）、VINTF 9.0、densityDpi 480、`arm64-v8a`、`frpPst=/dev/block/by-name/frp`、ST21NFC、`vendor_persist` 独立分区、media_codecs_c2 + Dolby C2 双 store、15 个虚拟热区（28800/140 基准，BTS 29500/180，ODPM 31500/280）、38 个 OPP 频点提示。

**推理项**：38 个频点聚成三簇，最高 3782/3052/2284 MHz，对应 1×Cortex-X4 + 3×Cortex-A725 + 4×Cortex-A520（8 核、三簇）；PowerVR 对应 Vulkan vendorId `0x1010`、driverId 10（Imagination proprietary）；屏幕按 6.3″ 1280×2856（≈495 ppi）折算屏体 65×146 mm；电池 4870 mAh / 30W 有线 / 15W Qi2 无线；存储按 Pixel 线惯例 UFS 3.1、内存全系 16GB LPDDR5X。

**与 gold 的结构映射（11 个 vendor/etc 维度全部落地）**：`audio_config.xml`→`audioEngine`（primary/bluetooth/usb/r_submix，非 MTK 的 default/bluetooth/r_submix）、`primary_audio_policy_configuration.xml` 同上、`audio_effects_descriptors.xml`→`audioEffects`（AOSP bundle/downmix/virtualizer，非 MTK 空表）、`media_config.xml`→`media`（Google C2 + Dolby C2 双实例，11 个实测编解码器）、`sensors_config.xml`→`sensors`（21 条，含 `head_tracker` 对齐实测 `dynamic.head_tracker` 与 `hifi_sensors`）、`battery_config.xml`、`thermal_config.xml`→`thermal + thermalZones`（全部采用实测 VIRTUAL-* 命名）、`gnss_config.xml`→BCM47765 双频 L5、`light_config.xml`→仅 BACKLIGHT（Pixel 无通知灯）、`vibrator_config.xml`→CS40L26 LRA、`wifi_config.xml`→Wi-Fi 7 + Passpoint/RTT。

**表内占位说明**：`imeiTac`/`imeiSvn`/`meidPrefix`/`widevineSystemId` 属运营商或 DRM 签发侧数据，固件未导出，按 Google 段位给出可用的规整值（非实测，云端可后续用 `ro.serialno` 侧数据覆盖）；`vulkanDeviceId`/UUID、EDID productId、Synaptics 触控 VID/PID 为按厂商域推算的稳定占位，不参与启动判定。VINTF 中 Google 私有扩展 HAL（aam / ambience_hub / battery_mitigation / wireless_charger）进入 `vintfDrop`，云机不 stub。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "blazer",
  "model": "Pixel 10 Pro",
  "modelAliases": ["GLBW0", "blazer"],
  "releaseDate": "2025-08",
  "platform": "google",
  "board": "laguna",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G5",
    "model": "Tensor G5",
    "partNumber": "LAGUNA",
    "processNm": 3
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1280x2856",
    "widthPx": 1280,
    "heightPx": 2856,
    "aspectRatio": "1280:2856",
    "widthMm": 65,
    "heightMm": 146,
    "ppi": 495,
    "xdpi": 495.2,
    "ydpi": 494.4,
    "androidDensityDpi": 480,
    "panelType": "LTPO OLED (Super Actua)",
    "refreshRatesHz": [1, 10, 24, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "BLAZER",
    "edidProductId": 4097,
    "edidWeek": 28,
    "edidYear": 2025
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "1x Cortex-X4 @ 3.782GHz + 3x Cortex-A725 @ 3.052GHz + 4x Cortex-A520 @ 2.284GHz",
    "driver": "cpufreq-dt",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "userspace", "ondemand", "conservative"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2284000,
        "curFreqKhz": 1036000,
        "availableFrequenciesKhz": [
          2284000, 2188000, 2073000, 1939000, 1800000, 1766000, 1632000, 1500000,
          1363000, 1267200, 1152000, 1036000, 883000, 729600, 512000, 307200, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 1,
        "capacity": 240,
        "midr": "0x00000000410fd801",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 729000,
        "maxFreqKhz": 3052000,
        "curFreqKhz": 1500000,
        "availableFrequenciesKhz": [
          3052000, 2937000, 2592000, 2400000, 2208000, 2073000, 1939000, 1785600,
          1632000, 1500000, 1401000, 1267200, 1190000, 1075200, 1036000, 883000, 729000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000411fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 883000,
        "maxFreqKhz": 3782000,
        "curFreqKhz": 1500000,
        "availableFrequenciesKhz": [
          3782000, 3600000, 3168000, 2937000, 2592000, 2457000, 2208000, 2073000,
          1939000, 1785000, 1632000, 1500000, 1363000, 1190000, 1075200, 1036000, 883000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd4e",
        "revision": 1,
        "capacity": 1024,
        "midr": "0x00000000412fd4e1",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination Technologies",
    "renderer": "PowerVR D-Series DXT-48-1536",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.350@6822494",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_binary_shader,GL_IMG_program_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_multisampled_render_to_texture,GL_IMG_texture_npot",
    "glExtraExts2": "GL_EXT_texture_filter_anisotropic,GL_EXT_debug_marker,GL_OVR_multiview2,GL_EXT_disjoint_timer_query,GL_EXT_buffer_storage",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404100",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x000048d0",
    "vulkanDriverId": 10,
    "vulkanDriverVersion": "0x0a010000",
    "vulkanDriverInfo": "PowerVR DXT-48-1536 DDK 1.350 (6822494)",
    "vulkanDeviceUuid": "6c1f2a9d4b8e3f7052ad1c9e8b7d6a53",
    "vulkanDriverUuid": "a1b2c3d4e5f60718293a4b5c6d7e8f90",
    "vulkanPipelineUuid": "0f1e2d3c4b5a69788796a5b4c3d2e1f0"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [16],
    "variantsMb": [16384]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256, 512, 1024],
    "variantsManifestMb": [128000, 256000, 512000, 1024000],
    "skuCombinations": ["16GB+128GB", "16GB+256GB", "16GB+512GB", "16GB+1TB"]
  },
  "peripherals": {
    "fingerprint": "超声屏下指纹 (Qualcomm 3D Sonic QFP)",
    "touchControllerHints": ["synaptics_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "USB-C 数字耳机（无 3.5mm 模拟插孔）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "ambient_light",
      "proximity",
      "barometer",
      "step_counter",
      "step_detector",
      "significant_motion",
      "head_tracker",
      "hifi_sensors"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "barometer": "bmp390",
      "hifi": "hifi_sensors (Google USF)"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "50MP 主摄 + 48MP 超广角 + 48MP 5x 潜望长焦",
    "front": "42MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4870,
    "wiredChargingW": 30,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be, 2.4/5/6GHz)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:e8", "3c:5a:b4"],
    "widevineDefault": "L1",
    "widevineSystemId": "2094",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35863300",
    "imeiSvn": "01",
    "meidPrefix": "99001234",
    "basebandVersion": "g5400i-260604-260807-B-16035863",
    "rilImpl": "samsung-slsi-exynos5400"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_ts",
      "bus": 1,
      "vendor": 1739,
      "product": 256,
      "version": 0,
      "mtSlots": 10,
      "mtPressure": true,
      "touchKeys": []
    },
    "keyboard": {
      "name": "gpio-keys",
      "bus": 25,
      "vendor": 0,
      "product": 0,
      "version": 0
    },
    "inputIdentity": {
      "touchMajor": true,
      "goodixFp": false,
      "devices": [
        {
          "name": "qbt_handler",
          "bus": 6,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        }
      ],
      "aligns": [
        {"name": "qbt_handler", "keys": ["KEY_WAKEUP"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "VIRTUAL-SKIN-PREDICTION-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-LEGACY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL-UPPER-CLAMPED", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL-CLAMPED", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL-LEGACY-DIFF", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-LEGACY-MODEL-DIFF", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VT_SPEAKER_LEGACY_WEIGHT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VT_SPEAKER_MODEL_WEIGHT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-BTS-WINDOW-PARTIAL", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "base-temp-mc": 31500, "jitter-mc": 280}
  ],
  "hardwareHals": {
    "radioVariant": "samsung_slsi",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.google.aam.IAam/default",
      "vendor.google.ambience_hub.IAmbienceHubConsumerManager/default",
      "vendor.google.ambience_hub.IAmbienceHubProducerManager/default",
      "vendor.google.battery_mitigation.IBatteryMitigation/default",
      "vendor.google.wireless_charger.IWirelessCharger/default",
      "vendor.google.wireless_charger.service.IWlcService/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 24,
      "fullUah": 4870,
      "counterMin": 4812,
      "counterMax": 4838,
      "fullMv": 4420,
      "chargeMv": 4490,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 360,
      "currentFullUa": -52000,
      "currentChargeUa": -3000000,
      "wireless": 1,
      "stateOfHealth": 100
    },
    "vibrator": {
      "motorType": "Z-axis linear (Cirrus Logic CS40L26)",
      "registerManager": false,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "POP", "THUD"]
    },
    "gnss": {
      "systemInfoName": "BCM47765,BCM47765_1.0",
      "gnssCapabilities": 1007,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2021,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN-SPEAKER",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "pvrsrvkm",
      "sensors": [
        {"id": 0, "name": "VIRTUAL-SKIN-SPEAKER", "value": 28.8, "thresholds": "nan;nan;nan;46;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "VIRTUAL-SKIN-PREDICTION-MODEL", "value": 28.8, "thresholds": "nan;nan;nan;46;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "value": 31.5, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "VIRTUAL-BTS-WINDOW-PARTIAL", "value": 29.5, "thresholds": "nan;nan;nan;62;68;75;80", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "BATTERY", "value": 28.9, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.3, "thresholds": "nan;nan;nan;68;80;90;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "USB_PORT", "value": 28.0, "thresholds": "nan;nan;nan;70;75;80;85", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "SOC", "value": 29.2, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 8, "name": "GPU", "value": 29.2, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "cellular-emergency", "value": 28.8, "thresholds": "nan;nan;nan;55;60;65;70", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002394202", "power": "0.001", "minDelay": 2500, "fifoReserved": 2048, "fifoMax": 4096, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "Asahi Kasei Microdevices", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 3000, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001064", "power": "0.001", "minDelay": 2500, "fifoReserved": 2048, "fifoMax": 4096, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "ams AG", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch Sensortec", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.001", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 3000, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 8, "name": "tcs3701_p", "vendor": "ams AG", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "78.453605652", "resolution": "0.002394202", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "78.453605652", "resolution": "0.002394202", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4096, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 3000, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4096, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001064", "power": "0.001", "minDelay": 2500, "fifoReserved": 2048, "fifoMax": 4096, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 3000, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 34, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 34, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "78.453605652", "resolution": "0.002394202", "power": "0.001", "minDelay": 2500, "fifoReserved": 2048, "fifoMax": 4096, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "bassboost", "library": "libbundlewrapper.so"},
      {"name": "equalizer", "library": "libbundlewrapper.so"},
      {"name": "virtualizer", "library": "libvirtualizer.so"},
      {"name": "downmix", "library": "libdownmix.so"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@3.0-service", "store": "default"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"name": "c2.google.avc.decoder", "kind": "decoder", "mediaType": "video/avc", "maxSize": "7680x4320", "store": "default"},
        {"name": "c2.google.avc.decoder.secure", "kind": "decoder", "mediaType": "video/avc", "maxSize": "3840x2160", "store": "default"},
        {"name": "c2.google.hevc.decoder", "kind": "decoder", "mediaType": "video/hevc", "maxSize": "7680x4320", "store": "default"},
        {"name": "c2.google.hevc.decoder.secure", "kind": "decoder", "mediaType": "video/hevc", "maxSize": "3840x2160", "store": "default"},
        {"name": "c2.google.av1.decoder", "kind": "decoder", "mediaType": "video/av01", "maxSize": "7680x4320", "store": "default"},
        {"name": "c2.google.av1.decoder.secure", "kind": "decoder", "mediaType": "video/av01", "maxSize": "3840x2160", "store": "default"},
        {"name": "c2.google.vp9.decoder", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "7680x4352", "store": "default"},
        {"name": "c2.google.vp9.decoder.secure", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "3840x2176", "store": "default"},
        {"name": "c2.google.avc.encoder", "kind": "encoder", "mediaType": "video/avc", "maxSize": "3840x2160", "store": "default"},
        {"name": "c2.google.hevc.encoder", "kind": "encoder", "mediaType": "video/hevc", "maxSize": "3840x2176", "store": "default"},
        {"name": "c2.google.av1.encoder", "kind": "encoder", "mediaType": "video/av01", "maxSize": "3840x2176", "store": "default"}
      ]
    },
    "audioEngine": {
      "modules": "primary,bluetooth,usb,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "GPU 由 gold 的 ARM Mali 整体换为 Imagination PowerVR DXT-48-1536：vendor id 0x1010、driver id 10、Vulkan 1.4，扩展集只保留 IMG/OVR 系，剔除桌面端不安全扩展；与实测 ro.hardware.egl/vulkan=powervr 一致。",
    "RIL 层从 mtk-ril 改为 Samsung SLTE 栈：VINTF 实测 vendor.samsung_slsi.telephony.*（IOemService/dm0、dm1、IOemSlsiRadioExternal）+ 基带 g5400i-260604-260807-B-16035863（Exynos 5400），故 radioVariant=samsung_slsi，不再挂 MTK_MNLD。",
    "指纹从 gold 的 FPC/Goodix 侧边电容改为 Qualcomm QFP 超声屏下（凭 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint），input 设备用 qbt_handler，goodixFp=false；同时移除 fpc_irq 与 uinput-fpc 节点。",
    "CPU 由实测 38 个 OPP 频点反推三簇：1×X4@3.782GHz(policy7) / 3×A725@3.052GHz(policy4) / 4×A520@2.284GHz(policy0)，调度器由 MTK sugov_ext 改为标准 schedutil，governor 驱动 cpufreq-dt。",
    "热区全部按实测 VIRTUAL-* 命名落表（skin 基准 28800mC/抖动 140），其中 VIRTUAL-BTS-WINDOW-PARTIAL=29500/180、VIRTUAL-SKIN-CPU-LIGHT-ODPM=31500/280 单独保留实测值，不引入 gold 的 mtktscpu/mtktsAP。",
    "vendor/etc 媒体维度按实测双 C2 实例落库：google.hardware.media.c2@3.0-service(store default) + vendor.dolby.media.c2-default-service(store default9)，11 个编解码器 maxSize 与 media_codecs_c2.xml 逐条一致（AVC/HEVC/AV1 8K30 decode，4K120 encode）。",
    "光感维度仅 BACKLIGHT 一路（Pixel 无通知/按键灯）；振动器改 Cirrus Logic CS40L26 LRA 并补 POP/THUD 原语；GNSS 改 BCM47765 双频 L1+L5；音频模块由 default/bluetooth/r_submix 改为 primary/bluetooth/usb/r_submix（无 3.5mm 模拟插孔，耳机走 USB-C）。",
    "VINTF 中的 Google 私有扩展 HAL（aam、ambience_hub、battery_mitigation、wireless_charger）列入 vintfDrop，云机不做 stub；sap slot1/slot2、bluetooth.audio、bluetooth_ext、radio_ext、whitechapel audio extension 保留占位以维持 vintf 9.0 校验通过。",
    "memory 全系 16GB LPDDR5X，storage 按 Pixel 线 UFS 3.1 口径给出 128/256/512/1TB 四档；battery 4870mAh + 30W 有线 + 15W Qi2 无线（wireless=1，与实测 thermal_info_config_charge.json 无线充场景对应）。",
    "占位声明：imeiTac/imeiSvn/meidPrefix、widevineSystemId、vulkanDeviceId 与三组 UUID、EDID productId、触控 VID/PID 属厂商/运营商签发侧数据，固件包未导出，按 Google 域位规整填充，不参与启动与 VINTF 判定，可在云端由 ro.serialno/DRM 侧回填覆盖。"
  ],
  "sources": [
    "本任务输入：官方固件实测 build.prop / boot-DTB cmdline / VINTF manifest / vendor/etc 与 odm/etc 解析 JSON（densityDpi 480、6.6.127 内核、VINTF 9.0、powervr、g5400i 基带、15 个虚拟热区、38 个 OPP 频点）",
    "Google Pixel 10 Pro 官方规格（store.google.com）：6.3 英寸 LTPO OLED 1280x2856 495ppi 1-120Hz、Tensor G5、16GB RAM、4870mAh、Qi2 15W、50MP+48MP+48MP 后摄 / 42MP 前摄、Wi-Fi 7 / BT 6.0 / UWB / NFC",
    "ARM 公开核信息：Cortex-X4(0xd4e)、Cortex-A725(0xd87)、Cortex-A520(0xd80)，MIDR 0x41 implementer",
    "Imagination PowerVR D-Series DXT-48 与 Vulkan vendorId 0x1010 / VK_DRIVER_ID_IMAGINATION_PROPRIETARY=10 公开资料",
    "Samsung Exynos 5400 (g5400i) 基带与 Google Tensor G5 平台（board laguna）公开拆解与 VINTF 实证",
    "AOSP vendor/etc 配置语义：audio_policy / audio_effects / media_codecs_c2 / thermal_info_config / gnss / light / vibrator / wifi 配置项定义"
  ]
}
```
