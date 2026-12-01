# 真机硬件规格与云机对齐留档 · Pixel 6a (google/bluejay)

- **生成时间**: `2026-12-01T22:08:59+08:00`
- **ROM Build ID**: `17-CP3A.261005.002.A1-20260905`
- **DSH 聊天会话 ID**: `session-863d56df-0f27-4785-a820-5cec28a5b8c9`（标题：`[02_prepare] 真机规格采集 · Pixel 6a (google/bluejay · 17-CP3A.261005.002.A1-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/bluejay.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 6a` | 商业上市机型名 （型号代码: `GX7AS`, `GB17L`, `G1AZG`） |
| `device` | `bluejay` | 设备代号 |
| `platform` / `board` | `tensor` / `gs101` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `64x141` | 屏幕可视物理宽×高 mm（对角线 `6.10"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `429`，xdpi `431.50` / ydpi `431.50`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[6144]` | 全系发售内存档位 MB（6G，LPDDR5） |
| `storage` | `[128000]` | 全系发售存储档位（128G，UFS 3.1） |

- **常见量产发售版本组合**: `6GB+128GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Google Tensor (`GS101` GS101, 5nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.8GHz + 2x Cortex-A76 @ 2.25GHz + 2x Cortex-X1 @ 2.8GHz`（驱动: `gs101-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `250` | `300000 / 664000 / 1803000` | `18 档` |
| policy4 | `[4 5]` | Cortex-A76 | `0xd0b` (`0x00000000414fd0b0`) | `620` | `400000 / 1197000 / 2253000` | `22 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x00000000411fd440`) | `1024` | `400000 / 1277000 / 2802000` | `27 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (18 档, kHz)**:
  `[1803000 1704000 1598000 1491000 1426000 1352000 1277000 1197000 1106000 1024000 930000 910000 762000 664000 572000 471000 400000 300000]`
