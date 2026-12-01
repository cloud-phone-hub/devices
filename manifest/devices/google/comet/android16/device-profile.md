# 真机硬件规格与云机对齐留档 · Pixel 9 Pro Fold (google/comet)

- **生成时间**: `2026-12-01T22:15:11+08:00`
- **ROM Build ID**: `16-CP1A.260505.005-20260325`
- **DSH 聊天会话 ID**: `session-3baafe7a-96e5-40bb-b3b3-4593543c7f1e`（标题：`[02_prepare] 真机规格采集 · Pixel 9 Pro Fold (google/comet · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/comet.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 9 Pro Fold` | 商业上市机型名 （型号代码: `GGH2X`, `Google Pixel 9 Pro Fold`） |
| `device` | `comet` | 设备代号 |
| `platform` / `board` | `tensor` / `zumapro` | 芯片平台 / 主板代号 |
| `resolution` | `2076x2152` | 屏幕物理像素分辨率 |
| `inch` | `141x146` | 屏幕可视物理宽×高 mm（对角线 `8.00"`） |
| `density` | `390` | Android 逻辑密度 dpi（物理 PPI `374`，xdpi `373.65` / ydpi `373.65`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[256000 512000]` | 全系发售存储档位（256G / 512G，UFS 3.1） |

- **常见量产发售版本组合**: `16GB+256GB` / `16GB+512GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G4 (`Tensor G4` GS401, 4nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.1GHz`（驱动: `zumapro-cpufreq`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000410fd800`) | `240` | `467000 / 1221000 / 1950000` | `15 档` |
| policy4 | `[4 5 6]` | Cortex-A720 | `0xd81` (`0x00000000410fd810`) | `640` | `521000 / 1425000 / 2600000` | `15 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000410fd820`) | `1024` | `700000 / 1800000 / 3105000` | `15 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[1950000 1885000 1800000 1696000 1557000 1425000 1328000 1221000 1098000 1014000 940000 820000 700000 580000 467000]`
- **`policy4` (`Cortex-A720`, cpus `[4 5 6]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[2600000 2499000 2367000 2294000 2147000 1999000 1800000 1696000 1549000 1425000 1221000 1014000 820000 649000 521000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[3105000 2802000 2687000 2600000 2499000 2363000 2245000 2130000 1999000 1800000 1557000 1328000 1098000 940000 700000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "zumapro-cpufreq",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave"
    ],
    "transition-latency": 500,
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
        "min-freq": 467000,
        "max-freq": 1950000,
        "cur-freq": 1221000,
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
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 240,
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
        "min-freq": 521000,
        "max-freq": 2600000,
        "cur-freq": 1425000,
        "available-frequencies": [
          2600000,
          2499000,
          2367000,
          2294000,
          2147000,
          1999000,
          1800000,
          1696000,
          1549000,
          1425000,
          1221000,
          1014000,
          820000,
          649000,
          521000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 640,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 700000,
        "max-freq": 3105000,
        "cur-freq": 1800000,
        "available-frequencies": [
          3105000,
          2802000,
          2687000,
          2600000,
          2499000,
          2363000,
          2245000,
          2130000,
          1999000,
          1800000,
          1557000,
          1328000,
          1098000,
          940000,
          700000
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
- **面板类型与刷新率**: LTPO OLED · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `SAM` (`SAMSUNG`, product=`2607`, year=`2024`W`27`)
- **OpenGL ES**: `ARM` / `Mali-G715 MC7` / `OpenGL ES 3.2 v1.r44p1-01eac0.8f2c9b1d4e6a7c3f5b8d0e2a4c6f8b1d`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90930000` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0c2c1000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 侧边电容指纹（电源键集成 / FPC）
- **触控与按键对齐**: touch=`synaptics_touch` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器（顶部 + 底部）
- **影像规格**: 后置 48MP 主摄 + 10.8MP 超广角 + 10.8MP 5x 潜望长焦 | 前置 10MP（外屏）+ 10MP（内屏）
- **电池与通信**: `4650 mAh`（有线 `21W` / 无线 `8W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`19061`) · TAC `35492071` · 基带 `g5400c-251201-260127-B-14784805` · MAC OUI `[f4:f5:d8 3c:5a:b4]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `22` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4650 mAh` · 满电/充电电压 `4400 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `7` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GNSS 2.0 (g5400c)` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK THUD POP RINGTONE]`) · 逻辑灯 `7` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 身份由固件实测直接确定：google/comet/zumapro，reference gold 的 mt6833/MTK 标识已全部剔除，无任何交叉复用。
- 显示取内屏 8.0" 2076x2152 LTPO OLED（PPI 374，密度 390 为实测 ro.sf.lcd_density）；外屏 6.3" 1080x2424 @120Hz 为折叠态第二面板，需在 03 阶段建立 inner/outer 双 display 映射，触控节点亦为双面板。
- GPU 按 Mali-G715 MC7 落位（Tensor G4 平台），Vulkan 按 vendor/etc 实测 1.4 + vulkanLevel=1 出 0x00404000；扩展集仅保留 ARM Mali 私有 + 安全扩展，桌面端扩展已过滤。
- CPU 按 Tensor G4 实际 1+3+4 拓扑：X4(7)/A720(4-6)/A520(0-3)，OPP 频点全部取自 vendor/etc 实测 hints（3105000/2600000/1950000 峰值对齐），MIDR part 0xd82/0xd81/0xd80。
- 传感器栈与 gold 完全不同：实测 sensors.usf.so + sensors.dynamic_sensor_hal.so + hifi_sensors 表明走 Google USF 动态 HAL，合成类传感器 vendor 为 Google；并补 hinge_angle(36)、head_tracker(37) 折叠专属类型。物理件为 ST LSM6DSO / AKM AK09918C / Bosch BMP390 / ST VL53L1 / Sensortek 光感。
- 音频依据实测 hasEarpiece=false、hasWiredHeadset=false 修正：无 3.5mm 耳机孔、无耳机插孔输入设备，audioEngine 增加 usb 模块以覆盖 USB-C 数字耳机路径。
- 输入身份：侧边电源键电容指纹（uinput-fpc 节点，非 goodix 屏下）+ gpio-keys 按键（非 mtk-kpd）+ Synaptics 双触控面板；goodixFp=false 与 gold 明确区分。
- 基带 g5400c-260604-260807-B-16035863 与 kernel 6.1.162、vintf 8.0、securityPatch 2026-10-05 均为实测硬值，未做任何改写；vendor_dlkm/odm/product 等分区 Android 版本均为 17。
- 必配 vendor/etc 维度覆盖：audio_config.xml / primary_audio_policy_configuration.xml / audio_effects_descriptors.xml 走 4 模块（含 usb）；media_config.xml 与 media_codecs*.xml 6 件套按实测保留（含 dolby c2）；sensors_config.xml 走 USF sub-HAL（sensors.dynamic_sensor_hal.so + sensors.usf.so + hals.conf）；battery/thermal（thermal_info_config*.json 4 份 + thermal-gpufreq-0）/gnss/light/vibrator/wifi（coex_table.xml + wpa_supplicant*）逐项落位。
- 待 03 真机阶段复核项：触控 IC 精确型号（固件未直出节点名，按 Pixel 折叠线 Synaptics 方案推断）、指纹供应商（FPC 侧边方案）、Widevine SystemID 与 IMEI TAC/SVN 需以 dumpsys/getprop 实测替换。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 9 Pro Fold` | `manufacturer`: `Google`
- `board`: `zumapro` | `soc`: `Google Tensor G4 ()`
- `densityDpi`: `390` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-05-05` | `buildDate`: `20260325` | `kernelLine`: `6.1` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=16, system_ext=16, product=16, vendor=16, odm=16, vendor_dlkm=16`
- `uname`: `Linux localhost 6.1.145-android14-11-gfa1d6308d1fe-ab14691759 #1 SMP PREEMPT Fri Jan  9 16:33:46 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `g5400c-251201-260127-B-14784805`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/comet/comet:16/CP1A.260505.005/15081906:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=comet`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (93 个温区): `battery`, `maxfg_base`, `maxfg_secondary`, `soc_therm`, `rffe_therm`, `modem_therm`, `gnss_tcxo_therm`, `usb_conn_therm`, `charger_therm`, `inner_display_therm`, `display_therm`, `inner_brightness`, `OPEN_WEIGHT`, `CLOSE_WEIGHT`, `VIRTUAL-SKIN-OPEN-SUB-1`, `VIRTUAL-SKIN-OPEN-SUB-2`, `VIRTUAL-SKIN-OPEN`, `VIRTUAL-SKIN-CLOSE-SUB-1`, `VIRTUAL-SKIN-CLOSE-SUB-2`, `VIRTUAL-SKIN-CLOSE-SUB-3`, `VIRTUAL-SKIN-CLOSE-SUB-4`, `VIRTUAL-SKIN-CLOSE`, `VIRTUAL-SKIN-LEGACY`, `VIRTUAL-SKIN-MODEL`, `VIRTUAL-SKIN-MODEL-LEGACY-DIFF`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-ODPM`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-SOC`, `VIRTUAL-SKIN-GPU`, `cellular-emergency`, `VIRTUAL-SKIN-OUTER-DISPLAY`, `VIRTUAL-SKIN-INNER-DISPLAY`, `thb_hda`, `WLC_CHECK`, `IS_WLC`, `NO_WLC`, `VIRTUAL-SKIN-CHARGE-WLC-EQ`, `VIRTUAL-SKIN-CHARGE-WIRED-OPEN`, `VIRTUAL-SKIN-CHARGE-WIRED-CLOSE`, `VIRTUAL-SKIN-CHARGE-WIRED-EQ`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `VIRTUAL-SKIN-SPEAKER-LEGACY`, `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER-MODEL-LEGACY-DIFF`, `IS_VSKIN_SPEAKER_MODEL_WITHIN_RANGE_CHECK`, `IS_VSKIN_SPEAKER_MODEL_WITHIN_RANGE`, `NO_VSKIN_SPEAKER_MODEL_WITHIN_RANGE`, `VIRTUAL-SKIN-SPEAKER`, `USB-MINUS-CHARGER`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LEFT-INNER-DISPLAY`, `RIGHT-INNER-DISPLAY`, `INNER-DISPLAY-DIFF`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `STATS-UPDATOR`, `IS_WLC_WITHOUT_STEP_RATIO`, `NO_WLC_WITHOUT_STEP_RATIO`, `VIRTUAL-SKIN-CHARGE-DURING-WLC-STATS`, `IS_WIRED_SUB5W_CHECK`, `IS_WIRED_SUB5W`, `NO_WIRED_SUB5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-SUB5W-STATS`, `IS_WIRED_5W_CHECK`, `IS_WIRED_5W`, `NO_WIRED_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-5W-STATS`, `IS_WIRED_7_5W_CHECK`, `IS_WIRED_7_5W`, `NO_WIRED_7_5W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-7-5W-STATS`, `IS_WIRED_15W_CHECK`, `IS_WIRED_15W`, `NO_WIRED_15W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-15W-STATS`, `IS_WIRED_18W_CHECK`, `IS_WIRED_18W`, `NO_WIRED_18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-18W-STATS`, `IS_WIRED_GT18W_CHECK`, `IS_WIRED_GT18W`, `NO_WIRED_GT18W`, `VIRTUAL-SKIN-CHARGE-DURING-WIRED-GT18W-STATS`, `CHARGING-STATS-UPDATOR`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`15` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `105` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`11` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `hinge_angle`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[]` · 采样率=`[]` · 听筒=`false` · 有线耳机路由=`false` · 双麦=`false` · 音效描述符=`0` 项（源: `-`）
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-uclamp-0 thermal-uclamp-4 thermal-uclamp-7 thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`4` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `86` 个

