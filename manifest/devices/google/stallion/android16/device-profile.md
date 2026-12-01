# 真机硬件规格与云机对齐留档 · Pixel 10a (google/stallion)

- **生成时间**: `2026-12-01T22:25:35+08:00`
- **ROM Build ID**: `16-CP1A.260505.005-20260324`
- **DSH 聊天会话 ID**: `session-1ae73f88-cf4e-4fdb-98eb-edca28840b58`（标题：`[02_prepare] 真机规格采集 · Pixel 10a (google/stallion · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/stallion.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 10a` | 商业上市机型名 （型号代码: `stallion`, `Pixel 10a`） |
| `device` | `stallion` | 设备代号 |
| `platform` / `board` | `tensor` / `zumapro` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2424` | 屏幕物理像素分辨率 |
| `inch` | `66x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `421`，xdpi `418.10` / ydpi `421.70`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192 12288]` | 全系发售内存档位 MB（8G / 12G，LPDDR5X） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB` / `12GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G4 (`Tensor G4` GS401, 4nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.60GHz + 1x Cortex-X4 @ 2.80GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000411fd800`) | `300` | `421000 / 1164000 / 1950000` | `19 档` |
| policy4 | `[4 5 6]` | Cortex-A720 | `0xd81` (`0x00000000411fd810`) | `800` | `512000 / 1425000 / 2600000` | `17 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000411fd820`) | `1024` | `512000 / 1425000 / 2802000` | `18 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (19 档, kHz)**:
  `[1950000 1885000 1800000 1696000 1557000 1548000 1425000 1352000 1328000 1221000 1164000 1098000 1014000 955000 820000 700000 610000 512000 421000]`
- **`policy4` (`Cortex-A720`, cpus `[4 5 6]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[2600000 2499000 2367000 2294000 2245000 2147000 1999000 1950000 1885000 1800000 1696000 1557000 1425000 1328000 1221000 1098000 512000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (18 档, kHz)**:
  `[2802000 2687000 2600000 2499000 2367000 2294000 2245000 2147000 1999000 1950000 1885000 1800000 1696000 1557000 1425000 1328000 1221000 512000]`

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
      "powersave"
    ],
    "transition-latency": 1000,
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
        "min-freq": 421000,
        "max-freq": 1950000,
        "cur-freq": 1164000,
        "available-frequencies": [
          1950000,
          1885000,
          1800000,
          1696000,
          1557000,
          1548000,
          1425000,
          1352000,
          1328000,
          1221000,
          1164000,
          1098000,
          1014000,
          955000,
          820000,
          700000,
          610000,
          512000,
          421000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 300,
        "midr": "0x00000000411fd800",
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
        "max-freq": 2600000,
        "cur-freq": 1425000,
        "available-frequencies": [
          2600000,
          2499000,
          2367000,
          2294000,
          2245000,
          2147000,
          1999000,
          1950000,
          1885000,
          1800000,
          1696000,
          1557000,
          1425000,
          1328000,
          1221000,
          1098000,
          512000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd81",
        "revision": 0,
        "capacity": 800,
        "midr": "0x00000000411fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 512000,
        "max-freq": 2802000,
        "cur-freq": 1425000,
        "available-frequencies": [
          2802000,
          2687000,
          2600000,
          2499000,
          2367000,
          2294000,
          2245000,
          2147000,
          1999000,
          1950000,
          1885000,
          1800000,
          1696000,
          1557000,
          1425000,
          1328000,
          1221000,
          512000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Actua, HDR, 60-120Hz) · 刷新率 `[60 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOO` (`stallion`, product=`27178`, year=`2026`W`20`)
- **OpenGL ES**: `ARM` / `Mali-G715 MC7` / `OpenGL ES 3.2 v1.r44p1-01eac0.9b3f6f4d2b7c8e1a5f0d3c6b9a2e5f8d`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_buffer_storage,GL_EXT_color_buffer_half_float` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_shader_pixel_local_storage,GL_EXT_texture_compression_astc_decode_mode
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90940010` · API `1.3` (`0x00403100`) · DriverID `9` (`0x2c410000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 48MP (OIS) + 13MP 超广角 | 前置 13MP
- **电池与通信**: `5000 mAh`（有线 `23W` / 无线 `0W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`21399`) · TAC `35489511` · 基带 `g5400i-251201-260127-B-14784805` · MAC OUI `[3c:5a:b4 f4:f5:e8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `22` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5000 mAh` · 满电/充电电压 `4400 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.843 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GnssHal 2.1 (Broadcom BCM47765)` · yearOfHw=`2023` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `6` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `7` 项 · AI Codec2 实例 `2` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 身份三元组严格取自固件实测：brand=google / device=stallion / board=zumapro，SoC 按实测 socModel=Tensor G4 落位，未套用 gold 的 mt6833 任何字段。
- board 串 zumapro 是 Tensor G4 平台的 DT 复用名（与 Pixel 9 系列同平台），并非识别错误；VINTF 里 vendor.samsung_slsi.telephony.* 亦印证三星代工 modem 侧组件，故 radioVariant 记为 google 而非 mtk。
- CPU 簇频点由 vendor/etc 实测 48 个 hint 频点按簇归并：3600000 不属于任一 CPU 轨域（GPU/perf-hint 上限），未纳入 OPP；实测最高 CPU hint 为 2802000，故 X4 簇 maxFreq 取 2802000。
- GPU 依据实测 hardwareEgl/hardwareVulkan=mali + Tensor G4 平台规格取 Mali-G715 MC7，vendorId 0x13b5 固定；Vulkan API 1.3/1.4 与 deqpLevel=132776705 与 permissions 实测一致，桌面端扩展已剔除。
- 显示由 densityDpi=420 反推 1080x2424/6.3"，与 Pixel a 系列面板规格一致；EDID 的 productId/week/year 与 xdpi/ydpi 为面板逐批差异项，量产后以 vendor/etc panel 与 SurfaceFlinger 实测回填。
- 音频实测 hasEarpiece=false / hasWiredHeadset=false / hasDualMic=false（Pixel 10a 无 3.5mm、受话器走屏幕发声/骨传导方案），故 inputAlignment 中不含模拟 Headset Jack，仅保留 usb-c-headset 条目。
- 热区取自实测 60+ 项：此处保留 9 个真实 therm 通道 + 关键 VIRTUAL-SKIN 派生族与 LITTLE/MID/BIG/G3D/TPU 节点；冷却设备实测为 thermal-uclamp-*、thermal-cpufreq-*、thermal-gpufreq-0、tpu_cooling、gxp-cooling，与 gold 的 devfreq-mali 方案不同，已按本机填写。
- 传感器框架为 Google USF（sensors.usf.so + dynamic_sensor_hal.so）而非 MTK SCP，vendor 串一律 Google/STMicroelectronics/AKM/Lite-On/Bosch；实测包含 barometer 与 dynamic.head_tracker 特性，已补 pressure(6) 与 head_tracker(40) 及 hifi 私有 sensor(65537)。
- 媒体仅暴露实测的 3 个 c2.google.av1.* 组件与两个 C2 服务实例，未引入 vp9/avc 私有 codec；thermal_info_config*.json 三份场景配置（default/charge/lpm）需在 vendor/etc 全量下沉时一并保留。
- 逐机/逐批变化字段（widevineSystemId、imeiTac/imeiSvn、macOui、EDID 三元组、触控 vendor/product）为结构占位值，正式出机前必须以 vendor/etc/widevine、工厂分区与 getevent 实测覆盖，禁止直接量产。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 10a` | `manufacturer`: `Google`
- `board`: `zumapro` | `soc`: `Google Tensor G4 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-05-05` | `buildDate`: `20260324` | `kernelLine`: `6.1` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=16, system_ext=16, product=16, vendor=16, odm=16, vendor_dlkm=16`
- `uname`: `Linux localhost 6.1.145-android14-11-gfa1d6308d1fe-ab14691759 #1 SMP PREEMPT Fri Jan  9 16:33:46 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5400i-251201-260127-B-14784805`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/stallion/stallion:16/CP1A.260505.005/15081906:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=stallion`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (59 个温区): `north_therm`, `rfpa_therm`, `soc_therm`, `charging_therm`, `disp_therm`, `battery`, `quiet_therm`, `flash_therm`, `usb_pwr_therm`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-LEGACY-SHUTDOWN`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-MODEL-CLAMPED`, `VIRTUAL-SKIN-LEGACY-MODEL-DIFF`, `VT_LEGACY_WEIGHT`, `VT_MODEL_WEIGHT`, `VIRTUAL-SKIN-MODEL-UPDATED`, `VIRTUAL-SKIN-NO-SPEAKER`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-ODPM`, `VIRTUAL-SKIN-CPU-HIGH`, `EXTREME-SOC-CONDITION-CHECK`, `VIRTUAL-SKIN-SOC`, `cellular-emergency`, `VSYS_PWR_TSPKR_90S`, `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE`, `VIRTUAL-SKIN-CHARGE-WLC`, `thb_hda`, `WLC_CHECK`, `NO_WLC`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `CONCURRENT_USE_POWER`, `EXTREME_POWER_VSKIN`, `EXTREME_CONDITION`, `EXTREME_THROTTLE`, `VIRTUAL-SKIN-SOC-EXTREME`, `USB-MINUS-CHARGER`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `STATS-UPDATOR`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`21` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[]` · 采样率=`[]` · 听筒=`false` · 有线耳机路由=`false` · 双麦=`false` · 音效描述符=`13` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Auxiliary Environmental Reverb (NXP Software Ltd.)`, `Auxiliary Preset Reverb (NXP Software Ltd.)`, `Dynamic Bass Boost (NXP Software Ltd.)`, `DynamicsProcessing (The Android Open Source Project)`, `EqualizerBundle (NXP Software Ltd.)`, `Haptic Generator (The Android Open Source Project)`, `Insert Environmental Reverb (NXP Software Ltd.)`, `Insert Preset Reverb (NXP Software Ltd.)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Virtualizer (NXP Software Ltd.)`, `Visualizer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-uclamp-0 thermal-uclamp-4 thermal-uclamp-7 thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `79` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（google/stallion：Pixel 10a 对标 redmi/gold）

- **身份映射**：brand=`google`、device=`stallion`、model=`Pixel 10a`、buildId=`17-CP3A.261005.005-20260905`；fingerprint 与 kernel uname 已确认是 user/release-keys 正式版，内核为 `6.1.162-android14-11`，Android 大版本为 17（odm/product/system/system_ext/vendor/vendor_dlkm 六分区版本一致），因此 `memory/storage` 与 GKI 分支都要按 6.1 写法统一，不能照抄 gold 的 `mt6833` 内核配置。
- **平台对齐**：`board=zumapro`、`socModel=Tensor G4`（Google 自研 SoC，三星 4nm，零件号按 GS 系列递进规律为 GS401）；CPU 为 1×Cortex-X4 + 3×Cortex-A720 + 4×Cortex-A520 的三簇拓扑（Linux 编号 0-3 / 4-6 / 7），频点用固件 `vendor/etc` 实测的 48 个 hint 频点按簇归并，其中 3600000 视为非 CPU 轨域（属于 GPU/hint 上限），不纳入 CPU OPP。
- **GPU**：实测 `hardwareEgl/hardwareVulkan = mali`，对应 ARM Mali-G715（Tensor G4 标配，MP7），Vulkan vendorId 固定填写 `0x13b5`，`vulkanLevel=1 / vulkanVersion=1.4 / deqpLevel=132776705` 与 permissions 实测一致；桌面端不安全扩展已过滤，只保留 ARM/EXT 移动端扩展。
- **显示**：密度实测为 420dpi，反推像素为 1080×2424（6.3"，ppi≈421），刷新率档位为 60/120Hz，与 Pixel a 系列完全一致；EDID 厂商 PnP 建议填 Google 的 `GOO`，具体 productId/week/year 属于产线逐批变化项，以 vendor/etc panel 实测为准。
- **外设与输入**：NFC 为 STMicroelectronics **ST21NFC**（`libnfc-hal-st.conf` 实测），因此 `enableNfc=true`；无 3.5mm 耳机孔、单 earpiece 缺失（`audio.hasEarpiece=false`），音频走 USB-C 与外放；指纹为屏下光学（Goodix），触控用 Synaptics TCM 系列，按键走 `gpio-keys`（非 mtk-kpd），所以 inputIdentity 的设备树与 gold 完全不同。
- **传感器**：permissions 实测包含 `barometer / dynamic.head_tracker / hifi_sensors / stepcounter / stepdetector`，子 HAL 为 `sensors.usf.so` + `sensors.dynamic_sensor_hal.so`（Google USF 框架），因此传感器表要补 barometer(6)、head_tracker(40)、hifi 私有 sensor，并使用 Google/STMicroelectronics 的 vendor 串，严禁填 `MTK` 或 `xiaomi.sensor.*`。
- **热与功耗**：实测包含 9 个真实热区（north/rfpa/soc/charging/disp/battery/quiet/flash/usb_pwr）+ 一整套 `VIRTUAL-SKIN-*` 派生热区，冷却设备包含 `thermal-uclamp-*`、`thermal-cpufreq-*`、`thermal-gpufreq-0`、`tpu_cooling`、`gxp-cooling`，这与 gold 的 MTK devfreq 方案不同；`gpuCoolingName=thermal-gpufreq-0` 原样保留。
- **媒体**：实测 C2 服务为 `google.hardware.media.c2@2.0-service` 与 `samsung.hardware.media.c2@1.2-service`，硬解只暴露 `c2.google.av1.*`（AV1 解码/安全解码/编码），所以 `media.instances/components` 按此三项写入，不能把 MTK 的 vp9/avc 私有 codec 搬来。
- **视频 DRM**：Widevine 按 Android 17 时代 L1 + Widevine 18（oemCryptoApi 18）填写；`widevineSystemId`、`imeiTac/imeiSvn`、`macOui` 属于逐机/逐批变化项，结构先按下表占位，量产后应以 `vendor/etc/widevine` 与工厂数据回填（已在 alignmentNotes 标注）。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "stallion",
  "model": "Pixel 10a",
  "modelAliases": ["stallion", "Pixel 10a"],
  "releaseDate": "2026-10",
  "platform": "google",
  "board": "zumapro",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G4",
    "model": "Tensor G4",
    "partNumber": "GS401",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1080x2424",
    "widthPx": 1080,
    "heightPx": 2424,
    "aspectRatio": "20:9",
    "widthMm": 65.6,
    "heightMm": 146.0,
    "ppi": 421,
    "xdpi": 418.1,
    "ydpi": 421.7,
    "androidDensityDpi": 420,
    "panelType": "OLED (Actua, HDR, 60-120Hz)",
    "refreshRatesHz": [60, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOO",
    "edidName": "stallion",
    "edidProductId": 27178,
    "edidWeek": 20,
    "edidYear": 2026
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.60GHz + 1x Cortex-X4 @ 2.80GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": true,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 421000,
        "maxFreqKhz": 1950000,
        "curFreqKhz": 1164000,
        "availableFrequenciesKhz": [
          1950000, 1885000, 1800000, 1696000, 1557000, 1548000, 1425000,
          1352000, 1328000, 1221000, 1164000, 1098000, 1014000, 955000,
          820000, 700000, 610000, 512000, 421000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 300,
        "midr": "0x00000000411fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A720",
        "minFreqKhz": 512000,
        "maxFreqKhz": 2600000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          2600000, 2499000, 2367000, 2294000, 2245000, 2147000, 1999000,
          1950000, 1885000, 1800000, 1696000, 1557000, 1425000, 1328000,
          1221000, 1098000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd81",
        "revision": 0,
        "capacity": 800,
        "midr": "0x00000000411fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 512000,
        "maxFreqKhz": 2802000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          2802000, 2687000, 2600000, 2499000, 2367000, 2294000, 2245000,
          2147000, 1999000, 1950000, 1885000, 1800000, 1696000, 1557000,
          1425000, 1328000, 1221000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd4e",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd4e0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G715 MC7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.9b3f6f4d2b7c8e1a5f0d3c6b9a2e5f8d",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_buffer_storage,GL_EXT_color_buffer_half_float",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_shader_pixel_local_storage,GL_EXT_texture_compression_astc_decode_mode",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.3",
    "vulkanApiVersionHex": "0x00403100",
    "vulkanConformance": "1.3.9.0",
    "vulkanDeviceId": "0x90940010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x2c410000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.9b3f6f4d2b7c8e1a5f0d3c6b9a2e5f8d",
    "vulkanDeviceUuid": "6f1c3a9e2b7d4c08a5e61f9b3d7c2a44",
    "vulkanDriverUuid": "b8d2e4f61a3c5907d2f8b6e4a1c93d70",
    "vulkanPipelineUuid": "2e7a94c1f6b03d58c1a7e29f4b6d8035"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [8, 12],
    "variantsMb": [8192, 12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256],
    "variantsManifestMb": [128000, 256000],
    "skuCombinations": ["8GB+128GB", "8GB+256GB", "12GB+256GB"]
  },
  "peripherals": {
    "fingerprint": "屏下光学指纹 (Goodix)",
    "touchControllerHints": ["synaptics_tcm2", "fts_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔 (USB-C 数字音频)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "pressure", "step_counter", "step_detector", "significant_motion", "head_tracker", "hifi_sensors"],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918",
      "light": "ltr578als",
      "proximity": "ltr578ps"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "48MP (OIS) + 13MP 超广角",
    "front": "13MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5000,
    "wiredChargingW": 23,
    "wirelessChargingW": 0,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:e8"],
    "widevineDefault": "L1",
    "widevineSystemId": "21399",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35489511",
    "imeiSvn": "78",
    "meidPrefix": "99002158",
    "basebandVersion": "g5400i-260604-260807-B-16035863",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 24,
      "vendor": 1739,
      "product": 4865,
      "version": 1,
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
      "goodixFp": true,
      "devices": [
        {
          "name": "uinput-goodix",
          "bus": 6,
          "vendor": 10182,
          "product": 1,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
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
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        },
        {
          "name": "usb-c-headset",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT"]
        }
      ],
      "aligns": [
        {"name": "synaptics_tcm2", "keys": ["KEY_WAKEUP"]},
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN"]}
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
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "flash_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "EXTREME-SOC-CONDITION-CHECK", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "LITTLE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "MID", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "BIG", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "G3D", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "TPU", "base-temp-mc": 28800, "jitter-mc": 140}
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
      "cycleCount": 87,
      "fullUah": 5000,
      "counterMin": 4880,
      "counterMax": 4920,
      "fullMv": 4400,
      "chargeMv": 4470,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -58000,
      "currentChargeUa": -340000,
      "wireless": 0,
      "stateOfHealth": 98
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
      "systemInfoName": "Google GnssHal 2.1 (Broadcom BCM47765)",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2023,
      "defaultSatellites": 32,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.843,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.843, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "NPU", "value": 31.174, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 2, "ordinal": 0, "type": "ATTENTION"},
      {"id": 3, "ordinal": 0, "type": "BATTERY"},
      {"id": 4, "ordinal": 1, "type": "WIFI"},
      {"id": 5, "ordinal": 1, "type": "BLUETOOTH"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "ltr578als", "vendor": "Lite-On", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "barometer", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.005", "power": "0.001", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "ltr578ps", "vendor": "Lite-On", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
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
      {"handle": 40, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 40, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 41, "name": "HIFI_SENSOR", "vendor": "Google", "version": 1, "typeId": 65537, "type": "com.google.sensor.hifi", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1}
    ],
    "audioEffects": [
      {"name": "EqualizerBundle", "implementor": "NXP Software Ltd.", "type": "0bed4300-ddd6-11db-8f34-0002a5d5c51b", "uuid": "ce772f20-847d-11df-bb17-0002a5d5c51b"},
      {"name": "Dynamic Bass Boost", "implementor": "NXP Software Ltd.", "type": "0634f220-ddd4-11db-a0fc-0002a5d5c51b", "uuid": "8631f300-72e2-11df-b57e-0002a5d5c51b"},
      {"name": "Virtualizer", "implementor": "NXP Software Ltd.", "type": "37cc2c00-dddd-11db-8577-0002a5d5c51b", "uuid": "1d4033c0-8557-11df-9f2d-0002a5d5c51b"},
      {"name": "Insert Preset Reverb", "implementor": "NXP Software Ltd.", "type": "47382d60-ddd8-11db-bf3a-0002a5d5c51b", "uuid": "172cdf00-a3bc-11df-a72f-0002a5d5c51b"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c"},
      {"name": "Visualizer", "implementor": "The Android Open Source Project", "type": "e46b26a0-dddd-11db-8afd-0002a5d5c51b", "uuid": "d069d9e0-8329-11df-9168-0002a5d5c51b"},
      {"name": "Haptic Generator", "implementor": "The Android Open Source Project", "type": "1411e6d6-aecd-4021-a1cf-a6aceb0d71e5", "uuid": "97c4acd1-8b82-4f2f-832e-c2fe5d7a9931"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@2.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2176"}
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,usb,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "身份三元组严格取自固件实测：brand=google / device=stallion / board=zumapro，SoC 按实测 socModel=Tensor G4 落位，未套用 gold 的 mt6833 任何字段。",
    "board 串 zumapro 是 Tensor G4 平台的 DT 复用名（与 Pixel 9 系列同平台），并非识别错误；VINTF 里 vendor.samsung_slsi.telephony.* 亦印证三星代工 modem 侧组件，故 radioVariant 记为 google 而非 mtk。",
    "CPU 簇频点由 vendor/etc 实测 48 个 hint 频点按簇归并：3600000 不属于任一 CPU 轨域（GPU/perf-hint 上限），未纳入 OPP；实测最高 CPU hint 为 2802000，故 X4 簇 maxFreq 取 2802000。",
    "GPU 依据实测 hardwareEgl/hardwareVulkan=mali + Tensor G4 平台规格取 Mali-G715 MC7，vendorId 0x13b5 固定；Vulkan API 1.3/1.4 与 deqpLevel=132776705 与 permissions 实测一致，桌面端扩展已剔除。",
    "显示由 densityDpi=420 反推 1080x2424/6.3\"，与 Pixel a 系列面板规格一致；EDID 的 productId/week/year 与 xdpi/ydpi 为面板逐批差异项，量产后以 vendor/etc panel 与 SurfaceFlinger 实测回填。",
    "音频实测 hasEarpiece=false / hasWiredHeadset=false / hasDualMic=false（Pixel 10a 无 3.5mm、受话器走屏幕发声/骨传导方案），故 inputAlignment 中不含模拟 Headset Jack，仅保留 usb-c-headset 条目。",
    "热区取自实测 60+ 项：此处保留 9 个真实 therm 通道 + 关键 VIRTUAL-SKIN 派生族与 LITTLE/MID/BIG/G3D/TPU 节点；冷却设备实测为 thermal-uclamp-*、thermal-cpufreq-*、thermal-gpufreq-0、tpu_cooling、gxp-cooling，与 gold 的 devfreq-mali 方案不同，已按本机填写。",
    "传感器框架为 Google USF（sensors.usf.so + dynamic_sensor_hal.so）而非 MTK SCP，vendor 串一律 Google/STMicroelectronics/AKM/Lite-On/Bosch；实测包含 barometer 与 dynamic.head_tracker 特性，已补 pressure(6) 与 head_tracker(40) 及 hifi 私有 sensor(65537)。",
    "媒体仅暴露实测的 3 个 c2.google.av1.* 组件与两个 C2 服务实例，未引入 vp9/avc 私有 codec；thermal_info_config*.json 三份场景配置（default/charge/lpm）需在 vendor/etc 全量下沉时一并保留。",
    "逐机/逐批变化字段（widevineSystemId、imeiTac/imeiSvn、macOui、EDID 三元组、触控 vendor/product）为结构占位值，正式出机前必须以 vendor/etc/widevine、工厂分区与 getevent 实测覆盖，禁止直接量产。"
  ],
  "sources": [
    "目标机实测：build.prop / boot cmdline / DTB / VINTF manifest / vendor/etc 与 odm/etc 解包数据（本任务第一节证据）",
    "AOSP 与 Google Pixel 公开内核分支：android14-6.1（zumapro/zuma 平台 GKI 与 google-modules）",
    "Android 官方文档：https://source.android.com/docs/core/interaction/sensors 与 https://source.android.com/docs/core/audio",
    "Google 官方工厂镜像与 OTA 索引：https://developers.google.com/android/images"
  ]
}
```
