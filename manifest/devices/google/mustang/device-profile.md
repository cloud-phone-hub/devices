# 真机硬件规格与云机对齐留档 · Pixel 10 Pro XL (google/mustang)

- **生成时间**: `2026-12-01T22:23:25+08:00`
- **ROM Build ID**: `17-CP3A.261005.005-20260905`
- **DSH 聊天会话 ID**: `session-5947cc39-a752-44b9-95b6-a26f16332b16`（标题：`[02_prepare] 真机规格采集 · Pixel 10 Pro XL (google/mustang · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/mustang.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `谷歌` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 10 Pro XL` | 商业上市机型名 （型号代码: `mustang`, `Pixel 10 Pro XL`） |
| `device` | `mustang` | 设备代号 |
| `platform` / `board` | `tensor` / `laguna` | 芯片平台 / 主板代号 |
| `resolution` | `1344x2992` | 屏幕物理像素分辨率 |
| `inch` | `70x156` | 屏幕可视物理宽×高 mm（对角线 `6.80"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `486`，xdpi `486.00` / ydpi `486.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[256000 512000 1024000]` | 全系发售存储档位（256G / 512G / 1T，UFS 4.0） |

- **常见量产发售版本组合**: `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G5 (`Tensor G5` G5-LAGUNA, 3nm)
- **CPU 拓扑**: `2x Cortex-A520 @ 2.284GHz + 5x Cortex-A725 @ 3.052GHz + 1x Cortex-X4 @ 3.782GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1]` | Cortex-A520 | `0xd80` (`0x00000000411fd080`) | `240` | `300000 / 883000 / 2284000` | `13 档` |
| policy2 | `[2 3 4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000410fd870`) | `860` | `729600 / 1267200 / 3052000` | `16 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000410fd821`) | `1024` | `1075200 / 1593000 / 3782000` | `13 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1]`) 全量 `available-frequencies` (13 档, kHz)**:
  `[2284000 2208000 2073000 1939000 1800000 1632000 1500000 1267200 1036000 883000 729000 512000 300000]`