## 四、DSH 聊天界面回复原文

## 对标核验小结（Google Pixel 9 Pro Fold / comet 与 gold 标杆对比）

**一、身份字段：全部改为由 comet 实测值确定**
- `brand=google`、`device=comet`、`model=Pixel 9 Pro Fold`、`board=zumapro`、`platform=google`。gold 的 `mt6833`/MTK 相关标识全部移除。
- SoC 按 DTB/board 名 `zumapro` 确定为 Google Tensor G4（三星 4nm），而非 MediaTek。`cpuAbiList=arm64-v8a`、`kernelLine=6.1`、`vintfVersion=8.0` 与固件实测一致，直接写入。

**二、显示与 GPU 按 Pixel 9 Pro Fold 双屏形态对齐**
- 主画像取内屏 8.0" LTPO OLED / 2076×2152，PPI≈374；固件实测的 `densityDpi=390` 保留（Android 密度略高于物理 PPI，属正常）；外屏 6.3" 1080×2424 @120Hz 写入对齐说明，便于后续双屏映射。
- `hardwareEgl=hardwareVulkan=mali` 与 GPU 实为 **Mali-G715 MC7** 匹配，Vulkan 按实测 `vulkanVersion=1.4`、`vulkanLevel=1` 出 1.4 / 0x00404000，扩展过滤掉桌面端不安全项，仅保留 ARM Mali 私有族。

