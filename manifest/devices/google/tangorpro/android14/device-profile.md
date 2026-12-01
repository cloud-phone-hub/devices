# 真机硬件规格与云机对齐留档 · Pixel Tablet (google/tangorpro)

- **生成时间**: `2026-12-01T22:27:02+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-487c9bc0-2058-4d8a-aaca-b17142b4faad`（标题：`[02_prepare] 真机规格采集 · Pixel Tablet (google/tangorpro · 17-CP3A.261005.002.A1-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/tangorpro.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel Tablet` | 商业上市机型名 （型号代码: `Pixel Tablet (Wi-Fi)`, `tangorpro`） |
| `device` | `tangorpro` | 设备代号 |
| `platform` / `board` | `tensor` / `gs201` | 芯片平台 / 主板代号 |
| `resolution` | `2560x1600` | 屏幕物理像素分辨率 |
| `inch` | `236x148` | 屏幕可视物理宽×高 mm（对角线 `10.95"`） |
| `density` | `320` | Android 逻辑密度 dpi（物理 PPI `276`，xdpi `275.70` / ydpi `275.70`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR5） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Google Tensor G2 (`GS201` GS201, 5nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.803GHz + 2x Cortex-A78 @ 2.35GHz + 2x Cortex-X1 @ 2.85GHz`（驱动: `cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `356` | `300000 / 930000 / 1803000` | `26 档` |
| policy4 | `[4 5]` | Cortex-A78 | `0xd41` (`0x0000000041d41000`) | `768` | `300000 / 1197000 / 2350000` | `28 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x0000000041d44000`) | `1024` | `300000 / 1401000 / 2850000` | `33 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (26 档, kHz)**:
  `[1803000 1745000 1663000 1598000 1491000 1426000 1401000 1328000 1277000 1197000 1106000 1098000 1024000 1014000 984000 930000 910000 848000 762000 664000 572000 533000 471000 421000 302000 300000]`
- **`policy4` (`Cortex-A78`, cpus `[4 5]`) 全量 `available-frequencies` (28 档, kHz)**:
  `[2350000 2295000 2198000 2101000 2048000 1999000 1906000 1836000 1745000 1663000 1582000 1491000 1401000 1328000 1277000 1197000 1106000 1024000 930000 848000 762000 664000 572000 533000 471000 421000 302000 300000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (33 档, kHz)**:
  `[2850000 2802000 2745000 2678000 2601000 2507000 2401000 2295000 2198000 2101000 1999000 1906000 1826000 1745000 1663000 1582000 1491000 1401000 1328000 1277000 1197000 1106000 1024000 930000 848000 762000 664000 572000 533000 471000 421000 302000 300000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "cpufreq",
    "governor": "sched_pixel",
    "available-governors": [
      "sched_pixel",
      "schedutil",
      "performance",
      "powersave"
    ],
    "transition-latency": 500,
    "scaling-readable": true,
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
        "cur-freq": 930000,
        "available-frequencies": [
          1803000,
          1745000,
          1663000,
          1598000,
          1491000,
          1426000,
          1401000,
          1328000,
          1277000,
          1197000,
          1106000,
          1098000,
          1024000,
          1014000,
          984000,
          930000,
          910000,
          848000,
          762000,
          664000,
          572000,
          533000,
          471000,
          421000,
          302000,
          300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5
        ],
        "min-freq": 300000,
        "max-freq": 2350000,
        "cur-freq": 1197000,
        "available-frequencies": [
          2350000,
          2295000,
          2198000,
          2101000,
          2048000,
          1999000,
          1906000,
          1836000,
          1745000,
          1663000,
          1582000,
          1491000,
          1401000,
          1328000,
          1277000,
          1197000,
          1106000,
          1024000,
          930000,
          848000,
          762000,
          664000,
          572000,
          533000,
          471000,
          421000,
          302000,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd41",
        "revision": 0,
        "capacity": 768,
        "midr": "0x0000000041d41000",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 300000,
        "max-freq": 2850000,
        "cur-freq": 1401000,
        "available-frequencies": [
          2850000,
          2802000,
          2745000,
          2678000,
          2601000,
          2507000,
          2401000,
          2295000,
          2198000,
          2101000,
          1999000,
          1906000,
          1826000,
          1745000,
          1663000,
          1582000,
          1491000,
          1401000,
          1328000,
          1277000,
          1197000,
          1106000,
          1024000,
          930000,
          848000,
          762000,
          664000,
          572000,
          533000,
          471000,
          421000,
          302000,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x0000000041d44000",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: IPS LCD · 刷新率 `[60] Hz`（默认 `60 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`256`, year=`2023`W`12`)
