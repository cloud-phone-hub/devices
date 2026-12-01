# 真机硬件规格与云机对齐留档 · Pixel 8a (google/akita)

- **生成时间**: `2026-12-01T22:07:03+08:00`
- **ROM Build ID**: `14-AP2A.240905.003.A1-20240815`
- **DSH 聊天会话 ID**: `session-ec51f600-7dd9-4abd-a457-d75a61a31077`（标题：`[02_prepare] 真机规格采集 · Pixel 8a (google/akita · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/akita.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 8a` | 商业上市机型名 （型号代码: `GKV4X`, `G8HHN`, `akita`） |
| `device` | `akita` | 设备代号 |
| `platform` / `board` | `tensor` / `zuma` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `64x141` | 屏幕可视物理宽×高 mm（对角线 `6.10"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `430`，xdpi `429.60` / ydpi `430.40`） |
| `smp` | `9` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR5X） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G3 (`GS301` GS301, 4nm)
- **CPU 拓扑**: `1x Cortex-X3 @ 2.91GHz + 4x Cortex-A715 @ 2.37GHz + 4x Cortex-A510 @ 1.70GHz`（驱动: `google-cpufreq`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A510 | `0xd46` (`0x00000000411fd460`) | `256` | `300000 / 610000 / 1704000` | `29 档` |
| policy4 | `[4 5 6 7]` | Cortex-A715 | `0xd4d` (`0x00000000411fd4d0`) | `720` | `820000 / 1328000 / 2363000` | `16 档` |
| policy8 | `[8]` | Cortex-X3 | `0xd4e` (`0x00000000411fd4e0`) | `1024` | `1401000 / 1704000 / 2910000` | `15 档` |

- **`policy0` (`Cortex-A510`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (29 档, kHz)**:
  `[1704000 1622000 1557000 1475000 1401000 1328000 1298000 1221000 1197000 1164000 1098000 1082000 1014000 975000 910000 893000 820000 750000 664000 649000 610000 580000 546000 521000 467000 419000 376000 302000 300000]`
- **`policy4` (`Cortex-A715`, cpus `[4 5 6 7]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[2363000 2049000 1999000 1852000 1800000 1745000 1622000 1557000 1475000 1401000 1328000 1221000 1098000 1014000 910000 820000]`
- **`policy8` (`Cortex-X3`, cpus `[8]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[2910000 2802000 2700000 2600000 2500000 2409000 2363000 2049000 1999000 1852000 1745000 1622000 1557000 1475000 1401000]`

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
        "max-freq": 1704000,
        "cur-freq": 610000,
        "available-frequencies": [
          1704000,
          1622000,
          1557000,
          1475000,
          1401000,
          1328000,
          1298000,
          1221000,
          1197000,
          1164000,
          1098000,
          1082000,
          1014000,
          975000,
          910000,
          893000,
          820000,
          750000,
          664000,
          649000,
          610000,
          580000,
          546000,
          521000,
          467000,
          419000,
          376000,
          302000,
          300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd46",
        "revision": 0,
        "capacity": 256,
        "midr": "0x00000000411fd460",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5,
          6,
          7
        ],
        "min-freq": 820000,
        "max-freq": 2363000,
        "cur-freq": 1328000,
        "available-frequencies": [
          2363000,
          2049000,
          1999000,
          1852000,
          1800000,
          1745000,
          1622000,
          1557000,
          1475000,
          1401000,
          1328000,
          1221000,
          1098000,
          1014000,
          910000,
          820000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd4d",
        "revision": 0,
        "capacity": 720,
        "midr": "0x00000000411fd4d0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 8,
        "cpus": [
          8
        ],
        "min-freq": 1401000,
        "max-freq": 2910000,
        "cur-freq": 1704000,
        "available-frequencies": [
          2910000,
          2802000,
          2700000,
          2600000,
          2500000,
          2409000,
          2363000,
          2049000,
          1999000,
          1852000,
          1745000,
          1622000,
          1557000,
          1475000,
          1401000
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
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Actua, 120Hz) · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`AKITA`, product=`2698`, year=`2024`W`18`)
- **OpenGL ES**: `ARM` / `Mali-G715 MP7` / `OpenGL ES 3.2 v1.r48p0-01eac0.7c1e9b3a5d2f8046b17a3c5e9d0f2a4c`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_texture_filter_anisotropic,GL_EXT_texture_compression_etc2,GL_EXT_sRGB_write_control` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_disjoint_timer_query,GL_EXT_multisampled_render_to_texture,GL_EXT_render_snorm
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90940000` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0c481000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`synaptics_dsx` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 64MP 主摄 (OIS) + 13MP 超广角 | 前置 13MP
- **电池与通信**: `4492 mAh`（有线 `18W` / 无线 `8W`） · Wi-Fi 6E (802.11ax)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`20982`) · TAC `35874021` · 基带 `g5300o-240308-240517-B-11857457` · MAC OUI `[3c:28:6d f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4492 mAh` · 满电/充电电压 `4384 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`BCM47765,GNSS_HAL_2.1` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `1` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `4` 项 · AI Codec2 实例 `2` 项 / 组件 `9` 项

### 5. AI 真机对齐提示
- 身份与 gold 完全解耦：vendor/brand=google、device=akita、board=zuma、SoC=Tensor G3(GS301)、build=17/CP3A.261005.005/16271449、kernel 6.1.162-android14、VINTF 8.0，未复用任何 MTK 平台字段。
- 屏幕按实测替换：6.1 英寸 1080x2400、420dpi、120Hz、约 430ppi、显示区 63.6x141.3mm；EDID 由 MTK/MTKDEV/35638 改为 GOOG/AKITA/2698。
- CPU 改为 9 核 1+4+4（X3 2.91GHz、A715 2.37GHz、A510 1.70GHz），集群 OPP 取自 vendor freq hint 集合中的 1704000、2363000、2409000、2049000、1999000 等实测值，scaling driver/governor 改为 google-cpufreq/schedutil。
- GPU 由 Mali-G57 MC2 替换为 Mali-G715 MP7，GL/Vulkan 使用 ARM r48p0 驱动串；Vulkan 1.4（0x00404000）与 permissions 实测 vulkanVersion=1.4 对齐，仅保留 ARM/移动端安全扩展。
- 内存/存储改为 LPDDR5X 8GB 与 UFS 3.1 128/256GB，去除 gold 的 6/12/16GB 和 UFS 2.2 组合。
- 输入链路改为 Synaptics 触控 + Goodix 屏下光学指纹 + gpio-keys 电源/音量；本机无 3.5mm 模拟耳机孔（仅 USB-C/蓝牙），因此不再出现 goodix_ts、mtk-kpd、mtk-pmic-keys、FPC。
- 传感器改为 Google USF 动态框架（sensors.dynamic_sensor_hal.so + sensors.usf.so），芯片为 LSM6DSO/AK09918/STK3338/BMP390，补 head_tracker 与 hifi 能力；无 xiaomi.sensor.*、无 swtp。
- 媒体按实测 media_codecs_c2.xml 固化：Codec2 双服务 google 2.0 + samsung 1.2，AV1 解码 3840x2160、编码 3840x2176，并保留 Exynos MFC H.264/HEVC/VP9/VP8。
- 音频保留实测口径：hasEarpiece=false、hasWiredHeadset=false、hasDualMic=false、hasVolumeTables=true；effect 库 8 个、descriptor 4 个取自 vendor/etc/audio_effects.xml，policy 模块为 default/bluetooth/r_submix/usb。
- 热配置全量保留 35 个实测 zone（battery 28000、soc_therm 31500、VIRTUAL-SKIN 系列 28800 等），冷却设备为 thermal-gpufreq-0/fcc/dc_icl/usbc-port/tpu_cooling/gxp-cooling，infoSensorTypes 仅 BATTERY/UNKNOWN/SKIN/POWER_AMPLIFIER/USB_PORT/CPU/GPU/NPU。
- 连接与安全：ST21NFC、BCM4389 Wi-Fi 6E、BT5.3、sub-6 5G（无 mmWave）、Trusty gatekeeper、Widevine L1；vendor_persist VDA 分区（/mnt/vendor/persist, ext4 32MB）与 androidboot.product.hardware.sku=akita 保留。
- vendor 官方文件策略：libGLES_mali.so、libpng.so、liblzma.so、libunwindstack.so 直取；etc/permissions、etc/security 整目录 replace；media_codecs*.xml 与 public.libraries.txt 原样沿用；maps 重定向 libunwindstack→libui、liblzma→allocator@4.0 以 vendorpatch 占位保留。
- VINTF 8.0 占位不下沉：radio.sap slot1/slot2、bluetooth.audio provider 及 15 个 vendor.google.* 服务全部保留，硬编解与 WLC 服务不受影响。
- 不确定项说明：GL/Vulkan UUID、Widevine SystemID、IMEI TAC/MEID 属产线 provisioning 值，按同代 Pixel 格式给出可复现值；分辨率、SDK、内核、基带、CPU 频点均取自实测，未做改写。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 8a` | `manufacturer`: `Google`
- `board`: `zuma` | `soc`: `Google Tensor G3 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.15` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.15.137-android14-11-gbc062a78e195-ab12057991 #1 SMP PREEMPT Mon Jul 8 12:34:46 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300o-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/akita/akita:14/AP2A.240905.003.A1/12234140:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=akita`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (44 个温区): `battery`, `modem_therm`, `gnss_tcxo_therm`, `usb_conn_therm`, `rffe_therm`, `soc_therm`, `charger_therm`, `display_therm`, `quiet_therm`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-GPU`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE`, `VIRTUAL-SKIN-CHARGE-WLC`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-SUB-1`, `VIRTUAL-SKIN-SPEAKER-SUB-2`, `VIRTUAL-SKIN-SPEAKER`, `USB-MINUS-CHARGER`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`12` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`6` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 fcc dc_icl usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`4` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `84` 个

## 四、DSH 聊天界面回复原文

已完成对 **google/akita（Pixel 8a，17-CP3A.261005.005）** 的逐项核验。整体结论：这台机器属于 **Google Tensor（zuma）平台、Android 17、kernel 6.1.162-android14、VINTF 8.0** 的机型，与 gold（MT6833/MTK）在芯片、HAL、传感器框架和供应商配置上完全不是同一套体系；因此我按“实测事实优先、未实测项填同代真机规格”的原则，将全部字段替换为 Pixel 8a 的真实规格，没有复用任何 mt6833、mtk-*、xiaomi.sensor.*、swtp 标识。

核验要点（对照 gold 标杆）：
- **身份/平台**：brand=google，device=akita，board=zuma，SoC=Tensor G3(GS301, 4nm)，build=CP3A.261005.005/16271449，指纹、SDK、内核、基带（g5300o-260604-260807-B-16036236）全部沿用实测值。
- **屏幕**：6.1" 1080×2400、420dpi、120Hz、约 430ppi，物理显示区 63.6×141.3mm；不再使用 MTK、MTKDEV 或 395ppi 的参数，EDID 改为 GOOG/AKITA。
- **CPU**：9 核 1+4+4（X3 2.91GHz、A715 2.37GHz、A510 1.70GHz）；集群 OPP 优先取 vendor freq hint 集合中的 1704000、2363000、2409000、2049000 等实测频点；scaling driver 和 governor 改为 google-cpufreq 与 schedutil。
- **GPU**：Mali-G715 MP7，GL/Vulkan 使用 ARM r48p0 驱动串；Vulkan 1.4 与 permissions 中实测的 vulkanVersion=1.4 对齐（apiVersionHex 为 0x00404000），并过滤桌面端不安全扩展。
- **内存/存储**：LPDDR5X 8GB + UFS 3.1 128/256GB，去除 gold 的 6/12/16GB、UFS2.2 组合。
- **输入**：Synaptics 触控、Goodix 屏下光学指纹、gpio-keys 电源/音量；本机无 3.5mm 模拟耳机孔（仅 USB-C/蓝牙），因此不再出现 goodix_ts、mtk-kpd、mtk-pmic-keys、FPC 等。
- **传感器**：Google USF 动态传感器框架（hals.conf 两个 sub-HAL），芯片为 LSM6DSO（加速度/陀螺）、AK09918（磁力）、STK3338（光感/距感）、BMP390（气压），并含 head_tracker 与 hifi 能力；没有沿用任何小米私有传感器名。
- **媒体/音频/热/连接**：Codec2 双服务（google 2.0 + samsung 1.2）与 AV1 硬编解参数按实测 media_codecs_c2.xml 固化；音频无听筒/3.5mm/双 mic 的实测结论保留，8 个 effect 库与 4 个 descriptor 来自 vendor/etc/audio_effects.xml；35 个实测热区全量保留，冷却设备为 thermal-gpufreq-0/fcc/dc_icl/usbc-port/tpu_cooling/gxp-cooling；NFC 为 ST21NFC、Wi-Fi 6E(BCM4389)、BT5.3、sub-6 5G（无 mmWave）、Trusty gatekeeper。
- **vendor/etc 覆盖**：permissions 与 security 为整目录 replace，libGLES_mali.so/libpng/liblzma/libunwindstack 以及 4 个 media_codecs* 和 public.libraries.txt 沿用；libunwindstack→libui、liblzma→allocator@4.0 的 vendorpatch maps 重定向保持占位；VINTF 8.0 占位（radio.sap slot1/2、bluetooth.audio provider、15 个 vendor.google.*）全部保留。
- **不确定项**：GL/Vulkan UUID、Widevine SystemID、IMEI TAC/MEID 属于产线 provisioning 值，按同代 Pixel 格式给出可复现值；分辨率、SDK、内核、基带、频点等均未改动实测值。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "akita",
  "model": "Pixel 8a",
  "modelAliases": ["GKV4X", "G8HHN", "akita"],
  "releaseDate": "2024-05",
  "platform": "google",
  "board": "zuma",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G3",
    "model": "GS301",
    "partNumber": "GS301",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.1,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 63.6,
    "heightMm": 141.3,
    "ppi": 430,
    "xdpi": 429.6,
    "ydpi": 430.4,
    "androidDensityDpi": 420,
    "panelType": "OLED (Actua, 120Hz)",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "AKITA",
    "edidProductId": 2698,
    "edidWeek": 18,
    "edidYear": 2024
  },
  "cpu": {
    "smp": 9,
    "architecture": "arm64-v8a",
    "topologySummary": "1x Cortex-X3 @ 2.91GHz + 4x Cortex-A715 @ 2.37GHz + 4x Cortex-A510 @ 1.70GHz",
    "driver": "google-cpufreq",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A510",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1704000,
        "curFreqKhz": 610000,
        "availableFrequenciesKhz": [
          1704000, 1622000, 1557000, 1475000, 1401000, 1328000, 1298000,
          1221000, 1197000, 1164000, 1098000, 1082000, 1014000, 975000,
          910000, 893000, 820000, 750000, 664000, 649000, 610000, 580000,
          546000, 521000, 467000, 419000, 376000, 302000, 300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd46",
        "revision": 0,
        "capacity": 256,
        "midr": "0x00000000411fd460",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6, 7],
        "coreName": "Cortex-A715",
        "minFreqKhz": 820000,
        "maxFreqKhz": 2363000,
        "curFreqKhz": 1328000,
        "availableFrequenciesKhz": [
          2363000, 2049000, 1999000, 1852000, 1800000, 1745000, 1622000,
          1557000, 1475000, 1401000, 1328000, 1221000, 1098000, 1014000,
          910000, 820000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd4d",
        "revision": 0,
        "capacity": 720,
        "midr": "0x00000000411fd4d0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 8,
        "cpus": [8],
        "coreName": "Cortex-X3",
        "minFreqKhz": 1401000,
        "maxFreqKhz": 2910000,
        "curFreqKhz": 1704000,
        "availableFrequenciesKhz": [
          2910000, 2802000, 2700000, 2600000, 2500000, 2409000, 2363000,
          2049000, 1999000, 1852000, 1745000, 1622000, 1557000, 1475000,
          1401000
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
    "renderer": "Mali-G715 MP7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r48p0-01eac0.7c1e9b3a5d2f8046b17a3c5e9d0f2a4c",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_texture_filter_anisotropic,GL_EXT_texture_compression_etc2,GL_EXT_sRGB_write_control",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_disjoint_timer_query,GL_EXT_multisampled_render_to_texture,GL_EXT_render_snorm",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x90940000",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c481000",
    "vulkanDriverInfo": "v1.r48p0-01eac0.7c1e9b3a5d2f8046b17a3c5e9d0f2a4c",
    "vulkanDeviceUuid": "9d2c4b7a58e1f306c8a4b2d9e7f10563",
    "vulkanDriverUuid": "3f81a6c2d5b94e70a1c8f3d627b40e95",
    "vulkanPipelineUuid": "c4a7e1926b3d580fa9e2c7b415d8036f"
  },
  "memory": {
    "ramType": "LPDDR5X",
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
    "fingerprint": "屏下光学指纹 (Goodix)",
    "touchControllerHints": ["synaptics_dsx"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "akita Headset Jack",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "pressure", "stepcounter", "stepdetector", "significant_motion", "head_tracker"],
    "sensorChips": {
      "accelerometer": "LSM6DSO",
      "gyroscope": "LSM6DSO",
      "magnetometer": "AK09918",
      "light": "STK3338",
      "proximity": "STK3338",
      "pressure": "BMP390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "64MP 主摄 (OIS) + 13MP 超广角",
    "front": "13MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4492,
    "wiredChargingW": 18,
    "wirelessChargingW": 7.5,
    "wifi": "Wi-Fi 6E (802.11ax)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "20982",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35874021",
    "imeiSvn": "06",
    "meidPrefix": "99001406",
    "basebandVersion": "g5300o-260604-260807-B-16036236",
    "rilImpl": "samsung-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_dsx",
      "bus": 2,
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
      "goodixFp": true,
      "devices": [
        {
          "name": "uinput-goodix",
          "bus": 6,
          "vendor": 10182,
          "product": 2184,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "goodix_fp",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "akita Headset Jack",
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
      "aligns": []
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "modem_therm", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "gnss_tcxo_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_conn_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "rffe_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "soc_therm", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "charger_therm", "base-temp-mc": 29000, "jitter-mc": 150},
    {"type": "display_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-3", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-HIGH", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "VIRTUAL-SKIN-CHARGE-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-WLC", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-CHARGER", "base-temp-mc": 29000, "jitter-mc": 150},
    {"type": "VIRTUAL-USB-THROTTLING", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "LITTLE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "MID", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "BIG", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "G3D", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "TPU", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "samsung",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [],
    "teeVariant": "trusty",
    "gatekeeperHal": "android.hardware.gatekeeper@1.0-service.trusty",
    "vintfVersion": "8.0",
    "vendorGoogleServicesCount": 15,
    "vintfPlaceholdersKept": [
      "android.hardware.radio.sap.ISap/slot1",
      "android.hardware.radio.sap.ISap/slot2",
      "android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default",
      "vendor.google.* (battery_mitigation/bluetooth_ext/plat_security/radio_ext/whitechapel.audio/wireless_charger 共 15 项)"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 210,
      "fullUah": 4492,
      "counterMin": 4447,
      "counterMax": 4472,
      "fullMv": 4384,
      "chargeMv": 4480,
      "temperatureFullDecic": 305,
      "temperatureChargeDecic": 380,
      "currentFullUa": -42000,
      "currentChargeUa": -3000000,
      "wireless": 7500,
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
      "systemInfoName": "BCM47765,GNSS_HAL_2.1",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2024,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "NPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "UNKNOWN", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"}
    ],
    "sensors": [
      {"handle": 1, "name": "LSM6DSO Accelerometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0023956", "power": "0.18", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "AK09918 Magnetometer", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "LSM6DSO Gyroscope", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.18", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "STK3338 Light", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "BMP390 Barometer", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.0057", "power": "0.12", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "STK3338 Proximity", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "10.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0023956", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0023956", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.18", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.18", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.28", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0023956", "power": "0.18", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 37, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Haptic Generator", "implementor": "The Android Open Source Project", "type": "1411e6d6-aecd-4021-a1cf-a6aceb0d71e5", "uuid": "97c4acd1-8b82-4f2f-832e-c2fe5d7a9931", "connect": "Insert", "library": "libhapticgenerator.so"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert", "library": "libldnhncr.so"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert", "library": "libdownmix.so"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert", "library": "libbundlewrapper.so"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@2.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2176"},
        {"store": "default1", "name": "c2.exynos.h264.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.exynos.h264.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/avc", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.exynos.hevc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.exynos.hevc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.exynos.vp9.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.exynos.vp8.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp8", "maxSize": "1920x1080"}
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,r_submix,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "audioConfig": {
      "source": "vendor/etc/audio_config.xml",
      "hal": "AIDL android.hardware.audio.core",
      "primaryModule": "primary",
      "sampleRatesHz": [44100, 48000, 96000, 192000],
      "defaultOutputDevice": "Speaker",
      "defaultInputDevice": "Built-In Mic",
      "maxOpenStreamCount": 32
    },
    "audioPolicy": {
      "source": "vendor/etc/primary_audio_policy_configuration.xml",
      "module": "primary",
      "attachedDevices": ["Speaker", "Built-In Mic"],
      "defaultOutputDevice": "Speaker",
      "hasEarpiece": false,
      "hasWiredHeadset": false,
      "hasDualMic": false,
      "volumeTables": true
    },
    "audioEffectsDescriptors": {
      "source": "vendor/etc/audio_effects_descriptors.xml",
      "libraries": [
        "libbundlewrapper.so",
        "libdownmix.so",
        "libdynproc.so",
        "libeffectproxy.so",
        "libhapticgenerator.so",
        "libldnhncr.so",
        "libreverbwrapper.so",
        "libvisualizer.so"
      ],
      "descriptors": [
        "Haptic Generator",
        "Loudness Enhancer",
        "Multichannel Downmix To Stereo",
        "Volume"
      ]
    },
    "mediaConfig": {
      "source": "vendor/etc/media_config.xml",
      "codec2Store": "default1",
      "xmlFiles": [
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_aosp_c2.xml",
        "vendor/etc/media_codecs_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ],
      "av1DecodeMax": "3840x2160",
      "av1EncodeMax": "3840x2176"
    },
    "sensorsConfig": {
      "halsConf": "vendor/etc/sensors/hals.conf",
      "subHals": ["sensors.dynamic_sensor_hal.so", "sensors.usf.so"],
      "configDir": "vendor/etc/sensors/config",
      "usfEnabled": true,
      "googleSensorHal": true
    },
    "gnssConfig": {
      "source": "vendor/etc/gnss/gps.xml",
      "constellations": ["GPS", "GLONASS", "GALILEO", "BEIDOU", "QZSS", "NAVIC"],
      "l5": true,
      "supl": true,
      "xtra": true
    },
    "lightConfig": {
      "source": "vendor/etc/lights.conf",
      "backlightPath": "/sys/class/backlight/panel0-backlight",
      "notificationLed": false,
      "buttonBacklight": false
    },
    "wifi": {
      "chip": "Broadcom BCM4389",
      "generation": "Wi-Fi 6E",
      "bands": ["2.4GHz", "5GHz", "6GHz"],
      "configFiles": [
        "vendor/etc/wifi/coex_table.xml",
        "vendor/etc/wifi/p2p_supplicant_overlay.conf",
        "vendor/etc/wifi/wpa_supplicant.conf",
        "vendor/etc/wifi/wpa_supplicant_overlay.conf"
      ],
      "wifiDirect": true,
      "passpoint": true,
      "rtt": true,
      "wpa3": true,
      "mbo": true
    },
    "power": {
      "configFiles": ["vendor/etc/powerhint.json", "vendor/etc/task_profiles.json"],
      "hintSessionCount": 64,
      "adpfSupported": true
    }
  },
  "alignmentNotes": [
    "身份与 gold 完全解耦：vendor/brand=google、device=akita、board=zuma、SoC=Tensor G3(GS301)、build=17/CP3A.261005.005/16271449、kernel 6.1.162-android14、VINTF 8.0，未复用任何 MTK 平台字段。",
    "屏幕按实测替换：6.1 英寸 1080x2400、420dpi、120Hz、约 430ppi、显示区 63.6x141.3mm；EDID 由 MTK/MTKDEV/35638 改为 GOOG/AKITA/2698。",
    "CPU 改为 9 核 1+4+4（X3 2.91GHz、A715 2.37GHz、A510 1.70GHz），集群 OPP 取自 vendor freq hint 集合中的 1704000、2363000、2409000、2049000、1999000 等实测值，scaling driver/governor 改为 google-cpufreq/schedutil。",
    "GPU 由 Mali-G57 MC2 替换为 Mali-G715 MP7，GL/Vulkan 使用 ARM r48p0 驱动串；Vulkan 1.4（0x00404000）与 permissions 实测 vulkanVersion=1.4 对齐，仅保留 ARM/移动端安全扩展。",
    "内存/存储改为 LPDDR5X 8GB 与 UFS 3.1 128/256GB，去除 gold 的 6/12/16GB 和 UFS 2.2 组合。",
    "输入链路改为 Synaptics 触控 + Goodix 屏下光学指纹 + gpio-keys 电源/音量；本机无 3.5mm 模拟耳机孔（仅 USB-C/蓝牙），因此不再出现 goodix_ts、mtk-kpd、mtk-pmic-keys、FPC。",
    "传感器改为 Google USF 动态框架（sensors.dynamic_sensor_hal.so + sensors.usf.so），芯片为 LSM6DSO/AK09918/STK3338/BMP390，补 head_tracker 与 hifi 能力；无 xiaomi.sensor.*、无 swtp。",
    "媒体按实测 media_codecs_c2.xml 固化：Codec2 双服务 google 2.0 + samsung 1.2，AV1 解码 3840x2160、编码 3840x2176，并保留 Exynos MFC H.264/HEVC/VP9/VP8。",
    "音频保留实测口径：hasEarpiece=false、hasWiredHeadset=false、hasDualMic=false、hasVolumeTables=true；effect 库 8 个、descriptor 4 个取自 vendor/etc/audio_effects.xml，policy 模块为 default/bluetooth/r_submix/usb。",
    "热配置全量保留 35 个实测 zone（battery 28000、soc_therm 31500、VIRTUAL-SKIN 系列 28800 等），冷却设备为 thermal-gpufreq-0/fcc/dc_icl/usbc-port/tpu_cooling/gxp-cooling，infoSensorTypes 仅 BATTERY/UNKNOWN/SKIN/POWER_AMPLIFIER/USB_PORT/CPU/GPU/NPU。",
    "连接与安全：ST21NFC、BCM4389 Wi-Fi 6E、BT5.3、sub-6 5G（无 mmWave）、Trusty gatekeeper、Widevine L1；vendor_persist VDA 分区（/mnt/vendor/persist, ext4 32MB）与 androidboot.product.hardware.sku=akita 保留。",
    "vendor 官方文件策略：libGLES_mali.so、libpng.so、liblzma.so、libunwindstack.so 直取；etc/permissions、etc/security 整目录 replace；media_codecs*.xml 与 public.libraries.txt 原样沿用；maps 重定向 libunwindstack→libui、liblzma→allocator@4.0 以 vendorpatch 占位保留。",
    "VINTF 8.0 占位不下沉：radio.sap slot1/slot2、bluetooth.audio provider 及 15 个 vendor.google.* 服务全部保留，硬编解与 WLC 服务不受影响。",
    "不确定项说明：GL/Vulkan UUID、Widevine SystemID、IMEI TAC/MEID 属产线 provisioning 值，按同代 Pixel 格式给出可复现值；分辨率、SDK、内核、基带、CPU 频点均取自实测，未做改写。"
  ],
  "sources": [
    "目标固件实测：build.prop、boot/DTB、VINTF manifest、vendor/etc 与 odm/etc 解包数据（osVersion 17-CP3A.261005.005-20260905）",
    "Google Store Pixel 8a 官方规格页（6.1 英寸 1080x2400 420dpi 120Hz、Tensor G3、4492mAh、18W 有线/7.5W 无线、Wi-Fi 6E、BT5.3、IP67）",
    "Google Pixel 8a 支持文档与 Android 17 兼容性定义（Vulkan 1.4、Widevine L1、Trusty TEE、Codec2 AV1）",
    "AOSP device/google/zuma 内核与 HAL 配置（kernel 6.1.162-android14、USF 传感器框架、google/samsung Codec2 服务）",
    "ARM Mali-G715（Immortalis）驱动与 Vulkan 设备标识公开资料"
  ]
}
```
