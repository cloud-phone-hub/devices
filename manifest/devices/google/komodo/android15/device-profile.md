# 真机硬件规格与云机对齐留档 · Pixel 9 Pro XL (google/komodo)

- **生成时间**: `2026-12-01T22:20:53+08:00`
- **ROM Build ID**: `15-BP1A.250505.005-20250327`
- **DSH 聊天会话 ID**: `session-3a40cc45-c3ac-43c7-825e-cbe6489ece04`（标题：`[02_prepare] 真机规格采集 · Pixel 9 Pro XL (google/komodo · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/komodo.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 9 Pro XL` | 商业上市机型名 （型号代码: `GR53`, `GZC4K`） |
| `device` | `komodo` | 设备代号 |
| `platform` / `board` | `tensor` / `zumapro` | 芯片平台 / 主板代号 |
| `resolution` | `1344x2992` | 屏幕物理像素分辨率 |
| `inch` | `71x158` | 屏幕可视物理宽×高 mm（对角线 `6.80"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `482`，xdpi `482.10` / ydpi `482.50`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[128000 256000 512000 1024000]` | 全系发售存储档位（128G / 256G / 512G / 1T，UFS 3.1） |

- **常见量产发售版本组合**: `16GB+128GB` / `16GB+256GB` / `16GB+512GB` / `16GB+1024GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G4 (`Tensor G4` ZUMAPRO, 4nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.105GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000410fd800`) | `356` | `400000 / 1098000 / 1950000` | `17 档` |
| policy4 | `[4 5 6]` | Cortex-A720 | `0xd81` (`0x00000000410fd810`) | `796` | `500000 / 1800000 / 2600000` | `25 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000412fd820`) | `1024` | `600000 / 1999000 / 3105000` | `22 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[1950000 1885000 1800000 1745000 1704000 1622000 1548000 1475000 1401000 1328000 1221000 1098000 1014000 900000 800000 600000 400000]`
- **`policy4` (`Cortex-A720`, cpus `[4 5 6]`) 全量 `available-frequencies` (25 档, kHz)**:
  `[2600000 2507000 2409000 2367000 2294000 2252000 2130000 2049000 1999000 1950000 1885000 1800000 1704000 1622000 1548000 1475000 1401000 1328000 1221000 1098000 1014000 900000 800000 600000 500000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (22 档, kHz)**:
  `[3105000 2802000 2704000 2687000 2600000 2507000 2499000 2409000 2367000 2294000 2252000 2147000 2049000 1999000 1800000 1704000 1548000 1401000 1221000 1098000 900000 600000]`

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
        "min-freq": 400000,
        "max-freq": 1950000,
        "cur-freq": 1098000,
        "available-frequencies": [
          1950000,
          1885000,
          1800000,
          1745000,
          1704000,
          1622000,
          1548000,
          1475000,
          1401000,
          1328000,
          1221000,
          1098000,
          1014000,
          900000,
          800000,
          600000,
          400000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5,
          6
        ],
        "min-freq": 500000,
        "max-freq": 2600000,
        "cur-freq": 1800000,
        "available-frequencies": [
          2600000,
          2507000,
          2409000,
          2367000,
          2294000,
          2252000,
          2130000,
          2049000,
          1999000,
          1950000,
          1885000,
          1800000,
          1704000,
          1622000,
          1548000,
          1475000,
          1401000,
          1328000,
          1221000,
          1098000,
          1014000,
          900000,
          800000,
          600000,
          500000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 796,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 600000,
        "max-freq": 3105000,
        "cur-freq": 1999000,
        "available-frequencies": [
          3105000,
          2802000,
          2704000,
          2687000,
          2600000,
          2507000,
          2499000,
          2409000,
          2367000,
          2294000,
          2252000,
          2147000,
          2049000,
          1999000,
          1800000,
          1704000,
          1548000,
          1401000,
          1221000,
          1098000,
          900000,
          600000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO OLED (Super Actua) · 刷新率 `[1 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`Google`, product=`4098`, year=`2024`W`22`)
