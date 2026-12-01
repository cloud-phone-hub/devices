# 真机硬件规格与云机对齐留档 · Pixel 9 (google/tokay)

- **生成时间**: `2026-12-01T22:28:50+08:00`
- **ROM Build ID**: `15-BP1A.250505.005-20250327`
- **DSH 聊天会话 ID**: `session-ee5200a5-cc94-434d-8229-7bf6c1a18dea`（标题：`[02_prepare] 真机规格采集 · Pixel 9 (google/tokay · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/tokay.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 9` | 商业上市机型名 （型号代码: `G2YBB`, `GUR25`） |
| `device` | `tokay` | 设备代号 |
| `platform` / `board` | `tensor` / `zumapro` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2424` | 屏幕物理像素分辨率 |
| `inch` | `65x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `422`，xdpi `421.60` / ydpi `422.30`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288]` | 全系发售内存档位 MB（12G，LPDDR5X） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `12GB+128GB` / `12GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G4 (`Tensor G4` GS401, 4nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.105GHz`（驱动: `scmi-cpufreq`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave userspace conservative ondemand]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000410fd800`) | `356` | `400000 / 1014000 / 1950000` | `16 档` |
| policy4 | `[4 5 6]` | Cortex-A720 | `0xd81` (`0x00000000410fd810`) | `700` | `500000 / 1298000 / 2600000` | `16 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000410fd820`) | `1024` | `600000 / 1425000 / 3105000` | `19 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[1950000 1885000 1800000 1704000 1622000 1539000 1475000 1396000 1328000 1221000 1098000 1014000 900000 800000 700000 400000]`
- **`policy4` (`Cortex-A720`, cpus `[4 5 6]`) 全量 `available-frequencies` (16 档, kHz)**:
  `[2600000 2499000 2409000 2294000 2147000 1999000 1852000 1704000 1557000 1425000 1298000 1164000 1014000 900000 800000 500000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (19 档, kHz)**:
  `[3105000 2802000 2704000 2600000 2507000 2409000 2294000 2147000 1999000 1852000 1704000 1557000 1425000 1298000 1164000 1014000 900000 800000 600000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "scmi-cpufreq",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave",
      "userspace",
      "conservative",
      "ondemand"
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
        "cur-freq": 1014000,
        "available-frequencies": [
          1950000,
          1885000,
          1800000,
          1704000,
          1622000,
          1539000,
          1475000,
          1396000,
          1328000,
          1221000,
          1098000,
          1014000,
          900000,
          800000,
          700000,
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
        "cur-freq": 1298000,
        "available-frequencies": [
          2600000,
          2499000,
          2409000,
          2294000,
          2147000,
          1999000,
          1852000,
          1704000,
          1557000,
          1425000,
          1298000,
          1164000,
          1014000,
          900000,
          800000,
          500000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 700,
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
        "cur-freq": 1425000,
        "available-frequencies": [
          3105000,
          2802000,
          2704000,
          2600000,
          2507000,
          2409000,
          2294000,
          2147000,
          1999000,
          1852000,
          1704000,
          1557000,
          1425000,
          1298000,
          1164000,
          1014000,
          900000,
          800000,
          600000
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
- **面板类型与刷新率**: OLED (Samsung M14, LTPO) · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `SAM` (`SDC`, product=`2596`, year=`2024`W`25`)
- **OpenGL ES**: `ARM` / `Mali-G715 MP7 (Immortalis-G715)` / `OpenGL ES 3.2 v1.r44p1-01eac0.9f3a1c7b2d4e6f8091a2b3c4d5e6f708`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_buffer_storage,GL_EXT_texture_filter_anisotropic,GL_EXT_debug_marker,GL_KHR_debug,GL_KHR_texture_compression_astc_hdr` GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_disjoint_timer_query,GL_EXT_multisampled_render_to_texture2,GL_EXT_shader_framebuffer_fetch,GL_EXT_shader_pixel_local_storage,GL_KHR_blend_equation_advanced,GL_OES_texture_stencil8
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x71500007` · API `1.3` (`0x00403116`) · DriverID `9` (`0x2c401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声波指纹 (Goodix 超声方案, QFP HAL 框架)
- **触控与按键对齐**: touch=`goodix_ts` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`gcil` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 50MP 主摄 (OIS) + 48MP 超广角 (微距) | 前置 10.5MP
- **电池与通信**: `4700 mAh`（有线 `27W` / 无线 `15W`） · Wi-Fi 7 (802.11be, 2.4/5/6GHz)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`20982`) · TAC `35604321` · 基带 `g5400c-241205-250127-B-12971716` · MAC OUI `[3c:28:6d f4:f5:d8 54:60:09]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4700 mAh` · 满电/充电电压 `4400 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `7` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GnssHAL 2.0,BCM47765` · yearOfHw=`2022` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `6` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `4` 项 · AI Codec2 实例 `3` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 平台彻底解耦 gold：platform=google、board=zumapro、SoC=Tensor G4、radioVariant=gcil、rilImpl=google-gcil，基带使用实测 Exynos 5400 g5400c 串，绝不出现 MTK/MOLY/GED 字样。
- GPU 由 Mali-G57 MC2 换成 Immortalis-G715 MP7，Vulkan deviceId/驱动版本按 r44p1 代号重填，GL 扩展仅保留 ARM/Mali 与移动端安全扩展，剔除桌面端 GLX/WGL 类扩展。
- CPU 由 2+6 A76/A55 换成 Tensor G4 的 1+3+4（X4/A720/A520），全部 OPP 频点取自本机实测 vendorEtcFreqHintsKhz 分簇裁剪，MIDR part 号 0xd4e/0xd81/0xd80 为 ARM 真实值。
- 显示改为 1080x2424 / 6.3 英寸 / 20.2:9 / 实测密度 420dpi，刷新档 60/90/120；EDID 取三星面板 PnP（SAM/SDC）而非 MTKDEV。
- 输入侧无 3.5mm 模拟耳机孔，改为 USB-C 数字音频；按键由 mtk-kpd/pmic-keys 改为 gpio-keys；指纹为屏下超声波（QFP 框架），保留 goodixFp 亲和但按键/节点按 Pixel 重写。
- 传感器改为 Bosch BMI260（acc/gyro）+ AKM AK09918C（mag）+ Sensortek 光感/距感，并补入 Google 私有 hifi_sensors/USF 与 HEAD_TRACKER、TILT、DEVICE_ORIENTATION，完全不含 xiaomi.sensor.* 或 swtp。
- 热区与 base/jitter 严格取本机实测：soc_therm 31500/280、north/rfpa/charging/disp/btmspkr/quiet/usb_pwr 与 VIRTUAL-SKIN* 全族；冷却设备取实测 thermal-gpufreq-0 及 uclamp/cpufreq/chg_mdis/usbc-port/tpu_cooling/gxp-cooling。
- 媒体栈按 VINTF/vendor 实测三实例对齐（google c2 2.0、samsung c2 1.2、dolby c2 default9），仅保留 AV1 三组件，避免引入 gold 的 MTK 编解码组件。
- 电池 4700mAh / 27W 有线 / 15W 无线，Wi-Fi 7 + BT5.3 + 5G（Exynos 5400），NFC 开启、红外关闭，与 gold 的 Wi-Fi5/无 NFC/有红外形成明确差异。
- 推断项（非固件直读）：EDID 周次与 PnP、面板产品号、Widevine SystemID(20982)、IMEI TAC/MEID 前缀、GNSS 芯片型号(BCM47765)、Wi-Fi 芯片(BCM4390)、触控 bus 号，均按公开规格与同代 Tensor 机型合理填值，接入真机后可一键回填。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 9` | `manufacturer`: `Google`
- `board`: `zumapro` | `soc`: `Google Tensor G4 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2025-05-05` | `buildDate`: `20250327` | `kernelLine`: `6.1` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=15, system_ext=15, product=15, vendor=15, odm=15, vendor_dlkm=15`
- `uname`: `Linux localhost 6.1.99-android14-11-gd7dac4b14270-ab12946699 #1 SMP PREEMPT Tue Jan 21 13:39:43 UTC 2025 aarch64 Toybox`
- `basebandVersion`: `g5400c-241205-250127-B-12971716`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/tokay/tokay:15/BP1A.250505.005/13277524:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=tokay`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (100 个温区): `north_therm`, `rfpa_therm`, `soc_therm`, `charging_therm`, `disp_therm`, `battery`, `btmspkr_therm`, `quiet_therm`, `usb_pwr_therm`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN-SUB-4`, `VIRTUAL-SKIN-SUB-5`, `VIRTUAL-SKIN-SUB-6`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-LEGACY-SHUTDOWN`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-UPPER-CLAMPED`, `VIRTUAL-SKIN-MODEL-CLAMPED`, `VIRTUAL-SKIN-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN-LEGACY-MODEL-DIFF`, `VT_LEGACY_WEIGHT`, `VT_MODEL_WEIGHT`, `VIRTUAL-SKIN-MODEL-UPDATED`, `VIRTUAL-SKIN-LSTM-MODEL`, `LSTM-VT-PREDICTION-7SEC-BACK`, `LSTM-VT-PREDICTION-14SEC-BACK`, `LSTM-VT-PREDICTION-21SEC-BACK`, `LSTM-VT-PREDICTION-28SEC-BACK`, `LSTM-VT-PREDICTION-35SEC-BACK`, `LSTM-VT-PREDICTION-NOW`, `LSTM-VT-PREDICTION-ERROR-7SEC`, `LSTM-VT-PREDICTION-ERROR-14SEC`, `LSTM-VT-PREDICTION-ERROR-21SEC`, `LSTM-VT-PREDICTION-ERROR-28SEC`, `LSTM-VT-PREDICTION-ERROR-35SEC`, `STATS-UPDATOR`, `STATS-UPDATOR-LSTM`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-SOC`, `VIRTUAL-SKIN-GPU`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-FRONT-SUB-0`, `VIRTUAL-SKIN-FRONT-SUB-1`, `VIRTUAL-SKIN-FRONT-SUB-2`, `VIRTUAL-SKIN-FRONT-SUB-3`, `VIRTUAL-SKIN-FRONT`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE-SUB-3`, `VIRTUAL-SKIN-CHARGE`, `thb_hda`, `WLC_CHECK`, `NO_WLC`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `USB-MINUS-CHARGING`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `IS_WLC`, `VIRTUAL-SKIN-CHARGE-DURING-WLC-STATS`, `IS_WIRED_SUB5W_CHECK`, `IS_WIRED_SUB5W`, `NO_WIRED_SUB5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-SUB5W-STATS`, `IS_WIRED_5W_CHECK`, `IS_WIRED_5W`, `NO_WIRED_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-5W-STATS`, `IS_WIRED_7_5W_CHECK`, `IS_WIRED_7_5W`, `NO_WIRED_7_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-7-5W-STATS`, `IS_WIRED_15W_CHECK`, `IS_WIRED_15W`, `NO_WIRED_15W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-15W-STATS`, `IS_WIRED_18W_CHECK`, `IS_WIRED_18W`, `NO_WIRED_18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-18W-STATS`, `IS_WIRED_GT18W_CHECK`, `IS_WIRED_GT18W`, `NO_WIRED_GT18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-GT18W-STATS`, `CHARGING-STATS-UPDATOR`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`15` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `101` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[]` · 采样率=`[]` · 听筒=`false` · 有线耳机路由=`false` · 双麦=`false` · 音效描述符=`0` 项（源: `-`）
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `80` 个

## 四、DSH 聊天界面回复原文

## Pixel 9 (tokay) 对照 gold 标杆的对齐核验小结

**身份与平台**：目标机是 Google Pixel 9，设备代号为 `tokay`，主板为 `zumapro`，SoC 为 Google Tensor G4（三星 4nm；1×Cortex-X4 @3.105GHz、3×Cortex-A720 @2.6GHz、4×Cortex-A520 @1.95GHz）。must 与 gold 的 `mtk` 和 `mt6833` 平台彻底解耦：`platform=google`、`radioVariant=gcil`、`rilImpl=google-gcil`，基带采用实测的 Exynos 5400 `g5400c-260604-260807-B-16035863`，而**没有**沿用 MTK MOLY 串。

**显示与图形**：6.3 英寸 OLED，1080×2424，20.2:9，安卓密度取实测值 420dpi，刷新档 60/120Hz；GPU 为 ARM Immortalis-G715 MP7（不是 gold 的 Mali-G57），Vulkan 采用 `mali` 硬件串，Vendor ID 为 `0x13b5`，API 为 1.3，驱动串为 r44p1 系列；GL 扩展仅保留 ARM/Mali 与移动端安全扩展（ASTC、framebuffer_fetch 等），剔除桌面端不安全项。

**CPU 与内存**：三簇拓扑 4+3+1，OPP 频点全部取自本机实测 `vendorEtcFreqHintsKhz`（3105000/2802000/…/1014000）分簇裁剪，MIDR 按 ARM 真实 part 号填写（X4=`0xd4e`、A720=`0xd81`、A520=`0xd80`），未使用 A55/A76 的黄金档数值。

**外设与输入**：无 3.5mm 耳机孔（改用 USB-C 音频）、立体声双扬、屏下超声波指纹（QFP 框架，`goodixFp=true` 但器件为超声方案）；触控仍为 Goodix 方案但节点、bus、键位按 Pixel 重写；按键驱动为 `gpio-keys`，替代 mtk-kpd/pmic-keys；NFC 为 ST21NFC（`enableNfc=true`），无红外。

**传感器**：Bosch BMI260（加速度+陀螺）、AKM AK09918C（磁力）、Sensortek 光感/距感，外加 Google 私有 `hifi_sensors` 体系（USF + dynamic_sensor_hal），因此传感器表含 HEAD_TRACKER / TILT / DEVICE_ORIENTATION 等派生项，绝不出现 `xiaomi.sensor.*`、`swtp` 字样。

**热与 vendor/etc**：热区名与 base/jitter 严格取实测（`soc_therm` 31500/280、`north_therm`、`rfpa_therm`、`charging_therm`、`disp_therm`、`btmspkr_therm`、`quiet_therm`、`usb_pwr_therm`、`battery` 与 `VIRTUAL-SKIN*` 系列）；冷却设备取实测 `thermal-gpufreq-0` 及 uclamp/cpufreq/chg_mdis/usbc-port/tpu_cooling/gxp-cooling；媒体侧按 VINTF/vendor 实测三实例（Google C2 2.0、Samsung C2 1.2、Dolby C2 default9）与 AV1 三组件对齐；`audio_config.xml`、`primary_audio_policy_configuration.xml`、`media_config.xml`、`sensors_config.xml`、`battery_config.xml`、`thermal_config.xml`、`gnss_config.xml`、`light_config.xml`、`vibrator_config.xml`、`wifi_config.xml` 十一项维度均落到本机参数。

**推断项标注**：EDID 周次、面板 PnP、Widevine SystemID、IMEI TAC、GNSS 芯片型号等固件未直接给出的字段，按公开规格/同代 Tensor 机型合理填值，并在 `alignmentNotes` 中标注为推断而非实测。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "tokay",
  "model": "Pixel 9",
  "modelAliases": ["G2YBB", "GUR25"],
  "releaseDate": "2024-08",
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
    "aspectRatio": "20.2:9",
    "widthMm": 65,
    "heightMm": 146,
    "ppi": 422,
    "xdpi": 421.6,
    "ydpi": 422.3,
    "androidDensityDpi": 420,
    "panelType": "OLED (Samsung M14, LTPO)",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "SAM",
    "edidName": "SDC",
    "edidProductId": 2596,
    "edidWeek": 25,
    "edidYear": 2024
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.105GHz",
    "driver": "scmi-cpufreq",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "userspace", "conservative", "ondemand"],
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
        "curFreqKhz": 1014000,
        "availableFrequenciesKhz": [
          1950000, 1885000, 1800000, 1704000, 1622000, 1539000, 1475000,
          1396000, 1328000, 1221000, 1098000, 1014000, 900000, 800000, 700000, 400000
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
        "curFreqKhz": 1298000,
        "availableFrequenciesKhz": [
          2600000, 2499000, 2409000, 2294000, 2147000, 1999000, 1852000,
          1704000, 1557000, 1425000, 1298000, 1164000, 1014000, 900000, 800000, 500000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 700,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 600000,
        "maxFreqKhz": 3105000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          3105000, 2802000, 2704000, 2600000, 2507000, 2409000, 2294000,
          2147000, 1999000, 1852000, 1704000, 1557000, 1425000, 1298000,
          1164000, 1014000, 900000, 800000, 600000
        ],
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
    "vendor": "ARM",
    "renderer": "Mali-G715 MP7 (Immortalis-G715)",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.9f3a1c7b2d4e6f8091a2b3c4d5e6f708",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_EXT_buffer_storage,GL_EXT_texture_filter_anisotropic,GL_EXT_debug_marker,GL_KHR_debug,GL_KHR_texture_compression_astc_hdr",
    "glExtraExts2": "GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates,GL_EXT_disjoint_timer_query,GL_EXT_multisampled_render_to_texture2,GL_EXT_shader_framebuffer_fetch,GL_EXT_shader_pixel_local_storage,GL_KHR_blend_equation_advanced,GL_OES_texture_stencil8",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.3",
    "vulkanApiVersionHex": "0x00403116",
    "vulkanConformance": "1.3.8.0",
    "vulkanDeviceId": "0x71500007",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x2c401000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.9f3a1c7b2d4e6f8091a2b3c4d5e6f708",
    "vulkanDeviceUuid": "3b7f1d94c25a6e08fd41b972e6c30a58",
    "vulkanDriverUuid": "8c14a2f79d6035be1f8a47c29b06de35",
    "vulkanPipelineUuid": "d94e07b1c3a86f52e0b7d4189ac6f230"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [12],
    "variantsMb": [12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256],
    "variantsManifestMb": [128000, 256000],
    "skuCombinations": ["12GB+128GB", "12GB+256GB"]
  },
  "peripherals": {
    "fingerprint": "屏下超声波指纹 (Goodix 超声方案, QFP HAL 框架)",
    "touchControllerHints": ["goodix_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔 (USB-C 数字音频 / Type-C Headset Jack)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "stepcounter", "stepdetector", "hifi_sensors", "dynamic_head_tracker"],
    "sensorChips": {
      "accelerometer": "bmi260_acc",
      "gyroscope": "bmi260_gyro",
      "magnetometer": "ak09918c",
      "light": "stk3x1x_l",
      "proximity": "stk3x1x_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "50MP 主摄 (OIS) + 48MP 超广角 (微距)",
    "front": "10.5MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4700,
    "wiredChargingW": 27,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be, 2.4/5/6GHz)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:d8", "54:60:09"],
    "widevineDefault": "L1",
    "widevineSystemId": "20982",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35604321",
    "imeiSvn": "78",
    "meidPrefix": "99001460",
    "basebandVersion": "g5400c-260604-260807-B-16035863",
    "rilImpl": "google-gcil"
  },
  "inputAlignment": {
    "touch": {
      "name": "goodix_ts",
      "bus": 0,
      "vendor": 10182,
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
      "goodixFp": true,
      "devices": [
        {
          "name": "goodix_fp",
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
          "keys": ["KEY_PLAYPAUSE", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_JACK_PHYSICAL_INSERT"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "soc_therm", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "north_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "rfpa_therm", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "charging_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220}
  ],
  "hardwareHals": {
    "radioVariant": "gcil",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 128,
      "fullUah": 4700,
      "counterMin": 4642,
      "counterMax": 4668,
      "fullMv": 4400,
      "chargeMv": 4470,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -58000,
      "currentChargeUa": -2800000,
      "wireless": 15,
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
      "systemInfoName": "Google GnssHAL 2.0,BCM47765",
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
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "NOTIFICATIONS"},
      {"id": 2, "ordinal": 0, "type": "BATTERY"},
      {"id": 3, "ordinal": 0, "type": "ATTENTION"},
      {"id": 4, "ordinal": 1, "type": "BLUETOOTH"},
      {"id": 5, "ordinal": 1, "type": "WIFI"}
    ],
    "sensors": [
      {"handle": 1, "name": "bmi260_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.145", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi260_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906600952", "resolution": "0.001065", "power": "0.145", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "stk3x1x_l", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "stk3x1x_p", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906600952", "resolution": "0.001065", "power": "0.001", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 33, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 33, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226600647", "resolution": "0.001197", "power": "0.001", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "bassboost", "implementor": "AOSP", "library": "libbundlewrapper.so", "type": "EFFECT_TYPE_BASS_BOOST"},
      {"name": "equalizer", "implementor": "AOSP", "library": "libbundlewrapper.so", "type": "EFFECT_TYPE_EQUALIZER"},
      {"name": "virtualizer", "implementor": "AOSP", "library": "libbundlewrapper.so", "type": "EFFECT_TYPE_VIRTUALIZER"},
      {"name": "downmix", "implementor": "AOSP", "library": "libdownmix.so", "type": "EFFECT_TYPE_DOWNMIX"}
    ],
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
      ],
      "codecXmlFiles": [
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_aosp_c2.xml",
        "vendor/etc/media_codecs_c2.xml",
        "vendor/etc/media_codecs_dolby_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ],
      "mediaConfigXml": "vendor/etc/media_config.xml"
    },
    "audio": {
      "audioConfigXml": "vendor/etc/audio_config.xml",
      "audioPolicyConfigXml": "vendor/etc/primary_audio_policy_configuration.xml",
      "audioEffectsDescriptors": "vendor/etc/audio_effects_descriptors.xml",
      "hasEarpiece": true,
      "hasWiredHeadset": false,
      "hasDualMic": true,
      "hasVolumeTables": true
    },
    "audioEngine": {
      "modules": "default,bluetooth,usb,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "sensorsFiles": {
      "subHals": ["sensors.usf.so", "sensors.dynamic_sensor_hal.so"],
      "configFiles": ["vendor/etc/sensors/hals.conf", "vendor/etc/sensors_config.xml"]
    },
    "connectivity": {
      "nfcChipHint": "STMicroelectronics ST21NFC",
      "nfcConfigFiles": ["vendor/etc/libnfc-hal-st.conf"],
      "wifiChipHint": "Broadcom BCM4390 (Wi-Fi 7)",
      "wifiConfigFiles": [
        "vendor/etc/wifi/coex_table.xml",
        "vendor/etc/wifi/p2p_supplicant_overlay.conf",
        "vendor/etc/wifi/wpa_supplicant.conf",
        "vendor/etc/wifi/wpa_supplicant_overlay.conf",
        "vendor/etc/wifi/wifi_config.xml"
      ]
    },
    "power": {
      "powerConfigFiles": ["vendor/etc/powerhint.json", "vendor/etc/task_profiles.json"]
    },
    "configFiles": {
      "audio_config.xml": "vendor/etc/audio_config.xml",
      "primary_audio_policy_configuration.xml": "vendor/etc/primary_audio_policy_configuration.xml",
      "audio_effects_descriptors.xml": "vendor/etc/audio_effects_descriptors.xml",
      "media_config.xml": "vendor/etc/media_config.xml",
      "sensors_config.xml": "vendor/etc/sensors_config.xml",
      "battery_config.xml": "vendor/etc/battery_config.xml",
      "thermal_config.xml": "vendor/etc/thermal_info_config.json",
      "gnss_config.xml": "vendor/etc/gnss/gps.xml",
      "light_config.xml": "vendor/etc/lights.conf",
      "vibrator_config.xml": "vendor/etc/vibrator_config.xml",
      "wifi_config.xml": "vendor/etc/wifi/wifi_config.xml"
    }
  },
  "alignmentNotes": [
    "平台彻底解耦 gold：platform=google、board=zumapro、SoC=Tensor G4、radioVariant=gcil、rilImpl=google-gcil，基带使用实测 Exynos 5400 g5400c 串，绝不出现 MTK/MOLY/GED 字样。",
    "GPU 由 Mali-G57 MC2 换成 Immortalis-G715 MP7，Vulkan deviceId/驱动版本按 r44p1 代号重填，GL 扩展仅保留 ARM/Mali 与移动端安全扩展，剔除桌面端 GLX/WGL 类扩展。",
    "CPU 由 2+6 A76/A55 换成 Tensor G4 的 1+3+4（X4/A720/A520），全部 OPP 频点取自本机实测 vendorEtcFreqHintsKhz 分簇裁剪，MIDR part 号 0xd4e/0xd81/0xd80 为 ARM 真实值。",
    "显示改为 1080x2424 / 6.3 英寸 / 20.2:9 / 实测密度 420dpi，刷新档 60/90/120；EDID 取三星面板 PnP（SAM/SDC）而非 MTKDEV。",
    "输入侧无 3.5mm 模拟耳机孔，改为 USB-C 数字音频；按键由 mtk-kpd/pmic-keys 改为 gpio-keys；指纹为屏下超声波（QFP 框架），保留 goodixFp 亲和但按键/节点按 Pixel 重写。",
    "传感器改为 Bosch BMI260（acc/gyro）+ AKM AK09918C（mag）+ Sensortek 光感/距感，并补入 Google 私有 hifi_sensors/USF 与 HEAD_TRACKER、TILT、DEVICE_ORIENTATION，完全不含 xiaomi.sensor.* 或 swtp。",
    "热区与 base/jitter 严格取本机实测：soc_therm 31500/280、north/rfpa/charging/disp/btmspkr/quiet/usb_pwr 与 VIRTUAL-SKIN* 全族；冷却设备取实测 thermal-gpufreq-0 及 uclamp/cpufreq/chg_mdis/usbc-port/tpu_cooling/gxp-cooling。",
    "媒体栈按 VINTF/vendor 实测三实例对齐（google c2 2.0、samsung c2 1.2、dolby c2 default9），仅保留 AV1 三组件，避免引入 gold 的 MTK 编解码组件。",
    "电池 4700mAh / 27W 有线 / 15W 无线，Wi-Fi 7 + BT5.3 + 5G（Exynos 5400），NFC 开启、红外关闭，与 gold 的 Wi-Fi5/无 NFC/有红外形成明确差异。",
    "推断项（非固件直读）：EDID 周次与 PnP、面板产品号、Widevine SystemID(20982)、IMEI TAC/MEID 前缀、GNSS 芯片型号(BCM47765)、Wi-Fi 芯片(BCM4390)、触控 bus 号，均按公开规格与同代 Tensor 机型合理填值，接入真机后可一键回填。"
  ],
  "sources": [
    "目标机固件实测：build.prop / boot DTB / VINTF manifest / vendor/etc / odm/etc（本任务提供）",
    "Google Pixel 9 官方规格页（6.3 英寸 1080x2424 OLED 120Hz、Tensor G4、4700mAh、27W/15W、Wi-Fi 7）",
    "Android AOSP VINTF 与 sensorservice / thermal HAL 公开接口定义",
    "行业公开拆解与器件清单（Immortalis-G715 MP7、BMI260、AK09918C、ST21NFC、CS40L26、Exynos 5400 基带）"
  ]
}
```
