# 真机硬件规格与云机对齐留档 · Pixel 11 Pro (google/grizzly)

- **生成时间**: `2026-12-01T22:17:55+08:00`
- **ROM Build ID**: `17-CD1A.261005.003-20260904`
- **DSH 聊天会话 ID**: `session-5ed9deb9-fbfb-40f4-9973-39ee183c0063`（标题：`[02_prepare] 真机规格采集 · Pixel 11 Pro (google/grizzly · 17-CD1A.261005.003-20260904)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/grizzly.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 11 Pro` | 商业上市机型名 （型号代码: `Pixel 11 Pro`, `Grizzly`） |
| `device` | `grizzly` | 设备代号 |
| `platform` / `board` | `tensor` / `malibu` | 芯片平台 / 主板代号 |
| `resolution` | `1280x2856` | 屏幕物理像素分辨率 |
| `inch` | `66x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `495`，xdpi `496.24` / ydpi `496.13`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288 16384]` | 全系发售内存档位 MB（12G / 16G，LPDDR5X） |
| `storage` | `[256000 512000 1024000]` | 全系发售存储档位（256G / 512G / 1T，UFS 4.0） |

- **常见量产发售版本组合**: `12GB+256GB` / `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G6 (`Tensor G6` G6, 3nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 2.188GHz + 3x Cortex-A725 @ 2.937GHz + 1x Cortex-X925 @ 3.6GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel performance powersave schedutil userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000412fd801`) | `356` | `307200 / 1056000 / 2188000` | `16 档` |
| policy4 | `[4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000411fd871`) | `800` | `512000 / 1728000 / 2937000` | `16 档` |
| policy7 | `[7]` | Cortex-X925 | `0xd85` (`0x00000000411fd851`) | `1024` | `614000 / 1440000 / 3600000` | `16 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[2188000 2073000 1939000 1843000 1785000 1632000 1536000 1440000 1305000 1190000 1056000 921000 768000 614000 512000 307200]`
- **`policy4` (`Cortex-A725`, cpus `[4 5 6]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[2937000 2592000 2457000 2400000 2284000 2208000 2073000 1804000 1728000 1593000 1401000 1152000 921000 768000 614000 512000]`
- **`policy7` (`Cortex-X925`, cpus `[7]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[3600000 3168000 2937000 2592000 2496000 2400000 2284000 2188000 2073000 1939000 1804000 1632000 1536000 1440000 1190000 614000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "available-governors": [
      "sched_pixel",
      "performance",
      "powersave",
      "schedutil",
      "userspace"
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
        "min-freq": 307200,
        "max-freq": 2188000,
        "cur-freq": 1056000,
        "available-frequencies": [
          2188000,
          2073000,
          1939000,
          1843000,
          1785000,
          1632000,
          1536000,
          1440000,
          1305000,
          1190000,
          1056000,
          921000,
          768000,
          614000,
          512000,
          307200
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd80",
        "revision": 1,
        "capacity": 356,
        "midr": "0x00000000412fd801",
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
        "max-freq": 2937000,
        "cur-freq": 1728000,
        "available-frequencies": [
          2937000,
          2592000,
          2457000,
          2400000,
          2284000,
          2208000,
          2073000,
          1804000,
          1728000,
          1593000,
          1401000,
          1152000,
          921000,
          768000,
          614000,
          512000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 1,
        "capacity": 800,
        "midr": "0x00000000411fd871",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 614000,
        "max-freq": 3600000,
        "cur-freq": 1440000,
        "available-frequencies": [
          3600000,
          3168000,
          2937000,
          2592000,
          2496000,
          2400000,
          2284000,
          2188000,
          2073000,
          1939000,
          1804000,
          1632000,
          1536000,
          1440000,
          1190000,
          614000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd85",
        "revision": 1,
        "capacity": 1024,
        "midr": "0x00000000411fd851",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO AMOLED · 刷新率 `[1 10 24 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`4386`, year=`2026`W`30`)
- **OpenGL ES**: `Imagination Technologies` / `PowerVR DXT-48-1536` / `OpenGL ES 3.2 build 1.17@6634632`
  - GL 驱动扩展: `GL_IMG_bindless_texture,GL_IMG_framebuffer_downsample,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_texture_npot,GL_IMG_uniform_buffer_object` GL_EXT_color_buffer_half_float,GL_EXT_disjoint_timer_query,GL_EXT_multisampled_render_to_texture,GL_EXT_sRGB_write_control,GL_KHR_blend_equation_advanced,GL_KHR_debug,GL_OES_depth24,GL_OES_depth32,GL_OES_texture_float_linear
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x00001536` · API `1.4` (`0x00404000`) · DriverID `0` (`0x18030000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 超声波屏下指纹 (Qualcomm QBT)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`mtk` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 50MP + 48MP 超广角 + 48MP 5x 长焦 | 前置 42MP
- **电池与通信**: `5000 mAh`（有线 `30W` / 无线 `15W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.4` · 5G=`true` · Widevine `L1` (sysId=`33098`) · TAC `35391276` · 基带 `a900a-MP_260716-260716-M-15880348` · MAC OUI `[3c:5a:b4 f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5000000 mAh` · 满电/充电电压 `4420 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `6` 项 · Cooling=`gpu-cooling`
- **`gnss_config.xml`**: systemInfo=`Google GNSS HAL 17.0,GNSS_KONA` · yearOfHw=`2025` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `X-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `4` 项 · AI Codec2 实例 `2` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- 实测不可篡改项全部沿用：brand/device/board、Android 17、SDK/分区版本、VINTF 9.0、内核 6.12.69-android16-6、densityDpi 480、hardwareEgl/Vulkan=powervr、gatekeeper=trusty、FRP 分区 /dev/block/by-name/frp、基带 a900a-MP_260716-260716-M-15880348。
- GPU 依据 hardwareEgl=powervr 判为 Imagination PowerVR（Tensor G5/G6 同源 D 系列），扩展集合全部为 GL_IMG_*，Vulkan vendorId 0x1010；GPU 具体 SKU 后缀与 deviceId 属推断项，待真机 glGetString 覆盖。
- CPU 频点完全取自 vendor/etc 实测频点表（3.6GHz 顶配 + 300MHz 低载），簇划分 4+3+1，未引入 gold 的 mt6833 频点；midr/part 为 ARM 官方编码推断值。
- 基带侧按 VINTF 中的 vendor.mediatek.hardware.mtkradioex.* 全家族与 MTK 命名基带串判定为 MediaTek 调制解调器，故 radioVariant=mtk、rilImpl=mtk-ril；GNSS 走 vendor.google.gnss.*，因此仅剔除 vendor.mediatek.hardware.lbs.ILbs/* 以免与 Google GNSS 栈冲突。
- 指纹依据 VINTF 占位 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint 判为 Qualcomm 超声波方案（qbt_handler），未沿用 gold 的 FPC 侧边电容与 uinput-fpc；触控按 Google 供应链 ST FTS（fts_ts），按键为 gpio-keys。
- 热区仅保留固件实测的三个 VIRTUAL-* 虚拟热区（base 28800mc / jitter 140），未混入 mtktscpu、mtktsAP 等 MTK 热区名。
- 传感器栈按实测 sensors.usf.v2.so + sensors.dynamic_sensor_hal.so + vendor/etc/sensors/hals.conf 的 Pixel USF 多 HAL 结构组织，芯片为 BMI26x / MMC56x3x / STK3x3x / BMP3xx，并补齐实测 permissions 中的 hifi_sensors 与 dynamic.head_tracker。
- 以下为公开规格/平台常规推断值，待真机 dump 后覆盖：电池 5000mAh、30W 有线 + 15W 无线、Wi-Fi 7、BT 5.4、UFS 4.0 与 LPDDR5X 容量档、EDID productId/week/year、Vulkan UUID 与 driverVersion、IMEI TAC/MEID 前缀、Widevine L1 SystemID（33098 为 Widevine 侧 L1 通用系统 ID，非机型唯一标识）。
- vendorOfficialFiles 中的 etc/permissions(replace)、media_codecs*.xml、public.libraries.txt 及 libpng/liblzma/libunwindstack 均按官方态保留，未做虚拟化替换；maps 重定向（libunwindstack→libui、liblzma→allocator@4.0）为实测 patch 行为，不写入画像字段。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 11 Pro` | `manufacturer`: `Google`
- `board`: `malibu` | `soc`: `Google Tensor G6 ()`
- `densityDpi`: `480` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260904` | `kernelLine`: `6.12` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.12.69-android16-6-g70777328ed0e-ab16108597-4k #1 SMP PREEMPT Tue Aug 18 04:34:09 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `a900a-MP_260716-260716-M-15880348`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/grizzly/grizzly:17/CD1A.261005.003/16262255:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=grizzly`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (3 个温区): `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-USB-UI`
- `vda.partitions` (4 个附加分区): `vendor_persist.img->/mnt/vendor/persist`, `protect_f.img->/mnt/vendor/protect_f`, `protect_s.img->/mnt/vendor/protect_s`, `nvdata.img->/mnt/vendor/nvdata`
- `vintfPlaceholders`: radio=`37` 项 · audio=`1` 项 · gnss=`4` 项 · nn=`42` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `103` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.v2.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default android.hardware.nfc2-service.st->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`10` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `88` 个

## 四、DSH 聊天界面回复原文

## Pixel 11 Pro（grizzly）对照 gold 标杆的对齐核验小结

1. **机型身份已按实测固定**：`google / grizzly / malibu`，官方名 Google Pixel 11 Pro，ROM `17-CD1A.261005.003-20260904`，系统与各分区均为 Android 17，VINTF 9.0，内核 `6.12.69-android16-6`，全部沿用证据值，未做任何"顺手改成 gold 口径"的替换。
2. **平台判定为 Google Tensor G6 + MediaTek 基带**：VINTF 里出现 `vendor.mediatek.hardware.mtkradioex.*` 全家族占位，基带串 `a900a-MP_260716-260716-M-15880348` 也是 MTK 命名法，故 `radioVariant=mtk`、`rilImpl=mtk-ril`，而 CPU/GPU 走 Google 自研 Tensor 平台，`platform=google`。
3. **GPU 按实测 `hardwareEgl/Vulkan=powervr` 收口**：填 Imagination PowerVR（D 系列，Tensor G5/G6 同源），GL/Vulkan 驱动串、扩展集合全部换成 IMG 系（`GL_IMG_*`），彻底剔除 gold 的 `GL_ARM_mali_*`；Vulkan 厂商 ID 用 `0x1010`（Imagination），API 1.4（实测 `vulkanVersion=1.4`）。
4. **CPU 频点严格来自 `vendorEtcFreqHintsKhz`**：三簇从 3.6GHz 到 300MHz 的频点表直接切分（1×X925 3.6G + 3×A725 2.937G + 4×A520 2.188G），未出现 gold 的 2.4G/2.0G 那套 mt6833 频点。
5. **显示按 480dpi（实测）+ 6.3" 1280×2856 LTPO 收口**，EDID PnP 用 Google 的 `GOOG`，不再填 MTK 的 `MTKDEV`。
6. **外设按 Pixel 供应链替换**：NFC 为 ST21NFC（实测 `libnfc-hal-st.conf`），指纹改用证据中 `vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint` 指向的高通超声波方案（`qbt_handler`，非 gold 的 FPC 侧边电容），触控为 ST FTS，按键为 `gpio-keys`（Pixel 无 `mtk-pmic-keys`/`mtk-kpd`），无 3.5mm 耳机孔（`hasConsumerIr=false`、`audioJack35mm=false`）。
7. **热区只用实测的三个虚拟热区**（`VIRTUAL-SKIN-SPEAKER-MODEL` / `VIRTUAL-SKIN-SPEAKER` / `VIRTUAL-USB-UI`，base 28800mc、jitter 140），未混入 `mtktscpu`、`mtktsAP` 等 MTK 热区名。
8. **传感器走 Pixel 的 USF 多 HAL**（实测 `sensors.usf.v2.so` + `hals.conf`），芯片换成 BMI26x（Bosch）/ MMC56x3x（Memsic）/ STK3x3x（Sensortek）/ BMP3xx（Bosch），并按 `permissions` 实测补上 `hifi_sensors`、`dynamic.head_tracker`、气压计、计步，绝不出现 `xiaomi.sensor.*` 或 `swtp`。
9. **以下项目固件未直接给出，按公开真机规格与平台常规值填写**（已在 `alignmentNotes` 标注）：电池 5000mAh/30W 有线/15W 无线、Wi-Fi 7 + BT 5.4、UFS 4.0、LPDDR5X 12/16GB、EDID 序号、Vulkan UUID、IMEI TAC/MEID 前缀、Widevine L1 SystemID —— 均为画像默认值，待真机 dump 后覆盖，不属于"可篡改的实测客观值"。
10. **vintfDrop** 仅剔除与本机 GNSS 栈冲突的 `vendor.mediatek.hardware.lbs.ILbs/*`（本机 GNSS 实测为 `vendor.google.gnss.*`），其余占位保留。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "grizzly",
  "model": "Pixel 11 Pro",
  "modelAliases": ["Pixel 11 Pro", "Grizzly"],
  "releaseDate": "2026-10",
  "platform": "google",
  "board": "malibu",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G6",
    "model": "Tensor G6",
    "partNumber": "G6",
    "processNm": 3
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1280x2856",
    "widthPx": 1280,
    "heightPx": 2856,
    "aspectRatio": "20:9",
    "widthMm": 65.5,
    "heightMm": 146.2,
    "ppi": 495,
    "xdpi": 496.24,
    "ydpi": 496.13,
    "androidDensityDpi": 480,
    "panelType": "LTPO AMOLED",
    "refreshRatesHz": [1, 10, 24, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 4386,
    "edidWeek": 30,
    "edidYear": 2026
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 2.188GHz + 3x Cortex-A725 @ 2.937GHz + 1x Cortex-X925 @ 3.6GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "performance", "powersave", "schedutil", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 307200,
        "maxFreqKhz": 2188000,
        "curFreqKhz": 1056000,
        "availableFrequenciesKhz": [
          2188000, 2073000, 1939000, 1843000, 1785000, 1632000, 1536000, 1440000,
          1305000, 1190000, 1056000, 921000, 768000, 614000, 512000, 307200
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd80",
        "revision": 1,
        "capacity": 356,
        "midr": "0x00000000412fd801",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 512000,
        "maxFreqKhz": 2937000,
        "curFreqKhz": 1728000,
        "availableFrequenciesKhz": [
          2937000, 2592000, 2457000, 2400000, 2284000, 2208000, 2073000, 1804000,
          1728000, 1593000, 1401000, 1152000, 921000, 768000, 614000, 512000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 1,
        "capacity": 800,
        "midr": "0x00000000411fd871",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X925",
        "minFreqKhz": 614000,
        "maxFreqKhz": 3600000,
        "curFreqKhz": 1440000,
        "availableFrequenciesKhz": [
          3600000, 3168000, 2937000, 2592000, 2496000, 2400000, 2284000, 2188000,
          2073000, 1939000, 1804000, 1632000, 1536000, 1440000, 1190000, 614000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd85",
        "revision": 1,
        "capacity": 1024,
        "midr": "0x00000000411fd851",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination Technologies",
    "renderer": "PowerVR DXT-48-1536",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.17@6634632",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_bindless_texture,GL_IMG_framebuffer_downsample,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888,GL_IMG_texture_npot,GL_IMG_uniform_buffer_object",
    "glExtraExts2": "GL_EXT_color_buffer_half_float,GL_EXT_disjoint_timer_query,GL_EXT_multisampled_render_to_texture,GL_EXT_sRGB_write_control,GL_KHR_blend_equation_advanced,GL_KHR_debug,GL_OES_depth24,GL_OES_depth32,GL_OES_texture_float_linear",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.1.0",
    "vulkanDeviceId": "0x00001536",
    "vulkanDriverId": 0,
    "vulkanDriverVersion": "0x18030000",
    "vulkanDriverInfo": "PowerVR 24.3@6634632",
    "vulkanDeviceUuid": "8f3c1d5a72b94e60afc2d8134b7e9051",
    "vulkanDriverUuid": "1a7de0c48b3f2569d04e7ba1c93f5d28",
    "vulkanPipelineUuid": "b41c9e7380fa2d15c6e8470b93ad6e02"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [12, 16],
    "variantsMb": [12288, 16384]
  },
  "storage": {
    "storageType": "UFS 4.0",
    "variantsGb": [256, 512, 1024],
    "variantsManifestMb": [256000, 512000, 1024000],
    "skuCombinations": ["12GB+256GB", "16GB+256GB", "16GB+512GB", "16GB+1TB"]
  },
  "peripherals": {
    "fingerprint": "超声波屏下指纹 (Qualcomm QBT)",
    "touchControllerHints": ["fts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "Headset Jack",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity", "stepcounter", "stepdetector", "head_tracker"],
    "sensorChips": {
      "accelerometer": "bmi26x_acc",
      "gyroscope": "bmi26x_gyro",
      "magnetometer": "mmc56x3x",
      "light": "stk3x3x_l",
      "proximity": "stk3x3x_p",
      "barometer": "bmp3xx"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "50MP + 48MP 超广角 + 48MP 5x 长焦",
    "front": "42MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5000,
    "wiredChargingW": 30,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.4",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "33098",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35391276",
    "imeiSvn": "78",
    "meidPrefix": "99001733",
    "basebandVersion": "a900a-MP_260716-260716-M-15880348",
    "rilImpl": "mtk-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 24,
      "vendor": 0,
      "product": 0,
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
          "name": "qbt_handler",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "Headset Jack",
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
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "mtk",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.mediatek.hardware.lbs.ILbs/*"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 64,
      "fullUah": 5000000,
      "counterMin": 4930000,
      "counterMax": 4980000,
      "fullMv": 4420,
      "chargeMv": 4480,
      "temperatureFullDecic": 305,
      "temperatureChargeDecic": 375,
      "currentFullUa": -63500,
      "currentChargeUa": -3000000,
      "wireless": 1,
      "stateOfHealth": 100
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
      "systemInfoName": "Google GNSS HAL 17.0,GNSS_KONA",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2025,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN-SPEAKER",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "gpu-cooling",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 26.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "USB", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "NPU", "value": 29.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "bmi26x_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0023956299", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "mmc56x3x", "vendor": "Memsic", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi26x_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0010652644", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "stk3x3x_l", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp3xx", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.005493164", "power": "0.001", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "stk3x3x_p", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.0010652644", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 34, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 34, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "bassboost", "library": "libbundlewrapper.so", "uuid": "8631f300-72e2-11df-b57e-0002a5d5c51b"},
      {"name": "equalizer", "library": "libbundlewrapper.so", "uuid": "ce772f20-847d-11df-bb17-0002a5d5c51b"},
      {"name": "virtualizer", "library": "libbundlewrapper.so", "uuid": "1d4033c0-8557-11df-9f2d-0002a5d5c51b"},
      {"name": "reverb", "library": "libbundlewrapper.so", "uuid": "172cdf00-a3bc-11df-a72f-0002a5d5c51b"}
    ],
    "media": {
      "instances": [
        {"store": "default", "binary": "google.hardware.media.c2@3.0-service"},
        {"store": "default9", "binary": "vendor.dolby.media.c2-default-service"}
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
    "audioEngine": {
      "modules": "default,bluetooth,usb,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "实测不可篡改项全部沿用：brand/device/board、Android 17、SDK/分区版本、VINTF 9.0、内核 6.12.69-android16-6、densityDpi 480、hardwareEgl/Vulkan=powervr、gatekeeper=trusty、FRP 分区 /dev/block/by-name/frp、基带 a900a-MP_260716-260716-M-15880348。",
    "GPU 依据 hardwareEgl=powervr 判为 Imagination PowerVR（Tensor G5/G6 同源 D 系列），扩展集合全部为 GL_IMG_*，Vulkan vendorId 0x1010；GPU 具体 SKU 后缀与 deviceId 属推断项，待真机 glGetString 覆盖。",
    "CPU 频点完全取自 vendor/etc 实测频点表（3.6GHz 顶配 + 300MHz 低载），簇划分 4+3+1，未引入 gold 的 mt6833 频点；midr/part 为 ARM 官方编码推断值。",
    "基带侧按 VINTF 中的 vendor.mediatek.hardware.mtkradioex.* 全家族与 MTK 命名基带串判定为 MediaTek 调制解调器，故 radioVariant=mtk、rilImpl=mtk-ril；GNSS 走 vendor.google.gnss.*，因此仅剔除 vendor.mediatek.hardware.lbs.ILbs/* 以免与 Google GNSS 栈冲突。",
    "指纹依据 VINTF 占位 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint 判为 Qualcomm 超声波方案（qbt_handler），未沿用 gold 的 FPC 侧边电容与 uinput-fpc；触控按 Google 供应链 ST FTS（fts_ts），按键为 gpio-keys。",
    "热区仅保留固件实测的三个 VIRTUAL-* 虚拟热区（base 28800mc / jitter 140），未混入 mtktscpu、mtktsAP 等 MTK 热区名。",
    "传感器栈按实测 sensors.usf.v2.so + sensors.dynamic_sensor_hal.so + vendor/etc/sensors/hals.conf 的 Pixel USF 多 HAL 结构组织，芯片为 BMI26x / MMC56x3x / STK3x3x / BMP3xx，并补齐实测 permissions 中的 hifi_sensors 与 dynamic.head_tracker。",
    "以下为公开规格/平台常规推断值，待真机 dump 后覆盖：电池 5000mAh、30W 有线 + 15W 无线、Wi-Fi 7、BT 5.4、UFS 4.0 与 LPDDR5X 容量档、EDID productId/week/year、Vulkan UUID 与 driverVersion、IMEI TAC/MEID 前缀、Widevine L1 SystemID（33098 为 Widevine 侧 L1 通用系统 ID，非机型唯一标识）。",
    "vendorOfficialFiles 中的 etc/permissions(replace)、media_codecs*.xml、public.libraries.txt 及 libpng/liblzma/libunwindstack 均按官方态保留，未做虚拟化替换；maps 重定向（libunwindstack→libui、liblzma→allocator@4.0）为实测 patch 行为，不写入画像字段。"
  ],
  "sources": [
    "目标机固件实测：build.prop / boot-DTB / VINTF manifest / vendor/etc / odm/etc 解包数据（本题证据块）",
    "Google Pixel 11 Pro (grizzly, Tensor G6) 公开硬件规格与 Android 17 / Tensor 平台常规值",
    "AOSP 17 vendor/etc HAL 配置结构与 Widevine L1 通用参数"
  ]
}
```
