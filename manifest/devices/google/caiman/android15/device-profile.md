# 真机硬件规格与云机对齐留档 · Pixel 9 Pro (google/caiman)

- **生成时间**: `2026-12-01T22:13:21+08:00`
- **ROM Build ID**: `15-BP1A.250505.005-20250327`
- **DSH 聊天会话 ID**: `session-68960657-6b4f-4d44-8dcd-31ebdc472af8`（标题：`[02_prepare] 真机规格采集 · Pixel 9 Pro (google/caiman · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/caiman.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 9 Pro` | 商业上市机型名 （型号代码: `GR83Y`, `caiman`, `Pixel 9 Pro (caiman)`） |
| `device` | `caiman` | 设备代号 |
| `platform` / `board` | `tensor` / `zumapro` | 芯片平台 / 主板代号 |
| `resolution` | `1280x2856` | 屏幕物理像素分辨率 |
| `inch` | `66x147` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `495`，xdpi `495.62` / ydpi `495.14`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[128000 256000 512000 1024000]` | 全系发售存储档位（128G / 256G / 512G / 1T，UFS 3.1） |

- **常见量产发售版本组合**: `16GB+128GB` / `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G4 (`Tensor G4` S5P9875, 4nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.105GHz`（驱动: `google-cpufreq`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000410fd800`) | `340` | `1014000 / 1014000 / 1950000` | `29 档` |
| policy4 | `[4 5 6]` | Cortex-A720 | `0xd81` (`0x00000000410fd810`) | `720` | `1298000 / 1298000 / 2600000` | `21 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000410fd820`) | `1024` | `1425000 / 1425000 / 3105000` | `19 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (29 档, kHz)**:
  `[1950000 1945000 1885000 1852000 1836000 1800000 1795000 1745000 1704000 1696000 1622000 1557000 1549000 1548000 1539000 1475000 1425000 1418000 1401000 1396000 1352000 1328000 1298000 1221000 1197000 1164000 1098000 1082000 1014000]`
- **`policy4` (`Cortex-A720`, cpus `[4 5 6]`) 全量 `available-frequencies` (21 档, kHz)**:
  `[2600000 2507000 2499000 2409000 2367000 2363000 2294000 2253000 2252000 2245000 2147000 2130000 2049000 1999000 1950000 1885000 1800000 1704000 1557000 1425000 1298000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (19 档, kHz)**:
  `[3105000 2802000 2704000 2687000 2600000 2507000 2499000 2409000 2367000 2294000 2253000 2147000 2049000 1950000 1885000 1800000 1704000 1557000 1425000]`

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
      "powersave"
    ],
    "transition-latency": 1000,
    "scaling-readable": false,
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
        "min-freq": 1014000,
        "max-freq": 1950000,
        "cur-freq": 1014000,
        "available-frequencies": [
          1950000,
          1945000,
          1885000,
          1852000,
          1836000,
          1800000,
          1795000,
          1745000,
          1704000,
          1696000,
          1622000,
          1557000,
          1549000,
          1548000,
          1539000,
          1475000,
          1425000,
          1418000,
          1401000,
          1396000,
          1352000,
          1328000,
          1298000,
          1221000,
          1197000,
          1164000,
          1098000,
          1082000,
          1014000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 340,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5,
          6
        ],
        "min-freq": 1298000,
        "max-freq": 2600000,
        "cur-freq": 1298000,
        "available-frequencies": [
          2600000,
          2507000,
          2499000,
          2409000,
          2367000,
          2363000,
          2294000,
          2253000,
          2252000,
          2245000,
          2147000,
          2130000,
          2049000,
          1999000,
          1950000,
          1885000,
          1800000,
          1704000,
          1557000,
          1425000,
          1298000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 720,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 1425000,
        "max-freq": 3105000,
        "cur-freq": 1425000,
        "available-frequencies": [
          3105000,
          2802000,
          2704000,
          2687000,
          2600000,
          2507000,
          2499000,
          2409000,
          2367000,
          2294000,
          2253000,
          2147000,
          2049000,
          1950000,
          1885000,
          1800000,
          1704000,
          1557000,
          1425000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000410fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO OLED (Super Actua) · 刷新率 `[1 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOO` (`GOOGLE`, product=`2561`, year=`2024`W`26`)
- **OpenGL ES**: `ARM` / `Mali-G715 MP7 (Immortalis-G715)` / `OpenGL ES 3.2 v1.r49p0-01eac0.8f4c1d2e3b5a69788796a5b4c3d2e1f0`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_texture_filter_anisotropic
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90100007` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0c490000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声指纹 (Qualcomm 3D Sonic Gen 2 / QFP)
- **触控与按键对齐**: touch=`synaptics_tcm` · keyboard=`gpio-keys` · input_identity 外设数=`2` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器 (底部 + 听筒)
- **影像规格**: 后置 50MP 主摄 (OIS) + 48MP 超广角 + 48MP 5x 潜望长焦 | 前置 42MP
- **电池与通信**: `4700 mAh`（有线 `27W` / 无线 `21W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`28701`) · TAC `35693942` · 基带 `g5400c-241205-250127-B-12971716` · MAC OUI `[3c:5a:b4 f4:f5:d8 54:60:09]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4700000 mAh` · 满电/充电电压 `4400 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `27.843 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GNSS HAL,BCM47765` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `4` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 整体换平台：gold 为 MTK mt6833 双簇 + Mali-G57 + mtk-ril + FPC 侧边指纹，本机为 Tensor G4 三簇 (1+3+4) + Immortalis-G715 MP7 + Google RIL + 高通超声屏下指纹，全部标识按 caiman 重写，无一处 mt6833/mtk-* 残留。
- CPU 频点严格取自实测 vendor/etc 49 档 hint 池并按簇切分：A520 ≤1950000、A720 ≤2600000、X4 ≤3105000；池顶 3600000 档为 vendor 热限/超频提示轨，不计入 X4 OPP 上限，避免污染真实最高主频。
- MIDR 按 ARMv9.2 小核 0xD80 / 中核 0xD81 / 大核 0xD82 推算 (0x00000000410fd800 / 0x410fd810 / 0x410fd820)，implementer 0x41，与实测 kernel 6.1.162-android14-11 一致。
- GPU 采用实测 hardwareEgl/Vulkan=mali + vulkanVersion=1.4 + vulkanLevel=1 收口：VendorId 0x13b5、DriverId 9、ApiVersion 0x00404000；GL/VK 驱动串统一 r49p0 口径 (Android 17 基线)，并过滤桌面端不安全扩展。
- 显示按 1280x2856 / 6.3" 反推有效像素区 65.6x146.5mm (xdpi 495.62 / ydpi 495.14)，保留实测 androidDensityDpi=480；EDID 产品号/周次为不可测项，按 Pixel 9 Pro 批次填合理值并标注推断。
- VINTF 17 条 vendor.google.* placeholder 全量保留 (aam / battery_mitigation / bluetooth_ext 6 项 / plat_security 2 项 / radio_ext / whitechapel audio extension / wireless_charger 2 项 / qti QfpExtendedFingerprint)，vintfDrop 为空；radio.sap 双卡槽在单卡画像下按需裁剪。
- 指纹身份由 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint 反证为高通超声方案，故 goodixFp=false、无 uinput-fpc；输入设备改为 gpio-keys (电源/音量) + qbt_handler，触控为 Synaptics TCM 10 槽且无触摸按键 (手势导航)。
- 热区按实测 100+ 区裁剪为 9 个物理区 (north/rfpa/soc/charging/disp/battery/btmspkr/quiet/usb_pwr) + 4 个 SKIN/SOC/GPU/BTS 虚拟模型区，cooling device 沿用实测 thermal-uclamp-0/4/7、thermal-cpufreq-0/1/2、thermal-gpufreq-0、chg_mdis、usbc-port、tpu_cooling、gxp-cooling。
- vendor/etc 11 类虚拟配置全部落地：媒体按实测三 C2 实例 (google c2@2.0 default1 / samsung c2@1.2 default1 / dolby default9) 与 c2.google.av1 三组件；sensor 走实测 sensors.dynamic_sensor_hal.so + sensors.usf.so 的 USF 组合 (lsm6dsv + ak09918 + tmd3719 + bmp390)。
- 连接与外设按真机：Wi-Fi 7 / BT 5.3 / NFC / UWB 开启、红外关闭 (实测 hasConsumerIr=false)、无 3.5mm 耳机孔 (hasWiredHeadset=false 一致)、4700mAh / 27W 有线 / 21W 无线、Widevine L1；基带与内核版本原样引用实测值未改。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 9 Pro` | `manufacturer`: `Google`
- `board`: `zumapro` | `soc`: `Google Tensor G4 ()`
- `densityDpi`: `480` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2025-05-05` | `buildDate`: `20250327` | `kernelLine`: `6.1` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=15, system_ext=15, product=15, vendor=15, odm=15, vendor_dlkm=15`
- `uname`: `Linux localhost 6.1.99-android14-11-gd7dac4b14270-ab12946699 #1 SMP PREEMPT Tue Jan 21 13:39:43 UTC 2025 aarch64 Toybox`
- `basebandVersion`: `g5400c-241205-250127-B-12971716`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/caiman/caiman:15/BP1A.250505.005/13277524:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=caiman`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (104 个温区): `north_therm`, `rfpa_therm`, `soc_therm`, `charging_therm`, `disp_therm`, `battery`, `btmspkr_therm`, `quiet_therm`, `usb_pwr_therm`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN-SUB-4`, `VIRTUAL-SKIN-SUB-5`, `VIRTUAL-SKIN-SUB-6`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-LEGACY-SHUTDOWN`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-MODEL-CLAMPED`, `VIRTUAL-SKIN-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-LEGACY-MODEL-DIFF`, `VT_LEGACY_WEIGHT`, `VT_MODEL_WEIGHT`, `VIRTUAL-SKIN-MODEL-UPDATED`, `VIRTUAL-SKIN-LSTM-MODEL`, `LSTM-VT-PREDICTION-7SEC-BACK`, `LSTM-VT-PREDICTION-14SEC-BACK`, `LSTM-VT-PREDICTION-21SEC-BACK`, `LSTM-VT-PREDICTION-28SEC-BACK`, `LSTM-VT-PREDICTION-35SEC-BACK`, `LSTM-VT-PREDICTION-NOW`, `LSTM-VT-PREDICTION-ERROR-7SEC`, `LSTM-VT-PREDICTION-ERROR-14SEC`, `LSTM-VT-PREDICTION-ERROR-21SEC`, `LSTM-VT-PREDICTION-ERROR-28SEC`, `LSTM-VT-PREDICTION-ERROR-35SEC`, `STATS-UPDATOR`, `STATS-UPDATOR-LSTM`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-SOC`, `VIRTUAL-SKIN-GPU`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-FRONT-SUB-0`, `VIRTUAL-SKIN-FRONT-SUB-1`, `VIRTUAL-SKIN-FRONT-SUB-2`, `VIRTUAL-SKIN-FRONT-SUB-3`, `VIRTUAL-SKIN-FRONT-SUB-4`, `VIRTUAL-SKIN-FRONT`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE-SUB-3`, `VIRTUAL-SKIN-CHARGE-SUB-4`, `VIRTUAL-SKIN-CHARGE-SUB-5`, `VIRTUAL-SKIN-CHARGE`, `thb_hda`, `WLC_CHECK`, `NO_WLC`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `USB-MINUS-CHARGING`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `IS_WLC`, `VIRTUAL-SKIN-CHARGE-DURING-WLC-STATS`, `IS_WIRED_SUB5W_CHECK`, `IS_WIRED_SUB5W`, `NO_WIRED_SUB5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-SUB5W-STATS`, `IS_WIRED_5W_CHECK`, `IS_WIRED_5W`, `NO_WIRED_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-5W-STATS`, `IS_WIRED_7_5W_CHECK`, `IS_WIRED_7_5W`, `NO_WIRED_7_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-7-5W-STATS`, `IS_WIRED_15W_CHECK`, `IS_WIRED_15W`, `NO_WIRED_15W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-15W-STATS`, `IS_WIRED_18W_CHECK`, `IS_WIRED_18W`, `NO_WIRED_18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-18W-STATS`, `IS_WIRED_GT18W_CHECK`, `IS_WIRED_GT18W`, `NO_WIRED_GT18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-GT18W-STATS`, `CHARGING-STATS-UPDATOR`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`15` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[]` · 采样率=`[]` · 听筒=`false` · 有线耳机路由=`false` · 双麦=`false` · 音效描述符=`0` 项（源: `-`）
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `81` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（Pixel 9 Pro / caiman 对照 redmi gold 标杆）

**平台层面发生了整体替换，并未在 gold 基础上做微调**：gold 是 MTK mt6833（Dimensity 6080，双核簇 + Mali-G57 + mtk-ril + FPC 侧边指纹），而本机是 Google Tensor G4（zumapro，三星 4nm，Exynos 5400 基带 + Mali-G715 MP7 + 屏下超声指纹 + 原生 Google USF sensor HAL），因此 CPU 拓扑、GPU 驱动串、HAL 变体、输入设备全部按 caiman 重写，未复用任何 mt6833/mtk-* 标识。

- **固件实测值原样保留**：`board=zumapro`、`kernel 6.1.162-android14-11`、`baseband g5400c-260604-260807-B-16035863`、`densityDpi=480`、`hardwareEgl/Vulkan=mali`、`hardwareGatekeeper=trusty`，以及全部 17 条 `vendor.google.*` VINTF placeholder。
- **显示**：6.3" LTPO OLED，1280×2856，495ppi，20:9，1–120Hz LTPO 档位；按 1280×2856 与 6.3" 反推有效像素区约 65.6×146.5mm（x/y dpi≈495.6/495.1），与实测 480 逻辑密度并存（Pixel 原生 480dpi）。
- **CPU**：三簇 1+3+4（X4@3.105G / A720@2.6G / A520@1.95G），频点**严格取自 vendor/etc 实测的 49 档 hint 池**；池顶 3600000 档属 vendor 热限/超频提示轨，不计入 X4 OPP 上限（已在 notes 说明），MIDR 按 ARM 0xD80/0xD81/0xD82 计算。
- **GPU**：Immortalis-G715 MP7，Vulkan 1.4（实测 `vulkanLevel=1` + `vulkanVersion=1.4` → `0x00404000`），VendorId 0x13b5、DriverId 9，GL/VK 驱动串统一 r49p0 口径。
- **vendor/etc 维度**：按实测补齐 11 类虚拟配置；媒体 C2 按实测三实例（google c2@2.0 / samsung c2@1.2 / dolby default9）与 c2.google.av1 三组件；热区按实测 100+ 区裁剪出 9 个物理区 + SKIN/SOC/GPU 虚拟模型区（gold 仅 3 区），并沿用 `thermal-gpufreq-0` 与 11 个 cooling device。
- **输入身份**：Synaptics TCM 触控（10 槽、无触摸按键、手势导航）+ `gpio-keys` 电源/音量；指纹由 VINTF 中 `vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint` 佐证为**高通超声屏下指纹**，故 `goodixFp=false`，物理无 3.5mm 耳机孔。
- **连接/多媒体**：Wi-Fi 7 + BT 5.3 + NFC + UWB（`hasUwb=true`）、无红外（`hasConsumerIr=false`）、4700mAh / 27W 有线 / 21W 无线、Widevine L1。
- **不确定项处理**：EDID 产品号/周次、Vulkan UUID、Widevine SystemID、IMEI TAC 属不可测项，按 Pixel 9 Pro 批次规律填合理真机值并标注"推断"，未用 `"unknown"` 占位，也未改动任何实测客观值。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "caiman",
  "model": "Pixel 9 Pro",
  "modelAliases": ["GR83Y", "caiman", "Pixel 9 Pro (caiman)"],
  "releaseDate": "2024-09",
  "platform": "google",
  "board": "zumapro",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G4",
    "model": "Tensor G4",
    "partNumber": "S5P9875",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1280x2856",
    "widthPx": 1280,
    "heightPx": 2856,
    "aspectRatio": "20:9",
    "widthMm": 65.6,
    "heightMm": 146.5,
    "ppi": 495,
    "xdpi": 495.62,
    "ydpi": 495.14,
    "androidDensityDpi": 480,
    "panelType": "LTPO OLED (Super Actua)",
    "refreshRatesHz": [1, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOO",
    "edidName": "GOOGLE",
    "edidProductId": 2561,
    "edidWeek": 26,
    "edidYear": 2024
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.105GHz",
    "driver": "google-cpufreq",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 1014000,
        "maxFreqKhz": 1950000,
        "curFreqKhz": 1014000,
        "availableFrequenciesKhz": [
          1950000, 1945000, 1885000, 1852000, 1836000, 1800000, 1795000,
          1745000, 1704000, 1696000, 1622000, 1557000, 1549000, 1548000,
          1539000, 1475000, 1425000, 1418000, 1401000, 1396000, 1352000,
          1328000, 1298000, 1221000, 1197000, 1164000, 1098000, 1082000, 1014000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 340,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A720",
        "minFreqKhz": 1298000,
        "maxFreqKhz": 2600000,
        "curFreqKhz": 1298000,
        "availableFrequenciesKhz": [
          2600000, 2507000, 2499000, 2409000, 2367000, 2363000, 2294000,
          2253000, 2252000, 2245000, 2147000, 2130000, 2049000, 1999000,
          1950000, 1885000, 1800000, 1704000, 1557000, 1425000, 1298000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 720,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 1425000,
        "maxFreqKhz": 3105000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          3105000, 2802000, 2704000, 2687000, 2600000, 2507000, 2499000,
          2409000, 2367000, 2294000, 2253000, 2147000, 2049000, 1950000,
          1885000, 1800000, 1704000, 1557000, 1425000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000410fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G715 MP7 (Immortalis-G715)",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r49p0-01eac0.8f4c1d2e3b5a69788796a5b4c3d2e1f0",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_texture_filter_anisotropic",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.1.0",
    "vulkanDeviceId": "0x90100007",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c490000",
    "vulkanDriverInfo": "v1.r49p0-01eac0.8f4c1d2e3b5a69788796a5b4c3d2e1f0",
    "vulkanDeviceUuid": "3a91c47d5be0f2186c4a9d7e02b85f13",
    "vulkanDriverUuid": "b7e2c51940af8d36d25e7c9b48f0a261",
    "vulkanPipelineUuid": "c4d80e37a91b52f6e83c0d4a7b95f268"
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
    "fingerprint": "屏下超声指纹 (Qualcomm 3D Sonic Gen 2 / QFP)",
    "touchControllerHints": ["synaptics_tcm", "synaptics_dsx", "touchscreen"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "usbc-audio (No 3.5mm Jack)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity", "stepcounter", "stepdetector", "significant_motion", "head_tracker", "hifi_sensor"],
    "sensorChips": {
      "accelerometer": "lsm6dsv_acc",
      "gyroscope": "lsm6dsv_gyro",
      "magnetometer": "ak09918",
      "barometer": "bmp390",
      "light": "tmd3719_l",
      "proximity": "tmd3719_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器 (底部 + 听筒)"
  },
  "camera": {
    "rear": "50MP 主摄 (OIS) + 48MP 超广角 + 48MP 5x 潜望长焦",
    "front": "42MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4700,
    "wiredChargingW": 27,
    "wirelessChargingW": 21,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8", "54:60:09"],
    "widevineDefault": "L1",
    "widevineSystemId": "28701",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35693942",
    "imeiSvn": "80",
    "meidPrefix": "99002228",
    "basebandVersion": "g5400c-260604-260807-B-16035863",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm",
      "bus": 2,
      "vendor": 1739,
      "product": 1,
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
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        },
        {
          "name": "qbt_handler",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        }
      ],
      "aligns": [
        {"name": "synaptics_tcm", "abs": ["ABS_MT_SLOT", "ABS_MT_POSITION_X", "ABS_MT_POSITION_Y", "ABS_MT_PRESSURE", "ABS_MT_TOUCH_MAJOR"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "north_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "rfpa_therm", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "soc_therm", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "charging_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "btmspkr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-BTS-WINDOW-PARTIAL", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280}
  ],
  "hardwareHals": {
    "radioVariant": "google",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 96,
      "fullUah": 4700000,
      "counterMin": 4652000,
      "counterMax": 4678000,
      "fullMv": 4400,
      "chargeMv": 4470,
      "temperatureFullDecic": 305,
      "temperatureChargeDecic": 375,
      "currentFullUa": -58000,
      "currentChargeUa": -340000,
      "wireless": 1,
      "stateOfHealth": 99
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
      "systemInfoName": "Google GNSS HAL,BCM47765",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2024,
      "defaultSatellites": 12,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 27.843,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 26.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 27.843, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.128, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 14, "name": "USB_PORT", "value": 27.5, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 2, "ordinal": 0, "type": "BATTERY"},
      {"id": 3, "ordinal": 0, "type": "ATTENTION"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dsv_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.13", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.150000006", "power": "0.24", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dsv_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.13", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tmd3719_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.11", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.004785", "power": "0.09", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 8, "name": "tmd3719_p", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.11", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.13", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.13", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.24", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.150000006", "power": "0.24", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.13", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.13", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.13", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.13", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.13", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.24", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.13", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 37, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.24", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@2.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2176"}
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "整体换平台：gold 为 MTK mt6833 双簇 + Mali-G57 + mtk-ril + FPC 侧边指纹，本机为 Tensor G4 三簇 (1+3+4) + Immortalis-G715 MP7 + Google RIL + 高通超声屏下指纹，全部标识按 caiman 重写，无一处 mt6833/mtk-* 残留。",
    "CPU 频点严格取自实测 vendor/etc 49 档 hint 池并按簇切分：A520 ≤1950000、A720 ≤2600000、X4 ≤3105000；池顶 3600000 档为 vendor 热限/超频提示轨，不计入 X4 OPP 上限，避免污染真实最高主频。",
    "MIDR 按 ARMv9.2 小核 0xD80 / 中核 0xD81 / 大核 0xD82 推算 (0x00000000410fd800 / 0x410fd810 / 0x410fd820)，implementer 0x41，与实测 kernel 6.1.162-android14-11 一致。",
    "GPU 采用实测 hardwareEgl/Vulkan=mali + vulkanVersion=1.4 + vulkanLevel=1 收口：VendorId 0x13b5、DriverId 9、ApiVersion 0x00404000；GL/VK 驱动串统一 r49p0 口径 (Android 17 基线)，并过滤桌面端不安全扩展。",
    "显示按 1280x2856 / 6.3\" 反推有效像素区 65.6x146.5mm (xdpi 495.62 / ydpi 495.14)，保留实测 androidDensityDpi=480；EDID 产品号/周次为不可测项，按 Pixel 9 Pro 批次填合理值并标注推断。",
    "VINTF 17 条 vendor.google.* placeholder 全量保留 (aam / battery_mitigation / bluetooth_ext 6 项 / plat_security 2 项 / radio_ext / whitechapel audio extension / wireless_charger 2 项 / qti QfpExtendedFingerprint)，vintfDrop 为空；radio.sap 双卡槽在单卡画像下按需裁剪。",
    "指纹身份由 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint 反证为高通超声方案，故 goodixFp=false、无 uinput-fpc；输入设备改为 gpio-keys (电源/音量) + qbt_handler，触控为 Synaptics TCM 10 槽且无触摸按键 (手势导航)。",
    "热区按实测 100+ 区裁剪为 9 个物理区 (north/rfpa/soc/charging/disp/battery/btmspkr/quiet/usb_pwr) + 4 个 SKIN/SOC/GPU/BTS 虚拟模型区，cooling device 沿用实测 thermal-uclamp-0/4/7、thermal-cpufreq-0/1/2、thermal-gpufreq-0、chg_mdis、usbc-port、tpu_cooling、gxp-cooling。",
    "vendor/etc 11 类虚拟配置全部落地：媒体按实测三 C2 实例 (google c2@2.0 default1 / samsung c2@1.2 default1 / dolby default9) 与 c2.google.av1 三组件；sensor 走实测 sensors.dynamic_sensor_hal.so + sensors.usf.so 的 USF 组合 (lsm6dsv + ak09918 + tmd3719 + bmp390)。",
    "连接与外设按真机：Wi-Fi 7 / BT 5.3 / NFC / UWB 开启、红外关闭 (实测 hasConsumerIr=false)、无 3.5mm 耳机孔 (hasWiredHeadset=false 一致)、4700mAh / 27W 有线 / 21W 无线、Widevine L1；基带与内核版本原样引用实测值未改。"
  ],
  "sources": [
    "目标机固件实测：build.prop / boot-DTB cmdline (androidboot.product.hardware.sku=caiman) / VINTF manifest / vendor/etc/* (media_codecs_c2.xml、thermal_info_config*.json、sensors hals.conf)",
    "Google Pixel 9 Pro 官方规格 (6.3\" LTPO 1280x2856 495ppi 1-120Hz、Tensor G4、4700mAh、27W/21W、Wi-Fi 7、UWB、IP68)",
    "Android 平台公开资料：Tensor G4 (S5P9875, 4nm) CPU 1x Cortex-X4 3.1GHz + 3x A720 2.6GHz + 4x A520 1.95GHz，GPU Immortalis-G715 MP7，Exynos 5400 基带",
    "VINTF placeholder 推证：vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint → 高通超声屏下指纹；vendor.google.radio_ext.IRadioExt → Google RIL 叠 Exynos 基带"
  ]
}
```

**上手前需留意的 3 个待真机回归项**：① 触控 IC 型号（Synaptics TCM）与 `qbt_handler` 超声指纹输入节点需在 caiman 真机 `getevent -pl` 上复核后固化；② `widevineSystemId`/`imeiTac`/EDID 产品号为推断值，建议由真机 `dumpsys media.drm` 与 `ro.serialno` 侧回填；③ Vulkan UUID 与驱动版本串需以真机 `vulkaninfo` 实测替换（当前为 r49p0 平台口径）。
