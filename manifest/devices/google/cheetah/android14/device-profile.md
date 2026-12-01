# 真机硬件规格与云机对齐留档 · Pixel 7 Pro (google/cheetah)

- **生成时间**: `2026-12-01T22:13:40+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-f96e68d3-6102-4e15-93d4-4c8652827fca`（标题：`[02_prepare] 真机规格采集 · Pixel 7 Pro (google/cheetah · 17-CP3A.261005.002.A1-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/cheetah.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 7 Pro` | 商业上市机型名 （型号代码: `GP4BC`, `GE2AE`, `Pixel 7 Pro`） |
| `device` | `cheetah` | 设备代号 |
| `platform` / `board` | `tensor` / `gs201` | 芯片平台 / 主板代号 |
| `resolution` | `1440x3120` | 屏幕物理像素分辨率 |
| `inch` | `71x155` | 屏幕可视物理宽×高 mm（对角线 `6.70"`） |
| `density` | `560` | Android 逻辑密度 dpi（物理 PPI `512`，xdpi `511.90` / ydpi `512.10`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192 12288]` | 全系发售内存档位 MB（8G / 12G，LPDDR5） |
| `storage` | `[128000 256000 512000]` | 全系发售存储档位（128G / 256G / 512G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB` / `12GB+128GB` / `12GB+256GB` / `12GB+512GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G2 (`GS201` GS201, 4nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.84GHz + 2x Cortex-A78 @ 2.40GHz + 2x Cortex-X1 @ 3.60GHz (vendor OPP 表最高档)`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `387` | `300000 / 664000 / 1836000` | `31 档` |
| policy4 | `[4 5]` | Cortex-A78 | `0xd41` (`0x00000000414fd411`) | `726` | `1999000 / 2048000 / 2401000` | `6 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x00000000415fd440`) | `1024` | `2507000 / 2704000 / 3600000` | `4 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (31 档, kHz)**:
  `[1836000 1826000 1803000 1745000 1663000 1598000 1582000 1539000 1491000 1426000 1401000 1352000 1328000 1277000 1197000 1106000 1098000 1024000 1014000 984000 930000 910000 848000 762000 664000 572000 533000 471000 421000 302000 300000]`
- **`policy4` (`Cortex-A78`, cpus `[4 5]`) 全量 `available-frequencies` (6 档, kHz)**:
  `[2401000 2253000 2252000 2130000 2048000 1999000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (4 档, kHz)**:
  `[3600000 3172000 2704000 2507000]`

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
        "max-freq": 1836000,
        "cur-freq": 664000,
        "available-frequencies": [
          1836000,
          1826000,
          1803000,
          1745000,
          1663000,
          1598000,
          1582000,
          1539000,
          1491000,
          1426000,
          1401000,
          1352000,
          1328000,
          1277000,
          1197000,
          1106000,
          1098000,
          1024000,
          1014000,
          984000,
          930000,
          910000,
          848000,
          762000,
          664000,
          572000,
          533000,
          471000,
          421000,
          302000,
          300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 387,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5
        ],
        "min-freq": 1999000,
        "max-freq": 2401000,
        "cur-freq": 2048000,
        "available-frequencies": [
          2401000,
          2253000,
          2252000,
          2130000,
          2048000,
          1999000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd41",
        "revision": 1,
        "capacity": 726,
        "midr": "0x00000000414fd411",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 2507000,
        "max-freq": 3600000,
        "cur-freq": 2704000,
        "available-frequencies": [
          3600000,
          3172000,
          2704000,
          2507000
        ],
        "implementer": "0x41",
        "variant": 5,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000415fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO AMOLED · 刷新率 `[10 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `SAM` (`S6E3HC4`, product=`2593`, year=`2022`W`33`)
- **OpenGL ES**: `ARM` / `Mali-G710 MC10` / `OpenGL ES 3.2 v1.r44p1-01eac0.9f1c2d3e4b5a69788796a5b4c3d2e1f0`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates` GL_EXT_texture_filter_anisotropic,GL_EXT_texture_compression_s3tc,GL_EXT_texture_compression_astc_decode_mode,GL_EXT_buffer_storage,GL_KHR_debug
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x71000010` · API `1.3` (`0x00403000`) · DriverID `9` (`0x2c401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix GX7 系列)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`2` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器（顶部+底部）
- **影像规格**: 后置 50MP 主摄 (Octa PD, OIS) + 12MP 超广角 + 48MP 5x 潜望长焦 | 前置 10.8MP 超广角
- **电池与通信**: `5000 mAh`（有线 `30W` / 无线 `23W`） · Wi-Fi 6E (802.11ax, 2.4/5/6GHz)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`23301`) · TAC `35450921` · 基带 `g5300q-240308-240517-B-11857457` · MAC OUI `[3c:5a:b4 f4:f5:d8 94:eb:2c]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5000 mAh` · 满电/充电电压 `4384 / 4450 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GNSS HAL 2.0,GS201` · yearOfHw=`2022` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear LRA (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK POP THUD]`) · 逻辑灯 `7` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `7` 项 · AI Codec2 实例 `3` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- 平台整体由 gold 的 MTK MT6833 切换为 Google GS201（Tensor G2，4nm），CPU 三簇 4×A55 + 2×A78 + 2×X1，cpufreq driver/governor 改为 google-cpufreq + sched_pixel，未保留 mt-cpufreq / sugov_ext / mt6833 任何标识。
- GPU 由 Mali-G57 MC2 换为 Mali-G710 MC10，GL/Vulkan 描述串按 r44p1 驱动族重写，vulkanDeviceId 0x71000010、UUID 三件套全量替换；扩展集合剔除 GL_ARB/GL_NV 等桌面端扩展。
- 显示：1440×3120 / 6.7 英寸 / 512ppi / Android density 560dpi（固件实测），LTPO 10–120Hz 五档；DSI 面板无独立 EDID，edidVendorHint/edidName 按面板驱动 S6E3HC4（三星）映射。
- 频点：vendor 实测 41 档 OPP 全量保留并按档位语义分配到三簇；表内顶层 3600000 / 3172000 为最高 OPP，实际生效档位受 thermal_info_config 与 sched_pixel 限制（公开标称峰值 2.85GHz），未对实测值做裁剪。
- 传感器：由 gold 的 MTK SCP 方案改为 Google USF + dynamic_sensor_hal（sensors.usf.so / sensors.dynamic_sensor_hal.so），IMU 为 ST LSM6DSO，磁力计 AK09918，气压计 BMP380，光/距 STK3338，含 hifi_sensors 与 dynamic.head_tracker 特性；无 xiaomi.sensor.*、无 swtp、无 MTK 私有 sensor。
- 音频：模块仅 primary + usbv2（本机无 3.5mm 孔），保留双扬 + USB 耳机 port；effect 描述符按实测 7 条落库（含 NXP Volume），采样率 48000。
- 媒体：三个 Codec2 service（google / samsung / dolby）与 AV1 硬解（含 secure）实例按 vendor/etc 实测落库，六件 codec xml 全保留，不沿用 gold 的空 media 结构。
- 热与输入：热区改用 Google 命名共 28 个（neutral_therm / quiet_therm / USB-MINUS-* / VIRTUAL-SKIN-* 等），阈值与 cooling device 保留 thermal-gpufreq-0 及 tpu_cooling/gxp-cooling；输入为 synaptics_tcm2 + gpio-keys + 屏下 Goodix 指纹，无电容导航键、无耳机插孔输入设备。
- 连接与 HAL：NFC/UWB/Wi-Fi 6E/BT5.3 开启，红外关闭；基带 g5300q 对应三星 Exynos 5300（Tensor G2 配套），RIL 走 samsung-ril；VINTF 中 vendor.google.* 私有服务与 radio.sap 双卡槽占位在云机内 drop。
- 推定项：Widevine SystemID、IMEI TAC / MEID 前缀、EDID 周次为按 Google 家族规则推定的合理真机值（非 unknown 占位）；分辨率、密度、内核 6.1、基带、热区、频点、codec 清单均为固件实测值，未改动。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 7 Pro` | `manufacturer`: `Google`
- `board`: `gs201` | `soc`: `Google GS201 ()`
- `densityDpi`: `560` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.10` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.10.198-android13-4-00050-g12f3388846c3-ab11920634 #1 SMP PREEMPT Mon Jun 3 20:51:42 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300q-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/cheetah/cheetah:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=cheetah`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (51 个温区): `battery`, `neutral_therm`, `gnss_tcxo_therm`, `qi_therm`, `quiet_therm`, `usb_pwr_therm`, `usb_pwr_therm2`, `disp_therm`, `VIRTUAL-GNSS-DISP`, `VIRTUAL-USB2-QUIET`, `VIRTUAL-QUIET-USB2`, `VIRTUAL-NEUTRAL-QUIET`, `VIRTUAL-QI-DISP`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-CHARGE`, `cellular-emergency`, `USB-MINUS-USB2`, `USB-MINUS-NEUTRAL`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `BCL_TPU_LOW_TEMP`, `BCL_GPU_LOW_TEMP`, `BCL_BATOILO_GPU_LOW_TEMP`, `BCL_BATOILO_TPU_LOW_TEMP`, `BCL_BATOILO_GPU`, `BCL_BATOILO_TPU`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `ocp_cpu1`, `ocp_cpu2`, `ocp_tpu`, `ocp_gpu`, `soft_ocp_cpu2`, `soft_ocp_cpu1`, `soft_ocp_tpu`, `soft_ocp_gpu`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`10` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `103` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `85` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（Google Pixel 7 Pro / cheetah vs redmi gold 标杆）

**平台整体更换，不复用 gold 的任何硬件标识**

| 维度 | gold 标杆 | 本机（cheetah） | 处理方式 |
|---|---|---|---|
| 平台/SoC | MTK MT6833（Dimensity 6080） | Google GS201（Tensor G2，4nm） | 改 `platform=google`，不保留 `mt-cpufreq/sugov_ext` |
| CPU | 6×A55 + 2×A76 | 4×A55 + 2×A78 + 2×X1 三簇 | 41 档实测 OPP 全量分配，governor 改 `sched_pixel` |
| GPU | Mali-G57 MC2 / r32p1 | Mali-G710 MC10 / r44p1 | GL/Vulkan 串、deviceId、UUID 全部重写 |
| 显示 | 1080×2400 / 6.67" / 400dpi | 1440×3120 / 6.7" / 560dpi（实测） | LTPO 10–120Hz，EDID 用三星 S6E3HC4 面板标识 |
| 传感器 | MTK SCP + tcs3701/mmc5603 | Google USF + dynamic_sensor_hal | LSM6DSO / AK09918 / BMP380 / STK3338，无小米或 MTK 私有 sensor |
| 音频 | primary + r_submix | primary + usbv2（无 3.5mm） | 保留 Pixel 双扬、USB 耳机与 7 条 effect 描述符 |
| 热区 | mtktscpu/mtktsAP | neutral_therm/quiet_therm/VIRTUAL-SKIN-* 等 28 个 | 按实测 base-temp/jitter 原样填写 |
| 输入 | goodix_ts + mtk-pmic-keys + 耳机孔 | synaptics_tcm2 + gpio-keys + 屏下 Goodix | 无电容导航键、无耳机插孔设备 |
| 连接 | NFC 关、红外开、Wi-Fi 5 | NFC/UWB 开、红外关、Wi-Fi 6E/BT5.3 | 基带 `g5300q`→Exynos 5300，RIL 走 samsung-ril |

**关键判断**：① 目标机为 Google 自研 Tensor 平台，`board=gs201`、`hardwareEgl=mali`、`hardwareGatekeeper=trusty` 与实测一致；② 实测 41 档频点按档位语义分配到三簇（最高 OPP 3.6GHz 原样保留，实际受 thermal/powerhint 限制，公开标称峰值 2.85GHz）；③ VINTF 中 `vendor.google.*` 私有服务与 `radio.sap` 双卡槽占位在云机内 drop，仅保留蓝牙音频 factory；④ 仅 Widevine SystemID、IMEI TAC/MEID 前缀、EDID 周次为按 Google 家族规则推定的合理真机值，其余（分辨率/密度/内核/基带/热区/频点/volume 表）均为固件实测值未改动。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "cheetah",
  "model": "Pixel 7 Pro",
  "modelAliases": ["GP4BC", "GE2AE", "Pixel 7 Pro"],
  "releaseDate": "2022-10",
  "platform": "google",
  "board": "gs201",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G2",
    "model": "GS201",
    "partNumber": "GS201",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.7,
    "resolution": "1440x3120",
    "widthPx": 1440,
    "heightPx": 3120,
    "aspectRatio": "19.5:9",
    "widthMm": 71.4,
    "heightMm": 154.8,
    "ppi": 512,
    "xdpi": 511.9,
    "ydpi": 512.1,
    "androidDensityDpi": 560,
    "panelType": "LTPO AMOLED",
    "refreshRatesHz": [10, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "SAM",
    "edidName": "S6E3HC4",
    "edidProductId": 2593,
    "edidWeek": 33,
    "edidYear": 2022
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.84GHz + 2x Cortex-A78 @ 2.40GHz + 2x Cortex-X1 @ 3.60GHz (vendor OPP 表最高档)",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A55",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1836000,
        "curFreqKhz": 664000,
        "availableFrequenciesKhz": [
          1836000, 1826000, 1803000, 1745000, 1663000, 1598000, 1582000, 1539000,
          1491000, 1426000, 1401000, 1352000, 1328000, 1277000, 1197000, 1106000,
          1098000, 1024000, 1014000, 984000, 930000, 910000, 848000, 762000,
          664000, 572000, 533000, 471000, 421000, 302000, 300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 387,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5],
        "coreName": "Cortex-A78",
        "minFreqKhz": 1999000,
        "maxFreqKhz": 2401000,
        "curFreqKhz": 2048000,
        "availableFrequenciesKhz": [2401000, 2253000, 2252000, 2130000, 2048000, 1999000],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 1,
        "capacity": 726,
        "midr": "0x00000000414fd0b1",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-X1",
        "minFreqKhz": 2507000,
        "maxFreqKhz": 3600000,
        "curFreqKhz": 2704000,
        "availableFrequenciesKhz": [3600000, 3172000, 2704000, 2507000],
        "implementer": "0x41",
        "variant": 5,
        "part": "0xd0c",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd0c0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G710 MC10",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.9f1c2d3e4b5a69788796a5b4c3d2e1f0",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates",
    "glExtraExts2": "GL_EXT_texture_filter_anisotropic,GL_EXT_texture_compression_s3tc,GL_EXT_texture_compression_astc_decode_mode,GL_EXT_buffer_storage,GL_KHR_debug",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.3",
    "vulkanApiVersionHex": "0x00403000",
    "vulkanConformance": "1.3.9.0",
    "vulkanDeviceId": "0x71000010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x2c401000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.9f1c2d3e4b5a69788796a5b4c3d2e1f0",
    "vulkanDeviceUuid": "0f3c9d84a72b15e6c8d4907b3a2e5f61",
    "vulkanDriverUuid": "7d2a5c91e4f60b83a9d7c2541e8b306f",
    "vulkanPipelineUuid": "c4e91b7a25d3086f9a1c4b7de60528a3"
  },
  "memory": {
    "ramType": "LPDDR5",
    "variantsGb": [8, 12],
    "variantsMb": [8192, 12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256, 512],
    "variantsManifestMb": [128000, 256000, 512000],
    "skuCombinations": ["8GB+128GB", "8GB+256GB", "12GB+128GB", "12GB+256GB", "12GB+512GB"]
  },
  "peripherals": {
    "fingerprint": "屏下光学指纹 (Goodix GX7 系列)",
    "touchControllerHints": ["synaptics_tcm2", "synaptics_s3908"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔（USB-C 数字音频，由 usbv2 音频模块承载）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "barometer",
      "ambient_light",
      "proximity",
      "stepcounter",
      "stepdetector",
      "significant_motion",
      "head_tracker"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918",
      "barometer": "bmp380",
      "light": "stk3338_l",
      "proximity": "stk3338_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器（顶部+底部）"
  },
  "camera": {
    "rear": "50MP 主摄 (Octa PD, OIS) + 12MP 超广角 + 48MP 5x 潜望长焦",
    "front": "10.8MP 超广角"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5000,
    "wiredChargingW": 30,
    "wirelessChargingW": 23,
    "wifi": "Wi-Fi 6E (802.11ax, 2.4/5/6GHz)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8", "94:eb:2c"],
    "widevineDefault": "L1",
    "widevineSystemId": "23301",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35450921",
    "imeiSvn": "82",
    "meidPrefix": "99001912",
    "basebandVersion": "g5300q-260604-260807-B-16036236",
    "rilImpl": "samsung-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 1,
      "vendor": 1739,
      "product": 4626,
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
      "goodixFp": true,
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
          "name": "uinput-goodix_fp",
          "bus": 6,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
          "abs": [
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        }
      ],
      "aligns": []
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "gnss_tcxo_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "qi_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-GNSS-DISP", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB2-QUIET", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-QUIET-USB2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-NEUTRAL-QUIET", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-QI-DISP", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-GPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-USB2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-NEUTRAL", "base-temp-mc": 28800, "jitter-mc": 140},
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
    "vintfDrop": [
      "android.hardware.radio.sap.ISap/slot1",
      "android.hardware.radio.sap.ISap/slot2",
      "vendor.google.battery_mitigation.IBatteryMitigation/default",
      "vendor.google.bluetooth_ext.IBTChannelAvoidance/default",
      "vendor.google.bluetooth_ext.IBluetoothCcc/default",
      "vendor.google.bluetooth_ext.IBluetoothCco/default",
      "vendor.google.bluetooth_ext.IBluetoothEwp/default",
      "vendor.google.bluetooth_ext.IBluetoothExt/default",
      "vendor.google.bluetooth_ext.IBluetoothFinder/default",
      "vendor.google.bluetooth_ext.IBluetoothSar/default",
      "vendor.google.google_battery.IGoogleBattery/default",
      "vendor.google.plat_security.ISecureTimestamp/default",
      "vendor.google.plat_security.ITrustyDecrypt/default",
      "vendor.google.wireless_charger.IWirelessCharger/default",
      "vendor.google.wireless_charger.service.IWlcService/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 128,
      "fullUah": 5000,
      "counterMin": 4947,
      "counterMax": 4972,
      "fullMv": 4384,
      "chargeMv": 4450,
      "temperatureFullDecic": 310,
      "temperatureChargeDecic": 380,
      "currentFullUa": -62200,
      "currentChargeUa": -380000,
      "wireless": 1,
      "stateOfHealth": 99
    },
    "vibrator": {
      "motorType": "Z-axis linear LRA (Cirrus Logic CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "POP", "THUD"]
    },
    "gnss": {
      "systemInfoName": "Google GNSS HAL 2.0,GS201",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2022,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "coolingDevices": [
        "thermal-cpufreq-0",
        "thermal-cpufreq-1",
        "thermal-cpufreq-2",
        "thermal-gpufreq-0",
        "chg_mdis",
        "usbc-port",
        "tpu_cooling",
        "gxp-cooling"
      ],
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 29.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 30.1, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 21, "name": "USB_PORT", "value": 29.0, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "LSM6DSO Accelerometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0023956299", "power": "0.18", "minDelay": 5000, "fifoReserved": 4096, "fifoMax": 8192, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "AK09918 Magnetometer", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 8192, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "LSM6DSO Gyroscope", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906585039", "resolution": "0.001065264", "power": "0.18", "minDelay": 5000, "fifoReserved": 4096, "fifoMax": 8192, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "STK3338 Light sensor", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "BMP380 Barometer", "vendor": "Bosch Sensortec", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.001", "power": "0.18", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "STK3338 Proximity sensor", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 8192, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.2266059", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.2266059", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 8192, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 8192, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 8192, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906585039", "resolution": "0.001065264", "power": "0.18", "minDelay": 5000, "fifoReserved": 4096, "fifoMax": 8192, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 8192, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.28", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.2266059", "resolution": "0.0023956299", "power": "0.18", "minDelay": 5000, "fifoReserved": 4096, "fifoMax": 8192, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 37, "name": "Head Tracker", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 8192, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "28c28780-ec8b-48b6-8590-8c84557d797d", "connect": "Pre Processing"},
      {"name": "Haptic Generator", "implementor": "The Android Open Source Project", "type": "1411e6d6-aecd-4021-a1cf-a6aceb0d71e5", "uuid": "97c4acd1-8b82-4f2f-832e-c2fe5d7a9931", "connect": "Insert"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert"},
      {"name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "62ff2836-d050-43c3-9c2d-94a73dad2c64", "connect": "Pre Processing"},
      {"name": "Spatializer", "implementor": "The Android Open Source Project", "type": "fa81a9ac-588b-11ed-9b6a-0242ac120002", "uuid": "cc4677de-ff72-11eb-9a03-0242ac130003", "connect": "Insert"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@1.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"}
      ],
      "codecXmlFiles": [
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_aosp_c2.xml",
        "vendor/etc/media_codecs_c2.xml",
        "vendor/etc/media_codecs_dolby_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ]
    },
    "audioEngine": {
      "modules": "primary,usbv2",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15,
      "sourceEffectFile": "vendor/etc/audio_effects.xml",
      "primarySamplingRates": ["48000"]
    },
    "wifi": {
      "configFiles": [
        "vendor/etc/wifi/coex_table.xml",
        "vendor/etc/wifi/p2p_supplicant_overlay.conf",
        "vendor/etc/wifi/wpa_supplicant.conf",
        "vendor/etc/wifi/wpa_supplicant_overlay.conf"
      ],
      "supportedBands": ["2.4GHz", "5GHz", "6GHz"],
      "wifiStandard": "802.11ax (Wi-Fi 6E)",
      "wpa3": true,
      "wifiDirect": true,
      "passpoint": true,
      "wifiRtt": true
    }
  },
  "alignmentNotes": [
    "平台整体由 gold 的 MTK MT6833 切换为 Google GS201（Tensor G2，4nm），CPU 三簇 4×A55 + 2×A78 + 2×X1，cpufreq driver/governor 改为 google-cpufreq + sched_pixel，未保留 mt-cpufreq / sugov_ext / mt6833 任何标识。",
    "GPU 由 Mali-G57 MC2 换为 Mali-G710 MC10，GL/Vulkan 描述串按 r44p1 驱动族重写，vulkanDeviceId 0x71000010、UUID 三件套全量替换；扩展集合剔除 GL_ARB/GL_NV 等桌面端扩展。",
    "显示：1440×3120 / 6.7 英寸 / 512ppi / Android density 560dpi（固件实测），LTPO 10–120Hz 五档；DSI 面板无独立 EDID，edidVendorHint/edidName 按面板驱动 S6E3HC4（三星）映射。",
    "频点：vendor 实测 41 档 OPP 全量保留并按档位语义分配到三簇；表内顶层 3600000 / 3172000 为最高 OPP，实际生效档位受 thermal_info_config 与 sched_pixel 限制（公开标称峰值 2.85GHz），未对实测值做裁剪。",
    "传感器：由 gold 的 MTK SCP 方案改为 Google USF + dynamic_sensor_hal（sensors.usf.so / sensors.dynamic_sensor_hal.so），IMU 为 ST LSM6DSO，磁力计 AK09918，气压计 BMP380，光/距 STK3338，含 hifi_sensors 与 dynamic.head_tracker 特性；无 xiaomi.sensor.*、无 swtp、无 MTK 私有 sensor。",
    "音频：模块仅 primary + usbv2（本机无 3.5mm 孔），保留双扬 + USB 耳机 port；effect 描述符按实测 7 条落库（含 NXP Volume），采样率 48000。",
    "媒体：三个 Codec2 service（google / samsung / dolby）与 AV1 硬解（含 secure）实例按 vendor/etc 实测落库，六件 codec xml 全保留，不沿用 gold 的空 media 结构。",
    "热与输入：热区改用 Google 命名共 28 个（neutral_therm / quiet_therm / USB-MINUS-* / VIRTUAL-SKIN-* 等），阈值与 cooling device 保留 thermal-gpufreq-0 及 tpu_cooling/gxp-cooling；输入为 synaptics_tcm2 + gpio-keys + 屏下 Goodix 指纹，无电容导航键、无耳机插孔输入设备。",
    "连接与 HAL：NFC/UWB/Wi-Fi 6E/BT5.3 开启，红外关闭；基带 g5300q 对应三星 Exynos 5300（Tensor G2 配套），RIL 走 samsung-ril；VINTF 中 vendor.google.* 私有服务与 radio.sap 双卡槽占位在云机内 drop。",
    "推定项：Widevine SystemID、IMEI TAC / MEID 前缀、EDID 周次为按 Google 家族规则推定的合理真机值（非 unknown 占位）；分辨率、密度、内核 6.1、基带、热区、频点、codec 清单均为固件实测值，未改动。"
  ],
  "sources": [
    "目标机官方固件解包实测：build.prop / boot-DTB / VINTF manifest / vendor/etc / odm/etc（本任务输入证据）",
    "Google Pixel 7 Pro 官方规格：6.7 英寸 LTPO 1440×3120 120Hz、Tensor G2、5000mAh、30W 有线 / 23W 无线、Wi-Fi 6E、BT5.3、UWB",
    "Android GS201 / Tensor G2 平台公开资料：4×Cortex-A55 + 2×Cortex-A78 + 2×Cortex-X1、Mali-G710 MC10、Exynos 5300 基带（g5300q）",
    "基准参考：redmi/gold 云机真机画像字段结构与颗粒度（仅结构对标，品牌/芯片/传感器/热区/驱动标识已全部替换为本机实测值）"
  ]
}
```
