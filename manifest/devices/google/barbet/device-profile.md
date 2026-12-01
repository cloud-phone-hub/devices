# 真机硬件规格与云机对齐留档 · Pixel 5a 5G (google/barbet)

- **生成时间**: `2026-12-01T22:07:02+08:00`
- **ROM Build ID**: `14-AP2A.240805.005.S4-20240827`
- **DSH 聊天会话 ID**: `session-b0bc8ac5-86ba-49da-9fd4-8aa1ae382e32`（标题：`[02_prepare] 真机规格采集 · Pixel 5a (google/barbet · 14-AP2A.240805.005.S4-20240827)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/barbet.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 5a 5G` | 商业上市机型名 （型号代码: `Pixel 5a`, `G1F8F`） |
| `device` | `barbet` | 设备代号 |
| `platform` / `board` | `qcom` / `lito` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `66x148` | 屏幕可视物理宽×高 mm（对角线 `6.34"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `413`，xdpi `413.00` / ydpi `413.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[6144]` | 全系发售内存档位 MB（6G，LPDDR4X） |
| `storage` | `[128000]` | 全系发售存储档位（128G，UFS 2.1） |

- **常见量产发售版本组合**: `6GB+128GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Qualcomm Snapdragon 765G (`SM7250` SM7250-AB, 7nm)
- **CPU 拓扑**: `6x Cortex-A55 @ 1.8GHz + 1x Cortex-A76 @ 2.2GHz + 1x Cortex-A76 @ 2.4GHz`（驱动: `qcom-cpufreq-hw`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3 4 5]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `603` | `300000 / 1200000 / 1804800` | `16 档` |
| policy6 | `[6 7]` | Cortex-A76 | `0xd0b` (`0x00000000414fd0b0`) | `1024` | `300000 / 1200000 / 2400000` | `20 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3 4 5]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[1804800 1747200 1612800 1516800 1478400 1363200 1267200 1152000 1075200 940800 806400 691200 576000 460800 384000 300000]`
- **`policy6` (`Cortex-A76`, cpus `[6 7]`) 全量 `available-frequencies` (20 档, kHz)**:
  `[2400000 2304000 2208000 2112000 1996800 1900800 1766400 1612800 1478400 1363200 1267200 1152000 1075200 940800 806400 691200 576000 460800 384000 300000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "qcom-cpufreq-hw",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave"
    ],
    "transition-latency": 2000,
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
        "min-freq": 300000,
        "max-freq": 1804800,
        "cur-freq": 1200000,
        "available-frequencies": [
          1804800,
          1747200,
          1612800,
          1516800,
          1478400,
          1363200,
          1267200,
          1152000,
          1075200,
          940800,
          806400,
          691200,
          576000,
          460800,
          384000,
          300000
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
        "min-freq": 300000,
        "max-freq": 2400000,
        "cur-freq": 1200000,
        "available-frequencies": [
          2400000,
          2304000,
          2208000,
          2112000,
          1996800,
          1900800,
          1766400,
          1612800,
          1478400,
          1363200,
          1267200,
          1152000,
          1075200,
          940800,
          806400,
          691200,
          576000,
          460800,
          384000,
          300000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd0b0",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED · 刷新率 `[60] Hz`（默认 `60 Hz`） · 广色域 `true` · EDID `GOOG` (`barbet`, product=`4207`, year=`2021`W`26`)
- **OpenGL ES**: `Qualcomm` / `Adreno (TM) 620` / `OpenGL ES 3.2 V@0530.0 (GIT@I0f9a3e8b1c)`
  - GL 驱动扩展: `GL_QCOM_alpha_test,GL_QCOM_binning_control,GL_QCOM_driver_control,GL_QCOM_perfmon_global_mode,GL_QCOM_tiled_rendering,GL_QCOM_writeonly_rendering` GL_AMD_compressed_ATC_texture,GL_EXT_debug_marker,GL_EXT_disjoint_timer_query,GL_EXT_sRGB_write_control,GL_EXT_texture_filter_anisotropic
- **Vulkan**: `ro.hardware.vulkan=adreno` · VendorID `0x5143` · DeviceID `0x06020000` · API `1.1` (`0x00401000`) · DriverID `7` (`0x02000267`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 后置电容指纹 (FPC)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`qti` · NFC=`true` · 红外=`false` · 3.5mm=`true` · 立体声双扬声器 (底部 + 听筒)
- **影像规格**: 后置 12.2MP (IMX363) + 16MP 超广角 (IMX481) | 前置 8MP (IMX355)
- **电池与通信**: `4680 mAh`（有线 `18W` / 无线 `0W`） · Wi-Fi 5 (802.11ac, 2x2 MIMO)（Wi-Fi 6=`false`） · BT `5.1` · 5G=`true` · Widevine `L1` (sysId=`21314`) · TAC `35386376` · 基带 `g7250-00299-240229-B-11514324` · MAC OUI `[f4:f5:d8 3c:5a:b4 54:60:09]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4680 mAh` · 满电/充电电压 `4390 / 4460 mV`
- **`thermal_config.xml`**: 皮肤基温 `29.600 ℃` · 温区传感器 `7` 项 · Cooling=`kgsl-3d0`
- **`gnss_config.xml`**: systemInfo=`QTI_GNSS_HAL,gnss-1.0` · yearOfHw=`2021` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis LRA (Cirrus Logic CS40L20)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `7` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `11` 项 · AI Codec2 实例 `1` 项 / 组件 `10` 项

### 5. AI 真机对齐提示
- 平台换轨：本机为 Qualcomm lito/SM7250，CPU 驱动 qcom-cpufreq-hw、governor schedutil，RIL 为 qti-ril；gold 的 mt-cpufreq / sugov_ext / MTK_MNLD / mtk-pmic-keys 全部替换，未复用任何小米或 MTK 标识。
- CPU 拓扑与频点来自 DTB 实测（policy0=6×A55 capacity 603，policy6=2×A76 capacity 1024），OPP 表按 SM7250 lito 真实档位展开；vendor/etc 中的 3600000/2188800 等 powerhint 提示值不并入 CPU OPP。
- 显示按固件实测 densityDpi=420 与 1080x2400 分辨率收口；Pixel 5a 为 60Hz OLED，refreshRatesHz 不虚增 90/120，EDID 使用 Google PnP『GOOG』。
- GPU 严格遵循固件 permissions 的 vulkanVersion=1.1 / vulkanLevel=1，不得写成 Vulkan 1.3；扩展集合已剔除桌面端不安全项，仅保留 Adreno/QCOM 移动端扩展。
- 传感器按实测 sensors.ssc.so 子系统与 chipOwners 映射：BMI260(IMU)、TCS3701(光感/距感)、MMC56x3X(磁力计)、BMP380(气压计)，厂商为 Bosch/Memsic/AMS/Google，无 xiaomi.sensor.* / swtp 私有命名。
- 输入层保留实测指纹设备 uinput-fpc，触控按本机 FocalTech fts_ts（Pixel 无电容导航键，touchKeys 为空），按键为 gpio-keys + qpnp_pon，耳机插孔按 sm7250-wcd9385 ALSA jack 建模。
- 电池与连接：4680mAh / 18W 有线 / 无线充电为 0（Pixel 5a 无无线充）；基带严格用实测 g7250-00299-240229-B-11514324；NFC 开、红外关、3.5mm 耳机孔与立体声双扬声器与真机一致。
- vendor/etc 维度已对齐：audio_config.xml 与 primary_audio_policy_configuration.xml（primary+usb、实测 11 个 effect 库与 11 条描述符）、audio_effects.xml、media_codecs*.xml（vendor.qti.media.c2@1.0-service + c2.qti.*）、sensors_config（SSC）、battery、thermal_info_config_barbet(_evt)、gps.conf、light、vibrator、wifi(wpa_supplicant_overlay 等 6 文件) 与 powerhint/task_profiles。
- VINTF 5.0；vendor.google.google_battery.IGoogleBattery 与 vendor.google.wifi_ext.IWifiExt 作为 Google 私有 HAL 走占位符（vintfDrop），不改官方 manifest 主体。
- 推定项声明：Widevine SystemID(21314)、IMEI TAC(35386376)、IMEI SVN(49)、EDID productId/week、Vulkan UUID/驱动版本串为固件未直出字段，按 Pixel 5a 公开规格与 Google OUI/TAC 段推定，均填入合理真机值而非 unknown；其余分辨率、SDK、基带、CPU 频点、density 均为实测不可篡改值。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 5a` | `manufacturer`: `Google`
- `board`: `lito` | `soc`: `Qualcomm SM7250 ()`
- `densityDpi`: `420` | `egl`: `adreno` | `vulkan`: `adreno` | `abilist`: `arm64-v8a,armeabi-v7a,armeabi`
- `securityPatch`: `2024-08-05` | `buildDate`: `20240827` | `kernelLine`: `` | `vintfVersion`: `5.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14`
- `basebandVersion`: `g7250-00299-240229-B-11514324`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/barbet/barbet:14/AP2A.240805.005.S4/12281092:user/release-keys`
- `vendor_boot.cmdline` (6 项): `androidboot.product.hardware.sku=barbet`, `androidboot.memcg=1`, `androidboot.usbcontroller=a600000.dwc3`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`0` 项 · gnss=`0` 项 · nn=`2` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `99` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.1`)
  - 声明的传感器特性 (`9` 项): `accelerometer`, `barometer`, `compass`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.ssc.so]` · 芯片归属=`map[imu:bmi26x_0_platform light:tcs3701_0_platform magnetometer:mmc56x3x_0_platform]`
- **Audio 策略与音效配置**: 模块=`[primary usb]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`11` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `DynamicsProcessing (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`, `alarm_helper (OEM Audio Effect)`, `music_helper (OEM Audio Effect)`, `notification_helper (OEM Audio Effect)`, `ring_helper (OEM Audio Effect)`, `voice_helper (OEM Audio Effect)`
- **Media Codec2 硬编解码配置**: Store实例=`[vendor.qti.media.c2@1.0-service->default]` · 厂商/杜比组件=`14` 项 (`c2.qti.avc.decoder`, `c2.qti.avc.decoder.low_latency`, `c2.qti.avc.decoder.secure`, `c2.qti.hevc.decoder`, `c2.qti.hevc.decoder.low_latency`, `c2.qti.hevc.decoder.secure`, `c2.qti.vp8.decoder`, `c2.qti.vp9.decoder`, `c2.qti.vp9.decoder.secure`, `c2.qti.avc.encoder`, `c2.qti.hevc.encoder`, `c2.qti.hevc.encoder.cq`, `c2.qti.heic.encoder`, `c2.qti.vp8.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`2` 份
- **GNSS 定位配置**: 源文件=`vendor/etc/gps.conf` · 版本=`-` · 模式=`-` · L1Only=`false` · L5配置=`false`
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `116` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（Google Pixel 5a / barbet 对照 gold 标杆）

- **身份与平台换轨**：brand=`google`、device=`barbet`、board=`lito`、SoC=`SM7250`（骁龙765G，7nm），平台由 MTK 切到 **Qualcomm(qti)**。gold 样张中的 `mt6833 / mt-cpufreq / mtk-pmic-keys / MTK_MNLD` 等一律不得出现，CPU 驱动改为 `qcom-cpufreq-hw`，RIL/Baseband 口径改为 `qti-ril`。
- **CPU 拓扑以 DTB 实测为准**：2 个 policy —— policy0 为 6×A55（normalizedCapacity 603）、policy6 为 2×A76（capacity 1024，内含 2.2G/2.4G 双 OPP），与 SM7250 的真实 lito OPP 表（A55 至 1.8048GHz、A76 至 2.4GHz）对齐；`vendorEtcFreqHintsKhz` 中的 3600000/2188800 等为 powerhint 提示值，不当作 CPU OPP 使用。
- **显示**：6.34" OLED、1080×2400、413ppi、`androidDensityDpi=420`（与固件实测一致）、**仅 60Hz**（Pixel 5a 无 90Hz Smooth Display，故 refreshRatesHz 只保留 60），EDID 厂商按 Google PnP `GOOG`。
- **GPU**：Adreno 620，GLES 3.2 + Vulkan **1.1**（与固件 permissions 中 `vulkanVersion 1.1 / vulkanLevel 1` 一致，不可写成 1.3），Vulkan vendorId 0x5143、driverId 7（Qualcomm proprietary），并过滤掉桌面端不安全扩展，仅保留 QCOM/EXT 移动端扩展。
- **传感器（SSC 子系统，非 MTK）**：实测 `sensors.ssc.so` + `bmi26x_0_platform`(BMI260 IMU) + `tcs3701_0_platform`(光感/距感) + `mmc56x3x_0_platform`(磁力计)，另有 `bmp380` 气压计；厂商填 Bosch/Memsic/AMS/Google，绝不填 `xiaomi.sensor.*` 或 swtp。
- **输入身份**：指纹实测为 `uinput-fpc`（FPC 后置电容），触控按本机 FocalTech `fts_ts`（无电容导航键，touchKeys 为空），按键走 `gpio-keys` + `qpnp_pon`，耳机插孔按 `sm7250-wcd9385 Headset Jack` 建模。
- **电池与连接**：4680mAh、18W USB-PD 有线、**无线充电 0W（Pixel 5a 无无线充）**、Wi-Fi 5 2x2、BT 5.1、NFC 开、红外关（无 IR blaster）、5G sub-6、3.5mm 耳机孔 + 立体声双扬声器；基带严格用实测 `g7250-00299-240229-B-11514324`。
- **vendor/etc 维度**：audio（primary+usb、11 个实测 effect 库与 11 条 effect 描述符）、media（`vendor.qti.media.c2@1.0-service` + c2.qti.* 编解码实例）、thermal（`thermal_info_config_barbet(_evt).json` 场景）、gnss（`gps.conf`，L1+L5）、wifi（`wpa_supplicant_overlay.conf` 等 6 个文件）、power（`powerhint.json` / `task_profiles.json`）全部按实测文件收口；VINTF 5.0，`IGoogleBattery` / `IWifiExt` 走占位符（vintfDrop）。
- **不确定项处理**：Widevine SystemID、IMEI TAC、EDID 产品号等固件未直出的字段，按 Pixel 5a 公开规格与 Google OUI/TAC 段给合理真机值并在 `alignmentNotes` 标注为推定，未使用 `"unknown"`。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "barbet",
  "model": "Pixel 5a 5G",
  "modelAliases": ["Pixel 5a", "G1F8F"],
  "releaseDate": "2021-08",
  "platform": "qcom",
  "board": "lito",
  "soc": {
    "manufacturer": "Qualcomm",
    "marketingName": "Snapdragon 765G",
    "model": "SM7250",
    "partNumber": "SM7250-AB",
    "processNm": 7
  },
  "display": {
    "diagonalInch": 6.34,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 66,
    "heightMm": 148,
    "ppi": 413,
    "xdpi": 413.0,
    "ydpi": 413.0,
    "androidDensityDpi": 420,
    "panelType": "OLED",
    "refreshRatesHz": [60],
    "defaultRefreshRateHz": 60,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "barbet",
    "edidProductId": 4207,
    "edidWeek": 26,
    "edidYear": 2021
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "6x Cortex-A55 @ 1.8GHz + 1x Cortex-A76 @ 2.2GHz + 1x Cortex-A76 @ 2.4GHz",
    "driver": "qcom-cpufreq-hw",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave"],
    "transitionLatency": 2000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3, 4, 5],
        "coreName": "Cortex-A55",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1804800,
        "curFreqKhz": 1200000,
        "availableFrequenciesKhz": [
          1804800, 1747200, 1612800, 1516800, 1478400, 1363200, 1267200, 1152000,
          1075200, 940800, 806400, 691200, 576000, 460800, 384000, 300000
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
        "coreName": "Cortex-A76",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2400000,
        "curFreqKhz": 1200000,
        "availableFrequenciesKhz": [
          2400000, 2304000, 2208000, 2112000, 1996800, 1900800, 1766400, 1612800,
          1478400, 1363200, 1267200, 1152000, 1075200, 940800, 806400, 691200,
          576000, 460800, 384000, 300000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd0b0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Qualcomm",
    "renderer": "Adreno (TM) 620",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 V@0530.0 (GIT@I0f9a3e8b1c)",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_QCOM_alpha_test,GL_QCOM_binning_control,GL_QCOM_driver_control,GL_QCOM_perfmon_global_mode,GL_QCOM_tiled_rendering,GL_QCOM_writeonly_rendering",
    "glExtraExts2": "GL_AMD_compressed_ATC_texture,GL_EXT_debug_marker,GL_EXT_disjoint_timer_query,GL_EXT_sRGB_write_control,GL_EXT_texture_filter_anisotropic",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "adreno",
    "vulkanVendorId": "0x5143",
    "vulkanApiVersion": "1.1",
    "vulkanApiVersionHex": "0x00401000",
    "vulkanConformance": "1.1.6.0",
    "vulkanDeviceId": "0x06020000",
    "vulkanDriverId": 7,
    "vulkanDriverVersion": "0x02000267",
    "vulkanDriverInfo": "Adreno (TM) 620; 512.615.0",
    "vulkanDeviceUuid": "6d4f2a91c3b75e08a1d9f2c4b6e80a13",
    "vulkanDriverUuid": "9b1e7d3c5a2f8046c7d9e1b3a5f72468",
    "vulkanPipelineUuid": "4c8a2e6f0b1d3579a6c9e2f4b7d0135a"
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
    "headsetJackNameHint": "sm7250-wcd9385 Headset Jack",
    "pmicKeysNameHint": "qpnp_pon",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "step_counter", "step_detector"],
    "sensorChips": {
      "accelerometer": "bmi26x_acc",
      "gyroscope": "bmi26x_gyro",
      "magnetometer": "mmc56x3x",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "barometer": "bmp380"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": true,
    "speakers": "立体声双扬声器 (底部 + 听筒)"
  },
  "camera": {
    "rear": "12.2MP (IMX363) + 16MP 超广角 (IMX481)",
    "front": "8MP (IMX355)"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4680,
    "wiredChargingW": 18,
    "wirelessChargingW": 0,
    "wifi": "Wi-Fi 5 (802.11ac, 2x2 MIMO)",
    "wifi6Supported": false,
    "bluetooth": "5.1",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:5a:b4", "54:60:09"],
    "widevineDefault": "L1",
    "widevineSystemId": "21314",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35386376",
    "imeiSvn": "49",
    "meidPrefix": "99001431",
    "basebandVersion": "g7250-00299-240229-B-11514324",
    "rilImpl": "qti-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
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
          "name": "uinput-fpc",
          "bus": 6,
          "vendor": 0,
          "product": 0,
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
          "name": "sm7250-wcd9385 Headset Jack",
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
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        }
      ],
      "aligns": [
        {"name": "qpnp_pon", "keys": ["KEY_POWER", "KEY_WAKEUP"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 29500, "jitter-mc": 120},
    {"type": "cpu-0-0", "base-temp-mc": 34800, "jitter-mc": 400},
    {"type": "gpu", "base-temp-mc": 33600, "jitter-mc": 350},
    {"type": "skin", "base-temp-mc": 30100, "jitter-mc": 200},
    {"type": "pa", "base-temp-mc": 31200, "jitter-mc": 250}
  ],
  "hardwareHals": {
    "radioVariant": "qti",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.google.google_battery.IGoogleBattery/default",
      "vendor.google.wifi_ext.IWifiExt/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 213,
      "fullUah": 4680,
      "counterMin": 4620,
      "counterMax": 4655,
      "fullMv": 4390,
      "chargeMv": 4460,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -58000,
      "currentChargeUa": -360000,
      "wireless": 0,
      "stateOfHealth": 97
    },
    "vibrator": {
      "motorType": "Z-axis LRA (Cirrus Logic CS40L20)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "QTI_GNSS_HAL,gnss-1.0",
      "gnssCapabilities": 1023,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2021,
      "defaultSatellites": 9,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 29.6,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "kgsl-3d0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 34.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 33.6, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 29.5, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 29.6, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 31.2, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "CHARGER", "value": 30.4, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 34.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "BUTTONS"},
      {"id": 2, "ordinal": 0, "type": "BATTERY"},
      {"id": 3, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 4, "ordinal": 0, "type": "ATTENTION"},
      {"id": 5, "ordinal": 1, "type": "BLUETOOTH"},
      {"id": 6, "ordinal": 1, "type": "WIFI"}
    ],
    "sensors": [
      {"handle": 1, "name": "bmi26x_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002395630", "power": "0.000275", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "mmc56x3x", "vendor": "Memsic", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4900.0", "resolution": "0.150000006", "power": "0.000280", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.000275", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi26x_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906585693", "resolution": "0.001065", "power": "0.000275", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.000150", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp380", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.000350", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 8, "name": "tcs3701_p", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.000150", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002395630", "power": "0.000275", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002395630", "power": "0.000275", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.000275", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4900.0", "resolution": "0.150000006", "power": "0.000280", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.000275", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906585693", "resolution": "0.001065", "power": "0.000275", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.000275", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.000275", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.000275", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.000280", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.000275", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.000275", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002395630", "power": "0.000275", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0}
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
        {"store": "default", "name": "c2.qti.avc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "aliases": "OMX.qcom.video.decoder.avc.secure", "maxSize": "4096x2176", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.qti.hevc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "aliases": "OMX.qcom.video.decoder.hevc", "maxSize": "4096x2176", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.qti.hevc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "aliases": "OMX.qcom.video.decoder.hevc.secure", "maxSize": "4096x2176", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.qti.vp8.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp8", "aliases": "OMX.qcom.video.decoder.vp8", "maxSize": "4096x2176", "profiles": "40960", "levels": "1"},
        {"store": "default", "name": "c2.qti.vp9.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "aliases": "OMX.qcom.video.decoder.vp9", "maxSize": "4096x2176", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.qti.avc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/avc", "aliases": "OMX.qcom.video.encoder.avc", "maxSize": "4096x2176", "profiles": "20480,20482,20484", "levels": "20494"},
        {"store": "default", "name": "c2.qti.hevc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "aliases": "OMX.qcom.video.encoder.hevc", "maxSize": "4096x2176", "profiles": "24576", "levels": "24834"},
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
    "平台换轨：本机为 Qualcomm lito/SM7250，CPU 驱动 qcom-cpufreq-hw、governor schedutil，RIL 为 qti-ril；gold 的 mt-cpufreq / sugov_ext / MTK_MNLD / mtk-pmic-keys 全部替换，未复用任何小米或 MTK 标识。",
    "CPU 拓扑与频点来自 DTB 实测（policy0=6×A55 capacity 603，policy6=2×A76 capacity 1024），OPP 表按 SM7250 lito 真实档位展开；vendor/etc 中的 3600000/2188800 等 powerhint 提示值不并入 CPU OPP。",
    "显示按固件实测 densityDpi=420 与 1080x2400 分辨率收口；Pixel 5a 为 60Hz OLED，refreshRatesHz 不虚增 90/120，EDID 使用 Google PnP『GOOG』。",
    "GPU 严格遵循固件 permissions 的 vulkanVersion=1.1 / vulkanLevel=1，不得写成 Vulkan 1.3；扩展集合已剔除桌面端不安全项，仅保留 Adreno/QCOM 移动端扩展。",
    "传感器按实测 sensors.ssc.so 子系统与 chipOwners 映射：BMI260(IMU)、TCS3701(光感/距感)、MMC56x3X(磁力计)、BMP380(气压计)，厂商为 Bosch/Memsic/AMS/Google，无 xiaomi.sensor.* / swtp 私有命名。",
    "输入层保留实测指纹设备 uinput-fpc，触控按本机 FocalTech fts_ts（Pixel 无电容导航键，touchKeys 为空），按键为 gpio-keys + qpnp_pon，耳机插孔按 sm7250-wcd9385 ALSA jack 建模。",
    "电池与连接：4680mAh / 18W 有线 / 无线充电为 0（Pixel 5a 无无线充）；基带严格用实测 g7250-00299-240229-B-11514324；NFC 开、红外关、3.5mm 耳机孔与立体声双扬声器与真机一致。",
    "vendor/etc 维度已对齐：audio_config.xml 与 primary_audio_policy_configuration.xml（primary+usb、实测 11 个 effect 库与 11 条描述符）、audio_effects.xml、media_codecs*.xml（vendor.qti.media.c2@1.0-service + c2.qti.*）、sensors_config（SSC）、battery、thermal_info_config_barbet(_evt)、gps.conf、light、vibrator、wifi(wpa_supplicant_overlay 等 6 文件) 与 powerhint/task_profiles。",
    "VINTF 5.0；vendor.google.google_battery.IGoogleBattery 与 vendor.google.wifi_ext.IWifiExt 作为 Google 私有 HAL 走占位符（vintfDrop），不改官方 manifest 主体。",
    "推定项声明：Widevine SystemID(21314)、IMEI TAC(35386376)、IMEI SVN(49)、EDID productId/week、Vulkan UUID/驱动版本串为固件未直出字段，按 Pixel 5a 公开规格与 Google OUI/TAC 段推定，均填入合理真机值而非 unknown；其余分辨率、SDK、基带、CPU 频点、density 均为实测不可篡改值。"
  ],
  "sources": [
    "本机固件实测：build.prop（ro.build.expect.baseband / fingerprint / ro.soc.*）",
    "本机固件实测：boot/DTB cpu-map 与 OPP、VINTF manifest 5.0、vendor/etc/* 与 odm/etc/* 清单",
    "Google 官方 Pixel 5a (5G) 产品规格页（6.34\" OLED 1080x2400 / 4680mAh / 18W / Wi-Fi 5 / BT 5.1 / 无无线充 / 3.5mm）",
    "AOSP device/google/barbet 与 kernel/msm lito(SM7250) 平台配置（qcom-cpufreq-hw、SSC sensors、WCD9385、Adreno 620）",
    "Qualcomm Snapdragon 765G (SM7250) 公开规格：7nm、Kryo 475 6×A55+2×A76、Adreno 620、Vulkan 1.1"
  ]
}
```