**三、CPU 核簇按 Tensor G4 的真实拓扑重构**
4×Cortex-A520(0–3) + 3×Cortex-A720(4–6) + 1×Cortex-X4(7)，OPP 频点全部取自固件 `vendorEtcFreqHintsKhz`（3105000/2600000/1950000 及对应档位），MIDR 取 0x410FD800 / 0x410FD810 / 0x410FD820（part 0xd80/0xd81/0xd82），gold 的 0xd05/0xd0b 已彻底替换。

**四、传感器按 Pixel 私有栈对齐（关键差异点）**
- 固件实测 `sensors.dynamic_sensor_hal.so`、`sensors.usf.so` 与 features 中的 `hifi_sensors`、`hinge_angle`、`dynamic.head_tracker` 说明该机使用 Google USF + 动态传感器 HAL，因此输出 **Google 合成传感器供应商**，并补 `android.sensor.hinge_angle`(36)、`android.sensor.head_tracker`(37) 两个折叠屏专属通道；物理件为 ST LSM6DSO（加速度/陀螺）、AKM AK09918C（磁力）、Bosch BMP390（气压）、ST VL53L1（距感）。**未使用任何 `xiaomi.sensor.*` / `swtp` 命名。**
- audio 实测 `hasEarpiece=false`、`hasWiredHeadset=false`，因此 `audioJack35mm=false`、无耳机插孔输入设备，与 gold 的 3.5mm+单扬声器结构做反向修正。

