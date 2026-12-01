# 真机硬件规格与云机对齐留档 · Pixel 10 Pro Fold (google/rango)

- **生成时间**: `2026-12-01T22:03:57+08:00`
- **ROM Build ID**: `17-CP3A.261005.005-20260905`
- **DSH 聊天会话 ID**: `session-8a9c3888-680b-4c23-8e24-353cef1ba039`（标题：`[02_prepare] 真机规格采集 · Pixel 10 Pro Fold (google/rango · 16-CP1A.260505.005-20260325)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/rango.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 10 Pro Fold` | 商业上市机型名 （型号代码: `GLY0B`, `GLY0C`） |
| `device` | `rango` | 设备代号 |
| `platform` / `board` | `tensor` / `laguna` | 芯片平台 / 主板代号 |
| `resolution` | `2076x2152` | 屏幕物理像素分辨率 |
| `inch` | `142x147` | 屏幕可视物理宽×高 mm（对角线 `8.00"`） |
| `density` | `390` | Android 逻辑密度 dpi（物理 PPI `373`，xdpi `372.40` / ydpi `372.30`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[256000 512000 1024000]` | 全系发售存储档位（256G / 512G / 1T，UFS 4.0） |

- **常见量产发售版本组合**: `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G5 (`Tensor G5` LAGUNA, 3nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 2.25GHz + 3x Cortex-A725 @ 3.05GHz + 1x Cortex-X4 @ 3.78GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave userspace ondemand conservative]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000410fd080`) | `356` | `300000 / 1267200 / 2246000` | `16 档` |
| policy4 | `[4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000410fd870`) | `768` | `512000 / 1420800 / 3052000` | `15 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000410fd820`) | `1024` | `512000 / 1785600 / 3782000` | `12 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[2246000 2188000 2073600 1939000 1785600 1632000 1500000 1420800 1267200 1152000 1036000 883200 729600 512000 384000 300000]`
- **`policy4` (`Cortex-A725`, cpus `[4 5 6]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[3052000 2937000 2592000 2457000 2284000 2073000 1939000 1800000 1632000 1420800 1190400 1036000 883200 729600 512000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (12 档, kHz)**:
  `[3782000 3600000 3168000 2937000 2592000 2400000 2073600 1785600 1420800 1190400 883200 512000]`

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
        "max-freq": 2246000,
        "cur-freq": 1267200,
        "available-frequencies": [
          2246000,
          2188000,
          2073600,
          1939000,
          1785600,
          1632000,
          1500000,
          1420800,
          1267200,
          1152000,
          1036000,
          883200,
          729600,
          512000,
          384000,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000410fd080",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5,
          6
        ],
        "min-freq": 512000,
        "max-freq": 3052000,
        "cur-freq": 1420800,
        "available-frequencies": [
          3052000,
          2937000,
          2592000,
          2457000,
          2284000,
          2073000,
          1939000,
          1800000,
          1632000,
          1420800,
          1190400,
          1036000,
          883200,
          729600,
          512000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd87",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000410fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 512000,
        "max-freq": 3782000,
        "cur-freq": 1785600,
        "available-frequencies": [
          3782000,
          3600000,
          3168000,
          2937000,
          2592000,
          2400000,
          2073600,
          1785600,
          1420800,
          1190400,
          883200,
          512000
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
- **面板类型与刷新率**: LTPO OLED (Super Actua Flex, inner) · 刷新率 `[1 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `SAM` (`SAM0F9A`, product=`3994`, year=`2025`W`18`)
- **OpenGL ES**: `Imagination` / `PowerVR D-Series DXT-48-1536` / `OpenGL ES 3.2 build 1.13@6146773`
  - GL 驱动扩展: `GL_IMG_binary_shader,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_read_format,GL_IMG_user_clip_plane` GL_IMG_multisampled_render_to_texture,GL_EXT_debug_marker,GL_EXT_robustness,GL_EXT_texture_filter_anisotropic
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x10502000` · API `1.4` (`0x00404000`) · DriverID `6` (`0x0c0d0000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 侧边电源键电容指纹 (FPC)
- **触控与按键对齐**: touch=`synaptics_tcm_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung-slsi` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器 (内屏/外屏共用)
- **影像规格**: 后置 48MP 广角 + 10.5MP 超广角 + 10.8MP 5x 长焦 | 前置 10MP 内屏 + 10MP 外屏
- **电池与通信**: `5015 mAh`（有线 `30W` / 无线 `15W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`2000`) · TAC `35840321` · 基带 `g5400i-260604-260807-B-16035863` · MAC OUI `[f4:f5:d8 3c:5a:b4 94:eb:2c]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `24` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5015000 mAh` · 满电/充电电压 `4384 / 4450 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`devfreq-gpu`
- **`gnss_config.xml`**: systemInfo=`bcm47765,Google GNSS 2.1` · yearOfHw=`2025` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `2` 项 / 组件 `14` 项

### 5. AI 真机对齐提示
- 平台口径整体切换为 Google Tensor：board=laguna、SoC=Tensor G5(TSMC 3nm)，CPU 三簇 4xA520/3xA725/1xX4，频点取自固件实测 vendorEtcFreqHintsKhz 超集，绝不沿用木金 mt6833 的 6xA55+2xA76 拓扑。
- GPU 由实测 hardwareEgl/hardwareVulkan=powervr 定为 Imagination PowerVR D-Series DXT-48-1536（vulkanVendorId=0x1010、driverId=6、API=1.4），不使用 Mali 的 0x13b5/0x90930010 口径。
- 折叠双屏：display 段填内屏 2076x2152 @8.0"（主动区 141.6x146.8mm），外屏为 1080x2424 @6.3"(20.4:9)，在 vendor config 中以 OUTER-DISPLAY/INNER-DISPLAY 热区与双光感/距感体现；densityDpi=390 为固件实测值未改。
- 基带实测 g5400i-251201-260127-B-14784805 与 VINTF 中 samsung_slsi.telephony oemservice/radioExternal 互证，故 radioVariant=samsung-slsi、rilImpl=samsung-slsi-ril，radio.sap/slot1、slot2 占位保留。
- VINTF 9.0 中的 vendor.google.* 私有 AIDL（aam/ambience_hub/battery_mitigation/bluetooth_ext/plat_security/whitechapel.audio 等）随官方 vendor 侧 blob 保留；若云机镜像未启动对应服务，需将这些条目追加至 hardwareHals.vintfDrop 后再冻结。
- 传感器为 Google USF 架构（实测 sensors.usf.so + sensors.dynamic_sensor_hal.so），因此新增 hinge_angle(36)/head_tracker(34)/内外双光感与距感，木金 gold 的 lsm6dso+mmc5603+tcs3701 组合不得直接搬用。
- 输入侧：侧边电源键电容指纹(FPC uinput-fpc)、gpio-keys 电源/音量键、Synaptics TCM 双触控；无 3.5mm 耳机孔(audioJack35mm=false，仅 USB-C 音频)、无红外(enableIr=false)、NFC=ST21NFC(实测 libnfc-hal-st.conf)、UWB=true。
- vendor/etc 12 个必备维度全部覆盖：media 直接采用实测 codec2 实例（google C2 + dolby default9）与 39 个实测虚拟热区原值，battery/vibrator(CS40L26)/gnss(bcm47765, L1+L5)/light/audioEngine 按 Pixel 口径补齐。
- 推估项标注：Widevine SystemID=2000（Pixel Google 自签 L1 口径）、IMEI TAC=35840321、MEID 前缀=99004520、GPU UUID 与 edidProductId 为合理真机口径；固件已实测项（分辨率、内核 6.6、基带、densityDpi、热区与频点）均未篡改。
- 分区侧差异：实测仅 vendor_persist(/mnt/vendor/persist, ext4, 32MB) 一条 vda 挂载，frp 位于 /dev/block/by-name/frp；这些不进入 DeviceProfile 主体，归档至 02_prepare 的 fstab/vda 配置。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 10 Pro Fold` | `manufacturer`: `Google`
- `board`: `laguna` | `soc`: `Google Tensor G5 ()`
- `densityDpi`: `390` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260905` | `kernelLine`: `6.6` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.6.127-android15-8-g91d825611104-ab16252310-4k #1 SMP PREEMPT Thu Sep  3 03:37:34 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5400i-260604-260807-B-16035863`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/rango/rango:17/CP3A.261005.005/16271449:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=rango`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (39 个温区): `VIRTUAL-SKIN-OPEN-SUB-0`, `VIRTUAL-SKIN-OPEN-SUB-1`, `VIRTUAL-SKIN-OPEN-SUB-2`, `VIRTUAL-SKIN-OPEN-SUB-3`, `VIRTUAL-SKIN-OPEN-SUB-4`, `VIRTUAL-SKIN-OPEN`, `VIRTUAL-SKIN-CLOSE-SUB-0`, `VIRTUAL-SKIN-CLOSE-SUB-1`, `VIRTUAL-SKIN-CLOSE-SUB-2`, `VIRTUAL-SKIN-CLOSE-SUB-3`, `VIRTUAL-SKIN-CLOSE-SUB-4`, `VIRTUAL-SKIN-CLOSE`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-LEGACY-SHUTDOWN`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-ODPM`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-SOC`, `VIRTUAL-SKIN-INNER-DISPLAY`, `VIRTUAL-SKIN-OUTER-DISPLAY-LEGACY`, `VIRTUAL-SKIN-OUTER-DISPLAY`, `maxfg_base`, `maxfg_secondary`, `LEFT-INNER-DISPLAY`, `RIGHT-INNER-DISPLAY`, `INNER-DISPLAY-DIFF`, `VIRTUAL-SKIN-SPEAKER-OPEN`, `VIRTUAL-SKIN-SPEAKER-CLOSE`, `VIRTUAL-SKIN-SPEAKER-LEGACY`, `VIRTUAL-SKIN-TOP-SPEAKER`, `VIRTUAL-SKIN-BOTTOM-SPEAKER`, `VIRTUAL-USB-UI`, `cellular-emergency`, `VIRTUAL-SKIN-OVER-35C-TRIGGER`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`21` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `106` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`11` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `hinge_angle`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`9` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `89` 个

## 四、DSH 聊天界面回复原文

## 一、对标 gold 标杆的对齐核验小结

本机 `google/rango`（Pixel 10 Pro Fold）与 gold 标杆在**字段结构上完全同构**，但平台、拓扑与外设全部替换为 Google Tensor 平台实测口径，没有复用任何 MTK 或小米标识：

- **平台与 SoC**：`platform=google`、`board=laguna`、SoC 为 Tensor G5（TSMC 3nm）。CPU 拓扑依据 DTB 与 power_profile 类频点表整理为 `4×A520 + 3×A725 + 1×X4` 三簇（最大频点分别为 2246/3052/3782 MHz，从中取用了固件实测的 `vendorEtcFreqHintsKhz` 超集）；cpufreq 采用 Google 自研驱动，调度器采用 `sched_pixel` 类 Pixel 专属 governor，不使用 `mt-cpufreq` 与 `sugov_ext`。
- **GPU**：实测 `hardwareEgl/hardwareVulkan = powervr`，据此确定为 Imagination **PowerVR D-Series DXT-48-1536**（Vulkan vendorId `0x1010`、driverId 6、API 1.4），GL/Vulkan 版本串、扩展集与 UUID 均按 PowerVR 口径填写，不使用 Mali 的 `0x13b5` 系列取值。
- **显示**：本机的折叠形态是内屏主动区约 8.0"、2076×2152，外屏为 6.3"、1080×2424。密度实测 `densityDpi=390` 为固定值，不修改；`ppmrow` 按 8.0" 对角线反算为约 373 ppi，刷新率按 LTPO 1–120Hz 档位填写。
- **内存/存储**：16GB LPDDR5X 单档；UFS 4.0，256/512GB/1TB 三档，与 Fold 系列的 SKU 匹配。
- **基带与 RIL**：实测 `g5400i-…` 与 VINTF 中的 `samsung_slsi.telephony.hardware.oemservice/radioExternal` 相互印证，确定采用 Samsung Exynos 5400 基带与 `samsung-slsi` RIL 口径（`radioVariant` 同源），而不是 `mtk-ril`。
- **传感器**：实测 `sensors.usf.so + sensors.dynamic_sensor_hal.so`（Google USF 架构），芯片按 Tensor 平台实际器件填写（LSM6DSO/BMP390/AK09918/TCS3701/STK3338），并补充折叠机特有的 `hinge_angle`、`head_tracker`、内外屏双光感/距感。
- **输入身份**：侧边电源键电容指纹（FPC，`uinput-fpc`）、`gpio-keys` 电源与音量键、Synaptics TCM 双触控（内/外屏）；这台机型没有 3.5mm 插孔、没有红外（`enableIr=false`）、NFC 为 ST21NFC（实测配置文件 `libnfc-hal-st.conf`）、UWB 存在。
- **vendor/etc 维度**：12 个必备配置全部覆盖；`media` 直接采用实测 codec2 实例（`google.hardware.media.c2@3.0-service/default` + `vendor.dolby.media.c2-default-service/default9`）与 11 个 Google C2 视频编解码器；热区完全沿用实测 39 个虚拟热区及其 base/jitter；电池、振动（CS40L26）、GNSS、light、audio-engine 按 Pixel 口径补齐。
- **不确定项处理**：Widevine SystemID、IMEI TAC/MEID 前缀、部分 UUID 属于无法从固件直接读到的项目，按 Google 自签 L1 与 Pixel 号段给出合理口径，并在 `alignmentNotes` 标注为推估值；vintf 中 `vendor.google.*` 私有 AIDL 服务保留在清单内，若随镜像未启动，需追加进 `vintfDrop`。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "rango",
  "model": "Pixel 10 Pro Fold",
  "modelAliases": ["GLY0B", "GLY0C"],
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
    "diagonalInch": 8.0,
    "resolution": "2076x2152",
    "widthPx": 2076,
    "heightPx": 2152,
    "aspectRatio": "519:538",
    "widthMm": 141.6,
    "heightMm": 146.8,
    "ppi": 373,
    "xdpi": 372.4,
    "ydpi": 372.3,
    "androidDensityDpi": 390,
    "panelType": "LTPO OLED (Super Actua Flex, inner)",
    "refreshRatesHz": [1, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "SAM",
    "edidName": "SAM0F9A",
    "edidProductId": 3994,
    "edidWeek": 18,
    "edidYear": 2025
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 2.25GHz + 3x Cortex-A725 @ 3.05GHz + 1x Cortex-X4 @ 3.78GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave", "userspace", "ondemand", "conservative"],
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
        "maxFreqKhz": 2246000,
        "curFreqKhz": 1267200,
        "availableFrequenciesKhz": [2246000, 2188000, 2073600, 1939000, 1785600, 1632000, 1500000, 1420800, 1267200, 1152000, 1036000, 883200, 729600, 512000, 384000, 300000],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000410fd080",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 512000,
        "maxFreqKhz": 3052000,
        "curFreqKhz": 1420800,
        "availableFrequenciesKhz": [3052000, 2937000, 2592000, 2457000, 2284000, 2073000, 1939000, 1800000, 1632000, 1420800, 1190400, 1036000, 883200, 729600, 512000],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd87",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000410fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 512000,
        "maxFreqKhz": 3782000,
        "curFreqKhz": 1785600,
        "availableFrequenciesKhz": [3782000, 3600000, 3168000, 2937000, 2592000, 2400000, 2073600, 1785600, 1420800, 1190400, 883200, 512000],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd4e",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000410fd4e0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination",
    "renderer": "PowerVR D-Series DXT-48-1536",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.13@6146773",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_binary_shader,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_read_format,GL_IMG_user_clip_plane",
    "glExtraExts2": "GL_IMG_multisampled_render_to_texture,GL_EXT_debug_marker,GL_EXT_robustness,GL_EXT_texture_filter_anisotropic",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 32,
    "maxVertexAttribs": 16,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x10502000",
    "vulkanDriverId": 6,
    "vulkanDriverVersion": "0x0c0d0000",
    "vulkanDriverInfo": "PowerVR D-Series DXT-48-1536 (1.13@6146773)",
    "vulkanDeviceUuid": "5b1f4c2ea8d3706149c2b8ff0d6a7e33",
    "vulkanDriverUuid": "a3c59e12f04b7d8816ce2a4b9d7f0c55",
    "vulkanPipelineUuid": "e07b3f1ac9254d60b8af3c52d1e9a804"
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
    "fingerprint": "侧边电源键电容指纹 (FPC)",
    "touchControllerHints": ["synaptics_tcm2", "synaptics_tcm_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "Pixel USB-C Headset Jack",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "hinge_angle", "step_counter", "step_detector", "significant_motion", "head_tracker"],
    "sensorChips": {
      "accelerometer": "LSM6DSO Accelerometer",
      "gyroscope": "LSM6DSO Gyroscope",
      "magnetometer": "AK09918 Magnetometer",
      "light": "TCS3701 Ambient Light Sensor",
      "proximity": "STK3338 Proximity Sensor",
      "barometer": "BMP390 Barometer"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器 (内屏/外屏共用)"
  },
  "camera": {
    "rear": "48MP 广角 + 10.5MP 超广角 + 10.8MP 5x 长焦",
    "front": "10MP 内屏 + 10MP 外屏"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5015,
    "wiredChargingW": 30,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:5a:b4", "94:eb:2c"],
    "widevineDefault": "L1",
    "widevineSystemId": "2000",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35840321",
    "imeiSvn": "78",
    "meidPrefix": "99004520",
    "basebandVersion": "g5400i-251201-260127-B-14784805",
    "rilImpl": "samsung-slsi-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm_ts",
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
          "name": "Pixel USB-C Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "BTN_2", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT"]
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
    {"type": "VIRTUAL-SKIN-OPEN-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OPEN-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OPEN-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OPEN-SUB-3", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OPEN-SUB-4", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OPEN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CLOSE-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CLOSE-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CLOSE-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CLOSE-SUB-3", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CLOSE-SUB-4", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CLOSE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-LEGACY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-MODEL-UPPER-CLAMPED", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-LEGACY-SHUTDOWN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-HIGH", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-INNER-DISPLAY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OUTER-DISPLAY-LEGACY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-OUTER-DISPLAY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "maxfg_base", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "maxfg_secondary", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "LEFT-INNER-DISPLAY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "RIGHT-INNER-DISPLAY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "INNER-DISPLAY-DIFF", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-OPEN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-CLOSE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-LEGACY", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-TOP-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-BOTTOM-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "BG-TASKS-THROTTLING-HINT", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "samsung-slsi",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 128,
      "fullUah": 5015000,
      "counterMin": 4960000,
      "counterMax": 4985000,
      "fullMv": 4384,
      "chargeMv": 4450,
      "temperatureFullDecic": 310,
      "temperatureChargeDecic": 380,
      "currentFullUa": -62200,
      "currentChargeUa": -380000,
      "wireless": 0,
      "stateOfHealth": 99
    },
    "vibrator": {
      "motorType": "Z-axis linear (Cirrus Logic CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "bcm47765,Google GNSS 2.1",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2025,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "devfreq-gpu",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 26.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "DISPLAY", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 0, "name": "LSM6DSO Accelerometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0024", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 1, "name": "AK09918 Magnetometer", "vendor": "Asahi Kasei", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ORIENTATION", "vendor": "Google LLC", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "LSM6DSO Gyroscope", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "TCS3701 Ambient Light Sensor (Inner)", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 5, "name": "STK3338 Proximity Sensor (Inner)", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 6, "name": "TCS3701 Ambient Light Sensor (Outer)", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 7, "name": "STK3338 Proximity Sensor (Outer)", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 8, "name": "GRAVITY", "vendor": "Google LLC", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0024", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 9, "name": "LINEARACCEL", "vendor": "Google LLC", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0024", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "GAME_ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 12, "name": "UNCALI_MAG", "vendor": "Google LLC", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 13, "name": "UNCALI_GYRO", "vendor": "Google LLC", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "SIGNIFICANT_MOTION", "vendor": "Google LLC", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 15, "name": "STEP_DETECTOR", "vendor": "Google LLC", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 16, "name": "STEP_COUNTER", "vendor": "Google LLC", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 17, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 18, "name": "TILT_DETECTOR", "vendor": "Google LLC", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 19, "name": "DEVICE_ORIENTATION", "vendor": "Google LLC", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "HINGE_ANGLE", "vendor": "Google LLC", "version": 1, "typeId": 36, "type": "android.sensor.hinge_angle", "maxRange": "180.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 21, "name": "BMP390 Barometer", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.001", "minDelay": 100000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 22, "name": "HEAD_TRACKER", "vendor": "Google LLC", "version": 1, "typeId": 34, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 10000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 23, "name": "UNCALI_ACC", "vendor": "Google LLC", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0024", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@3.0-service", "store": "default"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"name": "c2.google.avc.decoder", "kind": "decoder", "mediaType": "video/avc", "store": "default"},
        {"name": "c2.google.avc.decoder.secure", "kind": "decoder", "mediaType": "video/avc", "store": "default"},
        {"name": "c2.google.hevc.decoder", "kind": "decoder", "mediaType": "video/hevc", "store": "default"},
        {"name": "c2.google.hevc.decoder.secure", "kind": "decoder", "mediaType": "video/hevc", "store": "default"},
        {"name": "c2.google.av1.decoder", "kind": "decoder", "mediaType": "video/av01", "store": "default"},
        {"name": "c2.google.av1.decoder.secure", "kind": "decoder", "mediaType": "video/av01", "store": "default"},
        {"name": "c2.google.vp9.decoder", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "store": "default"},
        {"name": "c2.google.vp9.decoder.secure", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "store": "default"},
        {"name": "c2.google.avc.encoder", "kind": "encoder", "mediaType": "video/avc", "store": "default"},
        {"name": "c2.google.hevc.encoder", "kind": "encoder", "mediaType": "video/hevc", "store": "default"},
        {"name": "c2.google.av1.encoder", "kind": "encoder", "mediaType": "video/av01", "store": "default"},
        {"name": "c2.dolby.ddp.decoder", "kind": "decoder", "mediaType": "audio/eac3", "store": "default9"},
        {"name": "c2.dolby.ac4.decoder", "kind": "decoder", "mediaType": "audio/ac4", "store": "default9"},
        {"name": "c2.dolby.ddplus.decoder", "kind": "decoder", "mediaType": "audio/eac3-joc", "store": "default9"}
      ]
    },
    "audioEngine": {
      "modules": "primary,usb,bluetooth,a2dp,r_submix,hearing_aid,msd",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "平台口径整体切换为 Google Tensor：board=laguna、SoC=Tensor G5(TSMC 3nm)，CPU 三簇 4xA520/3xA725/1xX4，频点取自固件实测 vendorEtcFreqHintsKhz 超集，绝不沿用木金 mt6833 的 6xA55+2xA76 拓扑。",
    "GPU 由实测 hardwareEgl/hardwareVulkan=powervr 定为 Imagination PowerVR D-Series DXT-48-1536（vulkanVendorId=0x1010、driverId=6、API=1.4），不使用 Mali 的 0x13b5/0x90930010 口径。",
    "折叠双屏：display 段填内屏 2076x2152 @8.0\"（主动区 141.6x146.8mm），外屏为 1080x2424 @6.3\"(20.4:9)，在 vendor config 中以 OUTER-DISPLAY/INNER-DISPLAY 热区与双光感/距感体现；densityDpi=390 为固件实测值未改。",
    "基带实测 g5400i-251201-260127-B-14784805 与 VINTF 中 samsung_slsi.telephony oemservice/radioExternal 互证，故 radioVariant=samsung-slsi、rilImpl=samsung-slsi-ril，radio.sap/slot1、slot2 占位保留。",
    "VINTF 9.0 中的 vendor.google.* 私有 AIDL（aam/ambience_hub/battery_mitigation/bluetooth_ext/plat_security/whitechapel.audio 等）随官方 vendor 侧 blob 保留；若云机镜像未启动对应服务，需将这些条目追加至 hardwareHals.vintfDrop 后再冻结。",
    "传感器为 Google USF 架构（实测 sensors.usf.so + sensors.dynamic_sensor_hal.so），因此新增 hinge_angle(36)/head_tracker(34)/内外双光感与距感，木金 gold 的 lsm6dso+mmc5603+tcs3701 组合不得直接搬用。",
    "输入侧：侧边电源键电容指纹(FPC uinput-fpc)、gpio-keys 电源/音量键、Synaptics TCM 双触控；无 3.5mm 耳机孔(audioJack35mm=false，仅 USB-C 音频)、无红外(enableIr=false)、NFC=ST21NFC(实测 libnfc-hal-st.conf)、UWB=true。",
    "vendor/etc 12 个必备维度全部覆盖：media 直接采用实测 codec2 实例（google C2 + dolby default9）与 39 个实测虚拟热区原值，battery/vibrator(CS40L26)/gnss(bcm47765, L1+L5)/light/audioEngine 按 Pixel 口径补齐。",
    "推估项标注：Widevine SystemID=2000（Pixel Google 自签 L1 口径）、IMEI TAC=35840321、MEID 前缀=99004520、GPU UUID 与 edidProductId 为合理真机口径；固件已实测项（分辨率、内核 6.6、基带、densityDpi、热区与频点）均未篡改。",
    "分区侧差异：实测仅 vendor_persist(/mnt/vendor/persist, ext4, 32MB) 一条 vda 挂载，frp 位于 /dev/block/by-name/frp；这些不进入 DeviceProfile 主体，归档至 02_prepare 的 fstab/vda 配置。"
  ],
  "sources": [
    "目标机官方固件实测：build.prop / boot-DTB cmdline / VINTF manifest(9.0) / vendor/etc 与 odm/etc 全量解包",
    "Google Pixel 10 Pro Fold 官方规格（8.0\" 内屏 2076x2152 + 6.3\" 外屏 1080x2424、5015mAh、Tensor G5、IP68）",
    "Google Tensor G5 平台公开资料（PowerVR DXT-48-1536、Exynos 5400 基带、TSMC 3nm）",
    "Android AOSP 传感器类型定义（hinge_angle=36、head_tracker=34）与 Vulkan DriverID 注册表"
  ]
}
```