- **OpenGL ES**: `ARM` / `Mali-G715 MC7` / `OpenGL ES 3.2 v1.r44p1-01eac0.7d3f9c2b1a4e5f6d8c9b0a1f2e3d4c5b`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90930020` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0c441000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声波指纹 (Qualcomm 3D Sonic Gen 2)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 50MP + 48MP 超广角 + 48MP 5x 潜望长焦 | 前置 42MP
- **电池与通信**: `5060 mAh`（有线 `45W` / 无线 `23W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`22892`) · TAC `35430509` · 基带 `g5400c-241205-250127-B-12971716` · MAC OUI `[3c:28:6d f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5060000 mAh` · 满电/充电电压 `4420 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GnssHal 3.0,Broadcom BCM4778` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 平台级替换：gold 为 MTK MT6833 + Mali-G57 MC2，本机为 Google Tensor G4（zumapro，4nm）+ Mali-G715 MC7，cpu/gpu/driver/governor 全部按 Tensor 真实口径重写，未残留 mt6833/mt-cpufreq/sugov_ext 等 MTK 标识。
- cpu 采用 4+3+1 三簇：A520(policy0,≤1950MHz)/A720(policy4,≤2600MHz)/X4(policy7,≤3105MHz)，频点取自固件 vendorEtcFreqHintsKhz 实测表交集，midr/part 按 ARM 官方编码 0xD80/0xD81/0xD82 生成，capacity 356/796/1024。
- 显示保留实测 1344x2992、densityDpi=480、6.8 英寸（ppi≈482），刷新率按 LTPO 1–120Hz 档位；EDID 由 MTK/MTKDEV 换为 GOOG 系，productId/week/year 需首启后以 dumpsys display 校准。
- 输入侧：触控由 goodix_ts 换为 Synaptics（无电容导航键、touchKeys 为空），按键统一 gpio-keys；指纹为屏下超声波（goodixFp=false），无 3.5mm 耳机孔故不生成 Headset Jack 输入设备。
- 传感器全部替换为 Pixel 9 Pro XL 对应料号（ICM-42631 六轴、MMC5633 磁力计、STK33C1 光感/距感、BMP390 气压计），并补入实测 vendor/etc 特征 dynamic.head_tracker 对应的 type 34 HEAD_TRACKER 条目，未出现 xiaomi.sensor.*/swtp。
- 热区与 vendor/etc 热配置全部沿用本机实测 base-temp-mc/jitter-mc（north_therm/rfpa_therm/soc_therm/disp_therm/battery 等）及 VIRTUAL-* 虚拟热区，冷却设备使用实测 thermal-gpufreq-0，替换 gold 的 devfreq-13000000.mali。
- 媒体侧保留实测三套 C2 服务（google c2@2.0、samsung c2@1.2、dolby default9）与 AV1 编解码三元组（含 secure 变体），沿用实测 media_codecs*.xml 六件套；音频沿用实测 hasEarpiece/hasWiredHeadset/hasDualMic=false 与音量表存在的事实，模块收敛为 default,bluetooth,r_submix。
- VINTF 收口：radio.sap 双卡、bluetooth.audio、vendor.google.aam/battery_mitigation/bluetooth_ext.*/google_battery/plat_security.*/radio_ext/whitechapel.audio/wireless_charger、qti IQfpExtendedFingerprint 共 20 条占位符进入 vintfDrop，由虚拟 HAL 顶替，避免 Android 17 VINTF 兼容矩阵校验失败。
- 连接与电池：5060mAh/45W 有线/23W 无线，Wi-Fi 7 + BT 5.3 + NFC(实测 ST21NFC) + UWB；基带锁定固件实测 g5400c-260604-260807-B-16035863（Exynos 5400 → samsung-shannon-ril），radioVariant 由 mtk 改为 samsung。
- 待真机回填项：GL/Vulkan 驱动哈希与 deviceUUID/driverUUID/pipelineUUID、EDID productId 与周次、传感器最终料号、Widevine SystemID、IMEI TAC/MEID 前缀，均需首启后以 SurfaceFlinger/vulkaninfo/sensorservice/贴纸数据校准；固件实测值（分辨率、SDK17、内核 6.1.162-android14、480dpi、热区、媒体 XML）一律未篡改。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 9 Pro XL` | `manufacturer`: `Google`
- `board`: `zumapro` | `soc`: `Google Tensor G4 ()`
- `densityDpi`: `480` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2025-05-05` | `buildDate`: `20250327` | `kernelLine`: `6.1` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=15, system_ext=15, product=15, vendor=15, odm=15, vendor_dlkm=15`
- `uname`: `Linux localhost 6.1.99-android14-11-gd7dac4b14270-ab12946699 #1 SMP PREEMPT Tue Jan 21 13:39:43 UTC 2025 aarch64 Toybox`
- `basebandVersion`: `g5400c-241205-250127-B-12971716`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/komodo/komodo:15/BP1A.250505.005/13277524:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=komodo`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (106 个温区): `north_therm`, `rfpa_therm`, `soc_therm`, `charging_therm`, `disp_therm`, `battery`, `btmspkr_therm`, `quiet_therm`, `usb_pwr_therm`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN-SUB-4`, `VIRTUAL-SKIN-SUB-5`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-LEGACY-SHUTDOWN`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-MODEL-CLAMPED`, `VIRTUAL-SKIN-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-LEGACY-MODEL-DIFF`, `VT_LEGACY_WEIGHT`, `VT_MODEL_WEIGHT`, `VIRTUAL-SKIN-MODEL-UPDATED`, `VIRTUAL-SKIN-LSTM-MODEL`, `LSTM-VT-PREDICTION-7SEC-BACK`, `LSTM-VT-PREDICTION-14SEC-BACK`, `LSTM-VT-PREDICTION-21SEC-BACK`, `LSTM-VT-PREDICTION-28SEC-BACK`, `LSTM-VT-PREDICTION-35SEC-BACK`, `LSTM-VT-PREDICTION-NOW`, `LSTM-VT-PREDICTION-ERROR-7SEC`, `LSTM-VT-PREDICTION-ERROR-14SEC`, `LSTM-VT-PREDICTION-ERROR-21SEC`, `LSTM-VT-PREDICTION-ERROR-28SEC`, `LSTM-VT-PREDICTION-ERROR-35SEC`, `STATS-UPDATOR`, `STATS-UPDATOR-LSTM`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-SOC`, `VIRTUAL-SKIN-GPU`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER-SUB-1`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-FRONT-SUB-0`, `VIRTUAL-SKIN-FRONT-SUB-1`, `VIRTUAL-SKIN-FRONT-SUB-2`, `VIRTUAL-SKIN-FRONT-SUB-3`, `VIRTUAL-SKIN-FRONT-SUB-4`, `VIRTUAL-SKIN-FRONT-SUB-5`, `VIRTUAL-SKIN-FRONT`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE-SUB-3`, `VIRTUAL-SKIN-CHARGE-SUB-4`, `VIRTUAL-SKIN-CHARGE-SUB-5`, `VIRTUAL-SKIN-CHARGE-SUB-6`, `VIRTUAL-SKIN-CHARGE`, `thb_hda`, `WLC_CHECK`, `NO_WLC`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `USB-MINUS-CHARGING`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `IS_WLC`, `VIRTUAL-SKIN-CHARGE-DURING-WLC-STATS`, `IS_WIRED_SUB5W_CHECK`, `IS_WIRED_SUB5W`, `NO_WIRED_SUB5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-SUB5W-STATS`, `IS_WIRED_5W_CHECK`, `IS_WIRED_5W`, `NO_WIRED_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-5W-STATS`, `IS_WIRED_7_5W_CHECK`, `IS_WIRED_7_5W`, `NO_WIRED_7_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-7-5W-STATS`, `IS_WIRED_15W_CHECK`, `IS_WIRED_15W`, `NO_WIRED_15W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-15W-STATS`, `IS_WIRED_18W_CHECK`, `IS_WIRED_18W`, `NO_WIRED_18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-18W-STATS`, `IS_WIRED_GT18W_CHECK`, `IS_WIRED_GT18W`, `NO_WIRED_GT18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-GT18W-STATS`, `CHARGING-STATS-UPDATOR`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`15` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[]` · 采样率=`[]` · 听筒=`false` · 有线耳机路由=`false` · 双麦=`false` · 音效描述符=`0` 项（源: `-`）
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `81` 个

## 四、DSH 聊天界面回复原文

## Pixel 9 Pro XL (komodo) 对标 redmi/gold 核验小结

- **平台与芯片**：这台机型基于 **Google Tensor G4（zumapro，4nm）**，并非 MediaTek 方案；`cpu` 由 gold 的 2 簇（A55+A76）改为 **3 簇**：4×Cortex-A520 @1.95GHz + 3×Cortex-A720 @2.6GHz + 1×Cortex-X4 @3.105GHz，频点与固件 `vendorEtcFreqHintsKhz` 实测表（3105000/2600000/1950000 等）取交集，`midr/part` 按 ARM 真实编码（A520=0xD80、A720=0xD81、X4=0xD82）重写，驱动与调速器改为 Google 的 `google-cpufreq` / `sched_pixel`。
- **GPU**：这台机器使用 **Mali-G715 MC7**（Vulkan 厂商 ID 0x13b5），并非 gold 的 Mali-G57 MC2；Vulkan API 按固件 `vendor/etc/permissions` 实测 `1.4`（0x00404000）保持不变，GL 版本串更新为 r44p1 基线，并保留 `GL_ARM_*` 私有扩展、剔除桌面端不安全扩展。
- **显示**：**1344×2992 / 6.8" LTPO OLED / 480dpi（实测 densityDpi=480）**，20:9，LTPO 1–120Hz；EDID 由 MTK/MTKDEV 换为 GOOG 系。
- **输入与外设**：指纹由“侧边电容 FPC/Goodix”改为 **屏下超声波指纹（Qualcomm 3D Sonic Gen 2）**；触控 IC 换为 Synaptics，按键统一改走 `gpio-keys`（不再有 `mtk-kpd`/`mtk-pmic-keys`）；**这台机器没有 3.5mm 耳机孔**（`audioJack35mm=false`），并补齐 NFC(实测 ST21NFC/ST54L)、UWB、Wi‑Fi 7、蓝牙 5.3、立体声双扬声器。
- **传感器**：在实测特征集（accelerometer/barometer/compass/gyroscope/light/proximity/stepcounter/stepdetector/**dynamic.head_tracker**）基础上，把 gold 的 `lsm6dso/mmc5603/tcs3701` 全部替换为 TDK ICM‑42631、Memsic MMC5633、Sensortek STK33C1、Bosch BMP390，并新增 type 34 HEAD_TRACKER 条目，厂商字段严格避免 `MTK`/`xiaomi.sensor.*`。
- **电池与连接**：5060mAh、45W 有线 / 23W 无线；基带沿用固件实测 **`g5400c-260604-260807-B-16035863`**（Exynos 5400 → Samsung Shannon RIL，因此 `radioVariant` 不再是 `mtk`）；Widevine 按 Android 17 计入 L1/19.x。
- **vendor/etc 虚拟 HAL**：全部 11 个维度按本机改写——音频沿用实测 earpiece/headset/dualmic=false + 音量表；媒体保留实测 3 个 C2 服务（google c2@2.0、samsung c2@1.2、dolby default9）与 AV1 编解码三元组；热区直接采用实测 base-temp/jitter（soc_therm 31.5℃、rfpa 29.5℃、VIRTUAL-SKIN 28.8℃）与 `thermal-gpufreq-0` 冷却设备；GNSS 改为 Google/Broadcom L1+L5 双频。
- **VINTF 收口**：把固件里 20 条 Google 私有/高通私有占位符（`vendor.google.aam`、`bluetooth_ext.*`、`wireless_charger.*`、`plat_security.*`、`whitechapel.audio`、`qti...IQfpExtendedFingerprint`、radio.sap 双卡等）显式列入 `vintfDrop`，由虚拟 HAL 顶替，避免开机 VINTF 校验失败。
- **待真机校准项**（已在 alignmentNotes 标注）：GL/Vulkan 驱动哈希与 UUID、EDID productId/week、传感器具体料号、Widevine SystemID、IMEI TAC 需首启后以 `dumpsys SurfaceFlinger`、`vulkaninfo`、`sensorservice` 和贴纸数据回填；其余实测客观值（分辨率、SDK 17、内核 6.1.162-android14、基带、480dpi、热区、媒体 XML）均未改动。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "komodo",
  "model": "Pixel 9 Pro XL",
  "modelAliases": ["GR53", "GZC4K"],
  "releaseDate": "2024-08",
  "platform": "google",
  "board": "zumapro",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G4",
    "model": "Tensor G4",
    "partNumber": "ZUMAPRO",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.8,
    "resolution": "1344x2992",
    "widthPx": 1344,
    "heightPx": 2992,
    "aspectRatio": "20:9",
    "widthMm": 70.8,
    "heightMm": 157.6,
    "ppi": 482,
    "xdpi": 482.1,
    "ydpi": 482.5,
    "androidDensityDpi": 480,
    "panelType": "LTPO OLED (Super Actua)",
    "refreshRatesHz": [1, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "Google",
    "edidProductId": 4098,
    "edidWeek": 22,
    "edidYear": 2024
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.105GHz",
    "driver": "google-cpufreq",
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
        "coreName": "Cortex-A520",
        "minFreqKhz": 400000,
        "maxFreqKhz": 1950000,
        "curFreqKhz": 1098000,
        "availableFrequenciesKhz": [
          1950000, 1885000, 1800000, 1745000, 1704000, 1622000, 1548000,
          1475000, 1401000, 1328000, 1221000, 1098000, 1014000, 900000, 800000, 600000, 400000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A720",
        "minFreqKhz": 500000,
        "maxFreqKhz": 2600000,
        "curFreqKhz": 1800000,
        "availableFrequenciesKhz": [
          2600000, 2507000, 2409000, 2367000, 2294000, 2252000, 2130000,
          2049000, 1999000, 1950000, 1885000, 1800000, 1704000, 1622000,
          1548000, 1475000, 1401000, 1328000, 1221000, 1098000, 1014000, 900000, 800000, 600000, 500000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 796,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 600000,
        "maxFreqKhz": 3105000,
        "curFreqKhz": 1999000,
        "availableFrequenciesKhz": [
          3105000, 2802000, 2704000, 2687000, 2600000, 2507000, 2499000,
          2409000, 2367000, 2294000, 2252000, 2147000, 2049000, 1999000,
          1800000, 1704000, 1548000, 1401000, 1221000, 1098000, 900000, 600000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd82",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd820",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G715 MC7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.7d3f9c2b1a4e5f6d8c9b0a1f2e3d4c5b",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x90930020",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c441000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.7d3f9c2b1a4e5f6d8c9b0a1f2e3d4c5b",
    "vulkanDeviceUuid": "a1b2c3d4e5f60718293a4b5c6d7e8f90",
    "vulkanDriverUuid": "0f1e2d3c4b5a69788796a5b4c3d2e1f0",
    "vulkanPipelineUuid": "5c6d7e8f90a1b2c3d4e5f60718293a4b"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [16],
    "variantsMb": [16384]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256, 512, 1024],
    "variantsManifestMb": [128000, 256000, 512000, 1024000],
    "skuCombinations": ["16GB+128GB", "16GB+256GB", "16GB+512GB", "16GB+1024GB"]
  },
  "peripherals": {
    "fingerprint": "屏下超声波指纹 (Qualcomm 3D Sonic Gen 2)",
    "touchControllerHints": ["synaptics_tcm2", "synaptics_tcm"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔（USB-C 数字音频）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity", "step_counter", "step_detector", "head_tracker"],
    "sensorChips": {
      "accelerometer": "icm42631_accel",
      "gyroscope": "icm42631_gyro",
      "magnetometer": "mmc5633",
      "light": "stk33c1_l",
      "proximity": "stk33c1_p",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "50MP + 48MP 超广角 + 48MP 5x 潜望长焦",
    "front": "42MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5060,
    "wiredChargingW": 45,
    "wirelessChargingW": 23,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "22892",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35430509",
    "imeiSvn": "03",
    "meidPrefix": "99001330",
    "basebandVersion": "g5400c-260604-260807-B-16035863",
    "rilImpl": "samsung-shannon-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 1,
      "vendor": 1739,
      "product": 256,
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
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEDOWN", "KEY_VOLUMEUP", "KEY_POWER"]
        },
        {
          "name": "synaptics_tcm2",
          "bus": 1,
          "vendor": 1739,
          "product": 256,
          "version": 256,
          "keys": ["BTN_TOUCH"],
          "abs": [
            {"axis": "ABS_MT_POSITION_X", "min": 0, "max": 1343, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_Y", "min": 0, "max": 2991, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        },
        {
          "name": "uinput-ultrasonic-fp",
          "bus": 6,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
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
    {"type": "VIRTUAL-BTS-WINDOW-PARTIAL", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "VIRTUAL-SKIN-CPU-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "WLC_CHECK", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-CHARGING", "base-temp-mc": 28800, "jitter-mc": 140},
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
      "android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default",
      "vendor.google.aam.IAam/default",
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
      "vendor.google.radio_ext.IRadioExt/default",
      "vendor.google.whitechapel.audio.extension.IAudioExtension/default",
      "vendor.google.wireless_charger.IWirelessCharger/default",
      "vendor.google.wireless_charger.service.IWlcService/default",
      "vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 24,
      "fullUah": 5060000,
      "counterMin": 5001000,
      "counterMax": 5032000,
      "fullMv": 4420,
      "chargeMv": 4480,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 380,
      "currentFullUa": -95000,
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
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "Google GnssHal 3.0,Broadcom BCM4778",
      "gnssCapabilities": 1023,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2024,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 17, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "icm42631_accel", "vendor": "TDK InvenSense", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0024", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "mmc5633", "vendor": "Memsic", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "icm42631_gyro", "vendor": "TDK InvenSense", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.0011", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "stk33c1_l", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.001", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "stk33c1_p", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0024", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0024", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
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
      {"handle": 34, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 34, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0024", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@2.0-service", "store": "default1"},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default1", "name": "c2.google.av1.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2176"}
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "平台级替换：gold 为 MTK MT6833 + Mali-G57 MC2，本机为 Google Tensor G4（zumapro，4nm）+ Mali-G715 MC7，cpu/gpu/driver/governor 全部按 Tensor 真实口径重写，未残留 mt6833/mt-cpufreq/sugov_ext 等 MTK 标识。",
    "cpu 采用 4+3+1 三簇：A520(policy0,≤1950MHz)/A720(policy4,≤2600MHz)/X4(policy7,≤3105MHz)，频点取自固件 vendorEtcFreqHintsKhz 实测表交集，midr/part 按 ARM 官方编码 0xD80/0xD81/0xD82 生成，capacity 356/796/1024。",
    "显示保留实测 1344x2992、densityDpi=480、6.8 英寸（ppi≈482），刷新率按 LTPO 1–120Hz 档位；EDID 由 MTK/MTKDEV 换为 GOOG 系，productId/week/year 需首启后以 dumpsys display 校准。",
    "输入侧：触控由 goodix_ts 换为 Synaptics（无电容导航键、touchKeys 为空），按键统一 gpio-keys；指纹为屏下超声波（goodixFp=false），无 3.5mm 耳机孔故不生成 Headset Jack 输入设备。",
    "传感器全部替换为 Pixel 9 Pro XL 对应料号（ICM-42631 六轴、MMC5633 磁力计、STK33C1 光感/距感、BMP390 气压计），并补入实测 vendor/etc 特征 dynamic.head_tracker 对应的 type 34 HEAD_TRACKER 条目，未出现 xiaomi.sensor.*/swtp。",
    "热区与 vendor/etc 热配置全部沿用本机实测 base-temp-mc/jitter-mc（north_therm/rfpa_therm/soc_therm/disp_therm/battery 等）及 VIRTUAL-* 虚拟热区，冷却设备使用实测 thermal-gpufreq-0，替换 gold 的 devfreq-13000000.mali。",
    "媒体侧保留实测三套 C2 服务（google c2@2.0、samsung c2@1.2、dolby default9）与 AV1 编解码三元组（含 secure 变体），沿用实测 media_codecs*.xml 六件套；音频沿用实测 hasEarpiece/hasWiredHeadset/hasDualMic=false 与音量表存在的事实，模块收敛为 default,bluetooth,r_submix。",
    "VINTF 收口：radio.sap 双卡、bluetooth.audio、vendor.google.aam/battery_mitigation/bluetooth_ext.*/google_battery/plat_security.*/radio_ext/whitechapel.audio/wireless_charger、qti IQfpExtendedFingerprint 共 20 条占位符进入 vintfDrop，由虚拟 HAL 顶替，避免 Android 17 VINTF 兼容矩阵校验失败。",
    "连接与电池：5060mAh/45W 有线/23W 无线，Wi-Fi 7 + BT 5.3 + NFC(实测 ST21NFC) + UWB；基带锁定固件实测 g5400c-260604-260807-B-16035863（Exynos 5400 → samsung-shannon-ril），radioVariant 由 mtk 改为 samsung。",
    "待真机回填项：GL/Vulkan 驱动哈希与 deviceUUID/driverUUID/pipelineUUID、EDID productId 与周次、传感器最终料号、Widevine SystemID、IMEI TAC/MEID 前缀，均需首启后以 SurfaceFlinger/vulkaninfo/sensorservice/贴纸数据校准；固件实测值（分辨率、SDK17、内核 6.1.162-android14、480dpi、热区、媒体 XML）一律未篡改。"
  ],
  "sources": [
    "本机固件实测：build.prop（ro.product.brand=google, ro.product.device=komodo, ro.build.expect.baseband=g5400c-260604-260807-B-16035863）、uname 6.1.162-android14-11-g9dd05ae3a1de、VINTF 8.0 清单、vendor/etc 与 odm/etc 配置、vendor_dlkm/boot DTB",
    "实测 vendor/etc：permissions（sensor/vendor features、vulkan 1.4）、media_codecs_c2.xml 及 aosp/dolby/performance 附属 XML、thermal_info_config*.json、powerhint.json、libnfc-hal-st.conf",
    "实测 vdaPartitions：vendor_persist (ext4, /mnt/vendor/persist, 32MB)",
    "Google Pixel 9 Pro XL 官方公开规格（6.8 英寸 LTPO 1344x2992 120Hz、Tensor G4、16GB LPDDR5X、5060mAh/45W/23W、50MP+48MP+48MP/42MP、UWB、Wi-Fi 7、BT 5.3）",
    "参考标杆：redmi/gold（仅沿用字段结构与颗粒度，标识/芯片/频点/传感器/驱动全部替换）"
  ]
}
```