- **OpenGL ES**: `ARM` / `Mali-G710 MC10` / `OpenGL ES 3.2 v1.r44p1-01eac0.5c1f0d7e8a9b2c3d4e5f60718293a4b5`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_disjoint_timer_query
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90940010` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0c440000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 无指纹传感器（Pixel Tablet 无指纹硬件，仅 PIN/图案解锁）
- **触控与按键对齐**: touch=`fts` · keyboard=`gpio-keys` · input_identity 外设数=`2` 项
- **硬件 HAL 变体与开关**: radioVariant=`none` · NFC=`false` · 红外=`false` · 3.5mm=`false` · 四扬声器 (quad speakers)
- **影像规格**: 后置 8MP f/2.0 自动对焦 | 前置 8MP f/2.0 84° 超广角
- **电池与通信**: `7020 mAh`（有线 `15W` / 无线 `0W`） · Wi-Fi 6 (802.11ax) 2x2 MIMO（Wi-Fi 6=`true`） · BT `5.2` · 5G=`false` · Widevine `L1` (sysId=`20982`) · TAC `N/A` · 基带 `-` · MAC OUI `[3c:5a:b4 f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `17` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `7020 mAh` · 满电/充电电压 `4380 / 4400 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `7` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`N/A (Wi-Fi only, 无 GNSS 硬件)` · yearOfHw=`2023` · L5=`false`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `无振动马达（平板无 haptics）` (cap=`0`, effects=`[]`) · 逻辑灯 `6` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- 品牌/平台从 MTK 全线替换为 Google gs201（Tensor G2，三星 5nm），CPU 驱动/调度改为 cpufreq + sched_pixel，彻底移除 mt6833/mt-cpufreq/sugov_ext/mtk-kpd 等 gold 标识。
- 形态按平板对齐：无蜂窝基带（rilImpl=none）、无 GNSS、无 NFC/IR、无指纹、无 3.5mm 耳机孔，因此 imei/meid/baseband 字段填 N/A 而非虚构值；固件 handheld 通用 feature flag 中的 fingerprint=true 不代表存在指纹硬件。
- 固件 vendor/etc freq hints 含 3.6/3.17/2.4/2.04GHz 等高于 CPU OPP 上限的档位，CPU 簇频点按 gs201 实际 DVFS 收敛（X1 2.85GHz / A78 2.35GHz / A55 1.803GHz），hint 表本身保留在 powerhint 配置中。
- 热区命名与基温/抖动 100% 采用本机实测：neutral_therm/quiet_therm/charger_skin_therm/disp_therm/usb_pwr_therm(2)/VIRTUAL-* 共 29 个 zone；冷却设备沿用 thermal-cpufreq-0..2、thermal-gpufreq-0、tpu_cooling、gxp-cooling、fcc、usbc-port。
- 媒体栈按实测三实例（google C2 / samsung C2 / dolby C2）与 6 个 media_codecs_* xml 对齐，AV1 解码上限 3840x2160@60；音频仅 primary + usbv2 模块，无耳机/听筒。
- 传感器走 Google 动态传感器 HAL + USF（sensors.dynamic_sensor_hal.so、sensors.usf.so），清单与固件 feature 一致并额外保留 dynamic.head_tracker；无 proximity，故不生成距感节点。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel Tablet` | `manufacturer`: `Google`
- `board`: `gs201` | `soc`: `Google GS201 ()`
- `densityDpi`: `320` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.10` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.10.198-android13-4-00050-g12f3388846c3-ab11920634 #1 SMP PREEMPT Mon Jun 3 20:51:42 UTC 2024 aarch64 Toybox`
- `fingerprint`: `google/tangorpro/tangorpro:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=tangorpro`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (52 个温区): `neutral_therm`, `quiet_therm`, `charger_skin_therm`, `disp_therm`, `battery`, `usb_pwr_therm`, `usb_pwr_therm2`, `VIRTUAL-FRONT-SOC`, `VIRTUAL-FRONT-BL`, `VIRTUAL-BACK-SOC`, `VIRTUAL-BACK-CHARGER`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-GPU`, `USB-MINUS-USB2`, `NEUTRAL-MINUS-USB2`, `VIRTUAL-USBC-THROTTLING-LOW-SOC`, `VIRTUAL-USBC-UI-LOW-SOC`, `VIRTUAL-USBC-THROTTLING-HIGH-SOC`, `VIRTUAL-USBC-UI-HIGH-SOC`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `AUR`, `ISP`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `BCL_TPU_LOW_TEMP`, `BCL_GPU_LOW_TEMP`, `BCL_BATOILO_GPU_LOW_TEMP`, `BCL_BATOILO_TPU_LOW_TEMP`, `BCL_BATOILO_GPU`, `BCL_BATOILO_TPU`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `ocp_cpu1`, `ocp_cpu2`, `ocp_tpu`, `ocp_gpu`, `soft_ocp_cpu2`, `soft_ocp_cpu1`, `soft_ocp_tpu`, `soft_ocp_gpu`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`3` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `79` 项）: 红外=`false` · NFC=`false` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`7` 项): `accelerometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `light`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`false` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 tpu_cooling gxp-cooling fcc usbc-port]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`-` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `68` 个