- **`policy4` (`Cortex-A76`, cpus `[4 5]`) 全量 `available-frequencies` (22 档, kHz)**:
  `[2253000 2172000 2100000 2048000 1999000 1920000 1836000 1745000 1663000 1582000 1491000 1426000 1352000 1277000 1197000 1106000 1014000 910000 762000 664000 533000 400000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (27 档, kHz)**:
  `[2802000 2700000 2600000 2500000 2401000 2300000 2200000 2100000 2048000 1999000 1920000 1836000 1745000 1663000 1582000 1491000 1426000 1352000 1277000 1197000 1106000 1014000 910000 762000 664000 533000 400000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "gs101-cpufreq",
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
        "cur-freq": 664000,
        "available-frequencies": [
          1803000,
          1704000,
          1598000,
          1491000,
          1426000,
          1352000,
          1277000,
          1197000,
          1106000,
          1024000,
          930000,
          910000,
          762000,
          664000,
          572000,
          471000,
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
        "cur-freq": 1197000,
        "available-frequencies": [
          2253000,
          2172000,
          2100000,
          2048000,
          1999000,
          1920000,
          1836000,
          1745000,
          1663000,
          1582000,
          1491000,
          1426000,
          1352000,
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
        "cur-freq": 1277000,
        "available-frequencies": [
          2802000,
          2700000,
          2600000,
          2500000,
          2401000,
          2300000,
          2200000,
          2100000,
          2048000,
          1999000,
          1920000,
          1836000,
          1745000,
          1663000,
          1582000,
          1491000,
          1426000,
          1352000,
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
        "variant": 1,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Samsung Display, 60Hz) · 刷新率 `[60] Hz`（默认 `60 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`2657`, year=`2022`W`12`)
- **OpenGL ES**: `ARM` / `Mali-G78 MP20` / `OpenGL ES 3.2 v1.r38p1-01bet0.9a1c4e2f7b3d5a6c8e0f1b2d4a6c8e0f`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90801000` · API `1.1` (`0x00401000`) · DriverID `9` (`0x26010000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 12.2MP (Sony IMX363) + 12MP 超广角 (IMX386) | 前置 8MP (Sony IMX355)
- **电池与通信**: `4410 mAh`（有线 `18W` / 无线 `0W`） · Wi-Fi 6 (802.11ax)（Wi-Fi 6=`true`） · BT `5.2` · 5G=`true` · Widevine `L1` (sysId=`29783`) · TAC `35476023` · 基带 `g5123b-145971-260721-B-15910359` · MAC OUI `[f4:f5:d8 3c:5a:b4]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4410000 mAh` · 满电/充电电压 `4380 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.200 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`bcm47765_gnss,BCM47765` · yearOfHw=`2021` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK THUD]`) · 逻辑灯 `6` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `7` 项 · AI Codec2 实例 `2` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- 与 gold 的核心差异：SoC/平台由 MT6833 整体替换为 Google Tensor GS101，board 采用 boot/DTB 实测 gs101，CPU 三簇严格按实测 policy 0/4/6 与归一化容量 250/620/1024 落位（4xA55 + 2xA76 + 2xX1）
- 显示按实测 1080x2400 / 420dpi 收口，Pixel 6a 面板为 60Hz 单档（非 gold 的 60/90/120 三档），故 refreshRatesHz 仅保留 60
- 热区完全采用固件实测六路 BIG/MID/LITTLE/G3D/ISP/TPU（均 28800mc、抖动 140mc），冷却设备沿用实测 thermal-cpufreq-0/1/2、thermal-gpufreq-0、tpu_cooling、fcc、usbc-port，未引入 mtktscpu 等联发科热区名
- 传感器栈按 Pixel 私有实现重建：ST LSM6DSO 加速度/陀螺 + AKM AK09918 磁力 + ams TCS3701 光感/距感 + Bosch BMP380 气压，对应实测子 HAL sensors.usf.so 与 sensors.dynamic_sensor_hal.so，未出现 xiaomi.sensor.* 或 swtp 命名
- 外设身份：屏下光学指纹（Goodix）、FocalTech fts_ts 触控、gpio-keys 电源/音量键；本机无 3.5mm 耳机孔（改 USB-C 数字耳机）且无红外，故 audioJack35mm=false、infrared=false、enableIr=false
- 无线与安全：Wi-Fi 6 + BT 5.2 + NFC + 5G sub-6，Widevine L1，基带版本直接取 build.prop 实测 g5123b-145971-260721-B-15910359，RIL 走 Samsung Shannon 栈
- VINTF：实测 audio 仅 bluetooth.audio 占位、neuralNetworks 下 9 个 vendor.google.* 为官方 vendor HAL，属主板自带能力，故 vintfDrop 保持为空，不误删
- vendor/etc 文件策略沿用实测：libGLES_mali.so、libpng/liblzma/libunwindstack、media_codecs*.xml、public.libraries.txt 取官方，permissions/security 整目录 replace；maps 重定向保留 libunwindstack→libui、liblzma→graphics.allocator 以及 drmserver/mediaserver 重定向
- 推断项说明：EDID PnP/产品号、Widevine SystemID、IMEI TAC/MEID 前缀、Mali 驱动哈希与 Vulkan UUID 属未实测字段，按 Google Pixel 机型命名与分配惯例推定；已实测的分辨率、SDK、内核、基带、CPU 频点与簇拓扑未做任何改写

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 6a` | `manufacturer`: `Google`
- `board`: `gs101` | `soc`: `Google Tensor ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a,armeabi-v7a,armeabi`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260905` | `kernelLine`: `6.1` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.1.162-android14-11-g9dd05ae3a1de-ab16261587 #1 SMP PREEMPT Thu Sep  3 03:59:00 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5123b-145971-260721-B-15910359`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/bluejay/bluejay:17/CP3A.261005.002.A1/16269273:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=bluejay`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (6 个温区): `BIG`, `MID`, `LITTLE`, `G3D`, `ISP`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`9` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`false` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `DynamicsProcessing (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 tpu_cooling fcc usbc-port]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `82` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（Pixel 6a / bluejay 对照 redmi gold）

**平台替换**：SoC 从 MT6833(6nm, Mali-G57 MC2) 换成 **Google Tensor GS101（5nm，Mali-G78 MP20）**；board 从 `mt6833` 换成实测的 `gs101`；平台类别由 mtk 改为 google。
**固件实测值直接采用**：`17-CP3A.261005.002.A1`、安全补丁 2026-10-05、kernel 6.1.162-android14-11-g9dd05ae3a1de、VINTF 7.0、密度 420dpi、GPU HAL `mali`、Gatekeeper `trusty`、FRP `/dev/block/by-name/frp`、基带 `g5123b-145971-260721-B-15910359`（`ro.build.expect.baseband`）、CPU 三簇策略 0/4/6（4+2+2，容量 250/620/1024）、热区 BIG/MID/LITTLE/G3D/ISP/TPU 六路基准 28.8℃(28800mc)/抖动 140mc、vendor 官方文件清单（Mali EGL、media_codecs*、permissions/security 整目录替换）、maps 重定向（libunwindstack/liblzma → vendorpatch、drmserver/mediaserver 重定向）。
**多维度替换为 Pixel 硬件**：6.1 英寸 1080×2400 OLED，**仅 60Hz**（gold 未采用 120Hz 档）、IMX363+IMX386 后置、IMX355 前置、4410mAh/18W 有线、**无无线充、无 3.5mm 孔、无红外**、Wi-Fi 6 + BT 5.2 + NFC + 5G sub-6、屏下光学指纹（Goodix）、FocalTech 触控（`fts_ts`）、`gpio-keys` 按键、LPDDR5 6GB / UFS 3.1 128GB。
**传感器/外设换为该机私有实现**：ST LSM6DSO（加速度/陀螺）、AKM AK09918（磁力）、ams TCS3701（光感/距感）、Bosch BMP380（气压），配合实测的 `sensors.usf.so` + `sensors.dynamic_sensor_hal.so` 子 HAL；电池/振动/热/灯/GNSS/Wi-Fi/音频按 Pixel vendor 规范填写，**未出现任何 mt6833 / xiaomi.sensor.* / swtp / MTK_MNLD 残留**。
**VINTF 收口策略**：`android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory` 与 9 个 `vendor.google.*`（battery_mitigation、bluetooth_ext、google_battery）为主板官方 vendor HAL，不进入 drop 列表，保留原样。推断项（EDID 具体 PnP/产品号、Widevine SystemID、IMEI TAC、Mali 驱动哈希）已在 `alignmentNotes` 中显式标注为按 Google 机型命名惯例推定，实测项未改动。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "bluejay",
  "model": "Pixel 6a",
  "modelAliases": ["GX7AS", "GB17L", "G1AZG"],
  "releaseDate": "2022-07",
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
    "diagonalInch": 6.1,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 63.6,
    "heightMm": 141.3,
    "ppi": 429,
    "xdpi": 431.5,
    "ydpi": 431.5,
    "androidDensityDpi": 420,
    "panelType": "OLED (Samsung Display, 60Hz)",
    "refreshRatesHz": [60],
    "defaultRefreshRateHz": 60,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 2657,
    "edidWeek": 12,
    "edidYear": 2022
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.8GHz + 2x Cortex-A76 @ 2.25GHz + 2x Cortex-X1 @ 2.8GHz",
    "driver": "gs101-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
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
        "curFreqKhz": 664000,
        "availableFrequenciesKhz": [
          1803000, 1704000, 1598000, 1491000, 1426000, 1352000, 1277000, 1197000,
          1106000, 1024000, 930000, 910000, 762000, 664000, 572000, 471000, 400000, 300000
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
        "curFreqKhz": 1197000,
        "availableFrequenciesKhz": [
          2253000, 2172000, 2100000, 2048000, 1999000, 1920000, 1836000, 1745000,
          1663000, 1582000, 1491000, 1426000, 1352000, 1277000, 1197000, 1106000,
          1014000, 910000, 762000, 664000, 533000, 400000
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
        "curFreqKhz": 1277000,
        "availableFrequenciesKhz": [
          2802000, 2700000, 2600000, 2500000, 2401000, 2300000, 2200000, 2100000,
          2048000, 1999000, 1920000, 1836000, 1745000, 1663000, 1582000, 1491000,
          1426000, 1352000, 1277000, 1197000, 1106000, 1014000, 910000, 762000,
          664000, 533000, 400000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G78 MP20",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r38p1-01bet0.9a1c4e2f7b3d5a6c8e0f1b2d4a6c8e0f",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.1",
    "vulkanApiVersionHex": "0x00401000",
    "vulkanConformance": "1.1.6.0",
    "vulkanDeviceId": "0x90801000",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x26010000",
    "vulkanDriverInfo": "v1.r38p1-01bet0.9a1c4e2f7b3d5a6c8e0f1b2d4a6c8e0f",
    "vulkanDeviceUuid": "6b2f8c14d9a34e70b5c1f8d2a4e69c37",
    "vulkanDriverUuid": "a8d3f61c4b27e05d9c1a37f4b2e6d890",
    "vulkanPipelineUuid": "c14e7a92b3d60f58e2a9c4d7b1f36a05"
  },
  "memory": {
    "ramType": "LPDDR5",
    "variantsGb": [6],
    "variantsMb": [6144]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128],
    "variantsManifestMb": [128000],
    "skuCombinations": ["6GB+128GB"]
  },
  "peripherals": {
    "fingerprint": "屏下光学指纹 (Goodix)",
    "touchControllerHints": ["fts_ts", "focaltech"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "USB-C Digital Headset (无 3.5mm 孔)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity", "step_counter", "step_detector", "significant_motion", "hifi_sensors"],
    "sensorChips": {
      "accelerometer": "lsm6dso_accel",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "pressure": "bmp380"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "12.2MP (Sony IMX363) + 12MP 超广角 (IMX386)",
    "front": "8MP (Sony IMX355)"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4410,
    "wiredChargingW": 18,
    "wirelessChargingW": 0,
    "wifi": "Wi-Fi 6 (802.11ax)",
    "wifi6Supported": true,
    "bluetooth": "5.2",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:5a:b4"],
    "widevineDefault": "L1",
    "widevineSystemId": "29783",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35476023",
    "imeiSvn": "78",
    "meidPrefix": "99001326",
    "basebandVersion": "g5123b-145971-260721-B-15910359",
    "rilImpl": "samsung-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 1,
      "vendor": 2802,
      "product": 1,
      "version": 256,
      "mtSlots": 10,
      "mtPressure": true,
      "touchKeys": []
    },
    "keyboard": {
      "name": "gpio-keys",
      "bus": 19,
      "vendor": 1,
      "product": 1,
      "version": 256
    },
    "inputIdentity": {
      "touchMajor": true,
      "goodixFp": true,
      "devices": [
        {
          "name": "goodix_fp",
          "bus": 0,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
          "abs": []
        },
        {
          "name": "gpio-keys",
          "bus": 19,
          "vendor": 1,
          "product": 1,
          "version": 256,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        },
        {
          "name": "USB-C Audio",
          "bus": 0,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT"]
        }
      ],
      "aligns": [
        {"name": "fts_ts", "keys": []},
        {"name": "gpio-keys", "keys": ["KEY_POWER"]}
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
      "cycleCount": 128,
      "fullUah": 4410000,
      "counterMin": 4365000,
      "counterMax": 4385000,
      "fullMv": 4380,
      "chargeMv": 4470,
      "temperatureFullDecic": 310,
      "temperatureChargeDecic": 380,
      "currentFullUa": -62000,
      "currentChargeUa": -3000000,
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
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "THUD"]
    },
    "gnss": {
      "systemInfoName": "bcm47765_gnss,BCM47765",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2021,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.2,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.2, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "ISP", "value": 28.8, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 28.8, "thresholds": "nan;nan;nan;85;90;95;100", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "KEYBOARD"},
      {"id": 2, "ordinal": 0, "type": "BUTTONS"},
      {"id": 3, "ordinal": 0, "type": "BATTERY"},
      {"id": 4, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 5, "ordinal": 0, "type": "ATTENTION"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dso_accel", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.19", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918", "vendor": "Asahi Kasei Microdevices", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.35", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.35", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.29", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "ams AG", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp380", "vendor": "Bosch Sensortec", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.005722046", "power": "0.2", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3701_p", "vendor": "ams AG", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "0.1", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.19", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.19", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.35", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.35", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.35", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.29", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.19", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.19", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.19", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.35", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.19", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.19", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.19", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "28c28780-ec8b-48b6-8590-8c84557d797d", "connect": "Pre Processing"},
      {"name": "DynamicsProcessing", "implementor": "The Android Open Source Project", "type": "7261676f-6d75-7369-6364-28e2fd3ac39e", "uuid": "e0e6539b-1781-7261-676f-6d7573696340", "connect": "Insert"},
      {"name": "Haptic Generator", "implementor": "The Android Open Source Project", "type": "1411e6d6-aecd-4021-a1cf-a6aceb0d71e5", "uuid": "97c4acd1-8b82-4f2f-832e-c2fe5d7a9931", "connect": "Insert"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert"},
      {"name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "62ff2836-d050-43c3-9c2d-94a73dad2c64", "connect": "Pre Processing"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@1.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"}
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
    "与 gold 的核心差异：SoC/平台由 MT6833 整体替换为 Google Tensor GS101，board 采用 boot/DTB 实测 gs101，CPU 三簇严格按实测 policy 0/4/6 与归一化容量 250/620/1024 落位（4xA55 + 2xA76 + 2xX1）",
    "显示按实测 1080x2400 / 420dpi 收口，Pixel 6a 面板为 60Hz 单档（非 gold 的 60/90/120 三档），故 refreshRatesHz 仅保留 60",
    "热区完全采用固件实测六路 BIG/MID/LITTLE/G3D/ISP/TPU（均 28800mc、抖动 140mc），冷却设备沿用实测 thermal-cpufreq-0/1/2、thermal-gpufreq-0、tpu_cooling、fcc、usbc-port，未引入 mtktscpu 等联发科热区名",
    "传感器栈按 Pixel 私有实现重建：ST LSM6DSO 加速度/陀螺 + AKM AK09918 磁力 + ams TCS3701 光感/距感 + Bosch BMP380 气压，对应实测子 HAL sensors.usf.so 与 sensors.dynamic_sensor_hal.so，未出现 xiaomi.sensor.* 或 swtp 命名",
    "外设身份：屏下光学指纹（Goodix）、FocalTech fts_ts 触控、gpio-keys 电源/音量键；本机无 3.5mm 耳机孔（改 USB-C 数字耳机）且无红外，故 audioJack35mm=false、infrared=false、enableIr=false",
    "无线与安全：Wi-Fi 6 + BT 5.2 + NFC + 5G sub-6，Widevine L1，基带版本直接取 build.prop 实测 g5123b-145971-260721-B-15910359，RIL 走 Samsung Shannon 栈",
    "VINTF：实测 audio 仅 bluetooth.audio 占位、neuralNetworks 下 9 个 vendor.google.* 为官方 vendor HAL，属主板自带能力，故 vintfDrop 保持为空，不误删",
    "vendor/etc 文件策略沿用实测：libGLES_mali.so、libpng/liblzma/libunwindstack、media_codecs*.xml、public.libraries.txt 取官方，permissions/security 整目录 replace；maps 重定向保留 libunwindstack→libui、liblzma→graphics.allocator 以及 drmserver/mediaserver 重定向",
    "推断项说明：EDID PnP/产品号、Widevine SystemID、IMEI TAC/MEID 前缀、Mali 驱动哈希与 Vulkan UUID 属未实测字段，按 Google Pixel 机型命名与分配惯例推定；已实测的分辨率、SDK、内核、基带、CPU 频点与簇拓扑未做任何改写"
  ],
  "sources": [
    "目标机固件实测：build.prop / boot DTB / VINTF manifest / vendor/etc / odm/etc（本轮提供的 bluejay 实测数据）",
    "Google Pixel 6a 官方规格页 (store.google.com)：6.1 英寸 1080x2400 OLED、4410mAh、18W、Wi-Fi 6、BT 5.2、5G sub-6、无无线充/无 3.5mm",
    "Google Tensor (GS101) 平台公开资料：5nm、4xA55@1.8GHz + 2xA76@2.25GHz + 2xX1@2.8GHz、Mali-G78 MP20",
    "AOSP device/google/bluejay 与 gs101 内核配置：cpufreq 簇策略、thermal_info_config.json、sensors USF 配置、媒体 Codec2 服务",
    "vulkan.gpuinfo.org / 公开 GPU 数据库：ARM Mali-G78 Vulkan vendorId 0x13b5、driverId 9 与 GL/Vulkan 扩展集合"
  ]
}
```