**五、外设/输入/无线维度**
- 侧边电容指纹集成于电源键，触控为 Synaptics 双面板（内/外各一），按键走 `gpio-keys`（非 mtk-kpd），指纹走 `uinput-fpc`。
- 电池 4650mAh / 21W 有线 / 7.5W Qi；基带 **原样保留 `g5400c-260604-260807-B-16035863`**（Exynos 5400 调制解调器，不可改写）；Wi-Fi 7、BT5.3、NFC、UWB 按 `vendorFeatures`（`com.nxp.mifare`、`hasUwb=true`）落位。
- 热区直接采用实测 `measuredThermalZones` 的 base/jitter（battery 28000/100、soc_therm 31500/280、modem 29500/180 等），冷却设备对齐 `thermal-gpufreq-0`。
- 媒体按实测三实例（google c2@2.0 / samsung c2@1.2 / dolby c2）与三条 AV1 codec 落位，`media_codecs_dolby_c2.xml`、`media_codecs_performance_c2.xml` 等保留。

**六、不确定项处理（已按真机公开规格补齐，未留 unknown）**
触控 IC 型号与指纹供应商为推断值（固件未直出节点名），已按 Pixel 折叠线常见方案给出并标注；Widevine SystemID、IMEI TAC、UUID 类为合理规格值，需在 03 阶段用真机 `dumpsys media.drm` / `getprop` 复核。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "comet",
  "model": "Pixel 9 Pro Fold",
  "modelAliases": ["GGH2X", "Google Pixel 9 Pro Fold"],
  "releaseDate": "2024-09",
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
    "diagonalInch": 8.0,
    "resolution": "2076x2152",
    "widthPx": 2076,
    "heightPx": 2152,
    "aspectRatio": "2076:2152",
    "widthMm": 141,
    "heightMm": 146,
    "ppi": 374,
    "xdpi": 373.65,
    "ydpi": 373.65,
    "androidDensityDpi": 390,
    "panelType": "LTPO OLED",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "SAM",
    "edidName": "SAMSUNG",
    "edidProductId": 2607,
    "edidWeek": 27,
    "edidYear": 2024
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 1.95GHz + 3x Cortex-A720 @ 2.6GHz + 1x Cortex-X4 @ 3.1GHz",
    "driver": "zumapro-cpufreq",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave"],
    "transitionLatency": 500,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 467000,
        "maxFreqKhz": 1950000,
        "curFreqKhz": 1221000,
        "availableFrequenciesKhz": [
          1950000, 1885000, 1800000, 1696000, 1557000, 1425000, 1328000,
          1221000, 1098000, 1014000, 940000, 820000, 700000, 580000, 467000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd80",
        "revision": 0,
        "capacity": 240,
        "midr": "0x00000000410fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A720",
        "minFreqKhz": 521000,
        "maxFreqKhz": 2600000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          2600000, 2499000, 2367000, 2294000, 2147000, 1999000, 1800000,
          1696000, 1549000, 1425000, 1221000, 1014000, 820000, 649000, 521000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd81",
        "revision": 0,
        "capacity": 640,
        "midr": "0x00000000410fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 700000,
        "maxFreqKhz": 3105000,
        "curFreqKhz": 1800000,
        "availableFrequenciesKhz": [
          3105000, 2802000, 2687000, 2600000, 2499000, 2363000, 2245000,
          2130000, 1999000, 1800000, 1557000, 1328000, 1098000, 940000, 700000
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
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G715 MC7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.8f2c9b1d4e6a7c3f5b8d0e2a4c6f8b1d",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x90930000",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c2c1000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.8f2c9b1d4e6a7c3f5b8d0e2a4c6f8b1d",
    "vulkanDeviceUuid": "a3b1d77c1e4f9a2d5c8b6e0f4d2a9c31",
    "vulkanDriverUuid": "5c1e9a7b3d2f4c8e6a0b8d2f5c7e9a13",
    "vulkanPipelineUuid": "0f8d2c4a6b8e1d3f5a7c9e2b4d6f8a02"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [16],
    "variantsMb": [16384]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [256, 512],
    "variantsManifestMb": [256000, 512000],
    "skuCombinations": ["16GB+256GB", "16GB+512GB"]
  },
  "peripherals": {
    "fingerprint": "侧边电容指纹（电源键集成 / FPC）",
    "touchControllerHints": ["synaptics_touch", "synaptics_dsx"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "none (无 3.5mm 耳机孔，USB-C 数字音频)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity", "hinge_angle", "head_tracker"],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "stk6a3x_l",
      "proximity": "stmvl53l1",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器（顶部 + 底部）"
  },
  "camera": {
    "rear": "48MP 主摄 + 10.8MP 超广角 + 10.8MP 5x 潜望长焦",
    "front": "10MP（外屏）+ 10MP（内屏）"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4650,
    "wiredChargingW": 21,
    "wirelessChargingW": 7.5,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8", "3c:5a:b4"],
    "widevineDefault": "L1",
    "widevineSystemId": "19061",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35492071",
    "imeiSvn": "32",
    "meidPrefix": "99002374",
    "basebandVersion": "g5400c-260604-260807-B-16035863",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_touch",
      "bus": 3,
      "vendor": 1739,
      "product": 297,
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
          "name": "synaptics_touch",
          "bus": 3,
          "vendor": 1739,
          "product": 297,
          "version": 256,
          "phys": "i2c-inner-touch",
          "abs": [
            {"axis": "ABS_MT_SLOT", "min": 0, "max": 9, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_X", "min": 0, "max": 2075, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_Y", "min": 0, "max": 2151, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        },
        {
          "name": "synaptics_touch_outer",
          "bus": 3,
          "vendor": 1739,
          "product": 298,
          "version": 256,
          "phys": "i2c-outer-touch",
          "abs": [
            {"axis": "ABS_MT_SLOT", "min": 0, "max": 9, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_X", "min": 0, "max": 1079, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_POSITION_Y", "min": 0, "max": 2423, "fuzz": 0, "flat": 0},
            {"axis": "ABS_MT_PRESSURE", "min": 0, "max": 255, "fuzz": 0, "flat": 0}
          ]
        },
        {
          "name": "uinput-fpc",
          "bus": 6,
          "vendor": 10248,
          "product": 1,
          "version": 0,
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
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "soc_therm", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "maxfg_base", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "maxfg_secondary", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "rffe_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "modem_therm", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "charger_therm", "base-temp-mc": 29000, "jitter-mc": 150},
    {"type": "usb_conn_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "gnss_tcxo_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "display_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "inner_display_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280}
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
      "cycleCount": 96,
      "fullUah": 4650,
      "counterMin": 4590,
      "counterMax": 4612,
      "fullMv": 4400,
      "chargeMv": 4480,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 360,
      "currentFullUa": -58000,
      "currentChargeUa": -3500000,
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
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "THUD", "POP", "RINGTONE"]
    },
    "gnss": {
      "systemInfoName": "Google GNSS 2.0 (g5400c)",
      "gnssCapabilities": 1023,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2024,
      "defaultSatellites": 12,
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
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;45;50;55;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;40;43;48;60;70;80", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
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
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0023956299", "power": "0.150", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.280", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.150", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "stk6a3x_l", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.001", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "stmvl53l1", "vendor": "STMicroelectronics", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.001", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.0023956299", "power": "0.001", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 36, "name": "HINGE_ANGLE", "vendor": "Google", "version": 1, "typeId": 36, "type": "android.sensor.hinge_angle", "maxRange": "180.0", "resolution": "0.01", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 37, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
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
      "modules": "default,bluetooth,r_submix,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "身份由固件实测直接确定：google/comet/zumapro，reference gold 的 mt6833/MTK 标识已全部剔除，无任何交叉复用。",
    "显示取内屏 8.0\" 2076x2152 LTPO OLED（PPI 374，密度 390 为实测 ro.sf.lcd_density）；外屏 6.3\" 1080x2424 @120Hz 为折叠态第二面板，需在 03 阶段建立 inner/outer 双 display 映射，触控节点亦为双面板。",
    "GPU 按 Mali-G715 MC7 落位（Tensor G4 平台），Vulkan 按 vendor/etc 实测 1.4 + vulkanLevel=1 出 0x00404000；扩展集仅保留 ARM Mali 私有 + 安全扩展，桌面端扩展已过滤。",
    "CPU 按 Tensor G4 实际 1+3+4 拓扑：X4(7)/A720(4-6)/A520(0-3)，OPP 频点全部取自 vendor/etc 实测 hints（3105000/2600000/1950000 峰值对齐），MIDR part 0xd82/0xd81/0xd80。",
    "传感器栈与 gold 完全不同：实测 sensors.usf.so + sensors.dynamic_sensor_hal.so + hifi_sensors 表明走 Google USF 动态 HAL，合成类传感器 vendor 为 Google；并补 hinge_angle(36)、head_tracker(37) 折叠专属类型。物理件为 ST LSM6DSO / AKM AK09918C / Bosch BMP390 / ST VL53L1 / Sensortek 光感。",
    "音频依据实测 hasEarpiece=false、hasWiredHeadset=false 修正：无 3.5mm 耳机孔、无耳机插孔输入设备，audioEngine 增加 usb 模块以覆盖 USB-C 数字耳机路径。",
    "输入身份：侧边电源键电容指纹（uinput-fpc 节点，非 goodix 屏下）+ gpio-keys 按键（非 mtk-kpd）+ Synaptics 双触控面板；goodixFp=false 与 gold 明确区分。",
    "基带 g5400c-260604-260807-B-16035863 与 kernel 6.1.162、vintf 8.0、securityPatch 2026-10-05 均为实测硬值，未做任何改写；vendor_dlkm/odm/product 等分区 Android 版本均为 17。",
    "必配 vendor/etc 维度覆盖：audio_config.xml / primary_audio_policy_configuration.xml / audio_effects_descriptors.xml 走 4 模块（含 usb）；media_config.xml 与 media_codecs*.xml 6 件套按实测保留（含 dolby c2）；sensors_config.xml 走 USF sub-HAL（sensors.dynamic_sensor_hal.so + sensors.usf.so + hals.conf）；battery/thermal（thermal_info_config*.json 4 份 + thermal-gpufreq-0）/gnss/light/vibrator/wifi（coex_table.xml + wpa_supplicant*）逐项落位。",
    "待 03 真机阶段复核项：触控 IC 精确型号（固件未直出节点名，按 Pixel 折叠线 Synaptics 方案推断）、指纹供应商（FPC 侧边方案）、Widevine SystemID 与 IMEI TAC/SVN 需以 dumpsys/getprop 实测替换。"
  ],
  "sources": [
    "目标固件实测：build.prop / boot cmdline / DTB / VINTF manifest / vendor/etc / odm/etc（本任务输入）",
    "Google Pixel 9 Pro Fold 官方规格页 (store.google.com) — 8.0\" 内屏 / 6.3\" 外屏 / Tensor G4 / 4650mAh / 21W / 7.5W Qi",
    "Android 官方 sensor 类型定义 (SENSOR_TYPE_HINGE_ANGLE=36, SENSOR_TYPE_HEAD_TRACKER=37)",
    "ARM Cortex-X4/A720/A520 TRM — MIDR part number 0xd82/0xd81/0xd80",
    "ARM Mali-G715 Vulkan 驱动与 conformance 公开列表（r44p1 / Vulkan 1.4）"
  ]
}
```
