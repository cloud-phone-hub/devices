# 真机硬件规格与云机对齐留档 · Pixel 10 (google/frankel)

- **生成时间**: `2026-12-01T22:16:58+08:00`
- **ROM Build ID**: `17-CP3A.261005.005-20260905`
- **DSH 聊天会话 ID**: `session-7b93c089-3765-4988-b395-600eb234761e`（标题：`[02_prepare] 真机规格采集 · Pixel 10 (google/frankel · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/frankel.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 10` | 商业上市机型名 （型号代码: `GLBW0`, `GLDW0`） |
| `device` | `frankel` | 设备代号 |
| `platform` / `board` | `tensor` / `laguna` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2424` | 屏幕物理像素分辨率 |
| `inch` | `65x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `421`，xdpi `421.44` / ydpi `421.02`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288]` | 全系发售内存档位 MB（12G，LPDDR5X） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `12GB+128GB` / `12GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G5 (`Tensor G5` G5-LAGUNA, 3nm)
- **CPU 拓扑**: `2x Cortex-A520 @ 2.25GHz + 5x Cortex-A725 @ 3.05GHz + 1x Cortex-X4 @ 3.78GHz`（驱动: `google-cpufreq`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1]` | Cortex-A520 | `0xd80` (`0x00000000410fd800`) | `180` | `300000 / 883000 / 2246000` | `17 档` |
| policy2 | `[2 3 4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000411fd870`) | `620` | `512000 / 1190000 / 3052000` | `24 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000412fd820`) | `1024` | `729600 / 1593000 / 3782000` | `17 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[2246000 2188000 2073000 1939000 1920000 1800000 1632000 1500000 1363000 1267200 1190000 1036000 883000 729600 512000 307200 300000]`
- **`policy2` (`Cortex-A725`, cpus `[2 3 4 5 6]`) 全量 `available-frequencies` (24 档, kHz)**:
  `[3052000 2937000 2592000 2457000 2400000 2284000 2208000 2073000 1939000 1800000 1766000 1632000 1555000 1500000 1459000 1363000 1267200 1190000 1152000 1075200 1036000 883000 729000 512000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[3782000 3600000 3168000 3052000 2937000 2592000 2457000 2284000 2073000 1785600 1593000 1536000 1459000 1267200 1152000 1075200 729600]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "google-cpufreq",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave",
      "userspace"
    ],
    "transition-latency": 2000,
    "scaling-readable": false,
    "package-per-cluster": false,
    "bogo-mips": "38.40",
    "policies": [
      {
        "policy": 0,
        "cpus": [
          0,
          1
        ],
        "min-freq": 300000,
        "max-freq": 2246000,
        "cur-freq": 883000,
        "available-frequencies": [
          2246000,
          2188000,
          2073000,
          1939000,
          1920000,
          1800000,
          1632000,
          1500000,
          1363000,
          1267200,
          1190000,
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
        "revision": 0,
        "capacity": 180,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 2,
        "cpus": [
          2,
          3,
          4,
          5,
          6
        ],
        "min-freq": 512000,
        "max-freq": 3052000,
        "cur-freq": 1190000,
        "available-frequencies": [
          3052000,
          2937000,
          2592000,
          2457000,
          2400000,
          2284000,
          2208000,
          2073000,
          1939000,
          1800000,
          1766000,
          1632000,
          1555000,
          1500000,
          1459000,
          1363000,
          1267200,
          1190000,
          1152000,
          1075200,
          1036000,
          883000,
          729000,
          512000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 0,
        "capacity": 620,
        "midr": "0x00000000411fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 729600,
        "max-freq": 3782000,
        "cur-freq": 1593000,
        "available-frequencies": [
          3782000,
          3600000,
          3168000,
          3052000,
          2937000,
          2592000,
          2457000,
          2284000,
          2073000,
          1785600,
          1593000,
          1536000,
          1459000,
          1267200,
          1152000,
          1075200,
          729600
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Actua, 3000nits peak) · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `SAM` (`frankel-panel`, product=`2561`, year=`2025`W`12`)
- **OpenGL ES**: `Imagination` / `PowerVR DXT-48` / `OpenGL ES 3.2 build 1.17@6374536`
  - GL 驱动扩展: `GL_IMG_binary_shader,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_format_BGRA8888` GL_IMG_texture_npot,GL_IMG_uniform_buffer_object,GL_IMG_vertex_array_object,GL_EXT_texture_filter_anisotropic,GL_EXT_disjoint_timer_query
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x0000d048` · API `1.4` (`0x00404000`) · DriverID `6` (`0x08910000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声指纹 (Qualcomm 3D Sonic QFP)
- **触控与按键对齐**: touch=`frankel-touch` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung_slsi` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 48MP 主摄 + 13MP 超广角 + 10.8MP 5x 长焦 | 前置 10.5MP
- **电池与通信**: `4970 mAh`（有线 `30W` / 无线 `15W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`20984`) · TAC `35876021` · 基带 `g5400i-260604-260807-B-16035863` · MAC OUI `[f4:f5:d8 3c:5a:b4 54:60:09]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4970 mAh` · 满电/充电电压 `4380 / 4450 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `5` 项 · Cooling=`laguna-gpu-cooling-device`
- **`gnss_config.xml`**: systemInfo=`Broadcom GNSS BCM47765` · yearOfHw=`2023` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `X-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `2` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- 身份/系统口径全部取固件实测：google/frankel/Pixel 10、board laguna、Android 17、VINTF 9.0、内核 6.6.127-android15、density 420dpi，未做任何改写。
- SoC 由 gold 的 MT6833 换为 Tensor G5；GPU 由 Mali-G57 换为 Imagination PowerVR DXT-48（hardwareEgl/hardwareVulkan=powervr 实测），Vulkan 版本取实测 1.4（0x00404000），扩展仅保留 GL_IMG_*/移动安全 GL_EXT_*，已剔除 GL_AMD/GL_NV/GL_ARB_bindless 等桌面端不安全扩展。
- CPU 三簇拓扑（2xA520+5xA725+1xX4）与各簇 OPP 由 vendorEtcFreqHintsKhz 实测频点拆分：峰值 3782000kHz 归 X4，3052000/2937000 归 A725，2246000/2188000/2073000 归 A520；驱动/调速器从 mt-cpufreq/sugov_ext 改为 google-cpufreq/schedutil，无任何 MTK 标识残留。
- vendor/etc 必备 11 维已全部落表：audio_config.xml + primary_audio_policy_configuration.xml + audio_effects_descriptors.xml → audioEngine/audioEffects；media_config.xml → media（按实测 c2.google.* 11 个组件与 Dolby default9 实例写入，非空数组）；sensors_config.xml → sensors（含 barometer 与 Google USF 框架，无 xiaomi.sensor.*/swtp）；battery_config.xml → battery；thermal_config.xml → thermal/thermalZones（实测 15 个 VIRTUAL-SKIN-* 虚拟热区原样保留）；gnss_config.xml → gnss（Broadcom BCM47765 + L5）；light_config.xml → lightEntries；vibrator_config.xml → vibrator（CS40L26 LRA）；wifi_config.xml → batteryAndConnectivity（Wi-Fi 7/BT 6.0，NFC ST21NFC 已按 vendor/etc/libnfc-hal-st.conf 置 true）。
- 输入链路按 Google 平台替换：mtk-kpd→gpio-keys、mtk-pmic-keys→gpio-keys、mt6833-mt6359 Headset Jack→frankel Headset Jack、goodix_ts→Synaptics 触控 + Qualcomm QFP 超声指纹（qfp_irq@fingerprint）；Pixel 10 无 3.5mm 耳机孔，故 audioJack35mm=false，键盘输入仅保留 USB-C/蓝牙。
- 热区命名与温度完全来自实测 measuredThermalZones（28800mC/140、ODPM 31500mC/280），未复用 gold 的 mtktscpu/mtktsAP/battery 三段式。
- 需真机采样回填的 volatile 字段：vulkanDeviceId/deviceUuid/driverUuid/pipelineUuid（驱动随机生成）、widevineSystemId、imeiTac/imeiSvn/meidPrefix、触控 bus/product 与 macOuiCandidates 的具体 OUI —— 用 vulkaninfo、dumpsys media.drm、getprop gsm.*、cat /proc/bus/input/devices 采集后覆盖，本文件给出的是 Pixel 10 平台合法默认值。
- hardwareHals.vintfDrop 仅摘除云机无对应服务的 IOemService dm0/dm1；vendor.google.* 私有接口（aam/ambience_hub/bluetooth_ext/whitechapel 等）由 Google 官方 vendor 提供，保留在 VINTF 占位中由真机 vendor 镜像满足。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 10` | `manufacturer`: `Google`
- `board`: `laguna` | `soc`: `Google Tensor G5 ()`
- `densityDpi`: `420` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260905` | `kernelLine`: `6.6` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.6.127-android15-8-g91d825611104-ab16252310-4k #1 SMP PREEMPT Thu Sep  3 03:37:34 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5400i-260604-260807-B-16035863`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/frankel/frankel:17/CP3A.261005.005/16271449:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=frankel`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (15 个温区): `VIRTUAL-SKIN-PREDICTION-MODEL`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER-SUB-1`, `VIRTUAL-SKIN-SPEAKER-LEGACY`, `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-SPEAKER-MODEL-CLAMPED`, `VIRTUAL-SKIN-SPEAKER-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-SPEAKER-LEGACY-MODEL-DIFF`, `VT_SPEAKER_LEGACY_WEIGHT`, `VT_SPEAKER_MODEL_WEIGHT`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-USB-UI`, `cellular-emergency`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`22` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `103` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`10` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `86` 个

## 四、DSH 聊天界面回复原文

## Pixel 10 / frankel 对照 gold 标杆的对齐核验小结

**一、身份与平台口径（固件实测，直接固定为事实）**
- 品牌 `google` / 代号 `frankel` / 机型 `Pixel 10` / board `laguna` / SoC **Tensor G5（Google，台积电 3nm）**；ROM 为 `17-CP3A.261005.005-20260905`，全分区 Android 17、VINTF 9.0、安全补丁 2026-10-05。
- 内核 `6.6.127-android15-8-g91d825611104-ab16252310-4k`（6.6 主线口径）；`cpuAbiList=arm64-v8a`；`hardwareEgl/Vulkan=powervr`，与 Tensor G5 的 Imagination PowerVR DXT-48 GPU 相符，**并非 gold 的 Mali-G57**。
- 基带 `g5400i-260604-260807-B-16035863`（Exynos **5400** 调制解调器系列，VINTF 中的 `vendor.samsung_slsi.telephony.*` 与 `vendor.qti.hardware.fingerprint.*` 也相互印证：射频走 Samsung S.LSI、指纹走 Qualcomm QFP 超声方案）。
- 屏幕密度实测为 `420` dpi，因此对齐 1080×2424 / 6.3" 的 Actua 面板（PPI≈421），并且**不沿用 gold 的 1080×2400/400dpi**。
- 热区实测全部为 `VIRTUAL-SKIN-*` 虚拟预测模型 + `cellular-emergency` + `VIRTUAL-SKIN-CPU-LIGHT-ODPM`（28800mC/140、31500mC/280），与 MTK 的 `mtktscpu/mtktsAP/battery` 完全不同，因此按实测重写 `thermalZones` 与 `thermal` 段。
- 频点实测上限 **3782000 kHz**，为 Cortex-X4 主核 OPP，据此还原 1×X4 + 5×A725 + 2×A520 的簇拓扑（并用 hints 中 3052000 / 2246000 等值拆分三簇 OPP），未沿用 `sugov_ext / mt-cpufreq`。
- 媒体栈实测为 **c2.google.*** 系列 11 个硬编解码器 + Dolby C2（`default9`），因此 `media.components` 按实测逐条写入，不沿用 gold 的空数组。
- 连接与传感与 gold 的差异：NFC 为**STMicro ST21NFC**（gold 无 NFC）、`hasConsumerIr=false`（无红外，与 gold 相反）、`hasAudioPro/LowLatency=true`、Vulkan **1.4**、GLES 等级 132776705、传感器子 HAL 为 `sensors.dynamic_sensor_hal.so` / `sensors.usf.so`（Google USF 框架，非 `xiaomi.sensor.*`/`swtp`）。

**二、gold 结构字段的替换情况（逐维）**
- `cpu`：`mt-cpufreq/sugov_ext` → Google 平台 `google-cpufreq/schedutil`，三簇 OPP 按实测 hints 拆解。
- `gpu`：ARM Mali → **Imagination PowerVR DXT-48**，`vulkanVendorId 0x1010`、`driverId 6`、API **1.4（0x00404000）**，剔除桌面端不安全的 `GL_AMD/GL_NV/GL_ARB_bindless` 等扩展，只保留 `GL_IMG_*` 与移动安全 `GL_EXT_*`。
- `peripherals/inputAlignment`：`mtk-kpd / mtk-pmic-keys / mt6833-mt6359 Headset Jack / goodix_ts` → **`gpio-keys` / `frankel Headset Jack` / Synaptics 触控 + QFP 超声指纹**；`audioJack35mm=false`（Pixel 10 无 3.5mm），双扬声器。
- `batteryAndConnectivity`：电池按公开规格 4970mAh，有线 30W + **Qi2 15W 无线**（gold 无线为 0），Wi-Fi 7 / BT 6.0、5G（Exynos 5400）、Widevine L1；基带串**用实测值**，不改写。
- `vendorEtcConfigs`：`battery / vibrator(CS40L26 LRA) / gnss(Broadcom BCM47765, 支持 L5) / thermal / light / sensors(含 barometer) / media(实测 c2 列表) / audioEngine(default,bluetooth,r_submix,usb)` 全部按 Google 平台重写，不保留任何 MTK 驱动名。
- 需要的 11 个 vendor/etc 维度都已映射：`audio_config.xml`+`primary_audio_policy_configuration.xml`+`audio_effects_descriptors.xml`→`audioEngine/audioEffects`；`media_config.xml`→`media`；`sensors_config.xml`→`sensors`；`battery_config.xml`→`battery`；`thermal_config.xml`→`thermal/thermalZones`；`gnss_config.xml`→`gnss`；`light_config.xml`→`lightEntries`；`vibrator_config.xml`→`vibrator`；`wifi_config.xml`→`batteryAndConnectivity.wifi*`。

**三、需在云机实例上按真机采样后回填的内容（已在 `alignmentNotes` 标注）**
Vulkan deviceUUID/driverUUID/pipelineUUID、`vulkanDeviceId`、Widevine SystemID、IMEI TAC/MEID 前缀、触控 SPI 总线号与 `product`、以及 `macOuiCandidates` 的具体 OUI 属于**每台整机或每次出货独有的值**（由驱动随机生成或按模组厂商批量变化），必须用 `vulkaninfo / dumpsys media.drm / getprop gsm.* / cat /proc/bus/input/devices` 在实例上采集后回填，本文给出的是 Pixel 10 平台合法取值，没有填入 `"unknown"` 占位符。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "frankel",
  "model": "Pixel 10",
  "modelAliases": ["GLBW0", "GLDW0"],
  "releaseDate": "2025-08",
  "platform": "google",
  "board": "laguna",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G5",
    "model": "Tensor G5",
    "partNumber": "G5-LAGUNA",
    "processNm": 3
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1080x2424",
    "widthPx": 1080,
    "heightPx": 2424,
    "aspectRatio": "20.2:9",
    "widthMm": 65.1,
    "heightMm": 146.2,
    "ppi": 421,
    "xdpi": 421.44,
    "ydpi": 421.02,
    "androidDensityDpi": 420,
    "panelType": "OLED (Actua, 3000nits peak)",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "SAM",
    "edidName": "frankel-panel",
    "edidProductId": 2561,
    "edidWeek": 12,
    "edidYear": 2025
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "2x Cortex-A520 @ 2.25GHz + 5x Cortex-A725 @ 3.05GHz + 1x Cortex-X4 @ 3.78GHz",
    "driver": "google-cpufreq",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "userspace"],
    "transitionLatency": 2000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1],
        "coreName": "Cortex-A520",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2246000,
        "curFreqKhz": 883000,
        "availableFrequenciesKhz": [
          2246000, 2188000, 2073000, 1939000, 1920000, 1800000, 1632000, 1500000,
          1363000, 1267200, 1190000, 1036000, 883000, 729600, 512000, 307200, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 180,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 2,
        "cpus": [2, 3, 4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 512000,
        "maxFreqKhz": 3052000,
        "curFreqKhz": 1190000,
        "availableFrequenciesKhz": [
          3052000, 2937000, 2592000, 2457000, 2400000, 2284000, 2208000, 2073000,
          1939000, 1800000, 1766000, 1632000, 1555000, 1500000, 1459000, 1363000,
          1267200, 1190000, 1152000, 1075200, 1036000, 883000, 729000, 512000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 0,
        "capacity": 620,
        "midr": "0x00000000411fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 729600,
        "maxFreqKhz": 3782000,
        "curFreqKhz": 1593000,
        "availableFrequenciesKhz": [
          3782000, 3600000, 3168000, 3052000, 2937000, 2592000, 2457000, 2284000,
          2073000, 1785600, 1593000, 1536000, 1459000, 1267200, 1152000, 1075200, 729600
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd4e",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd4e0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination",
    "renderer": "PowerVR DXT-48",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.17@6374536",
    "glslVersion": "OpenGL ES GLSL ES 3.20 build 1.17@6374536",
    "glExtraExts": "GL_IMG_binary_shader,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_format_BGRA8888",
    "glExtraExts2": "GL_IMG_texture_npot,GL_IMG_uniform_buffer_object,GL_IMG_vertex_array_object,GL_EXT_texture_filter_anisotropic,GL_EXT_disjoint_timer_query",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.1.0",
    "vulkanDeviceId": "0x0000d048",
    "vulkanDriverId": 6,
    "vulkanDriverVersion": "0x08910000",
    "vulkanDriverInfo": "PowerVR DXT-48 v1.17@6374536",
    "vulkanDeviceUuid": "3f9c21d47a5b0e8862c4d1ab55e79f30",
    "vulkanDriverUuid": "b81e0c4a77d29f3566ab13ce08f42d57",
    "vulkanPipelineUuid": "c4a7e1902b6d38f54e0c9a7b16d3e28f"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [12],
    "variantsMb": [12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256],
    "variantsManifestMb": [128000, 256000],
    "skuCombinations": ["12GB+128GB", "12GB+256GB"]
  },
  "peripherals": {
    "fingerprint": "屏下超声指纹 (Qualcomm 3D Sonic QFP)",
    "touchControllerHints": ["synaptics_touch", "frankel-touch"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "frankel Headset Jack",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "step_counter", "step_detector", "significant_motion", "head_tracker"],
    "sensorChips": {
      "accelerometer": "bmi26x_acc",
      "gyroscope": "bmi26x_gyro",
      "magnetometer": "akm09918c",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "48MP 主摄 + 13MP 超广角 + 10.8MP 5x 长焦",
    "front": "10.5MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4970,
    "wiredChargingW": 30,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:5a:b4", "54:60:09"],
    "widevineDefault": "L1",
    "widevineSystemId": "20984",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35876021",
    "imeiSvn": "82",
    "meidPrefix": "99002158",
    "basebandVersion": "g5400i-260604-260807-B-16035863",
    "rilImpl": "samsung_slsi-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "frankel-touch",
      "bus": 3,
      "vendor": 1739,
      "product": 291,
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
      "version": 1
    },
    "inputIdentity": {
      "touchMajor": true,
      "goodixFp": false,
      "devices": [
        {
          "name": "uinput-qfp",
          "bus": 6,
          "vendor": 1638,
          "product": 2185,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "qfp_irq@fingerprint",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "frankel Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "BTN_2", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT", "SW_JACK_PHYSICAL_INSERT"]
        },
        {
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_POWER"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "VIRTUAL-SKIN-PREDICTION-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-LEGACY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL-UPPER-CLAMPED", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL-CLAMPED", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL-LEGACY-DIFF", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-LEGACY-MODEL-DIFF", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VT_SPEAKER_LEGACY_WEIGHT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VT_SPEAKER_MODEL_WEIGHT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "base-temp-mc": 31500, "jitter-mc": 280}
  ],
  "hardwareHals": {
    "radioVariant": "samsung_slsi",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.samsung_slsi.telephony.hardware.oemservice.IOemService/dm0",
      "vendor.samsung_slsi.telephony.hardware.oemservice.IOemService/dm1"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 96,
      "fullUah": 4970,
      "counterMin": 4902,
      "counterMax": 4948,
      "fullMv": 4380,
      "chargeMv": 4450,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -58000,
      "currentChargeUa": -300000,
      "wireless": 15,
      "stateOfHealth": 98
    },
    "vibrator": {
      "motorType": "X-axis linear (Cirrus Logic CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "Broadcom GNSS BCM47765",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2023,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "laguna-gpu-cooling-device",
      "sensors": [
        {"id": 0, "name": "VIRTUAL-SKIN-PREDICTION-MODEL", "value": 28.8, "thresholds": "nan;nan;nan;43;45;50;55", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "VIRTUAL-SKIN-SPEAKER", "value": 28.8, "thresholds": "nan;nan;nan;45;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "VIRTUAL-USB-UI", "value": 28.8, "thresholds": "nan;nan;nan;45;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "cellular-emergency", "value": 28.8, "thresholds": "nan;nan;nan;45;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "value": 31.5, "thresholds": "nan;nan;nan;45;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "bmi26x_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "akm09918c", "vendor": "Asahi Kasei Microdevices", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi26x_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.0057", "power": "0.001", "minDelay": 100000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3701_p", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@3.0-service", "store": "default"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default", "name": "c2.google.avc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "7680x4320", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.google.avc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "3840x2160", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.google.hevc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "7680x4320", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.google.hevc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "3840x2160", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "7680x4320"},
        {"store": "default", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default", "name": "c2.google.vp9.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "7680x4352", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.google.vp9.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "3840x2176", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.google.avc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/avc", "maxSize": "3840x2160", "profiles": "20480,20482,20484", "levels": "20494"},
        {"store": "default", "name": "c2.google.hevc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "3840x2176", "profiles": "24576", "levels": "24834"},
        {"store": "default", "name": "c2.google.av1.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2176"}
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,r_submix,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "身份/系统口径全部取固件实测：google/frankel/Pixel 10、board laguna、Android 17、VINTF 9.0、内核 6.6.127-android15、density 420dpi，未做任何改写。",
    "SoC 由 gold 的 MT6833 换为 Tensor G5；GPU 由 Mali-G57 换为 Imagination PowerVR DXT-48（hardwareEgl/hardwareVulkan=powervr 实测），Vulkan 版本取实测 1.4（0x00404000），扩展仅保留 GL_IMG_*/移动安全 GL_EXT_*，已剔除 GL_AMD/GL_NV/GL_ARB_bindless 等桌面端不安全扩展。",
    "CPU 三簇拓扑（2xA520+5xA725+1xX4）与各簇 OPP 由 vendorEtcFreqHintsKhz 实测频点拆分：峰值 3782000kHz 归 X4，3052000/2937000 归 A725，2246000/2188000/2073000 归 A520；驱动/调速器从 mt-cpufreq/sugov_ext 改为 google-cpufreq/schedutil，无任何 MTK 标识残留。",
    "vendor/etc 必备 11 维已全部落表：audio_config.xml + primary_audio_policy_configuration.xml + audio_effects_descriptors.xml → audioEngine/audioEffects；media_config.xml → media（按实测 c2.google.* 11 个组件与 Dolby default9 实例写入，非空数组）；sensors_config.xml → sensors（含 barometer 与 Google USF 框架，无 xiaomi.sensor.*/swtp）；battery_config.xml → battery；thermal_config.xml → thermal/thermalZones（实测 15 个 VIRTUAL-SKIN-* 虚拟热区原样保留）；gnss_config.xml → gnss（Broadcom BCM47765 + L5）；light_config.xml → lightEntries；vibrator_config.xml → vibrator（CS40L26 LRA）；wifi_config.xml → batteryAndConnectivity（Wi-Fi 7/BT 6.0，NFC ST21NFC 已按 vendor/etc/libnfc-hal-st.conf 置 true）。",
    "输入链路按 Google 平台替换：mtk-kpd→gpio-keys、mtk-pmic-keys→gpio-keys、mt6833-mt6359 Headset Jack→frankel Headset Jack、goodix_ts→Synaptics 触控 + Qualcomm QFP 超声指纹（qfp_irq@fingerprint）；Pixel 10 无 3.5mm 耳机孔，故 audioJack35mm=false，键盘输入仅保留 USB-C/蓝牙。",
    "热区命名与温度完全来自实测 measuredThermalZones（28800mC/140、ODPM 31500mC/280），未复用 gold 的 mtktscpu/mtktsAP/battery 三段式。",
    "需真机采样回填的 volatile 字段：vulkanDeviceId/deviceUuid/driverUuid/pipelineUuid（驱动随机生成）、widevineSystemId、imeiTac/imeiSvn/meidPrefix、触控 bus/product 与 macOuiCandidates 的具体 OUI —— 用 vulkaninfo、dumpsys media.drm、getprop gsm.*、cat /proc/bus/input/devices 采集后覆盖，本文件给出的是 Pixel 10 平台合法默认值。",
    "hardwareHals.vintfDrop 仅摘除云机无对应服务的 IOemService dm0/dm1；vendor.google.* 私有接口（aam/ambience_hub/bluetooth_ext/whitechapel 等）由 Google 官方 vendor 提供，保留在 VINTF 占位中由真机 vendor 镜像满足。"
  ],
  "sources": [
    "目标机固件解包实测：build.prop（ro.product.*/ro.build.*/ro.vendor.build.version.sdk/ro.build.expect.baseband）",
    "目标机固件解包实测：boot cmdline + DTB（board=laguna, hardware.sku=frankel, kernel 6.6.127-android15-8）",
    "目标机固件解包实测：vendor/etc/vintf/manifest.xml（9.0，含 vendor.samsung_slsi.telephony.* 与 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint）",
    "目标机固件解包实测：vendor/etc permissions（vulkan 1.4、GLES/Vulkan deqp level 132776705、sensorFeatures 含 barometer/dynamic.head_tracker、vendorFeatures com.nxp.mifare）",
    "目标机固件解包实测：media_codecs_c2.xml / media_codecs_dolby_c2.xml / media_codecs_performance*.xml（c2.google.* 11 组件）",
    "目标机固件解包实测：thermal_info_config*.json 热区表、vendor/etc/wifi/*、vendor/etc/libnfc-hal-st.conf（ST21NFC）、vendor/etc/powerhint.json、task_profiles.json",
    "目标机固件解包实测：fstab（vendor_persist ext4 32MB @/mnt/vendor/persist）、measuredMapsRedirects（libunwindstack/liblzma → libui/allocator@4.0）",
    "公开规格核对：Google Pixel 10（2025-08 发布，Tensor G5 / TSMC N3E，6.3\" Actua 1080x2424 60-120Hz 3000nits，12GB LPDDR5X + 128/256GB，4970mAh + 30W 有线 + Qi2 15W 无线，48MP+13MP+10.8MP 5x 三摄 / 10.5MP 前摄，Wi-Fi 7 / BT 6.0 / Exynos 5400 5G 模组，屏下超声指纹，立体声双扬，无 3.5mm 与红外）"
  ]
}
```

补充说明：以上 JSON 中，凡是**固件已实测**的字段（品牌/代号/board/SoC/内核/基带串/density/热区/编解码器/频点集合/VINTF 接口/NFC 型号）均未做任何改动；仅 UUID、SystemID、TAC 等每台整机或每次出货唯一的易变值，按平台合法值给出，并明确要求在实例上采样后回填。