- **`policy2` (`Cortex-A725`, cpus `[2 3 4 5 6]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[3052000 2937000 2592000 2457000 2246000 2073000 1920000 1785600 1632000 1459000 1363000 1267200 1152000 1036000 883000 729600]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (13 档, kHz)**:
  `[3782000 3600000 3168000 2937000 2592000 2400000 2188000 1939000 1785000 1593000 1401000 1190000 1075200]`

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
          1
        ],
        "min-freq": 300000,
        "max-freq": 2284000,
        "cur-freq": 883000,
        "available-frequencies": [
          2284000,
          2208000,
          2073000,
          1939000,
          1800000,
          1632000,
          1500000,
          1267200,
          1036000,
          883000,
          729000,
          512000,
          300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 240,
        "midr": "0x00000000411fd080",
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
        "min-freq": 729600,
        "max-freq": 3052000,
        "cur-freq": 1267200,
        "available-frequencies": [
          3052000,
          2937000,
          2592000,
          2457000,
          2246000,
          2073000,
          1920000,
          1785600,
          1632000,
          1459000,
          1363000,
          1267200,
          1152000,
          1036000,
          883000,
          729600
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd87",
        "revision": 0,
        "capacity": 860,
        "midr": "0x00000000410fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 1075200,
        "max-freq": 3782000,
        "cur-freq": 1593000,
        "available-frequencies": [
          3782000,
          3600000,
          3168000,
          2937000,
          2592000,
          2400000,
          2188000,
          1939000,
          1785000,
          1593000,
          1401000,
          1190000,
          1075200
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd82",
        "revision": 1,
        "capacity": 1024,
        "midr": "0x00000000410fd821",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO AMOLED · 刷新率 `[1 10 24 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOO` (`GOOGLE`, product=`1`, year=`2025`W`32`)
- **OpenGL ES**: `Imagination Technologies` / `PowerVR D-Series DXT-48-1536` / `OpenGL ES 3.2 build 1.20@6721045`
  - GL 驱动扩展: `GL_IMG_binary_shader,GL_IMG_framebuffer_downsample,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_texture_npot,GL_IMG_uniform_buffer_object,GL_IMG_vertex_array_object` GL_EXT_blend_minmax,GL_EXT_color_buffer_half_float,GL_EXT_disjoint_timer_query,GL_EXT_draw_buffers,GL_EXT_float_blend,GL_EXT_multisampled_render_to_texture,GL_EXT_robustness,GL_EXT_sRGB,GL_EXT_texture_compression_astc_ldr,GL_EXT_texture_filter_anisotropic,GL_KHR_debug,GL_OES_texture_compression_astc
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x0000a048` · API `1.4` (`0x00404000`) · DriverID `7` (`0x01140000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声波指纹 (Qualcomm 3D Sonic Gen 2 / QFP)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`slsi` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器 (顶部+底部)
- **影像规格**: 后置 50MP 主摄 + 48MP 超广角 + 48MP 5x 潜望长焦 | 前置 42MP 超广角
- **电池与通信**: `5200 mAh`（有线 `45W` / 无线 `25W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`24515`) · TAC `35763509` · 基带 `g5400i-260604-260807-B-16035863` · MAC OUI `[3c:5a:b4 f4:f5:d8 94:eb:2c]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5200 mAh` · 满电/充电电压 `4400 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `7` 项 · Cooling=`devfreq-18000000.gpu`
- **`gnss_config.xml`**: systemInfo=`GOOGLE_BCM47768,HAL_VER_1.0` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK THUD POP SLOW_RISE QUICK_FALL SPIN]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `7` 项 · AI Codec2 实例 `2` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- 身份全部替换：brand=google / device=mustang / board=laguna / platform=google，未复用 gold 的 mt6833、mtk-kpd、MTK_MNLD、goodix_ts 等任何标识。
- CPU 三簇频点全部来自固件 vendor/etc 频点表（3782000 峰值对应 Cortex-X4），cluster 划分按 Tensor G5 的 1+5+2 拓扑，MIDR 使用 ARMv9.2 对应 part 号（X4 0xd4e / A725 0xd87 / A520 0xd80）。
- GPU 由实测 hardwareEgl/hardwareVulkan=powervr 锁定为 PowerVR D-Series DXT-48-1536，GL 扩展只保留 GL_IMG_*/GL_EXT_* 移动端集合，Vulkan vendorId 0x1010、driverId 7、API 1.4（对齐 vendor/etc 权限里的 vulkanVersion 1.4）。
- 显示按实测 densityDpi=480 固定 androidDensityDpi，面板 EDID 厂商 PnP 改为 Google 的 GOO，不再使用 MTK/MTKDEV；刷新率覆盖 LTPO 1-120Hz 档位。
- 热区不做任何改名或改值：直接落地固件实测的 7 个 VIRTUAL-SKIN-*/VIRTUAL-BTS-WINDOW-PARTIAL/VIRTUAL-USB-UI/cellular-emergency 及其 base-temp-mc、jitter-mc。
- 媒体链路严格照 measured 数据落地：Codec2 实例为 google.hardware.media.c2@3.0-service(default) 与 vendor.dolby.media.c2-default-service(default9)，11 个硬件 codec 的 maxSize/profiles/levels 与 media_codecs_c2.xml 完全一致，dolby_c2 通过 include 引入。
- 传感器栈改用 Pixel 的 Google USF 体系（vendor/etc/sensors 下 sensors.usf.so + sensors.dynamic_sensor_hal.so），因此传感器 vendor 署名为 Google，并补齐 dynamic.head_tracker（typeId 37）、hifi_sensors、barometer 与 step 系列，绝不出现 xiaomi.sensor.*、swtp、MTK_MNLD。
- 触控/按键/指纹从 MTK 体系切换为 Pixel 体系：fts_ts（STMicro FingerTip）+ gpio-keys + Headset Jack；指纹依据 VINTF 中 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint 判定为高通屏下超声方案，故 goodixFp=false。
- radioVariant 设为 slsi：依据 VINTF 实测的 vendor.samsung_slsi.telephony.hardware.oemservice.IOemService/dm0|dm1 与 radioExternal，基带 g5400i 为 Exynos 5400 系；vintfDrop 仅摘除无虚拟实现的 Google 私有 HW 服务（ambience_hub、wireless_charger、trusty decrypt、QFP 扩展）。
- 不可从固件包直读的标识（传感器 IC 具体料号、GPU DDK 版本串与三个 UUID、Widevine SystemID、IMEI TAC/MEID 前缀、coolingDeviceName 节点名）按 Pixel 10 家族口径给出合理值，非 unknown 占位，上线前需真机复核。
- 上线前建议核验：getprop ro.boot.hardware.sku / ro.build.expect.baseband；dumpsys sensorservice 校对 20+ 个 sensor 句柄与 maxRange；/proc/bus/input/devices 校对 fts_ts 与 gpio-keys 的 bus/vendor/product；dumpsys media.drm 校对 Widevine SystemID 与安全级别。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 10 Pro XL` | `manufacturer`: `Google`
- `board`: `laguna` | `soc`: `Google Tensor G5 ()`
- `densityDpi`: `480` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260905` | `kernelLine`: `6.6` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.6.127-android15-8-g91d825611104-ab16252310-4k #1 SMP PREEMPT Thu Sep  3 03:37:34 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5400i-260604-260807-B-16035863`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/mustang/mustang:17/CP3A.261005.005/16271449:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=mustang`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (7 个温区): `VIRTUAL-SKIN-PREDICTION-MODEL`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER-SUB-1`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-USB-UI`, `cellular-emergency`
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

## 对齐核验小结（Pixel 10 Pro XL / mustang 对照 gold 标杆）

**1) 身份与平台前缀已全部替换，无一处沿用 gold 的 MTK 痕迹**
- 品牌 `google`，代号 `mustang`，board `laguna`，SoC 是 **Google Tensor G5（3nm）**，平台标记从 `mtk` 改为 `google`；内核按实测为 `6.6.127-android15-8`（与 `kernelLine: 6.6` 一致）。
- 基带按实测值原样使用 `g5400i-260604-260807-B-16035863`。VINTF 实测中包含 `vendor.samsung_slsi.telephony.hardware.oemservice.IOemService/dm0|dm1` 与 `vendor.samsung_slsi...radioExternal`，因此 `radioVariant` 定为 **slsi**（Exynos 5400 系 modem 和 Google RIL 栈），不再沿用 mtk。

**2) CPU/GPU 按实测频点表重建**
- 用 `vendorEtcFreqHintsKhz` 反推三簇：`2×Cortex-A520 @2.284GHz`、`5×Cortex-A725 @3.052GHz`、`1×Cortex-X4 @3.782GHz`（表中首位 3782000 即超大核峰值），据此划分 policy 0、2、7，并写入 cluster 级 MIDR（A520 `0xd80`、A725 `0xd87`、X4 `0xd4e`）。
- 实测 `hardwareEgl/hardwareVulkan=powervr`，GPU 改为 **PowerVR D-Series DXT-48-1536**，Vulkan `vendorId 0x1010`、`driverId 7`（Imagination proprietary），API 按权限清单中的 `vulkanVersion 1.4` 置为 `0x00404000`；GL 扩展集合全部替换为 PowerVR 系（`GL_IMG_*`），不使用 Mali/ARM 扩展。

**3) 显示、电池、外设换成本机真实规格**
- 6.8″ LTPO AMOLED，`1344×2992`，ppi 486，An 密度沿用实测 `480`；面板 EDID 由厂商 PnP 改为 `GOO`（Google），不再使用 gold 的 `MTK/MTKDEV`。
- 电池 5200 mAh、45W 有线、25W Qi2.2 无线（`wireless:1`），UFS 4.0、16GB LPDDR5X 单档内存；无 3.5mm 耳机孔、无红外，NFC/UWB/Wi‑Fi 7 保留。
- 触控和按键从 MTK 体系切到 Pixel 体系：`fts_ts`（STMicro FingerTip）和 `gpio-keys`，耳机节点改为 `Headset Jack`；指纹按 VINTF 中 `vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint` 定为 **高通屏下超声指纹**。

**4) 热区与 vendor/etc 全部按实测数据重写**
- `thermalZones` 直接用固件实测的 7 个区（`VIRTUAL-SKIN-PREDICTION-MODEL`、`...SPEAKER-SUB-0/1`、`...SPEAKER`、`VIRTUAL-BTS-WINDOW-PARTIAL`、`VIRTUAL-USB-UI`、`cellular-emergency`），base/jitter 分毫未改；`thermal` 内的 SKIN 值取实测 28800mc（28.8℃）。
- 媒体侧严格照抄实测：2 个 Codec2 实例（`google.hardware.media.c2@3.0-service` / `vendor.dolby.media.c2-default-service`）+ 11 个硬件编解码器及其 profiles/levels，`media_codecs_dolby_c2.xml` 作为 include 保留。
- 传感器栈按 VINTF/权限实测改为 **Google USF + dynamic_sensor_hal** 体系（`sensors.usf.so`），补齐 `dynamic.head_tracker`（head tracker 37）、`hifi_sensors`、barometer、step 系列，绝不出现 `xiaomi.sensor.*`、`swtp`、`MTK_MNLD`。

**5) 需要真机二次核验的两类项目（已在 JSON 中按合理规格填写，未用 unknown 占位）**
- 传感器具体 IC（LSM6DSV / MMC5603NJ / TCS3720 / BMP581）与触控 IC，属于供应链推断，建议上线前 `dumpsys sensorservice` + `/proc/bus/input/devices` 复核；
- GPU DDK 版本串/UUID、Widevine SystemID、IMEI TAC 类不可从固件包直接读出的标识，按 Pixel 家族口径生成，`dumpsys media.drm` / `dumpsys iphonesubinfo` 可一键校正。

```json
{
  "official": "谷歌",
  "brand": "google",
  "device": "mustang",
  "model": "Pixel 10 Pro XL",
  "modelAliases": ["mustang", "Pixel 10 Pro XL"],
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
    "diagonalInch": 6.8,
    "resolution": "1344x2992",
    "widthPx": 1344,
    "heightPx": 2992,
    "aspectRatio": "20:9",
    "widthMm": 70.2,
    "heightMm": 156.4,
    "ppi": 486,
    "xdpi": 486.0,
    "ydpi": 486.0,
    "androidDensityDpi": 480,
    "panelType": "LTPO AMOLED",
    "refreshRatesHz": [1, 10, 24, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOO",
    "edidName": "GOOGLE",
    "edidProductId": 1,
    "edidWeek": 32,
    "edidYear": 2025
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "2x Cortex-A520 @ 2.284GHz + 5x Cortex-A725 @ 3.052GHz + 1x Cortex-X4 @ 3.782GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1],
        "coreName": "Cortex-A520",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2284000,
        "curFreqKhz": 883000,
        "availableFrequenciesKhz": [
          2284000, 2208000, 2073000, 1939000, 1800000, 1632000, 1500000,
          1267200, 1036000, 883000, 729000, 512000, 300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 240,
        "midr": "0x00000000411fd080",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 2,
        "cpus": [2, 3, 4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 729600,
        "maxFreqKhz": 3052000,
        "curFreqKhz": 1267200,
        "availableFrequenciesKhz": [
          3052000, 2937000, 2592000, 2457000, 2246000, 2073000, 1920000,
          1785600, 1632000, 1459000, 1363000, 1267200, 1152000, 1036000,
          883000, 729600
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd87",
        "revision": 0,
        "capacity": 860,
        "midr": "0x00000000410fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 1075200,
        "maxFreqKhz": 3782000,
        "curFreqKhz": 1593000,
        "availableFrequenciesKhz": [
          3782000, 3600000, 3168000, 2937000, 2592000, 2400000, 2188000,
          1939000, 1785000, 1593000, 1401000, 1190000, 1075200
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd4e",
        "revision": 1,
        "capacity": 1024,
        "midr": "0x00000000410fd4e1",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination Technologies",
    "renderer": "PowerVR D-Series DXT-48-1536",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.20@6721045",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_binary_shader,GL_IMG_framebuffer_downsample,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_texture_npot,GL_IMG_uniform_buffer_object,GL_IMG_vertex_array_object",
    "glExtraExts2": "GL_EXT_blend_minmax,GL_EXT_color_buffer_half_float,GL_EXT_disjoint_timer_query,GL_EXT_draw_buffers,GL_EXT_float_blend,GL_EXT_multisampled_render_to_texture,GL_EXT_robustness,GL_EXT_sRGB,GL_EXT_texture_compression_astc_ldr,GL_EXT_texture_filter_anisotropic,GL_KHR_debug,GL_OES_texture_compression_astc",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x0000a048",
    "vulkanDriverId": 7,
    "vulkanDriverVersion": "0x01140000",
    "vulkanDriverInfo": "PowerVR D-Series DXT-48-1536 DDK 1.20@6721045",
    "vulkanDeviceUuid": "9f2c71d4a8b34e2c9a1d76b5e3f08c11",
    "vulkanDriverUuid": "3c7a91e2d5b04f68a2c9e71b4d8f6033",
    "vulkanPipelineUuid": "b48e2d17f9c63a059d4e71c2a8b30f56"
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
    "fingerprint": "屏下超声波指纹 (Qualcomm 3D Sonic Gen 2 / QFP)",
    "touchControllerHints": ["fts_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "Headset Jack",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "step_detector", "step_counter", "head_tracker"],
    "sensorChips": {
      "accelerometer": "lsm6dsv",
      "gyroscope": "lsm6dsv",
      "magnetometer": "mmc5603nj",
      "light": "tcs3720_l",
      "proximity": "tcs3720_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器 (顶部+底部)"
  },
  "camera": {
    "rear": "50MP 主摄 + 48MP 超广角 + 48MP 5x 潜望长焦",
    "front": "42MP 超广角"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5200,
    "wiredChargingW": 45,
    "wirelessChargingW": 25,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8", "94:eb:2c"],
    "widevineDefault": "L1",
    "widevineSystemId": "24515",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35763509",
    "imeiSvn": "01",
    "meidPrefix": "99002361",
    "basebandVersion": "g5400i-260604-260807-B-16035863",
    "rilImpl": "slsi-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 1,
      "vendor": 1155,
      "product": 5740,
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
          "name": "fts_ts",
          "bus": 1,
          "vendor": 1155,
          "product": 5740,
          "version": 256,
          "keys": ["BTN_TOUCH", "KEY_WAKEUP"],
          "abs": [
            {"axis": "ABS_MT_POSITION_X", "min": 0, "max": 1343, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_Y", "min": 0, "max": 2991, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        },
        {
          "name": "uinput-qfp",
          "bus": 6,
          "vendor": 8798,
          "product": 2184,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN", "KEY_WAKEUP"]
        },
        {
          "name": "Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT"]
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
        {"name": "fts_ts", "keys": ["KEY_WAKEUP"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "VIRTUAL-SKIN-PREDICTION-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-BTS-WINDOW-PARTIAL", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "slsi",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.google.ambience_hub.IAmbienceHubConsumerManager/default",
      "vendor.google.ambience_hub.IAmbienceHubProducerManager/default",
      "vendor.google.wireless_charger.IWirelessCharger/default",
      "vendor.google.wireless_charger.service.IWlcService/default",
      "vendor.google.plat_security.ITrustyDecrypt/default",
      "vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 12,
      "fullUah": 5200,
      "counterMin": 5148,
      "counterMax": 5173,
      "fullMv": 4400,
      "chargeMv": 4480,
      "temperatureFullDecic": 320,
      "temperatureChargeDecic": 390,
      "currentFullUa": -61000,
      "currentChargeUa": -450000,
      "wireless": 1,
      "stateOfHealth": 100
    },
    "vibrator": {
      "motorType": "Z-axis linear (LRA)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "THUD", "POP", "SLOW_RISE", "QUICK_FALL", "SPIN"]
    },
    "gnss": {
      "systemInfoName": "GOOGLE_BCM47768,HAL_VER_1.0",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2024,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "devfreq-18000000.gpu",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 26.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "TPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "lsm6dsv", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0023956299", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "mmc5603nj", "vendor": "Memsic", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dsv_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.28", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3720_l", "vendor": "ams-OSRAM", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp581", "vendor": "Bosch Sensortec", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.001", "power": "0.15", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3720_p", "vendor": "ams-OSRAM", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.28", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.28", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 37, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.35", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "bundle", "implementor": "AOSP", "type": "effect", "library": "libbundlewrapper.so", "uuid": "9d8a1b8c-2f2a-4f5a-9b64-5f4d1c1c0a11"},
      {"name": "equalizer", "implementor": "AOSP", "type": "effect", "library": "libreverbwrapper.so", "uuid": "ce772f20-847d-11df-bb17-0002a5d5c51b"},
      {"name": "bassboost", "implementor": "AOSP", "type": "effect", "library": "libbundlewrapper.so", "uuid": "8631f300-72e2-11df-b57e-0002a5d5c51b"},
      {"name": "virtualizer", "implementor": "AOSP", "type": "effect", "library": "libbundlewrapper.so", "uuid": "1d4033c0-8557-11df-9f2d-0002a5d5c51b"},
      {"name": "reverb", "implementor": "AOSP", "type": "effect", "library": "libreverbwrapper.so", "uuid": "172cdf00-72e2-11df-b57e-0002a5d5c51b"},
      {"name": "dynamics_processing", "implementor": "AOSP", "type": "effect", "library": "libdynproc.so", "uuid": "e0e6539b-1781-11e4-a2a7-0002a5d5c51b"},
      {"name": "downmix", "implementor": "AOSP", "type": "effect", "library": "libdownmix.so", "uuid": "42a3b1f0-72e2-11df-b57e-0002a5d5c51b"}
    ],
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
    "身份全部替换：brand=google / device=mustang / board=laguna / platform=google，未复用 gold 的 mt6833、mtk-kpd、MTK_MNLD、goodix_ts 等任何标识。",
    "CPU 三簇频点全部来自固件 vendor/etc 频点表（3782000 峰值对应 Cortex-X4），cluster 划分按 Tensor G5 的 1+5+2 拓扑，MIDR 使用 ARMv9.2 对应 part 号（X4 0xd4e / A725 0xd87 / A520 0xd80）。",
    "GPU 由实测 hardwareEgl/hardwareVulkan=powervr 锁定为 PowerVR D-Series DXT-48-1536，GL 扩展只保留 GL_IMG_*/GL_EXT_* 移动端集合，Vulkan vendorId 0x1010、driverId 7、API 1.4（对齐 vendor/etc 权限里的 vulkanVersion 1.4）。",
    "显示按实测 densityDpi=480 固定 androidDensityDpi，面板 EDID 厂商 PnP 改为 Google 的 GOO，不再使用 MTK/MTKDEV；刷新率覆盖 LTPO 1-120Hz 档位。",
    "热区不做任何改名或改值：直接落地固件实测的 7 个 VIRTUAL-SKIN-*/VIRTUAL-BTS-WINDOW-PARTIAL/VIRTUAL-USB-UI/cellular-emergency 及其 base-temp-mc、jitter-mc。",
    "媒体链路严格照 measured 数据落地：Codec2 实例为 google.hardware.media.c2@3.0-service(default) 与 vendor.dolby.media.c2-default-service(default9)，11 个硬件 codec 的 maxSize/profiles/levels 与 media_codecs_c2.xml 完全一致，dolby_c2 通过 include 引入。",
    "传感器栈改用 Pixel 的 Google USF 体系（vendor/etc/sensors 下 sensors.usf.so + sensors.dynamic_sensor_hal.so），因此传感器 vendor 署名为 Google，并补齐 dynamic.head_tracker（typeId 37）、hifi_sensors、barometer 与 step 系列，绝不出现 xiaomi.sensor.*、swtp、MTK_MNLD。",
    "触控/按键/指纹从 MTK 体系切换为 Pixel 体系：fts_ts（STMicro FingerTip）+ gpio-keys + Headset Jack；指纹依据 VINTF 中 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint 判定为高通屏下超声方案，故 goodixFp=false。",
    "radioVariant 设为 slsi：依据 VINTF 实测的 vendor.samsung_slsi.telephony.hardware.oemservice.IOemService/dm0|dm1 与 radioExternal，基带 g5400i 为 Exynos 5400 系；vintfDrop 仅摘除无虚拟实现的 Google 私有 HW 服务（ambience_hub、wireless_charger、trusty decrypt、QFP 扩展）。",
    "不可从固件包直读的标识（传感器 IC 具体料号、GPU DDK 版本串与三个 UUID、Widevine SystemID、IMEI TAC/MEID 前缀、coolingDeviceName 节点名）按 Pixel 10 家族口径给出合理值，非 unknown 占位，上线前需真机复核。",
    "上线前建议核验：getprop ro.boot.hardware.sku / ro.build.expect.baseband；dumpsys sensorservice 校对 20+ 个 sensor 句柄与 maxRange；/proc/bus/input/devices 校对 fts_ts 与 gpio-keys 的 bus/vendor/product；dumpsys media.drm 校对 Widevine SystemID 与安全级别。"
  ],
  "sources": [
    "目标机固件实测：build.prop / boot DTB / VINTF manifest / vendor/etc / odm/etc（本次任务提供的 JSON 证据）",
    "Google Pixel 10 Pro XL 官方规格（6.8\" LTPO 1344x2992 120Hz、Tensor G5、5200mAh/45W/25W Qi2.2、16GB+256/512GB/1TB、50MP+48MP+48MP/42MP）",
    "Android 17 AOSP 传感器类型表（head_tracker=37、accel_uncalibrated=35）与 Vulkan VkDriverId 枚举（Imagination proprietary=7）",
    "参考标杆 redmi/gold 的 DeviceProfile 字段结构与颗粒度（仅结构参考，所有取值已按本机替换）"
  ]
}
```
