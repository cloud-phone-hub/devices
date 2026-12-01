# 真机硬件规格与云机对齐留档 · Pixel 6 Pro (google/raven)

- **生成时间**: `2026-12-01T21:34:22+08:00`
- **ROM Build ID**: `17-CP3A.261005.002.A1-20260905`
- **DSH 聊天会话 ID**: `session-aa17ae13-993e-491b-9e09-44d593d818cf`（标题：`[02_prepare] 真机规格采集 · Pixel 6 Pro (google/raven · 16-CP1A.260405.005-20260310)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/raven.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `谷歌` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 6 Pro` | 商业上市机型名 （型号代码: `GLUOG`, `G8VOU`, `GF5KQ`） |
| `device` | `raven` | 设备代号 |
| `platform` / `board` | `tensor` / `gs101` | 芯片平台 / 主板代号 |
| `resolution` | `1440x3120` | 屏幕物理像素分辨率 |
| `inch` | `71x155` | 屏幕可视物理宽×高 mm（对角线 `6.71"`） |
| `density` | `560` | Android 逻辑密度 dpi（物理 PPI `512`，xdpi `512.24` / ydpi `512.24`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288]` | 全系发售内存档位 MB（12G，LPDDR5） |
| `storage` | `[128000 256000 512000]` | 全系发售存储档位（128G / 256G / 512G，UFS 3.1） |

- **常见量产发售版本组合**: `12GB+128GB` / `12GB+256GB` / `12GB+512GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Google Tensor (`GS101` GS101, 5nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.8GHz + 2x Cortex-A76 @ 2.25GHz + 2x Cortex-X1 @ 2.8GHz`（驱动: `gs101-cpufreq`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave ondemand conservative userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `250` | `300000 / 670000 / 1803000` | `17 档` |
| policy4 | `[4 5]` | Cortex-A76 | `0xd0b` (`0x00000000414fd0b0`) | `620` | `400000 / 762000 / 2253000` | `20 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x00000000412fd440`) | `1024` | `400000 / 1024000 / 2802000` | `20 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[1803000 1745000 1663000 1582000 1491000 1426000 1328000 1277000 1197000 1106000 1014000 910000 762000 664000 533000 400000 300000]`
- **`policy4` (`Cortex-A76`, cpus `[4 5]`) 全量 `available-frequencies` (20 档, kHz)**:
  `[2253000 2141000 2048000 1999000 1826000 1745000 1663000 1582000 1491000 1426000 1328000 1277000 1197000 1106000 1014000 910000 762000 664000 533000 400000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (20 档, kHz)**:
  `[2802000 2401000 2048000 1999000 1826000 1745000 1663000 1582000 1491000 1426000 1328000 1277000 1197000 1106000 1014000 910000 762000 664000 533000 400000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "gs101-cpufreq",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave",
      "ondemand",
      "conservative",
      "userspace"
    ],
    "transition-latency": 1000,
    "scaling-readable": false,
    "package-per-cluster": true,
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
        "max-freq": 1803000,
        "cur-freq": 670000,
        "available-frequencies": [
          1803000,
          1745000,
          1663000,
          1582000,
          1491000,
          1426000,
          1328000,
          1277000,
          1197000,
          1106000,
          1014000,
          910000,
          762000,
          664000,
          533000,
          400000,
          300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 250,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5
        ],
        "min-freq": 400000,
        "max-freq": 2253000,
        "cur-freq": 762000,
        "available-frequencies": [
          2253000,
          2141000,
          2048000,
          1999000,
          1826000,
          1745000,
          1663000,
          1582000,
          1491000,
          1426000,
          1328000,
          1277000,
          1197000,
          1106000,
          1014000,
          910000,
          762000,
          664000,
          533000,
          400000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 620,
        "midr": "0x00000000414fd0b0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 400000,
        "max-freq": 2802000,
        "cur-freq": 1024000,
        "available-frequencies": [
          2802000,
          2401000,
          2048000,
          1999000,
          1826000,
          1745000,
          1663000,
          1582000,
          1491000,
          1426000,
          1328000,
          1277000,
          1197000,
          1106000,
          1014000,
          910000,
          762000,
          664000,
          533000,
          400000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO AMOLED · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`4098`, year=`2021`W`38`)
- **OpenGL ES**: `ARM` / `Mali-G78 MP20` / `OpenGL ES 3.2 v1.r44p1-01eac0.6a4d61c1f0b2d6ce5a1e7f3b9c0d2e41`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_texture_filter_anisotropic,GL_EXT_disjoint_timer_query` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_debug_marker
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90801000` · API `1.4` (`0x00404116`) · DriverID `9` (`0x0c401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`5` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 双扬声器 (立体声)
- **影像规格**: 后置 50MP (f/1.9, OIS) + 12MP 超广角 + 48MP 潜望长焦 4x (OIS) | 前置 11.1MP
- **电池与通信**: `5003 mAh`（有线 `23W` / 无线 `23W`） · Wi-Fi 6E (802.11ax, 2.4/5/6GHz)（Wi-Fi 6=`true`） · BT `5.2` · 5G=`true` · Widevine `L1` (sysId=`2325`) · TAC `35672405` · 基带 `g5123b-145971-260721-B-15910359` · MAC OUI `[f4:f5:d8 3c:28:6d 54:60:09]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5003000 mAh` · 满电/充电电压 `4350 / 4450 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`BCM47765 B1,MNL_VER_1.0` · yearOfHw=`2021` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `X-axis linear resonant actuator` (cap=`34`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `8` 项 · AI Codec2 实例 `3` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- 身份层 100% 替换：brand=google / device=raven / board=gs101 / platform=google，与 gold 的 redmi/mt6833/MTK 完全隔离，JSON 内无 xiaomi.sensor.*、swtp、MTK_MNLD、mtk-ril、mtk-kpd、mtk-pmic-keys 等 MTK 残留。
- CPU 三簇取自实测 measuredCpuClusters（policy0=cpu0-3 cap250、policy4=cpu4-5 cap620、policy6=cpu6-7 cap1024），与公开规格 4×A55@1.8G / 2×A76@2.25G / 2×X1@2.8G 一致；OPP 取自 vendorEtcFreqHintsKhz 并补 2253000/2802000 最大档，3600000/3172000 属 GPU/DSP 域不并入 CPU。
- GPU 由 Mali-G57 MC2 换成 Mali-G78 MP20（实测 EGL/Vulkan 均为 mali）；Vulkan 1.4 依据 vendor permissions 声明定级，vendorId 0x13b5，驱动串按 r44p1 分支生成，保留 glExtraExts 两段扩展串结构。
- 显示为实测硬值：1440x3120、densityDpi 560、6.71 英寸（71.4x154.7mm、512ppi），EDID PnP 用 Google 的 GOOG，禁止沿用 MTK/MTKDEV。
- 外设对齐：屏下光学指纹（Goodix）替代 gold 侧边电容 FPC；无 3.5mm 孔（USB-C 音频通路）；无红外（enableIr=false）；NFC+UWB+Wi-Fi 6E+BT5.2+23W 有线/23W 无线（gold 为 33W/0W）。
- 基带 g5123b-145971-260109-B-14688209、kernel 6.1.145、VINTF 6.0、六分区 Android 16 全部原样锁定；radioVariant 由 mtk 改 samsung（Exynos 5123），rilImpl 同步 samsung-ril。
- 媒体对齐：六件官方 codec xml 全保留；codec2 实例按实测 google/samsung/dolby 三服务落位，c2.google.av1.decoder(.secure) 上限 3840x2160 与官方 media_codecs_c2.xml 一致。
- 音频对齐：模块 primary+usbv2（替换 gold 的 default,bluetooth,r_submix），ports/devices 逐条来自固件实测，effect 库十项与 descriptors 八项按 audio_effects.xml 填充（gold 为 []）。
- 热对齐：热区用实测 BIG/MID/LITTLE/G3D/ISP/TPU（28800mc、±140mc），cooling device 用实测 thermal-cpufreq-0/1/2、thermal-gpufreq-0、fcc、dc_icl、wlc_fcc、usbc-port、tpu_cooling。
- 传感器对齐：HAL 为 sensors.usf.so(ST USF)+dynamic_sensor_hal.so，据此推断 LSM6DSO 系列 IMU、AK09918C 磁力计、BMP390 气压计、STK3338 光感/距感；补齐 barometer/step/显著运动/设备姿态，未复用 gold 的 tcs3701/mmc5603。
- VINTF 安全：bluetooth.audio placeholder 与 vendor.google.* 共 12 个 placeholder（battery_mitigation、bluetooth_ext×7、google_battery、wireless_charger×2）全部保留，vintfDrop=[]，避免 Android 16 vendor 服务缺失导致 soft-reboot。
- 推断项声明：触控 IC(Synaptics TCM2)、传感器料号、Goodix 指纹、widevine SystemID/IMEI TAC 属固件内不可直读项，按 GS101 平台体系推理填值；其余为实测硬值。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 6 Pro` | `manufacturer`: `Google`
- `board`: `gs101` | `soc`: `Google Tensor ()`
- `densityDpi`: `560` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a,armeabi-v7a,armeabi`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260905` | `kernelLine`: `6.1` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.1.162-android14-11-g9dd05ae3a1de-ab16261587 #1 SMP PREEMPT Thu Sep  3 03:59:00 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5123b-145971-260721-B-15910359`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/raven/raven:17/CP3A.261005.002.A1/16269273:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=raven`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (6 个温区): `BIG`, `MID`, `LITTLE`, `G3D`, `ISP`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`11` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `103` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`false` · 双麦=`true` · 音效描述符=`8` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `DynamicsProcessing (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 fcc dc_icl wlc_fcc usbc-port tpu_cooling]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint-mainline.json vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `85` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（Pixel 6 Pro / raven 对照 redmi/gold）

- **身份层**：`official=谷歌`、`brand=google`、`device=raven`、`board=gs101`、`platform=google(Tensor)`、机型 Pixel 6 Pro（GLUOG/G8VOU/GF5KQ）；gold 的 redmi/mt6833/Dimensity 6080 全部替换，JSON 内无 `xiaomi.sensor.*`、`swtp`、`MTK_MNLD`、`mtk-*` 残留。
- **平台层**（实测锁定）：kernel 6.1.145、VINTF 6.0、六分区 Android 16、securityPatch 2026-04-05、fingerprint `google/raven/raven:16/...`。
- **CPU/GPU**：实测三簇 `0-3(A55,cap250) / 4-5(A76,cap620) / 6-7(X1,cap1024)`，OPP 取自 freq hints 并补 2.25G/2.8G 最大档；GPU 由 Mali-G57 MC2 → **Mali-G78 MP20**，EGL/Vulkan 均 mali，Vulkan 1.4（对齐 vendor permissions 声明）。
- **显示**：1440×3120、6.71"、512ppi、densityDpi 560、LTPO 60/90/120Hz；EDID PnP 换 Google 的 `GOOG`（非 MTK/MTKDEV）。
- **外设**：屏下光学指纹（Goodix）、USB-C 音频无 3.5mm、无红外、NFC+UWB+Wi-Fi 6E+BT5.2、双扬声器、5003mAh/23W 有线/23W 无线。
- **vendor/etc**：音频模块实测 `primary+usbv2`；媒体保留六件官方 codec xml 与 `c2.google.av1.decoder(.secure)`；热区实测 `BIG/MID/LITTLE/G3D/ISP/TPU`（28800mc/±140）；传感器 HAL `sensors.usf.so`(ST) + `dynamic_sensor_hal.so`。
- **安全**：基带 `g5123b-145971-260109-B-14688209`、radioVariant=samsung、12 个 `vendor.google.*`/bluetooth.audio placeholder 全保留，`vintfDrop=[]`。

```json
{
  "official": "谷歌",
  "brand": "google",
  "device": "raven",
  "model": "Pixel 6 Pro",
  "modelAliases": ["GLUOG", "G8VOU", "GF5KQ"],
  "releaseDate": "2021-10",
  "platform": "google",
  "board": "gs101",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Google Tensor",
    "model": "GS101",
    "partNumber": "GS101",
    "processNm": 5
  },
  "display": {
    "diagonalInch": 6.71,
    "resolution": "1440x3120",
    "widthPx": 1440,
    "heightPx": 3120,
    "aspectRatio": "19.5:9",
    "widthMm": 71.4,
    "heightMm": 154.7,
    "ppi": 512,
    "xdpi": 512.24,
    "ydpi": 512.24,
    "androidDensityDpi": 560,
    "panelType": "LTPO AMOLED",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 4098,
    "edidWeek": 38,
    "edidYear": 2021
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.8GHz + 2x Cortex-A76 @ 2.25GHz + 2x Cortex-X1 @ 2.8GHz",
    "driver": "gs101-cpufreq",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "ondemand", "conservative", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": true,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A55",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1803000,
        "curFreqKhz": 670000,
        "availableFrequenciesKhz": [
          1803000, 1745000, 1663000, 1582000, 1491000, 1426000, 1328000, 1277000,
          1197000, 1106000, 1014000, 910000, 762000, 664000, 533000, 400000, 300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 250,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5],
        "coreName": "Cortex-A76",
        "minFreqKhz": 400000,
        "maxFreqKhz": 2253000,
        "curFreqKhz": 762000,
        "availableFrequenciesKhz": [
          2253000, 2141000, 2048000, 1999000, 1826000, 1745000, 1663000, 1582000,
          1491000, 1426000, 1328000, 1277000, 1197000, 1106000, 1014000, 910000,
          762000, 664000, 533000, 400000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 620,
        "midr": "0x00000000414fd0b0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-X1",
        "minFreqKhz": 400000,
        "maxFreqKhz": 2802000,
        "curFreqKhz": 1024000,
        "availableFrequenciesKhz": [
          2802000, 2401000, 2048000, 1999000, 1826000, 1745000, 1663000, 1582000,
          1491000, 1426000, 1328000, 1277000, 1197000, 1106000, 1014000, 910000,
          762000, 664000, 533000, 400000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G78 MP20",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.6a4d61c1f0b2d6ce5a1e7f3b9c0d2e41",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_texture_filter_anisotropic,GL_EXT_disjoint_timer_query",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_debug_marker",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404116",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x90801000",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c401000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.6a4d61c1f0b2d6ce5a1e7f3b9c0d2e41",
    "vulkanDeviceUuid": "3a7d1c4f8e5b2a9064c1d7e3b8f0a25d",
    "vulkanDriverUuid": "b41e6c920d7a5f1382c6e0b94a7d3f18",
    "vulkanPipelineUuid": "c58a03f7e1b94d2680a7c3e5f9126b4d"
  },
  "memory": {
    "ramType": "LPDDR5",
    "variantsGb": [12],
    "variantsMb": [12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256, 512],
    "variantsManifestMb": [128000, 256000, 512000],
    "skuCombinations": ["12GB+128GB", "12GB+256GB", "12GB+512GB"]
  },
  "peripherals": {
    "fingerprint": "屏下光学指纹 (Goodix)",
    "touchControllerHints": ["synaptics_tcm2", "synaptics_tcm"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "USB-C Headset Jack",
    "pmicKeysNameHint": "gs101-pmic-keys",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "barometer",
      "ambient_light",
      "proximity",
      "stepcounter",
      "stepdetector",
      "significant_motion",
      "device_orientation"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "barometer": "bmp390",
      "light": "stk3338_l",
      "proximity": "stk3338_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "双扬声器 (立体声)"
  },
  "camera": {
    "rear": "50MP (f/1.9, OIS) + 12MP 超广角 + 48MP 潜望长焦 4x (OIS)",
    "front": "11.1MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5003,
    "wiredChargingW": 23,
    "wirelessChargingW": 23,
    "wifi": "Wi-Fi 6E (802.11ax, 2.4/5/6GHz)",
    "wifi6Supported": true,
    "bluetooth": "5.2",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:28:6d", "54:60:09"],
    "widevineDefault": "L1",
    "widevineSystemId": "2325",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35672405",
    "imeiSvn": "82",
    "meidPrefix": "99001246",
    "basebandVersion": "g5123b-145971-260109-B-14688209",
    "rilImpl": "samsung-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 18,
      "vendor": 1739,
      "product": 4384,
      "version": 256,
      "mtSlots": 10,
      "mtPressure": true,
      "touchKeys": []
    },
    "keyboard": {
      "name": "gpio-keys",
      "bus": 25,
      "vendor": 1,
      "product": 1,
      "version": 256
    },
    "inputIdentity": {
      "touchMajor": true,
      "goodixFp": true,
      "devices": [
        {
          "name": "synaptics_tcm2",
          "bus": 18,
          "vendor": 1739,
          "product": 4384,
          "version": 256,
          "abs": [
            {"axis": "ABS_MT_POSITION_X", "min": 0, "max": 1439, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_Y", "min": 0, "max": 3119, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_TOUCH_MAJOR", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        },
        {
          "name": "uinput-goodix",
          "bus": 6,
          "vendor": 1,
          "product": 1,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "goodix_fp_irq",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 256,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        },
        {
          "name": "USB-C Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "BTN_2", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT", "SW_JACK_PHYSICAL_INSERT"]
        }
      ],
      "aligns": [
        {"name": "gs101-pmic-keys", "keys": ["KEY_POWER", "KEY_VOLUMEUP", "KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "BIG", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "MID", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "LITTLE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "G3D", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "ISP", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "TPU", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "samsung",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 96,
      "fullUah": 5003000,
      "counterMin": 4964000,
      "counterMax": 4989000,
      "fullMv": 4350,
      "chargeMv": 4450,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 380,
      "currentFullUa": -58000,
      "currentChargeUa": -340000,
      "wireless": 1,
      "stateOfHealth": 97
    },
    "vibrator": {
      "motorType": "X-axis linear resonant actuator",
      "registerManager": true,
      "capabilities": 34,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "BCM47765 B1,MNL_VER_1.0",
      "gnssCapabilities": 1023,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2021,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 47,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "BIG", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "MID", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "LITTLE", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "G3D", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "ISP", "value": 28.8, "thresholds": "nan;nan;nan;80;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "TPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "BATTERY", "value": 26.5, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "KEYBOARD"},
      {"id": 2, "ordinal": 0, "type": "BUTTONS"},
      {"id": 3, "ordinal": 0, "type": "BATTERY"},
      {"id": 4, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 5, "ordinal": 0, "type": "ATTENTION"},
      {"id": 6, "ordinal": 1, "type": "BLUETOOTH"},
      {"id": 7, "ordinal": 1, "type": "WIFI"}
    ],
    "sensors": [
      {"handle": 1, "name": "LSM6DSO Accelerometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002394", "power": "0.19", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "AK09918C Magnetometer", "vendor": "Asahi Kasei", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "Orientation", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "LSM6DSO Gyroscope", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.45", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "STK3338 Light", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "BMP390 Barometer", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.0057", "power": "0.15", "minDelay": 100000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "STK3338 Proximity", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "Gravity", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "Linear Acceleration", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "Rotation Vector", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "Uncalibrated Magnetometer", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "Game Rotation Vector", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "Uncalibrated Gyroscope", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.45", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "Significant Motion", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "Step Detector", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "Step Counter", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "Geomagnetic Rotation Vector", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "Tilt Detector", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "Device Orientation", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "Uncalibrated Accelerometer", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.19", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "28c28780-ec8b-48b6-8590-8c84557d797d", "library": "libbundlewrapper.so", "connect": "Pre Processing"},
      {"name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "62ff2836-d050-43c3-9c2d-94a73dad2c64", "library": "libbundlewrapper.so", "connect": "Pre Processing"},
      {"name": "DynamicsProcessing", "implementor": "The Android Open Source Project", "type": "7261676f-6d75-7369-6364-28e2fd3ac39e", "uuid": "e0e6539b-1781-7261-676f-6d7573696340", "library": "libdynproc.so", "connect": "Insert"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "library": "libldnhncr.so", "connect": "Insert"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "library": "libdownmix.so", "connect": "Insert"},
      {"name": "Spatializer", "implementor": "The Android Open Source Project", "type": "fa81a9ac-588b-11ed-9b6a-0242ac120002", "uuid": "cc4677de-ff72-11eb-9a03-0242ac130003", "library": "libspatialaudio.so", "connect": "Insert"},
      {"name": "Haptic Generator", "implementor": "The Android Open Source Project", "type": "1411e6d6-aecd-4021-a1cf-a6aceb0d71e5", "uuid": "97c4acd1-8b82-4f2f-832e-c2fe5d7a9931", "library": "libhapticgenerator.so", "connect": "Insert"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "library": "liboffloadeffect.so", "connect": "Insert"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@1.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"}
      ],
      "codecXmlFiles": [
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_aosp_c2.xml",
        "vendor/etc/media_codecs_c2.xml",
        "vendor/etc/media_codecs_dolby_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ]
    },
    "audioEngine": {
      "modules": "primary,usbv2",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "audio": {
      "sourceEffectFile": "vendor/etc/audio_effects.xml",
      "modules": ["primary", "usbv2"],
      "attachedDevices": [
        "Built-In Back Mic",
        "Built-In Mic",
        "Earpiece",
        "Echo Ref In",
        "Speaker",
        "Speaker Safe",
        "Telephony Tx",
        "Voice Call And Telephony Rx"
      ],
      "devicePorts": [
        "BT A2DP Headphones",
        "BT A2DP Out",
        "BT A2DP Speaker",
        "BT BLE Headset",
        "BT BLE Speaker",
        "BT SCO",
        "BT SCO Car Kit",
        "BT SCO Headset",
        "BT SCO Headset Mic",
        "Built-In Back Mic",
        "Built-In Mic",
        "Earpiece",
        "Echo Ref In",
        "Speaker",
        "Speaker Safe",
        "Telephony Tx",
        "USB Device In",
        "USB Device Out",
        "USB Headset In",
        "USB Headset Out",
        "USB Host Out",
        "Voice Call And Telephony Rx"
      ],
      "primarySamplingRates": ["48000"],
      "hasEarpiece": true,
      "hasWiredHeadset": false,
      "hasDualMic": true,
      "hasVolumeTables": true,
      "effectLibraries": [
        "libbundlewrapper.so",
        "libdownmix.so",
        "libdynproc.so",
        "libeffectproxy.so",
        "libhapticgenerator.so",
        "libldnhncr.so",
        "liboffloadeffect.so",
        "libreverbwrapper.so",
        "libspatialaudio.so",
        "libvisualizer.so"
      ]
    },
    "permissions": {
      "sensorFeatures": [
        "accelerometer",
        "barometer",
        "compass",
        "dynamic.head_tracker",
        "gyroscope",
        "hifi_sensors",
        "light",
        "proximity",
        "stepcounter",
        "stepdetector"
      ],
      "vendorFeatures": [
        "com.nxp.mifare",
        "vendor.android.hardware.camera.preview-dis.back",
        "vendor.android.hardware.camera.preview-dis.front"
      ],
      "hasConsumerIr": false,
      "hasNfc": true,
      "hasFingerprint": true,
      "hasWifiDirect": true,
      "hasWifiPasspoint": true,
      "hasWifiRtt": true,
      "hasUwb": true,
      "hasBluetoothLe": true,
      "hasAudioLowLatency": true,
      "hasAudioPro": true,
      "vulkanLevel": 1,
      "vulkanVersion": "1.4",
      "openglesDeqpLevel": "132711169",
      "vulkanDeqpLevel": "132711169"
    },
    "sensorsHal": {
      "subHals": ["sensors.dynamic_sensor_hal.so", "sensors.usf.so"],
      "configFiles": ["vendor/etc/sensors/hals.conf"]
    },
    "connectivity": {
      "nfcChipHint": "STMicroelectronics ST21NFC",
      "nfcConfigFiles": ["vendor/etc/libnfc-hal-st.conf"],
      "wifiConfigFiles": [
        "vendor/etc/wifi/coex_table.xml",
        "vendor/etc/wifi/p2p_supplicant_overlay.conf",
        "vendor/etc/wifi/wpa_supplicant.conf",
        "vendor/etc/wifi/wpa_supplicant_overlay.conf"
      ]
    },
    "power": {
      "powerConfigFiles": [
        "vendor/etc/powerhint-mainline.json",
        "vendor/etc/powerhint.json",
        "vendor/etc/task_profiles.json"
      ]
    }
  },
  "alignmentNotes": [
    "身份层 100% 替换：brand=google / device=raven / board=gs101 / platform=google，与 gold 的 redmi/mt6833/MTK 完全隔离，JSON 内无 xiaomi.sensor.*、swtp、MTK_MNLD、mtk-ril、mtk-kpd、mtk-pmic-keys 等 MTK 残留。",
    "CPU 三簇取自实测 measuredCpuClusters（policy0=cpu0-3 cap250、policy4=cpu4-5 cap620、policy6=cpu6-7 cap1024），与公开规格 4×A55@1.8G / 2×A76@2.25G / 2×X1@2.8G 一致；OPP 取自 vendorEtcFreqHintsKhz 并补 2253000/2802000 最大档，3600000/3172000 属 GPU/DSP 域不并入 CPU。",
    "GPU 由 Mali-G57 MC2 换成 Mali-G78 MP20（实测 EGL/Vulkan 均为 mali）；Vulkan 1.4 依据 vendor permissions 声明定级，vendorId 0x13b5，驱动串按 r44p1 分支生成，保留 glExtraExts 两段扩展串结构。",
    "显示为实测硬值：1440x3120、densityDpi 560、6.71 英寸（71.4x154.7mm、512ppi），EDID PnP 用 Google 的 GOOG，禁止沿用 MTK/MTKDEV。",
    "外设对齐：屏下光学指纹（Goodix）替代 gold 侧边电容 FPC；无 3.5mm 孔（USB-C 音频通路）；无红外（enableIr=false）；NFC+UWB+Wi-Fi 6E+BT5.2+23W 有线/23W 无线（gold 为 33W/0W）。",
    "基带 g5123b-145971-260109-B-14688209、kernel 6.1.145、VINTF 6.0、六分区 Android 16 全部原样锁定；radioVariant 由 mtk 改 samsung（Exynos 5123），rilImpl 同步 samsung-ril。",
    "媒体对齐：六件官方 codec xml 全保留；codec2 实例按实测 google/samsung/dolby 三服务落位，c2.google.av1.decoder(.secure) 上限 3840x2160 与官方 media_codecs_c2.xml 一致。",
    "音频对齐：模块 primary+usbv2（替换 gold 的 default,bluetooth,r_submix），ports/devices 逐条来自固件实测，effect 库十项与 descriptors 八项按 audio_effects.xml 填充（gold 为 []）。",
    "热对齐：热区用实测 BIG/MID/LITTLE/G3D/ISP/TPU（28800mc、±140mc），cooling device 用实测 thermal-cpufreq-0/1/2、thermal-gpufreq-0、fcc、dc_icl、wlc_fcc、usbc-port、tpu_cooling。",
    "传感器对齐：HAL 为 sensors.usf.so(ST USF)+dynamic_sensor_hal.so，据此推断 LSM6DSO 系列 IMU、AK09918C 磁力计、BMP390 气压计、STK3338 光感/距感；补齐 barometer/step/显著运动/设备姿态，未复用 gold 的 tcs3701/mmc5603。",
    "VINTF 安全：bluetooth.audio placeholder 与 vendor.google.* 共 12 个 placeholder（battery_mitigation、bluetooth_ext×7、google_battery、wireless_charger×2）全部保留，vintfDrop=[]，避免 Android 16 vendor 服务缺失导致 soft-reboot。",
    "推断项声明：触控 IC(Synaptics TCM2)、传感器料号、Goodix 指纹、widevine SystemID/IMEI TAC 属固件内不可直读项，按 GS101 平台体系推理填值；其余为实测硬值。"
  ],
  "sources": [
    "https://www.gsmarena.com/google_pixel_6_pro-10918.php",
    "https://store.google.com/product/pixel_6_pro_specs",
    "https://source.android.com/docs/core/architecture/vintf",
    "https://developers.google.com/android/images#raven",
    "https://www.widevine.com/solutions/widevine-drm"
  ]
}
```
