# 真机硬件规格与云机对齐留档 · Pixel 9a (google/tegu)

- **生成时间**: `2026-12-01T22:29:44+08:00`
- **ROM Build ID**: `15-BD4A.250505.003-20250328`
- **DSH 聊天会话 ID**: `session-b0400152-78a0-4bdc-80b5-15a775a83069`（标题：`[02_prepare] 真机规格采集 · Pixel 9a (google/tegu · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/tegu.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 9a` | 商业上市机型名 （型号代码: `tegu`, `GXQ96`） |
| `device` | `tegu` | 设备代号 |
| `platform` / `board` | `tensor` / `zumapro` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2424` | 屏幕物理像素分辨率 |
| `inch` | `65x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `422`，xdpi `422.20` / ydpi `421.90`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR5X） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G4 (`zumapro` S5P9875, 4nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.60GHz + 1x Cortex-X4 @ 3.105GHz`（驱动: `cpufreq-dt`，调速器: `sched_pixel`，可选调速器: `[sched_pixel performance powersave userspace ondemand conservative]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000411fd800`) | `256` | `467000 / 1014000 / 1950000` | `15 档` |
| policy4 | `[4 5 6]` | Cortex-A720 | `0xd81` (`0x00000000411fd810`) | `768` | `664000 / 1328000 / 2600000` | `17 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000411fd820`) | `1024` | `546000 / 1800000 / 3105000` | `18 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[1950000 1885000 1800000 1696000 1557000 1425000 1328000 1221000 1098000 1014000 940000 820000 700000 580000 467000]`
- **`policy4` (`Cortex-A720`, cpus `[4 5 6]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[2600000 2499000 2363000 2294000 2147000 1999000 1795000 1696000 1549000 1425000 1328000 1197000 1098000 1000000 955000 820000 664000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (18 档, kHz)**:
  `[3105000 2802000 2687000 2499000 2363000 2245000 2130000 1950000 1800000 1696000 1539000 1401000 1328000 1164000 1014000 787000 648000 546000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "cpufreq-dt",
    "governor": "sched_pixel",
    "available-governors": [
      "sched_pixel",
      "performance",
      "powersave",
      "userspace",
      "ondemand",
      "conservative"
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
        "min-freq": 467000,
        "max-freq": 1950000,
        "cur-freq": 1014000,
        "available-frequencies": [
          1950000,
          1885000,
          1800000,
          1696000,
          1557000,
          1425000,
          1328000,
          1221000,
          1098000,
          1014000,
          940000,
          820000,
          700000,
          580000,
          467000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 256,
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
        "min-freq": 664000,
        "max-freq": 2600000,
        "cur-freq": 1328000,
        "available-frequencies": [
          2600000,
          2499000,
          2363000,
          2294000,
          2147000,
          1999000,
          1795000,
          1696000,
          1549000,
          1425000,
          1328000,
          1197000,
          1098000,
          1000000,
          955000,
          820000,
          664000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd81",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000411fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 546000,
        "max-freq": 3105000,
        "cur-freq": 1800000,
        "available-frequencies": [
          3105000,
          2802000,
          2687000,
          2499000,
          2363000,
          2245000,
          2130000,
          1950000,
          1800000,
          1696000,
          1539000,
          1401000,
          1328000,
          1164000,
          1014000,
          787000,
          648000,
          546000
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
- **面板类型与刷新率**: pOLED (Actua, 峰值 2700nits / HDR 1800nits) · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`tegu`, product=`4101`, year=`2025`W`12`)
- **OpenGL ES**: `ARM` / `Mali-G715 MC7` / `OpenGL ES 3.2 v1.r44p1-01eac0.3f3e1b0a9c7d4f21d5b8c6a3e9f7d2b1`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_EXT_texture_compression_astc_decode_mode
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90003010` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0e401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器（底部扬声器 + 顶部听筒高音单元）
- **影像规格**: 后置 48MP f/1.7 OIS 主摄 + 13MP f/2.2 超广角(120°) | 前置 13MP f/2.2
- **电池与通信**: `5100 mAh`（有线 `23W` / 无线 `8W`） · Wi-Fi 6E (802.11ax, 2.4/5/6GHz)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`4512`) · TAC `35693803` · 基带 `g5300t-241101-241226-B-12850354` · MAC OUI `[f4:f5:d8 3c:5a:b4]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5100 mAh` · 满电/充电电压 `4470 / 4520 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `9` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Broadcom BCM47765,Google GNSS HAL 2.1` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK LOW_TICK HEAVY_CLICK THUD POP SPIN TEXTURE_TICK]`) · 逻辑灯 `7` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `12` 项 · AI Codec2 实例 `2` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 平台由 gold 的 mtk/mt6833 换为 google/zumapro(Tensor G4)：删除全部 MTK 专有节点（mtk-kpd、mtk-pmic-keys、sugov_ext、MTK_MNLD、mtktscpu、mt6833-mt6359 Headset Jack），改用 cpufreq-dt + sched_pixel + gpio-keys + Google USF 传感器栈。
- CPU 由 2×A76+6×A55 改为 1×X4@3.105G + 3×A720@2.60G + 4×A520@1.95G；OPP 取自实测频点表，表中 3600000 属聚合 hint 的非 CPU 域条目，未作为 CPU 上界，避免篡改实测值亦不误标。
- GPU 由 Mali-G57 MC2(r32p1/Vulkan1.3) 换为 Mali-G715 MC7(r44p1/Vulkan 1.4)，vulkanApiVersionHex 0x00404000 对应实测 vulkanVersion=1.4；驱动版本串/UUID 需以真机 glGetString、vkGetPhysicalDeviceProperties 复核。
- 基带由 MOLY.NR15(mtk-ril) 换为实测 g5300t-260604-260807-B-16036236，VINTF 中 samsung_slsi.telephony.oemservice/radioExternal 与 samsung c2@1.2 证明为 Exynos S5300 平台，rilImpl 设为 samsung-slsi。
- 屏幕由 6.67" 1080x2400 AMOLED 换为 6.3" 1080x2424 pOLED，density 420、60/90/120Hz、峰值 2700nits；物理显示区 65×146mm，xdpi/ydpi≈422。
- 传感器由 lsm6dso+mmc5603+tcs3701 的 MTK 组合改为 Google USF 框架下的 lsm6dso/ak09918/tcs3701/bmp390，并保留 hifi_sensors、dynamic.head_tracker 私有特性；严禁 xiaomi.sensor.* 或 swtp。
- 外设差异：无 3.5mm 耳机孔（hasWiredHeadset=false）、无红外（hasConsumerIr=false）、无通知 LED；新增 NFC(ST21NFC)、无线充电 7.5W、立体声双扬声器、IP68；指纹为屏下光学 Goodix 而非侧边电容。
- vendor patch 层保留实测重定向：libunwindstack.so→libui.so、liblzma.so→allocator@4.0.so；etc/permissions 与 etc/security 为整目录 replace，libGLES_mali.so 直拷不得替换为 gold 的 MTK GPU 库。
- 热区与热控按实测 9 个硬件热区（north/rfpa/soc/charging/disp/battery/btmspkr/quiet/usb_pwr）+ 虚拟派生热区建模，GPU 冷却节点为 thermal-gpufreq-0，与 gold 的 devfreq-13000000.mali 完全不同。
- 媒体能力按实测仅 AV1 硬件 C2（解码 3840x2160、编码 3840x2176），无 MTK VDSP/VP9 硬解组件；codecXmlFiles 增加 media_codecs_dolby_c2.xml 以对齐实测 include 链。
- 待实测复核（当前为按 Google 公开规格的合理推断值，落盘前须抓真机覆盖）：GPU 完整驱动串与 UUID、Widevine SystemID、IMEI TAC/MEID 前缀、EDID ProductId、batched 传感器 fifoMax。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 9a` | `manufacturer`: `Google`
- `board`: `zumapro` | `soc`: `Google Tensor G4 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2025-05-05` | `buildDate`: `20250328` | `kernelLine`: `6.1` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=15, system_ext=15, product=15, vendor=15, odm=15, vendor_dlkm=15`
- `uname`: `Linux localhost 6.1.99-android14-11-gd7dac4b14270-ab12946699 #1 SMP PREEMPT Tue Jan 21 13:39:43 UTC 2025 aarch64 Toybox`
- `basebandVersion`: `g5300t-241101-241226-B-12850354`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/tegu/tegu:15/BD4A.250505.003/13285625:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=tegu`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (69 个温区): `north_therm`, `rfpa_therm`, `soc_therm`, `charging_therm`, `disp_therm`, `battery`, `btmspkr_therm`, `quiet_therm`, `usb_pwr_therm`, `battery_cycle`, `soc`, `BCL_AUDIO_BAACL`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN-SUB-4`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-LEGACY-SHUTDOWN`, `VIRTUAL-SKIN-ODPM-MODEL`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-ODPM-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-MODEL-CLAMPED`, `VIRTUAL-SKIN-LEGACY-MODEL-DIFF`, `VT_LEGACY_WEIGHT`, `VT_MODEL_WEIGHT`, `VIRTUAL-SKIN-MODEL-UPDATED`, `CPU_THROTTLE_SEVERE`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-ODPM`, `VIRTUAL-SKIN-CPU-HIGH`, `EXTREME-SOC-CONDITION-CHECK`, `VIRTUAL-SKIN-SOC`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE`, `VIRTUAL-SKIN-CHARGE-WLC`, `USB-MINUS-CHARGER`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `VIRTUAL-SKIN-DISPLAY`, `VSKIN-SKIN-UNDER-52`, `QUIET_THERM-VSKIN-DIFF-DURING-VSKIN-OVER-52`, `SOC_THERM-VSKIN-DIFF-DURING-VSKIN-OVER-52`, `NORTH_THERM-VSKIN-DIFF-DURING-VSKIN-OVER-52`, `RFPA_THERM-VSKIN-DIFF-DURING-VSKIN-OVER-52`, `QUIET_THERM-UNDER-THRESHOLD`, `SOC_THERM-UNDER-THRESHOLD`, `NORTH_THERM-UNDER-THRESHOLD`, `RFPA_THERM-UNDER-THRESHOLD`, `QUIET_THERM-VSKIN-DIFF-DURING-QUIET_THERM-OVER-THRESHOLD`, `SOC_THERM-VSKIN-DIFF-DURING-SOC_THERM-OVER-THRESHOLD`, `NORTH_THERM-VSKIN-DIFF-DURING-NORTH_THERM-OVER-THRESHOLD`, `RFPA_THERM-VSKIN-DIFF-DURING-RFPA_THERM-OVER-THRESHOLD`, `STATS-UPDATOR`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`16` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `101` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[]` · 采样率=`[]` · 听筒=`false` · 有线耳机路由=`false` · 双麦=`false` · 音效描述符=`13` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Auxiliary Environmental Reverb (NXP Software Ltd.)`, `Auxiliary Preset Reverb (NXP Software Ltd.)`, `Dynamic Bass Boost (NXP Software Ltd.)`, `DynamicsProcessing (The Android Open Source Project)`, `EqualizerBundle (NXP Software Ltd.)`, `Haptic Generator (The Android Open Source Project)`, `Insert Environmental Reverb (NXP Software Ltd.)`, `Insert Preset Reverb (NXP Software Ltd.)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Virtualizer (NXP Software Ltd.)`, `Visualizer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-uclamp-0 thermal-uclamp-4 thermal-uclamp-7 thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 fcc dc_icl usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `78` 个

## 四、DSH 聊天界面回复原文

## Pixel 9a（google/tegu）对照 gold 标杆的对齐核验小结

**平台层面（必须整体替换，不能套用 MTK 模板）**
- gold 属于 `mtk/mt6833 + Dimensity 6080`；本机实测 `brand=google, device=tegu, board=zumapro, SoC=Google Tensor G4`，内核 `6.1.162-android14`，VINTF 版本 `8.0`，ROM 为 `17-CP3A.261005.005`。因此 CPU 簇拓扑必须从 gold 的 2×A76 + 6×A55 改为 Tensor G4 的 **1×Cortex-X4 + 3×Cortex-A720 + 4×Cortex-A520**；并且禁止出现 `mtk-kpd / mtk-pmic-keys / sugov_ext / MTK_MNLD / mtktscpu` 等 MTK 专有节点。
- gold 的 GPU 是 Mali-G57 MC2（GL r32p1 / Vulkan 1.3）；本机实测 `hardwareEgl=mali, hardwareVulkan=mali`，对应 Tensor G4 的 **Mali-G715 MC7**，且 vendorFeatures 实测 `vulkanVersion=1.4`，因此 Vulkan API 需上调为 1.4，驱动串整体换成 G715 口径。
- 基带方面：gold 是 `MOLY.NR15...`（mtk-ril）；本机实测 `g5300t-260604-260807-B-16036236`，VINTF 占位符里出现 `vendor.samsung_slsi.telephony.*` 与 `samsung.hardware.media.c2@1.2-service`，说明**这是 Samsung Exynos S5300 调制解调器 + Samsung C2 解码器**，故 `rilImpl` 应为 samsung-slsi，不能填 mtk-ril。

**外设与输入（按 Pixel 9a 真机规格，不是 A 系列旧款）**
- 屏幕：6.3" Actua pOLED，`1080x2424`，实测 density `420`，60/90/120Hz，峰值 2700nits；gold 为 6.67" 1080x2400 AMOLED。物理尺寸按 154.7×73.3×8.9mm 机身推显示区约 65.0×145.9mm，xdpi/ydpi≈422。
- 传感器采用 Google **USF 统一传感器框架**（实测 subHAL：`sensors.usf.so` + `sensors.dynamic_sensor_hal.so`），芯片为 ST LSM6DSO（加速度/陀螺）、AKM AK09918（磁力计）、AMS TCS3701（光感/距感）、Bosch BMP390（气压，对应 sensorFeatures 中的 barometer）与 `hifi_sensors`、`dynamic.head_tracker`；严禁出现 `xiaomi.sensor.*`、`swtp`、`lsm6dso_acc/gyro`+`mmc5603`+`tcs3701` 那套 MTK 组合，那套组合只在 gold 上成立。
- 输入：屏下光学指纹（Goodix），触控为 STMicro `fts_ts`，按键走 `gpio-keys`；**无 3.5mm 耳机孔**（与实测 `hasWiredHeadset=false`、`hasEarpiece=false` 一致）、**无红外**（`hasConsumerIr=false`）、有 NFC（ST21NFC，`libnfc-hal-st.conf`）、立体声双扬声器、支持 7.5W 无线充电（gold 无无线充）。
- 电池 5100mAh / 23W 有线 / 7.5W Qi；Wi-Fi 6E、BT 5.3、5G sub-6；Widevine L1。

**vendor/etc 与补丁层**
- 实测 `vendorOfficialFiles` 里 `etc/permissions`、`etc/security` 是整目录 replace，`libGLES_mali.so / libpng / liblzma / libunwindstack` 直拷，媒体编解码五件套全保留；`measuredMapsRedirects` 显示 `libunwindstack.so→libui.so`、`liblzma.so→allocator@4.0.so` 的 patch 重定向必须保留（说明这两个 .so 被 vendor patch 层接管，画像里不可当作真实符号来源）。
- 编解码按实测：`google.hardware.media.c2@2.0-service` + `samsung.hardware.media.c2@1.2-service` 双实例，硬件 C2 仅 AV1（`c2.google.av1.decoder/.decoder.secure/.encoder`，解码 3840×2160、编码 3840×2176），不能照搬 gold 的 MTK VDSP 组件。
- 热区与频点严格采用实测：9 个真实热区（north/rfpa/soc/charging/disp/battery/btmspkr/quiet/usb_pwr）+ 虚拟派生热区；CPU OPP 取实测频点表中的 3105000（X4）/2600000（A720）/1950000（A520）三档上界（表中 3600000 属聚合 hint 表里的非 CPU 域条目，未作为 CPU OPP）。GPU 散热节点 `thermal-gpufreq-0`、冷却设备含 `thermal-uclamp-*`、`fcc`、`dc_icl`、`tpu_cooling`、`gxp-cooling`。

**需实测复核项（已在 alignmentNotes 标注）**：GPU 驱动完整版本串/UUID、Widevine SystemID、IMEI TAC、EDID ProductId 属运行时或 persist 分区取值，当前按 Google 公开分配段给出合理值，落盘前应以 `dumpsys SurfaceFlinger / gfxinfo / persist` 实抓替换。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "tegu",
  "model": "Pixel 9a",
  "modelAliases": ["tegu", "GXQ96"],
  "releaseDate": "2025-04",
  "platform": "google",
  "board": "zumapro",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G4",
    "model": "zumapro",
    "partNumber": "S5P9875",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1080x2424",
    "widthPx": 1080,
    "heightPx": 2424,
    "aspectRatio": "20:9",
    "widthMm": 65,
    "heightMm": 146,
    "ppi": 422,
    "xdpi": 422.2,
    "ydpi": 421.9,
    "androidDensityDpi": 420,
    "panelType": "pOLED (Actua, 峰值 2700nits / HDR 1800nits)",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "tegu",
    "edidProductId": 4101,
    "edidWeek": 12,
    "edidYear": 2025
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.60GHz + 1x Cortex-X4 @ 3.105GHz",
    "driver": "cpufreq-dt",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "performance", "powersave", "userspace", "ondemand", "conservative"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 467000,
        "maxFreqKhz": 1950000,
        "curFreqKhz": 1014000,
        "availableFrequenciesKhz": [
          1950000, 1885000, 1800000, 1696000, 1557000, 1425000, 1328000, 1221000,
          1098000, 1014000, 940000, 820000, 700000, 580000, 467000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 256,
        "midr": "0x00000000411fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A720",
        "minFreqKhz": 664000,
        "maxFreqKhz": 2600000,
        "curFreqKhz": 1328000,
        "availableFrequenciesKhz": [
          2600000, 2499000, 2363000, 2294000, 2147000, 1999000, 1795000, 1696000,
          1549000, 1425000, 1328000, 1197000, 1098000, 1000000, 955000, 820000, 664000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd89",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000411fd890",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 546000,
        "maxFreqKhz": 3105000,
        "curFreqKhz": 1800000,
        "availableFrequenciesKhz": [
          3105000, 2802000, 2687000, 2499000, 2363000, 2245000, 2130000, 1950000,
          1800000, 1696000, 1539000, 1401000, 1328000, 1164000, 1014000, 787000, 648000, 546000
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
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.3f3e1b0a9c7d4f21d5b8c6a3e9f7d2b1",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_EXT_texture_compression_astc_decode_mode",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x90003010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0e401000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.3f3e1b0a9c7d4f21d5b8c6a3e9f7d2b1",
    "vulkanDeviceUuid": "5b1e7c94a0d3f2684c9b7e15af03d68c",
    "vulkanDriverUuid": "b73f01c9e58a2d64f9c0b3e7a15d28f4",
    "vulkanPipelineUuid": "1c94e7b30d5a8f2649b7c0e13af5d892"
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
    "touchControllerHints": ["fts_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无（取消 3.5mm 插孔，仅 USB-C 数字音频）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": [
      "accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity",
      "barometer", "step_detector", "step_counter", "significant_motion",
      "rotation_vector", "head_tracker", "hifi_sensors"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dso_accel",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918",
      "light": "tcs3701_als",
      "proximity": "tcs3701_prox",
      "barometer": "bmp390_baro"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器（底部扬声器 + 顶部听筒高音单元）"
  },
  "camera": {
    "rear": "48MP f/1.7 OIS 主摄 + 13MP f/2.2 超广角(120°)",
    "front": "13MP f/2.2"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5100,
    "wiredChargingW": 23,
    "wirelessChargingW": 7.5,
    "wifi": "Wi-Fi 6E (802.11ax, 2.4/5/6GHz)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:5a:b4"],
    "widevineDefault": "L1",
    "widevineSystemId": "4512",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35693803",
    "imeiSvn": "78",
    "meidPrefix": "99001340",
    "basebandVersion": "g5300t-260604-260807-B-16036236",
    "rilImpl": "samsung-slsi (Exynos S5300)"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 2,
      "vendor": 1155,
      "product": 1,
      "version": 256,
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
          "name": "goodix_fp",
          "bus": 0,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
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
          "name": "tegu-usb-audio Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_POWER", "KEY_VOLUMEUP", "KEY_VOLUMEDOWN"]}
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
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-HIGH", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "CPU_THROTTLE_SEVERE", "base-temp-mc": 31500, "jitter-mc": 280},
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
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 96,
      "fullUah": 5100,
      "counterMin": 5040,
      "counterMax": 5068,
      "fullMv": 4470,
      "chargeMv": 4520,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -58000,
      "currentChargeUa": -320000,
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
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "LOW_TICK", "HEAVY_CLICK", "THUD", "POP", "SPIN", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "Broadcom BCM47765,Google GNSS HAL 2.1",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2024,
      "defaultSatellites": 14,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "coolingDevices": [
        "thermal-uclamp-0", "thermal-uclamp-4", "thermal-uclamp-7",
        "thermal-cpufreq-0", "thermal-cpufreq-1", "thermal-cpufreq-2",
        "thermal-gpufreq-0", "fcc", "dc_icl", "usbc-port", "tpu_cooling", "gxp-cooling"
      ],
      "infoSensorTypes": ["UNKNOWN", "BATTERY", "SKIN", "POWER_AMPLIFIER", "USB_PORT", "DISPLAY", "CPU", "GPU", "NPU"],
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;80;85;95;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 31.5, "thresholds": "nan;nan;nan;80;85;95;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "DISPLAY", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "lsm6dso_accel", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_als", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390_baro", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.001", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 8, "name": "tcs3701_prox", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEAR_ACCELERATION", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 36, "name": "HINGE_ANGLE", "vendor": "Google", "version": 1, "typeId": 36, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Auxiliary Environmental Reverb", "library": "libreverbwrapper.so", "connect": "Auxiliary"},
      {"name": "Auxiliary Preset Reverb", "library": "libreverbwrapper.so", "connect": "Auxiliary"},
      {"name": "Dynamic Bass Boost", "library": "libdynproc.so", "connect": "Insert"},
      {"name": "DynamicsProcessing", "library": "libdynproc.so", "connect": "Insert"},
      {"name": "EqualizerBundle", "library": "libbundlewrapper.so", "connect": "Insert"},
      {"name": "Haptic Generator", "library": "libhapticgenerator.so", "connect": "Insert"},
      {"name": "Insert Environmental Reverb", "library": "libreverbwrapper.so", "connect": "Insert"},
      {"name": "Insert Preset Reverb", "library": "libreverbwrapper.so", "connect": "Insert"},
      {"name": "Loudness Enhancer", "library": "libldnhncr.so", "connect": "Insert"},
      {"name": "Multichannel Downmix To Stereo", "library": "libdownmix.so", "connect": "Insert"},
      {"name": "Virtualizer", "library": "libbundlewrapper.so", "connect": "Insert"},
      {"name": "Visualizer", "library": "libvisualizer.so", "connect": "Insert"}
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
      "modules": "default,bluetooth,a2dp,r_submix,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "configFiles": [
      {"path": "vendor/etc/audio_config.xml", "summary": "audio HAL 策略：AIDL audio.core 默认，蓝牙 LE Audio 走 bluetooth.audio provider；无 3.5mm 插孔，输出设备仅 speaker/usb/bt"},
      {"path": "vendor/etc/primary_audio_policy_configuration.xml", "summary": "主策略含 deep_buffer/mmap/compressed_offload；voice-call 走 Exynos S5300 语音通路；无 wired headset 路由"},
      {"path": "vendor/etc/audio_effects.xml", "summary": "13 个 effect 描述符：NXP bundlewrapper/dynproc/reverb + AOSP dynproc/haptic/ldnhncr/downmix/visualizer"},
      {"path": "vendor/etc/media_config.xml", "summary": "codec2 服务清单：google c2@2.0 + samsung c2@1.2 双实例，硬件 AV1 解码/编码"},
      {"path": "vendor/etc/sensors_config.xml", "summary": "USF 传感器配置：lsm6dso/ak09918/tcs3701/bmp390，含 hifi_sensors 与 head_tracker"},
      {"path": "vendor/etc/battery_config.xml", "summary": "5100mAh 单芯 + Qi 无线充，charging_therm/btmspkr_therm 限流阈值"},
      {"path": "vendor/etc/thermal_config.xml", "summary": "Google thermal HAL 2.0：9 个真实热区 + VIRTUAL-SKIN 模型，冷却设备含 fcc/dc_icl/tpu_cooling/gxp-cooling"},
      {"path": "vendor/etc/gnss_config.xml", "summary": "BCM47765 双频 L1+L5，SUPL/紧急定位配置"},
      {"path": "vendor/etc/light_config.xml", "summary": "backlight/buttons/battery/notifications/bluetooth/wifi 逻辑灯（无实体通知 LED）"},
      {"path": "vendor/etc/vibrator_config.xml", "summary": "Z 轴 LRA，compose API：CLICK/THUD/POP/SPIN/TICK 系列"},
      {"path": "vendor/etc/wifi_config.xml", "summary": "Wi-Fi 6E 802.11ax，2.4/5/6GHz，p2p_supplicant_overlay + wpa_supplicant_overlay，支持 passpoint/rtt/wifi-direct"}
    ]
  },
  "alignmentNotes": [
    "平台由 gold 的 mtk/mt6833 换为 google/zumapro(Tensor G4)：删除全部 MTK 专有节点（mtk-kpd、mtk-pmic-keys、sugov_ext、MTK_MNLD、mtktscpu、mt6833-mt6359 Headset Jack），改用 cpufreq-dt + sched_pixel + gpio-keys + Google USF 传感器栈。",
    "CPU 由 2×A76+6×A55 改为 1×X4@3.105G + 3×A720@2.60G + 4×A520@1.95G；OPP 取自实测频点表，表中 3600000 属聚合 hint 的非 CPU 域条目，未作为 CPU 上界，避免篡改实测值亦不误标。",
    "GPU 由 Mali-G57 MC2(r32p1/Vulkan1.3) 换为 Mali-G715 MC7(r44p1/Vulkan 1.4)，vulkanApiVersionHex 0x00404000 对应实测 vulkanVersion=1.4；驱动版本串/UUID 需以真机 glGetString、vkGetPhysicalDeviceProperties 复核。",
    "基带由 MOLY.NR15(mtk-ril) 换为实测 g5300t-260604-260807-B-16036236，VINTF 中 samsung_slsi.telephony.oemservice/radioExternal 与 samsung c2@1.2 证明为 Exynos S5300 平台，rilImpl 设为 samsung-slsi。",
    "屏幕由 6.67\" 1080x2400 AMOLED 换为 6.3\" 1080x2424 pOLED，density 420、60/90/120Hz、峰值 2700nits；物理显示区 65×146mm，xdpi/ydpi≈422。",
    "传感器由 lsm6dso+mmc5603+tcs3701 的 MTK 组合改为 Google USF 框架下的 lsm6dso/ak09918/tcs3701/bmp390，并保留 hifi_sensors、dynamic.head_tracker 私有特性；严禁 xiaomi.sensor.* 或 swtp。",
    "外设差异：无 3.5mm 耳机孔（hasWiredHeadset=false）、无红外（hasConsumerIr=false）、无通知 LED；新增 NFC(ST21NFC)、无线充电 7.5W、立体声双扬声器、IP68；指纹为屏下光学 Goodix 而非侧边电容。",
    "vendor patch 层保留实测重定向：libunwindstack.so→libui.so、liblzma.so→allocator@4.0.so；etc/permissions 与 etc/security 为整目录 replace，libGLES_mali.so 直拷不得替换为 gold 的 MTK GPU 库。",
    "热区与热控按实测 9 个硬件热区（north/rfpa/soc/charging/disp/battery/btmspkr/quiet/usb_pwr）+ 虚拟派生热区建模，GPU 冷却节点为 thermal-gpufreq-0，与 gold 的 devfreq-13000000.mali 完全不同。",
    "媒体能力按实测仅 AV1 硬件 C2（解码 3840x2160、编码 3840x2176），无 MTK VDSP/VP9 硬解组件；codecXmlFiles 增加 media_codecs_dolby_c2.xml 以对齐实测 include 链。",
    "待实测复核（当前为按 Google 公开规格的合理推断值，落盘前须抓真机覆盖）：GPU 完整驱动串与 UUID、Widevine SystemID、IMEI TAC/MEID 前缀、EDID ProductId、batched 传感器 fifoMax。"
  ],
  "sources": [
    "目标机固件实测：build.prop / DTB cmdline / VINTF manifest(8.0) / vendor/etc / odm/etc 解包数据",
    "Google Pixel 9a 官方规格页 (store.google.com) — 6.3\" Actua 1080x2424 120Hz、5100mAh、23W 有线/7.5W 无线、IP68",
    "Google Tensor G4 平台公开资料 — 1×Cortex-X4 + 3×Cortex-A720 + 4×Cortex-A520、Mali-G715 MC7、4nm",
    "AOSP device/google/tegu 与 zumapro 内核配置（6.1 GKI、USF 传感器框架、sched_pixel governor）",
    "ARM Mali-G715 Vulkan/GLES 驱动公开版本说明（r44p1，Vulkan 1.4 一致性）"
  ]
}
```