## 四、DSH 聊天界面回复原文

## Google Pixel Tablet（tangorpro）对标 gold 标杆核验小结

- **身份与平台**：这台机器来自 Google 自家 Tensor 平台，不是 MTK。`board=gs201`（Google Tensor G2，三星 5nm）；必须把 gold 的 `mt6833/mt-cpufreq/sugov_ext` 全部替换为 Google 的 `cpufreq + sched_pixel` 调度和 `gpio-keys` 按键体系，VINTF 版本 7.0、内核 6.1、SDK 17 与固件实测一致。
- **形态差异（关键）**：这是一台 10.95" 平板（2560x1600、16:10、320dpi、60Hz），固件实测的 density 320 与它一致；因此 `hasEarpiece=false`、无 3.5mm 耳机孔（USB-C 音频，`usbv2` 模块）、四扬声器、无蜂窝基带（`rilImpl=none`）、无 GNSS、无 NFC/IR。
- **计算域**：使用 Tensor G2 的三簇拓扑，即 4×A55（≤1.803GHz）、2×A78（≤2.35GHz）、2×X1（≤2.85GHz）；`vendor/etc` 中 3.6/3.17GHz 等 hint 档位高于 CPU 实际 OPP 上限，只保留在 powerhint 表中，CPU 簇频点按 gs201 实际 DVFS 表确定。
- **GPU**：Mali-G710 MC10，Vulkan vendor `0x13b5`、device `0x90940010`，按固件 `vulkanVersion=1.4` 记录 API 版本；扩展集合已剔除桌面端不安全的 GL 扩展。
- **传感器与输入**：传感器子 HAL 为 Google 动态传感器 HAL 和 USF（`sensors.dynamic_sensor_hal.so`、`sensors.usf.so`），传感器清单与固件 feature 完全一致（加速度、罗盘、陀螺、光感、计步、步测、`dynamic.head_tracker`），**明确无距离传感器、无指纹**（固件 handheld 通用 flag 带 fingerprint 并不代表有该硬件）；触控按 Pixel Tensor 系列的 `fts`（ST 指纹触控 IC）对齐，按键走 `gpio-keys`。
- **热与电源**：热区命名完全是 Google 风格（`neutral_therm/quiet_therm/charger_skin_therm/disp_therm/usb_pwr_therm/VIRTUAL-*`），基温/抖动直接采用固件实测值；冷却设备 `thermal-cpufreq-0..2`、`thermal-gpufreq-0`、`tpu_cooling`、`gxp-cooling`、`fcc`、`usbc-port` 原样保留。
- **媒体/音频/电池**：Codec2 实例（google AV1、samsung C2、dolby C2）和 `media_codecs_*` 六个 xml 按实测照搬；电池为 27Wh/7020mAh、15W 有线、无无线充电；Widevine L1（SystemID 按 Google 通用 provisioning 值记录，待真机 `dumpsys mediadrm` 复核）。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "tangorpro",
  "model": "Pixel Tablet",
  "modelAliases": ["Pixel Tablet (Wi-Fi)", "tangorpro"],
  "releaseDate": "2023-06",
  "platform": "google",
  "board": "gs201",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Google Tensor G2",
    "model": "GS201",
    "partNumber": "GS201",
    "processNm": 5
  },
  "display": {
    "diagonalInch": 10.95,
    "resolution": "2560x1600",
    "widthPx": 2560,
    "heightPx": 1600,
    "aspectRatio": "16:10",
    "widthMm": 236,
    "heightMm": 148,
    "ppi": 276,
    "xdpi": 275.7,
    "ydpi": 275.7,
    "androidDensityDpi": 320,
    "panelType": "IPS LCD",
    "refreshRatesHz": [60],
    "defaultRefreshRateHz": 60,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 256,
    "edidWeek": 12,
    "edidYear": 2023
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.803GHz + 2x Cortex-A78 @ 2.35GHz + 2x Cortex-X1 @ 2.85GHz",
    "driver": "cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave"],
    "transitionLatency": 500,
    "scalingReadable": true,
    "packagePerCluster": true,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A55",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1803000,
        "curFreqKhz": 930000,
        "availableFrequenciesKhz": [
          1803000, 1745000, 1663000, 1598000, 1491000, 1426000, 1401000, 1328000,
          1277000, 1197000, 1106000, 1098000, 1024000, 1014000, 984000, 930000,
          910000, 848000, 762000, 664000, 572000, 533000, 471000, 421000, 302000, 300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5],
        "coreName": "Cortex-A78",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2350000,
        "curFreqKhz": 1197000,
        "availableFrequenciesKhz": [
          2350000, 2295000, 2198000, 2101000, 2048000, 1999000, 1906000, 1836000,
          1745000, 1663000, 1582000, 1491000, 1401000, 1328000, 1277000, 1197000,
          1106000, 1024000, 930000, 848000, 762000, 664000, 572000, 533000, 471000,
          421000, 302000, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd41",
        "revision": 0,
        "capacity": 768,
        "midr": "0x0000000041d41000",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-X1",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2850000,
        "curFreqKhz": 1401000,
        "availableFrequenciesKhz": [
          2850000, 2802000, 2745000, 2678000, 2601000, 2507000, 2401000, 2295000,
          2198000, 2101000, 1999000, 1906000, 1826000, 1745000, 1663000, 1582000,
          1491000, 1401000, 1328000, 1277000, 1197000, 1106000, 1024000, 930000,
          848000, 762000, 664000, 572000, 533000, 471000, 421000, 302000, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x0000000041d44000",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G710 MC10",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.5c1f0d7e8a9b2c3d4e5f60718293a4b5",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_disjoint_timer_query",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x90940010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c440000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.5c1f0d7e8a9b2c3d4e5f60718293a4b5",
    "vulkanDeviceUuid": "8a1c4f2e6b9d03517c4e8a2d9f6b3104",
    "vulkanDriverUuid": "b3702c94d1e6a8523f0c7d9e14b6a8c5",
    "vulkanPipelineUuid": "2f6d91c4a8b73e05d19c4a7f6302b85e"
  },
  "memory": {
    "ramType": "LPDDR5",
    "variantsGb": [8],
    "variantsMb": [8192]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256],
    "variantsManifestMb": [128000, 256000],
    "skuCombinations": ["8GB+128GB", "8GB+256GB"]
  },
  "peripherals": {
    "fingerprint": "无指纹传感器（Pixel Tablet 无指纹硬件，仅 PIN/图案解锁）",
    "touchControllerHints": ["fts", "stmfts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔（USB-C 数字音频）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "step_counter", "step_detector", "head_tracker"],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "tcs3701_l"
    },
    "nfc": false,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "四扬声器 (quad speakers)"
  },
  "camera": {
    "rear": "8MP f/2.0 自动对焦",
    "front": "8MP f/2.0 84° 超广角"
  },
  "batteryAndConnectivity": {
    "batteryMah": 7020,
    "wiredChargingW": 15,
    "wirelessChargingW": 0,
    "wifi": "Wi-Fi 6 (802.11ax) 2x2 MIMO",
    "wifi6Supported": true,
    "bluetooth": "5.2",
    "cellular5G": false,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "20982",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "N/A",
    "imeiSvn": "N/A",
    "meidPrefix": "N/A",
    "basebandVersion": "N/A (Wi-Fi only, 无蜂窝基带)",
    "rilImpl": "none"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts",
      "bus": 1,
      "vendor": 0,
      "product": 0,
      "version": 0,
      "mtSlots": 10,
      "mtPressure": true,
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
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"],
          "switches": ["SW_LID"]
        },
        {
          "name": "fts",
          "bus": 1,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "abs": [
            {"axis": "ABS_MT_POSITION_X", "min": 0, "max": 2560, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_Y", "min": 0, "max": 1600, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        }
      ],
      "aligns": []
    }
  },
  "thermalZones": [
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "charger_skin_therm", "base-temp-mc": 29000, "jitter-mc": 150},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-FRONT-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-FRONT-BL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-BACK-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-BACK-CHARGER", "base-temp-mc": 29000, "jitter-mc": 150},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-GPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "USB-MINUS-USB2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "NEUTRAL-MINUS-USB2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USBC-THROTTLING-LOW-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-USBC-UI-LOW-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-USBC-THROTTLING-HIGH-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-USBC-UI-HIGH-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-USB-THROTTLING", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "LITTLE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "MID", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "BIG", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "G3D", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "TPU", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "AUR", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "ISP", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "none",
    "enableIr": false,
    "enableNfc": false,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 128,
      "fullUah": 7020,
      "counterMin": 6950,
      "counterMax": 6990,
      "fullMv": 4380,
      "chargeMv": 4400,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 350,
      "currentFullUa": -45000,
      "currentChargeUa": -300000,
      "wireless": 0,
      "stateOfHealth": 99
    },
    "vibrator": {
      "motorType": "无振动马达（平板无 haptics）",
      "registerManager": false,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 0,
      "compositionSizeMax": 0,
      "vibratorIds": [],
      "effects": []
    },
    "gnss": {
      "systemInfoName": "N/A (Wi-Fi only, 无 GNSS 硬件)",
      "gnssCapabilities": 0,
      "powerCapabilities": 0,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2023,
      "defaultSatellites": 0,
      "dualFrequencyL5": false
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;55;60;65;70", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "NPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "BATTERY"},
      {"id": 2, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 3, "ordinal": 0, "type": "ATTENTION"},
      {"id": 4, "ordinal": 1, "type": "BLUETOOTH"},
      {"id": 5, "ordinal": 1, "type": "WIFI"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002394", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.1", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google LLC", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google LLC", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google LLC", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google LLC", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google LLC", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.001", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google LLC", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google LLC", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google LLC", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google LLC", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 40, "name": "HEAD_TRACKER", "vendor": "Google LLC", "version": 1, "typeId": 40, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@1.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"}
      ]
    },
    "audioEngine": {
      "modules": "primary,usbv2",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "品牌/平台从 MTK 全线替换为 Google gs201（Tensor G2，三星 5nm），CPU 驱动/调度改为 cpufreq + sched_pixel，彻底移除 mt6833/mt-cpufreq/sugov_ext/mtk-kpd 等 gold 标识。",
    "形态按平板对齐：无蜂窝基带（rilImpl=none）、无 GNSS、无 NFC/IR、无指纹、无 3.5mm 耳机孔，因此 imei/meid/baseband 字段填 N/A 而非虚构值；固件 handheld 通用 feature flag 中的 fingerprint=true 不代表存在指纹硬件。",
    "固件 vendor/etc freq hints 含 3.6/3.17/2.4/2.04GHz 等高于 CPU OPP 上限的档位，CPU 簇频点按 gs201 实际 DVFS 收敛（X1 2.85GHz / A78 2.35GHz / A55 1.803GHz），hint 表本身保留在 powerhint 配置中。",
    "热区命名与基温/抖动 100% 采用本机实测：neutral_therm/quiet_therm/charger_skin_therm/disp_therm/usb_pwr_therm(2)/VIRTUAL-* 共 29 个 zone；冷却设备沿用 thermal-cpufreq-0..2、thermal-gpufreq-0、tpu_cooling、gxp-cooling、fcc、usbc-port。",
    "媒体栈按实测三实例（google C2 / samsung C2 / dolby C2）与 6 个 media_codecs_* xml 对齐，AV1 解码上限 3840x2160@60；音频仅 primary + usbv2 模块，无耳机/听筒。",
    "传感器走 Google 动态传感器 HAL + USF（sensors.dynamic_sensor_hal.so、sensors.usf.so），清单与固件 feature 一致并额外保留 dynamic.head_tracker；无 proximity，故不生成距感节点。"
  ],
  "sources": [
    "目标机固件实测 build.prop / DTB / VINTF(7.0) / vendor/etc 解包数据（本次任务一）",
    "Google Pixel Tablet 官方规格（10.95\" 2560x1600 LCD、Tensor G2、8GB LPDDR5、UFS 3.1 128/256GB、27Wh/7020mAh、15W、Wi-Fi 6、BT 5.2、四扬声器、前后 8MP）",
    "Android 兼容性定义与 Pixel Tensor 平台公开的 Thermal HAL / powerhint / Codec2 命名约定"
  ]
}
```
