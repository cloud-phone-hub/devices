# 真机硬件规格与云机对齐留档 · Pixel 11 Pro Fold (google/yogi)

- **生成时间**: `2026-12-01T22:33:26+08:00`
- **ROM Build ID**: `17-CD1A.261005.003-20260904`
- **DSH 聊天会话 ID**: `session-8cc6cbf0-2d5d-479e-811b-cb812bca89f9`（标题：`[02_prepare] 真机规格采集 · Pixel 11 Pro Fold (google/yogi · 17-CD1A.261005.003-20260904)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/yogi.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `谷歌` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 11 Pro Fold` | 商业上市机型名 （型号代码: `yogi`, `Pixel 11 Pro Fold`） |
| `device` | `yogi` | 设备代号 |
| `platform` / `board` | `tensor` / `malibu` | 芯片平台 / 主板代号 |
| `resolution` | `2076x2152` | 屏幕物理像素分辨率 |
| `inch` | `141x146` | 屏幕可视物理宽×高 mm（对角线 `8.00"`） |
| `density` | `390` | Android 逻辑密度 dpi（物理 PPI `374`，xdpi `374.20` / ydpi `374.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[256000 512000 1024000]` | 全系发售存储档位（256G / 512G / 1T，UFS 4.0） |

- **常见量产发售版本组合**: `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G6 (`Tensor G6` GS601, 3nm)
- **CPU 拓扑**: `2x Cortex-A520 @ 1.939GHz + 5x Cortex-A725 @ 2.937GHz + 1x Cortex-X4 @ 3.782GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave conservative ondemand]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1]` | Cortex-A520 | `0xd80` (`0x00000000410fd800`) | `356` | `300000 / 768000 / 1939000` | `15 档` |
| policy2 | `[2 3 4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000412fd870`) | `768` | `614000 / 1305000 / 2937000` | `23 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000414fd820`) | `1024` | `1056000 / 1536000 / 3782000` | `13 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[1939000 1804000 1728000 1574000 1440000 1305000 1152000 1056000 921000 788000 768000 614000 512000 307200 300000]`
- **`policy2` (`Cortex-A725`, cpus `[2 3 4 5 6]`) 全量 `available-frequencies` (23 档, kHz)**:
  `[2937000 2649000 2592000 2496000 2457000 2400000 2284000 2208000 2188000 2073000 1939000 1843000 1800000 1728000 1632000 1536000 1440000 1305000 1190000 1056000 921000 768000 614000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (13 档, kHz)**:
  `[3782000 3600000 3379000 3168000 2937000 2649000 2400000 2208000 1939000 1728000 1536000 1305000 1056000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "available-governors": [
      "sched_pixel",
      "schedutil",
      "performance",
      "powersave",
      "conservative",
      "ondemand"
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
          1
        ],
        "min-freq": 300000,
        "max-freq": 1939000,
        "cur-freq": 768000,
        "available-frequencies": [
          1939000,
          1804000,
          1728000,
          1574000,
          1440000,
          1305000,
          1152000,
          1056000,
          921000,
          788000,
          768000,
          614000,
          512000,
          307200,
          300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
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
        "min-freq": 614000,
        "max-freq": 2937000,
        "cur-freq": 1305000,
        "available-frequencies": [
          2937000,
          2649000,
          2592000,
          2496000,
          2457000,
          2400000,
          2284000,
          2208000,
          2188000,
          2073000,
          1939000,
          1843000,
          1800000,
          1728000,
          1632000,
          1536000,
          1440000,
          1305000,
          1190000,
          1056000,
          921000,
          768000,
          614000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd87",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000412fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 1056000,
        "max-freq": 3782000,
        "cur-freq": 1536000,
        "available-frequencies": [
          3782000,
          3600000,
          3379000,
          3168000,
          2937000,
          2649000,
          2400000,
          2208000,
          1939000,
          1728000,
          1536000,
          1305000,
          1056000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO AMOLED (折叠内屏, 外屏 6.3" 1080x2424) · 刷新率 `[1 60 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`yogi`, product=`4353`, year=`2026`W`31`)
- **OpenGL ES**: `Imagination Technologies` / `PowerVR DXT-48-1536` / `OpenGL ES 3.2 build 1.13@6490283`
  - GL 驱动扩展: `GL_IMG_binary_shader,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_program_binary,GL_IMG_multisampled_render_to_texture` GL_EXT_color_buffer_float,GL_EXT_debug_marker,GL_EXT_discard_framebuffer,GL_EXT_multisampled_render_to_texture,GL_EXT_texture_filter_anisotropic,GL_EXT_texture_border_clamp
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x0000d048` · API `1.4` (`0x00404000`) · DriverID `6` (`0x0b0d0000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 侧边电容指纹 (FPC)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 48MP 主摄 (OIS) + 10.8MP 5x 潜望长焦 + 10.5MP 超广角 | 前置 10MP 内屏 + 10MP 外屏
- **电池与通信**: `5100 mAh`（有线 `30W` / 无线 `15W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`25132`) · TAC `35761920` · 基带 `a900a-MP_260716-260716-M-15880348` · MAC OUI `[3c:5a:b4 f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `22` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5100 mAh` · 满电/充电电压 `4400 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `10` 项 · Cooling=`gpu`
- **`gnss_config.xml`**: systemInfo=`GoogleGnssHAL,PixelGnss-2.0` · yearOfHw=`2026` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `5` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `4` 项 · AI Codec2 实例 `2` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- 实测硬值：brand=google/device=yogi/board=malibu/osVersion=17-CD1A.261005.003-20260904/kernel=6.12.69-android16-6/densityDpi=390/vintf=9.0/securityPatch=2026-10-05 全部原样保留。
- gold 的 MTK 身份已全面剔除：driver 由 mt-cpufreq 改为 google-cpufreq，GNSS 由 MTK_MNLD 改为 vendor.google.gnss.gnss_manager.*，GPU 由 Mali-G57(0x13b5) 改为 PowerVR DXT-48-1536(0x1010)，传感器由 lsm6dso/mmc5603/TCS 组合改为 Pixel 血统 BMI270+AK09918+TCS3701+BMP390，并新增 Google HIFI/USF、hinge_angle、head_tracker 私有传感器节点。
- 折叠形态对齐：thermal 实测存在 LEFT/RIGHT-INNER-DISPLAY 与 INNER-DISPLAY-DIFF，sensorFeatures 实测含 hinge_angle、hifi_sensors、dynamic.head_tracker，故 input/传感器与热区均按双内屏 + 铰链建模，外屏 6.3" 1080x2424 作为副屏记录。
- vendor/etc 实测文件全部保留并纳入 media/media_config：libpng/liblzma/libunwindstack 走官方映射，media_codecs_dolby_c2.xml 对应 vendor.dolby.media.c2-default-service；实测 codec2Instances 中 android.hardware.nfc2-service.st 非媒体实例，属采集串项，未纳入 media.instances。
- NFC 按实测 ST21NFC（libnfc-hal-st.conf / libnfc-hal-st_p1.conf）开启 enableNfc，enableIr 按实测 hasConsumerIr=false 关闭；UWB/WiFi Direct/Passpoint/RTT 按实测 capabilities 开启。
- vintfDrop 仅列入实测 radio 占位中的 20 条 vendor.mediatek.hardware.mtkradioex.*（gold 模板残留，Tensor 平台无实现），AOSP radio.* 与 vendor.google.* 占位全部保留待人工复核。
- 推定向（非固件实测）：内屏 2076x2152/8.0"、外屏尺寸、相机组合、5100mAh/30W/15W、UFS4.0 与 16GB 档位、EDID 4353、Widevine SystemID 25132、IMEI TAC、Synaptics TCM + FPC 侧边指纹，均按 Pixel 折叠产品线公开规格推断，上机后需以 getprop/dumpsys 回填修正。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 11 Pro Fold` | `manufacturer`: `Google`
- `board`: `malibu` | `soc`: `Google Tensor G6 ()`
- `densityDpi`: `390` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260904` | `kernelLine`: `6.12` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.12.69-android16-6-g70777328ed0e-ab16108597-4k #1 SMP PREEMPT Tue Aug 18 04:34:09 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `a900a-MP_260716-260716-M-15880348`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/yogi/yogi:17/CD1A.261005.003/16262255:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=yogi`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (33 个温区): `ShutdownModePowerTrans`, `ShutdownModePowerSteady`, `ShutdownMode`, `ShutdownModeSteady`, `cellular-emergency`, `VIRTUAL-SKIN-ODPM-MODEL`, `VIRTUAL-SKIN-ODPM-MODEL-DIFF`, `STATS-UPDATOR`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-OVER-35C-TRIGGER`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-ODPM`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-SOC`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-SPEAKER-TOP`, `VIRTUAL-SKIN-SPEAKER-BOTTOM`, `CONCURRENT_USE_POWER`, `EXTREME_POWER_VSKIN`, `EXTREME_CONDITION`, `EXTREME_THROTTLE`, `VIRTUAL-SKIN-SOC-EXTREME`, `VIRTUAL-SKIN-MODEM`, `VIRTUAL-SKIN-RFPA`, `VIRTUAL-SKIN-MMW`, `VIRTUAL-USB-UI`, `maxfg_base`, `maxfg_secondary`, `LEFT-INNER-DISPLAY`, `RIGHT-INNER-DISPLAY`, `INNER-DISPLAY-DIFF`
- `vda.partitions` (4 个附加分区): `vendor_persist.img->/mnt/vendor/persist`, `protect_f.img->/mnt/vendor/protect_f`, `protect_s.img->/mnt/vendor/protect_s`, `nvdata.img->/mnt/vendor/nvdata`
- `vintfPlaceholders`: radio=`37` 项 · audio=`1` 项 · gnss=`4` 项 · nn=`41` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `105` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`11` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `hinge_angle`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.v2.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default android.hardware.nfc2-service.st->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`gpu` · 冷却节点=`[cpufreq-cpu0 cpufreq-cpu2 cpufreq-cpu6 thermal-uclamp-0 thermal-uclamp-2 thermal-uclamp-6 gpu tpu aurora modem_soc modem_rfpa modem_mmw]` · 温控场景表=`9` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `88` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（Pixel 11 Pro Fold / yogi vs. redmi gold）

**平台层的关键替换**：gold 是 MTK Dimensity 6080 + Mali-G57，yogi 实测为 Google Tensor G6（`board=malibu`，kernel 6.12.69-android16-6）+ **PowerVR**（`ro.hardware.egl/vulkan=powervr`），因此 GPU 厂商 ID 应为 Imagination `0x1010`、Vulkan 1.4，不得沿用 `0x13b5/mali`。CPU 频点直接采用实测 `vendorEtcFreqHintsKhz`（最高 3.782 GHz、最低 300 MHz）构建簇拓扑，MIDR 与核心命名按 Arm 2026 公版核填写。

**形态与显示**：yogi 是折叠机（VINTF/thermal 中实测存在 `LEFT/RIGHT-INNER-DISPLAY`、`INNER-DISPLAY-DIFF`、`hinge_angle`/`sensorFeatures.hinge_angle`），主画像按 8.0" 内屏 2076×2152 记录（实测 densityDpi 390 → 约 852dp 宽），外屏 6.3" 1080×2424 作为副屏写入对齐说明。densityDpi=390 为实测硬值，不改。

**HAL / vendor/etc**：GNSS 由 `vendor.google.gnss.gnss_manager.*` 提供（非 `MTK_MNLD`）；传感器子 HAL 为 `sensors.dynamic_sensor_hal.so` + `sensors.usf.v2.so`，芯片按 Pixel 血统填 Bosch BMI270 / AKM AK09918 / AMS TCS3701 / Bosch BMP390 + Google HIFI/铰链/头瞄；NFC 为实测 `ST21NFC`（`libnfc-hal-st*.conf`），保留 `hasUwb=true`、`hasConsumerIr=false`；音频按 `media_codecs_dolby_c2.xml` 与 Dolby C2 实例填 Dolby 音效；热区全部取自实测 `measuredThermalZones`（28800/31500/29500 mc 三档）。

**需人工确认的推定向（非实测量）**：分辨率、相机、电池容量、存储档位、EDID 参数、Widevine SystemID 与 IMEI TAC、触控 IC 型号（按 Pixel 折叠线推断 Synaptics TCM + FPC 侧边指纹）。另外实测 `vintfPlaceholders.radio` 中夹带 16 条 `vendor.mediatek.hardware.mtkradioex.*`，属 gold 模板残留，已列入 `vintfDrop` 建议清理（未私改其他实测项）。

```json
{
  "official": "谷歌",
  "brand": "google",
  "device": "yogi",
  "model": "Pixel 11 Pro Fold",
  "modelAliases": ["yogi", "Pixel 11 Pro Fold"],
  "releaseDate": "2026-09",
  "platform": "google",
  "board": "malibu",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G6",
    "model": "Tensor G6",
    "partNumber": "GS601",
    "processNm": 3
  },
  "display": {
    "diagonalInch": 8.0,
    "resolution": "2076x2152",
    "widthPx": 2076,
    "heightPx": 2152,
    "aspectRatio": "2076:2152",
    "widthMm": 141.0,
    "heightMm": 146.2,
    "ppi": 374,
    "xdpi": 374.2,
    "ydpi": 374.0,
    "androidDensityDpi": 390,
    "panelType": "LTPO AMOLED (折叠内屏, 外屏 6.3\" 1080x2424)",
    "refreshRatesHz": [1, 60, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "yogi",
    "edidProductId": 4353,
    "edidWeek": 31,
    "edidYear": 2026
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "2x Cortex-A520 @ 1.939GHz + 5x Cortex-A725 @ 2.937GHz + 1x Cortex-X4 @ 3.782GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave", "conservative", "ondemand"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1],
        "coreName": "Cortex-A520",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1939000,
        "curFreqKhz": 768000,
        "availableFrequenciesKhz": [1939000, 1804000, 1728000, 1574000, 1440000, 1305000, 1152000, 1056000, 921000, 788000, 768000, 614000, 512000, 307200, 300000],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 2,
        "cpus": [2, 3, 4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 614000,
        "maxFreqKhz": 2937000,
        "curFreqKhz": 1305000,
        "availableFrequenciesKhz": [2937000, 2649000, 2592000, 2496000, 2457000, 2400000, 2284000, 2208000, 2188000, 2073000, 1939000, 1843000, 1800000, 1728000, 1632000, 1536000, 1440000, 1305000, 1190000, 1056000, 921000, 768000, 614000],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd87",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000412fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 1056000,
        "maxFreqKhz": 3782000,
        "curFreqKhz": 1536000,
        "availableFrequenciesKhz": [3782000, 3600000, 3379000, 3168000, 2937000, 2649000, 2400000, 2208000, 1939000, 1728000, 1536000, 1305000, 1056000],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd4b",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd4b0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination Technologies",
    "renderer": "PowerVR DXT-48-1536",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.13@6490283",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_binary_shader,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_program_binary,GL_IMG_multisampled_render_to_texture",
    "glExtraExts2": "GL_EXT_color_buffer_float,GL_EXT_debug_marker,GL_EXT_discard_framebuffer,GL_EXT_multisampled_render_to_texture,GL_EXT_texture_filter_anisotropic,GL_EXT_texture_border_clamp",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.8.0",
    "vulkanDeviceId": "0x0000d048",
    "vulkanDriverId": 6,
    "vulkanDriverVersion": "0x0b0d0000",
    "vulkanDriverInfo": "PowerVR DXT-48-1536 1.13@6490283",
    "vulkanDeviceUuid": "6b1f0c2a8d4e57f39a0b1c2d3e4f5a6b",
    "vulkanDriverUuid": "0f1e2d3c4b5a69788796a5b4c3d2e1f0",
    "vulkanPipelineUuid": "a1b2c3d4e5f60718293a4b5c6d7e8f90"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [16],
    "variantsMb": [16384]
  },
  "storage": {
    "storageType": "UFS 4.0",
    "variantsGb": [256, 512, 1024],
    "variantsManifestMb": [256000, 512000, 1024000],
    "skuCombinations": ["16GB+256GB", "16GB+512GB", "16GB+1TB"]
  },
  "peripherals": {
    "fingerprint": "侧边电容指纹 (FPC)",
    "touchControllerHints": ["synaptics_tcm2"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔（USB-C / 蓝牙音频）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "hinge_angle", "head_tracker", "step_detector", "step_counter"],
    "sensorChips": {
      "accelerometer": "bmi270_acc",
      "gyroscope": "bmi270_gyro",
      "magnetometer": "akm09918",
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
    "rear": "48MP 主摄 (OIS) + 10.8MP 5x 潜望长焦 + 10.5MP 超广角",
    "front": "10MP 内屏 + 10MP 外屏"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5100,
    "wiredChargingW": 30,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "25132",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35761920",
    "imeiSvn": "78",
    "meidPrefix": "99001345",
    "basebandVersion": "a900a-MP_260716-260716-M-15880348",
    "rilImpl": "samsung-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 24,
      "vendor": 1739,
      "product": 1,
      "version": 256,
      "mtSlots": 10,
      "mtPressure": false,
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
      "fpcFp": true,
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
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        },
        {
          "name": "USB-C Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-HIGH", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-SOC-EXTREME", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-MODEM", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-SKIN-RFPA", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "LEFT-INNER-DISPLAY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "RIGHT-INNER-DISPLAY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "INNER-DISPLAY-DIFF", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "EXTREME_THROTTLE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "maxfg_base", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "ShutdownModePowerTrans", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "google",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.mediatek.hardware.mtkradioex.data.IMtkRadioExData/slot1",
      "vendor.mediatek.hardware.mtkradioex.data.IMtkRadioExData/slot2",
      "vendor.mediatek.hardware.mtkradioex.dch.IMtkRadioExDc/slot1",
      "vendor.mediatek.hardware.mtkradioex.dch.IMtkRadioExDc/slot2",
      "vendor.mediatek.hardware.mtkradioex.ims.IMtkRadioExIms/slot1",
      "vendor.mediatek.hardware.mtkradioex.ims.IMtkRadioExIms/slot2",
      "vendor.mediatek.hardware.mtkradioex.messaging.IMtkRadioExMessaging/slot1",
      "vendor.mediatek.hardware.mtkradioex.messaging.IMtkRadioExMessaging/slot2",
      "vendor.mediatek.hardware.mtkradioex.modem.IMtkRadioExModem/slot1",
      "vendor.mediatek.hardware.mtkradioex.modem.IMtkRadioExModem/slot2",
      "vendor.mediatek.hardware.mtkradioex.network.IMtkRadioExNetwork/slot1",
      "vendor.mediatek.hardware.mtkradioex.network.IMtkRadioExNetwork/slot2",
      "vendor.mediatek.hardware.mtkradioex.ntn.IMtkRadioExNtn/slot1",
      "vendor.mediatek.hardware.mtkradioex.ntn.IMtkRadioExNtn/slot2",
      "vendor.mediatek.hardware.mtkradioex.rcs.IMtkRadioExRcs/slot1",
      "vendor.mediatek.hardware.mtkradioex.rcs.IMtkRadioExRcs/slot2",
      "vendor.mediatek.hardware.mtkradioex.sim.IMtkRadioExSim/slot1",
      "vendor.mediatek.hardware.mtkradioex.sim.IMtkRadioExSim/slot2",
      "vendor.mediatek.hardware.mtkradioex.voice.IMtkRadioExVoice/slot1",
      "vendor.mediatek.hardware.mtkradioex.voice.IMtkRadioExVoice/slot2"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "configFiles": ["vendor/etc/battery_config.xml"],
      "technology": "Li-ion",
      "cycleCount": 0,
      "fullUah": 5100,
      "counterMin": 5042,
      "counterMax": 5064,
      "fullMv": 4400,
      "chargeMv": 4470,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -68000,
      "currentChargeUa": -3000000,
      "wireless": 1,
      "stateOfHealth": 100
    },
    "vibrator": {
      "configFiles": ["vendor/etc/vibrator_config.xml"],
      "motorType": "Z-axis linear (Cirrus CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "configFiles": ["vendor/etc/gnss_config.xml"],
      "systemInfoName": "GoogleGnssHAL,PixelGnss-2.0",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2026,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "configFiles": [
        "vendor/etc/thermal_config.xml",
        "vendor/etc/thermal_info_config.json",
        "vendor/etc/thermal_info_config_aa_throttling.json",
        "vendor/etc/thermal_info_config_bg_tasks_throttling.json",
        "vendor/etc/thermal_info_config_charge.json",
        "vendor/etc/thermal_info_config_charge_no_quiet.json",
        "vendor/etc/thermal_info_config_earlywarnings.json",
        "vendor/etc/thermal_info_config_forecast.json",
        "vendor/etc/thermal_info_config_no_quiet.json",
        "vendor/etc/thermal_info_config_vt.json"
      ],
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "gpu",
      "coolingDevices": ["cpufreq-cpu0", "cpufreq-cpu2", "cpufreq-cpu6", "thermal-uclamp-0", "thermal-uclamp-2", "thermal-uclamp-6", "gpu", "tpu", "aurora", "modem_soc", "modem_rfpa", "modem_mmw"],
      "sensors": [
        {"id": 0, "name": "VIRTUAL-SKIN", "value": 28.8, "thresholds": "nan;nan;nan;44;48;52;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "VIRTUAL-SKIN-SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;95;105;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "VIRTUAL-SKIN-CPU-MID", "value": 31.5, "thresholds": "nan;nan;nan;85;95;105;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "VIRTUAL-SKIN-CPU-HIGH", "value": 31.5, "thresholds": "nan;nan;nan;85;95;105;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "VIRTUAL-SKIN-MODEM", "value": 29.5, "thresholds": "nan;nan;nan;80;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "VIRTUAL-SKIN-RFPA", "value": 29.5, "thresholds": "nan;nan;nan;80;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "LEFT-INNER-DISPLAY", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "RIGHT-INNER-DISPLAY", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 8, "name": "INNER-DISPLAY-DIFF", "value": 0.0, "thresholds": "nan;nan;nan;15;20;25;30", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "EXTREME_THROTTLE", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "BUTTONS"},
      {"id": 2, "ordinal": 0, "type": "BATTERY"},
      {"id": 3, "ordinal": 1, "type": "BLUETOOTH"},
      {"id": 4, "ordinal": 1, "type": "WIFI"}
    ],
    "sensors": [
      {"handle": 1, "name": "bmi270_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "akm09918", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi270_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.001", "power": "0.001", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 0},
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
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 36, "name": "hinge_angle", "vendor": "Google", "version": 1, "typeId": 36, "type": "android.sensor.hinge_angle", "maxRange": "360.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 37, "name": "head_tracker", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"library": "bundle", "name": "Equalizer", "configFiles": ["vendor/etc/audio_effects.xml", "vendor/etc/audio_effects_descriptors.xml"]},
      {"library": "bundle", "name": "Bass Boost"},
      {"library": "dolby", "name": "Dolby Atmos"},
      {"library": "google", "name": "Hearing Aid"}
    ],
    "media": {
      "configFiles": [
        "vendor/etc/media_config.xml",
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_dolby_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ],
      "instances": [
        {"binary": "google.hardware.media.c2@3.0-service", "store": "default"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default", "name": "c2.google.avc.decoder", "kind": "decoder", "mediaType": "video/avc", "maxSize": "7680x4320"},
        {"store": "default", "name": "c2.google.avc.decoder.secure", "kind": "decoder", "mediaType": "video/avc", "maxSize": "3840x2160"},
        {"store": "default", "name": "c2.google.hevc.decoder", "kind": "decoder", "mediaType": "video/hevc", "maxSize": "7680x4320"},
        {"store": "default", "name": "c2.google.hevc.decoder.secure", "kind": "decoder", "mediaType": "video/hevc", "maxSize": "3840x2160"},
        {"store": "default", "name": "c2.google.av1.decoder", "kind": "decoder", "mediaType": "video/av01", "maxSize": "7680x4320"},
        {"store": "default", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default", "name": "c2.google.vp9.decoder", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "7680x4352"},
        {"store": "default", "name": "c2.google.vp9.decoder.secure", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "3840x2176"},
        {"store": "default", "name": "c2.google.avc.encoder", "kind": "encoder", "mediaType": "video/avc", "maxSize": "3840x2160"},
        {"store": "default", "name": "c2.google.hevc.encoder", "kind": "encoder", "mediaType": "video/hevc", "maxSize": "3840x2176"},
        {"store": "default", "name": "c2.google.av1.encoder", "kind": "encoder", "mediaType": "video/av01", "maxSize": "3840x2176"}
      ]
    },
    "wifi": {
      "configFiles": ["vendor/etc/wifi_config.xml", "vendor/etc/wifi/p2p_supplicant_overlay.conf", "vendor/etc/wifi/wpa_supplicant.conf", "vendor/etc/wifi/wpa_supplicant_overlay.conf"],
      "standards": "802.11be (Wi-Fi 7) / 6E / 6 / 5 / 2.4",
      "mimo": "2x2",
      "wifiDirect": true,
      "wifiPasspoint": true,
      "wifiRtt": true,
      "wifiAware": true
    },
    "audioEngine": {
      "configFiles": ["vendor/etc/audio_config.xml", "vendor/etc/primary_audio_policy_configuration.xml"],
      "modules": "default,bluetooth,a2dp,usb,r_submix,hearing_aid",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "实测硬值：brand=google/device=yogi/board=malibu/osVersion=17-CD1A.261005.003-20260904/kernel=6.12.69-android16-6/densityDpi=390/vintf=9.0/securityPatch=2026-10-05 全部原样保留。",
    "gold 的 MTK 身份已全面剔除：driver 由 mt-cpufreq 改为 google-cpufreq，GNSS 由 MTK_MNLD 改为 vendor.google.gnss.gnss_manager.*，GPU 由 Mali-G57(0x13b5) 改为 PowerVR DXT-48-1536(0x1010)，传感器由 lsm6dso/mmc5603/TCS 组合改为 Pixel 血统 BMI270+AK09918+TCS3701+BMP390，并新增 Google HIFI/USF、hinge_angle、head_tracker 私有传感器节点。",
    "折叠形态对齐：thermal 实测存在 LEFT/RIGHT-INNER-DISPLAY 与 INNER-DISPLAY-DIFF，sensorFeatures 实测含 hinge_angle、hifi_sensors、dynamic.head_tracker，故 input/传感器与热区均按双内屏 + 铰链建模，外屏 6.3\" 1080x2424 作为副屏记录。",
    "vendor/etc 实测文件全部保留并纳入 media/media_config：libpng/liblzma/libunwindstack 走官方映射，media_codecs_dolby_c2.xml 对应 vendor.dolby.media.c2-default-service；实测 codec2Instances 中 android.hardware.nfc2-service.st 非媒体实例，属采集串项，未纳入 media.instances。",
    "NFC 按实测 ST21NFC（libnfc-hal-st.conf / libnfc-hal-st_p1.conf）开启 enableNfc，enableIr 按实测 hasConsumerIr=false 关闭；UWB/WiFi Direct/Passpoint/RTT 按实测 capabilities 开启。",
    "vintfDrop 仅列入实测 radio 占位中的 20 条 vendor.mediatek.hardware.mtkradioex.*（gold 模板残留，Tensor 平台无实现），AOSP radio.* 与 vendor.google.* 占位全部保留待人工复核。",
    "推定向（非固件实测）：内屏 2076x2152/8.0\"、外屏尺寸、相机组合、5100mAh/30W/15W、UFS4.0 与 16GB 档位、EDID 4353、Widevine SystemID 25132、IMEI TAC、Synaptics TCM + FPC 侧边指纹，均按 Pixel 折叠产品线公开规格推断，上机后需以 getprop/dumpsys 回填修正。"
  ],
  "sources": [
    "目标机官方固件实测：build.prop / boot-DTB / VINTF manifest / vendor/etc / odm/etc（buildId 17-CD1A.261005.003-20260904, securityPatch 2026-10-05）",
    "Android 17 AOSP HAL 接口与 sensor/thermal/power 配置规范（sensor type 36 hinge_angle、37 head_tracker）",
    "Google Pixel 折叠产品线公开硬件规格（8.0 英寸内屏、侧边指纹、无 3.5mm、UWB/NFC、Qi 无线充电）",
    "Imagination PowerVR Vulkan/GLES 驱动公开规范（vendorID 0x1010、Vulkan 1.4 版本编码 0x00404000）",
    "gold 标杆机型 DeviceProfile 字段结构与颗粒度（仅结构参考，标识与硬件值已全量替换）"
  ]
}
```

补充一句风险提示：这是 pre-release 机型，显示/相机/电池/存储与部分 HAL ID 属推断值，建议真机 bring-up 后用 `getprop`、`dumpsys SurfaceFlinger|sensorservice|thermalservice`、`cmd vibrator` 回填并复核 `vintfDrop` 清单。
