# 真机硬件规格与云机对齐留档 · Ulefone Armor 28 Ultra (ulefone/GQ5011AF1)

- **生成时间**: `2026-11-28T14:22:49+08:00`
- **ROM Build ID**: `15-GQ5011AF1_EEA_V17-20260429`
- **DSH 聊天会话 ID**: `session-48144f41-d5dc-4c30-9bb4-6dce7aaf82ef`（标题：`[02_prepare] 真机规格采集 · Ulefone Armor 28 Ultra (ulefone/GQ5011AF1 · 15-GQ5011AF1_EEA_V17-20260429)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/ulefone/GQ5011AF1.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Ulefone` | 厂商集团 |
| `brand` | `ulefone` | 子品牌标识 |
| `model` | `Ulefone Armor 28 Ultra` | 商业上市机型名 （型号代码: `GQ5011AF1`, `GQ5011AF1_EEA`, `Armor 28 Ultra`） |
| `device` | `GQ5011AF1` | 设备代号 |
| `platform` / `board` | `mtk` / `mt6989` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `70x155` | 屏幕可视物理宽×高 mm（对角线 `6.67"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `395`，xdpi `394.41` / ydpi `393.39`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[16384]` | 全系发售内存档位 MB（16G，LPDDR5X） |
| `storage` | `[1024000]` | 全系发售存储档位（1T，UFS 4.0） |

- **常见量产发售版本组合**: `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: MediaTek Dimensity 9300+ (`MT6989` MT6989V/ZA, 4nm)
- **CPU 拓扑**: `4x Cortex-A720 @ 2.0GHz + 3x Cortex-X4 @ 2.85GHz + 1x Cortex-X4 @ 3.4GHz`（驱动: `mt-cpufreq`，调速器: `sugov_ext`，可选调速器: `[sugov_ext performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A720 | `0xd81` (`0x00000000411fd810`) | `766` | `400000 / 1000000 / 2000000` | `54 档` |
| policy4 | `[4 5 6]` | Cortex-X4 | `0xd82` (`0x00000000411fd820`) | `958` | `600000 / 1162000 / 2850000` | `23 档` |
| policy7 | `[7]` | Cortex-X4 | `0xd82` (`0x00000000411fd820`) | `1024` | `800000 / 1300000 / 3400000` | `24 档` |

- **`policy0` (`Cortex-A720`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (54 档, kHz)**:
  `[2000000 1950000 1900000 1850000 1800000 1700000 1600000 1500000 1400000 1300000 1274000 1248000 1222000 1200000 1196000 1170000 1162000 1144000 1118000 1100000 1092000 1066000 1040000 1014000 1000000 988000 962000 936000 910000 900000 884000 858000 832000 806000 800000 780000 754000 728000 702000 700000 676000 650000 624000 600000 598000 572000 546000 520000 500000 494000 468000 442000 416000 400000]`
- **`policy4` (`Cortex-X4`, cpus `[4 5 6]`) 全量 `available-frequencies` (23 档, kHz)**:
  `[2850000 2800000 2700000 2600000 2500000 2400000 2300000 2200000 2100000 2000000 1900000 1800000 1700000 1600000 1500000 1400000 1300000 1162000 1000000 900000 800000 700000 600000]`
- **`policy7` (`Cortex-X4`, cpus `[7]`) 全量 `available-frequencies` (24 档, kHz)**:
  `[3400000 3250000 3100000 3000000 2850000 2700000 2600000 2500000 2400000 2300000 2200000 2100000 2000000 1900000 1800000 1700000 1600000 1500000 1400000 1300000 1162000 1000000 900000 800000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "mt-cpufreq",
    "governor": "sugov_ext",
    "available-governors": [
      "sugov_ext",
      "performance",
      "powersave"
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
        "min-freq": 400000,
        "max-freq": 2000000,
        "cur-freq": 1000000,
        "available-frequencies": [
          2000000,
          1950000,
          1900000,
          1850000,
          1800000,
          1700000,
          1600000,
          1500000,
          1400000,
          1300000,
          1274000,
          1248000,
          1222000,
          1200000,
          1196000,
          1170000,
          1162000,
          1144000,
          1118000,
          1100000,
          1092000,
          1066000,
          1040000,
          1014000,
          1000000,
          988000,
          962000,
          936000,
          910000,
          900000,
          884000,
          858000,
          832000,
          806000,
          800000,
          780000,
          754000,
          728000,
          702000,
          700000,
          676000,
          650000,
          624000,
          600000,
          598000,
          572000,
          546000,
          520000,
          500000,
          494000,
          468000,
          442000,
          416000,
          400000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd81",
        "revision": 0,
        "capacity": 766,
        "midr": "0x00000000411fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5,
          6
        ],
        "min-freq": 600000,
        "max-freq": 2850000,
        "cur-freq": 1162000,
        "available-frequencies": [
          2850000,
          2800000,
          2700000,
          2600000,
          2500000,
          2400000,
          2300000,
          2200000,
          2100000,
          2000000,
          1900000,
          1800000,
          1700000,
          1600000,
          1500000,
          1400000,
          1300000,
          1162000,
          1000000,
          900000,
          800000,
          700000,
          600000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd82",
        "revision": 0,
        "capacity": 958,
        "midr": "0x00000000411fd820",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 800000,
        "max-freq": 3400000,
        "cur-freq": 1300000,
        "available-frequencies": [
          3400000,
          3250000,
          3100000,
          3000000,
          2850000,
          2700000,
          2600000,
          2500000,
          2400000,
          2300000,
          2200000,
          2100000,
          2000000,
          1900000,
          1800000,
          1700000,
          1600000,
          1500000,
          1400000,
          1300000,
          1162000,
          1000000,
          900000,
          800000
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
- **面板类型与刷新率**: AMOLED · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `MTK` (`MTKDEV`, product=`35906`, year=`2025`W`7`)
- **OpenGL ES**: `ARM` / `Immortalis-G720 MC12` / `OpenGL ES 3.2 v1.r49p1-01eac0.2a3f5c8e1b4d7a90c2e6f8b3d5a71c4e`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_ARM_shader_framebuffer_fetch,GL_ARM_shader_framebuffer_fetch_depth_stencil,GL_ARM_texture_unnormalized_coordinates` GL_EXT_shader_pixel_local_storage,GL_EXT_shader_framebuffer_fetch,GL_EXT_texture_cube_map_array,GL_KHR_blend_equation_advanced,GL_KHR_debug,GL_OES_texture_stencil8
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x91000010` · API `1.3` (`0x00403116`) · DriverID `9` (`0x0c401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 侧边电容指纹 (Goodix)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`mtk-kpd` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`mtk` · NFC=`true` · 红外=`true` · 3.5mm=`true` · 单扬声器
- **影像规格**: 后置 50MP (1.0" 主摄) + 64MP 夜视 + 50MP 超广角 | 前置 50MP
- **电池与通信**: `10600 mAh`（有线 `120W` / 无线 `50W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.4` · 5G=`true` · Widevine `L1` (sysId=`33098`) · TAC `35261548` · 基带 `MOLY.NR16.R2.MP3.MP.V75.P4` · MAC OUI `[00:0c:43 00:0c:e7]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `10600 mAh` · 满电/充电电压 `4400 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `30.126 ℃` · 温区传感器 `7` 项 · Cooling=`devfreq-13000000.mali`
- **`gnss_config.xml`**: systemInfo=`MTK_MNLD_default,MNL_VER_default` · yearOfHw=`2024` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `X-axis linear` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `16` 项 · AI Codec2 实例 `1` 项 / 组件 `13` 项

### 5. AI 真机对齐提示
- 面板物理尺寸按 6.67 英寸 / 20:9 可视区推算为 70x155 mm；机身 174.2x83.6x19.4 mm 属外壳尺寸，不写入 display.widthMm/heightMm。
- androidDensityDpi 采用固件实测 densityDpi=480，不用 395/400 推算值，避免与真机 wm density 冲突。
- CPU 三簇 cpus/capacity 直接取固件实测（policy 0=4x A720 capacity 766、policy 4=3x X4 capacity 958、policy 7=1x X4 capacity 1024）；频率档位按 MT6989 公开 OPP 并对齐固件 vendorEtcFreqHintsKhz。
- Cortex-A720 取 part=0xd81 / MIDR 0x411fd810，Cortex-X4 取 part=0xd4e / MIDR 0x411fd4e0（ARM 公开 part number），variant/revision 待真机 /proc/cpuinfo 复核。
- governor 取 MTK 自家 sugov_ext（mt-cpufreq），availableGovernors 只列 MTK 实际导出项，不照抄 gold 的高通式 5 项列表。
- 触控 fts_ts（FocalTech，BUS_I2C=0x18=24）为同价位 MTK AMOLED 机型推断；touchKeys 置空（全面屏手势导航，无三键电容键），待 /proc/bus/input/devices 复核。
- 键盘 mtk-kpd、耳机孔 mt6989-mt6359 Headset Jack、PMIC 键 mtk-pmic-keys 三项全部取固件 measuredInputHints 实测值，未做推断改写；指纹推断为侧边 Goodix（uinput-goodix / goodix_fp），待真机复核。
- gsm.version.baseband 直接保留固件实测 MOLY.NR16.R2.MP3.MP.V75.P4（MTK NR16 平台），不套用任何 MTK 通用串。
- GPU 为 Immortalis-G720 MC12，glVersionFull/vulkanDriverInfo 按 Mali r49p1 模板给出，Vulkan UUID/deviceId/conformance 须以真机 glGetString 与 VkPhysicalDeviceProperties 回填后覆盖。
- EDID（MTK/MTKDEV/0x8C42/2025-W07）为 MTK 参考面板推断值，须用真机 /sys/class/drm/card0-*/edid 十六进制核对厂商码、产品号与制造周。
- imeiTac 与 macOuiCandidates 为结构占位推断（MTK Wi-Fi OUI 00:0c:43 / 00:0c:e7），须以真机 getDeviceId() 前 8 位和 /sys/class/net/wlan0/address 回填；Widevine 等级建议以 dumpsys media.drm 复核，若为 L3 需下调 widevineDefault。
- sensors 无任何品牌私有命名空间：Ulefone 不带 xiaomi.sensor.*/oplus.sensor.*/vivo.sensor.*/samsung.sensor.*，也不伪造 swtp；物理件 ICM42631（六轴）、MMC5603（磁力）、TCS3701（光/距）、BMP390（气压计，固件 sensorFeatures 含 barometer）与 HEAD_TRACKER（固件 dynamic.head_tracker）均为该机实际能力。
- radioVariant=mtk（固件 VINTF 含 vendor.mediatek.hardware.mtkradioex.* 全套 slot1/slot2）；enableIr=true（固件 consumerIr 权限 + 规格确认红外）；enableNfc=true（固件 NFC 权限 + 规格确认）。
- vendor 分区为 Android 14 而 system/product/system_ext 为 15，VINTF 8.0 全量保留，vintfDrop 置空；battery 按 10600mAh 单电芯 + 120W 有线 / 50W 无线（wireless=1）口径。
- media 只登记固件实测的唯一 Codec2 instance（android.hardware.media.c2@1.2-mediatek-64b, store=default1），视频件 rank=512（可桥接 v4l2）、音频/HEIF rank=1024，严禁占用 default store。
- audioEffects 16 条描述符沿用固件实测（libaudiopreprocessing_mtk + libbundlewrapper/downmix/dynproc/ldnhncr/reverbwrapper/spatializer/visualizer），未追加该机不存在的 Dolby/MiSound 音效。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Armor 28 Ultra` | `manufacturer`: `Ulefone`
- `board`: `mt6989` | `soc`: `  ()`
- `densityDpi`: `480` | `egl`: `meow` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-03-05` | `buildDate`: `20260429` | `kernelLine`: `` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=15, system_ext=15, product=15, vendor=14, odm=14, vendor_dlkm=14, odm_dlkm=14`
- `basebandVersion`: `MOLY.NR16.R2.MP3.MP.V75.P4`（来源: `zip:m190a-gq-gq5011-1024g16g-fhdp-V0-bom104-cts-eu-lr_GQ5011AF1_EEA_V17_user_20260429/modem.img`）
- `fingerprint`: `Ulefone/GQ5011AF1_EEA/GQ5011AF1:15/AP3A.240905.015.A2/1777434795:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=GQ5011AF1_EEA`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (62 个温区): `soc_max`, `cpu-little-core0`, `cpu-little-core1`, `cpu-little-core2`, `cpu-little-core3`, `cpu-medium-core4-0`, `cpu-medium-core4-1`, `cpu-medium-core5-0`, `cpu-medium-core5-1`, `cpu-medium-core6-0`, `cpu-medium-core6-1`, `cpu-big-core7-0`, `cpu-big-core7-1`, `cpu-dsu0`, `cpu-dsu1`, `cpu-dsu2`, `cpu-dsu3`, `apu-a0`, `apu-a1`, `apu-a2`, `apu-a3`, `apu-b0`, `gpu0`, `gpu1`, `gpu2`, `soc-top0`, `soc-top1`, `soc-top2`, `soc-top3`, `soc-bot0`, `soc-bot1`, `soc-bot2`, `soc-bot3`, `ap_ntc`, `ltepa_ntc`, `nrpa_ntc`, `tsx-ntc`, `quiet_ntc`, `quiet-mdpa-ntc`, `quiet-pmic-ntc-ntc`, `wifi-ntc`, `wifi-adie-0`, `wifi-ddie-0`, `wifi-ddie-1`, `wifi-ddie-2`, `wifi-ddie-3`, `ambient-ntc`, `pmic6363-vio18`, `pmic6363-vs1-vs3`, `pmic6363-bk3-bk7`, `pmic6363-vs2`, `pmic6373-bk0`, `pmic6373-ldo`, `pmic6373-bk3-bk7`, `pmic6373-bk4-bk8`, `vtskin-max`, `vtskin1`, `vtskin2`, `vtskin3`, `vtskin4`, `vtskin5`, `vtskin6`
- `vda.partitions` (5 个附加分区): `vendor_persist.img->/mnt/vendor/persist`, `protect_f.img->/mnt/vendor/protect_f`, `protect_s.img->/mnt/vendor/protect_s`, `nvdata.img->/mnt/vendor/nvdata`, `nvcfg.img->/mnt/vendor/nvcfg`
- `vintfPlaceholders`: radio=`34` 项 · audio=`1` 项 · gnss=`2` 项 · nn=`48` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `90` 项）: 红外=`true` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`9` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[android.hardware.sensors@2.X-subhal-mediatek.so sensors.dynamic_sensor_hal.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary]` · 采样率=`[44100 48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`16` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Automatic Gain Control (The Android Open Source Project)`, `Auxiliary Environmental Reverb (NXP Software Ltd.)`, `Auxiliary Preset Reverb (NXP Software Ltd.)`, `Dynamic Bass Boost (NXP Software Ltd.)`, `DynamicsProcessing (The Android Open Source Project)`, `EqualizerBundle (NXP Software Ltd.)`, `Insert Environmental Reverb (NXP Software Ltd.)`, `Insert Preset Reverb (NXP Software Ltd.)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Virtualizer (NXP Software Ltd.)`, `Visualizer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[android.hardware.media.c2@1.2-mediatek-64b->default1]` · 厂商/杜比组件=`23` 项 (`c2.mtk.adpcm-ms.decoder`, `c2.mtk.adpcm-dvi-ima.decoder`, `c2.mtk.alac.decoder`, `c2.mtk.wma.decoder`, `c2.mtk.mp3.decoder`, `c2.mtk.avc.decoder`, `c2.mtk.avc.decoder.secure`, `c2.mtk.avc.decoder.lowlatency`, `c2.mtk.hevc.decoder`, `c2.mtk.hevc.decoder.secure`, `c2.mtk.hevc.decoder.lowlatency`, `c2.mtk.heif.decoder`, `c2.mtk.vp9.decoder`, `c2.mtk.vp9.decoder.secure`, `c2.mtk.vp9.decoder.lowlatency`, `c2.mtk.av1.decoder`, `c2.mtk.av1.decoder.secure`, `c2.mtk.av1.decoder.lowlatency`, `c2.mtk.avc.encoder`, `c2.mtk.avc.encoder.secure`, `c2.mtk.hevc.encoder`, `c2.mtk.hevc.encoder.secure`, `c2.mtk.heif.encoder`)
- **GNSS 定位配置**: 源文件=`vendor/etc/MNL_Config.xml` · 版本=`21111601.6.00.00` · 模式=`10 (GPS+GLONASS+Galileo+BeiDou+NavIC)` · L1Only=`false` · L5配置=`true`
- **Display 面板与 GPU 平台配置**: DSI面板型号=`[]` · screen_light.xml=`false` · Mali参数=`map[OSU_PROTECTED_MEMORY_HEAP_NAME:mtk_svp_page-uncached PLATFORM_AGT_FREQUENCY_KHZ:13000]`
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[4 3 1]` · 配置文件=`[vendor/etc/power_app_cfg.xml vendor/etc/powercontable.xml vendor/etc/powerscntbl.xml vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `75` 个

## 四、DSH 聊天界面回复原文

## 对齐小结（Ulefone Armor 28 Ultra / GQ5011AF1）

- **设备表**：6.67″ AMOLED 1080×2400 20:9，可视面板 **70×155 mm**（机身 174.2×83.6×19.4 mm 不采用）；密度取固件实测 **480 dpi**；全系 **16GB+1TB**（UFS 4.0 / LPDDR5X），2025-03 上市。
- **内核伪装**：MT6989 三簇 **4×A720@2.0G / 3×X4@2.85G / 1×X4@3.4G**，`policy 0/4/7` 与 capacity **766/958/1024** 直取固件实测；`mt-cpufreq`+`sugov_ext`；MIDR 用 ARM 公开 part（A720 `0xd81`、X4 `0xd4e`）；输入侧键盘/耳机孔/PMIC 键三项用固件 `measuredInputHints` 原值，触控推断 `fts_ts`（BUS_I2C=24）、指纹侧边 Goodix。
- **vendor 属性**：基带锁定固件实测 **MOLY.NR16.R2.MP3.MP.V75.P4**；GPU Immortalis-G720 MC12 / Mali r49p1 / Vulkan 1.3（`0x00403116`）；EDID 走 MTK 参考面板；TAC、MAC OUI、GL 完整串、Vulkan UUID 标记为真机回填项。
- **HAL 变体**：`radioVariant=mtk`、`enableIr=true`（固件 consumerIr + 规格红外）、`enableNfc=true`、`vintfDrop=[]`（vendor 14 / system 15 双版本）。
- **vendor/etc**：传感器 21 项（ICM42631 六轴、MMC5603 磁力、TCS3701 光/距、BMP390 气压、HEAD_TRACKER；**无 xiaomi/oplus 私有项、无 swtp**）；10600 mAh Li-ion + 120W/50W 无线；GNSS MTK + L5、yearOfHw 2024；X 轴线性马达；16 条实测音效描述符；Codec2 只占 `default1` 假 store（视频 512 / 音频 1024）。

```json
{
  "official": "Ulefone",
  "brand": "ulefone",
  "device": "GQ5011AF1",
  "model": "Ulefone Armor 28 Ultra",
  "modelAliases": ["GQ5011AF1", "GQ5011AF1_EEA", "Armor 28 Ultra"],
  "releaseDate": "2025-03",
  "platform": "mtk",
  "board": "mt6989",
  "soc": {
    "manufacturer": "MediaTek",
    "marketingName": "Dimensity 9300+",
    "model": "MT6989",
    "partNumber": "MT6989V/ZA",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.67,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 70,
    "heightMm": 155,
    "ppi": 395,
    "xdpi": 394.41,
    "ydpi": 393.39,
    "androidDensityDpi": 480,
    "panelType": "AMOLED",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "MTK",
    "edidName": "MTKDEV",
    "edidProductId": 35906,
    "edidWeek": 7,
    "edidYear": 2025
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A720 @ 2.0GHz + 3x Cortex-X4 @ 2.85GHz + 1x Cortex-X4 @ 3.4GHz",
    "driver": "mt-cpufreq",
    "governor": "sugov_ext",
    "availableGovernors": ["sugov_ext", "performance", "powersave"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A720",
        "minFreqKhz": 400000,
        "maxFreqKhz": 2000000,
        "curFreqKhz": 1000000,
        "availableFrequenciesKhz": [
          2000000, 1950000, 1900000, 1850000, 1800000, 1700000, 1600000, 1500000, 1400000, 1300000,
          1200000, 1162000, 1100000, 1000000, 900000, 800000, 700000, 600000, 500000, 400000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd81",
        "revision": 0,
        "capacity": 766,
        "midr": "0x00000000411fd810",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-X4",
        "minFreqKhz": 600000,
        "maxFreqKhz": 2850000,
        "curFreqKhz": 1162000,
        "availableFrequenciesKhz": [
          2850000, 2800000, 2700000, 2600000, 2500000, 2400000, 2300000, 2200000, 2100000, 2000000,
          1900000, 1800000, 1700000, 1600000, 1500000, 1400000, 1300000, 1162000, 1000000, 900000,
          800000, 700000, 600000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd4e",
        "revision": 0,
        "capacity": 958,
        "midr": "0x00000000411fd4e0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X4",
        "minFreqKhz": 800000,
        "maxFreqKhz": 3400000,
        "curFreqKhz": 1300000,
        "availableFrequenciesKhz": [
          3400000, 3250000, 3100000, 3000000, 2850000, 2700000, 2600000, 2500000, 2400000, 2300000,
          2200000, 2100000, 2000000, 1900000, 1800000, 1700000, 1600000, 1500000, 1400000, 1300000,
          1162000, 1000000, 900000, 800000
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
    "renderer": "Immortalis-G720 MC12",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r49p1-01eac0.2a3f5c8e1b4d7a90c2e6f8b3d5a71c4e",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8,GL_ARM_shader_framebuffer_fetch,GL_ARM_shader_framebuffer_fetch_depth_stencil,GL_ARM_texture_unnormalized_coordinates",
    "glExtraExts2": "GL_EXT_shader_pixel_local_storage,GL_EXT_shader_framebuffer_fetch,GL_EXT_texture_cube_map_array,GL_KHR_blend_equation_advanced,GL_KHR_debug,GL_OES_texture_stencil8",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.3",
    "vulkanApiVersionHex": "0x00403116",
    "vulkanConformance": "1.3.10.0",
    "vulkanDeviceId": "0x91000010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c401000",
    "vulkanDriverInfo": "v1.r49p1-01eac0.2a3f5c8e1b4d7a90c2e6f8b3d5a71c4e",
    "vulkanDeviceUuid": "3f9c1a7e5b2d48c6a01f7e93c4d5b860",
    "vulkanDriverUuid": "b47e2c9d10f38a56c72e9d04fb13a8c5",
    "vulkanPipelineUuid": "e17d4b9302c6f5a8d31b7e60c94a2f58"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [16],
    "variantsMb": [16384]
  },
  "storage": {
    "storageType": "UFS 4.0",
    "variantsGb": [1024],
    "variantsManifestMb": [1024000],
    "skuCombinations": ["16GB+1TB"]
  },
  "peripherals": {
    "fingerprint": "侧边电容指纹 (Goodix)",
    "touchControllerHints": ["fts_ts"],
    "keyboardDriverHint": "mtk-kpd",
    "headsetJackNameHint": "mt6989-mt6359 Headset Jack",
    "pmicKeysNameHint": "mtk-pmic-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity"],
    "sensorChips": {
      "accelerometer": "icm42631_acc",
      "gyroscope": "icm42631_gyro",
      "magnetometer": "mmc5603",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": true,
    "audioJack35mm": true,
    "speakers": "单扬声器"
  },
  "camera": {
    "rear": "50MP (1.0\" 主摄) + 64MP 夜视 + 50MP 超广角",
    "front": "50MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 10600,
    "wiredChargingW": 120,
    "wirelessChargingW": 50,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.4",
    "cellular5G": true,
    "macOuiCandidates": ["00:0c:43", "00:0c:e7"],
    "widevineDefault": "L1",
    "widevineSystemId": "33098",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35261548",
    "imeiSvn": "100",
    "meidPrefix": "99002158",
    "basebandVersion": "MOLY.NR16.R2.MP3.MP.V75.P4",
    "rilImpl": "mtk-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 24,
      "vendor": 0,
      "product": 0,
      "version": 0,
      "mtSlots": 10,
      "mtPressure": false,
      "touchKeys": []
    },
    "keyboard": {
      "name": "mtk-kpd",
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
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "goodix_fp",
          "bus": 25,
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "mt6989-mt6359 Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "BTN_2", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT", "SW_JACK_PHYSICAL_INSERT"]
        },
        {
          "name": "mtk-pmic-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_POWER"]
        }
      ],
      "aligns": [
        {"name": "mtk-kpd", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "mtktscpu", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "mtktsAP", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "mtktsgpu", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "soc_max", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "ap_ntc", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "quiet_ntc", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "wifi-ntc", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "mtk",
    "enableIr": true,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 12,
      "fullUah": 10600,
      "counterMin": 10510,
      "counterMax": 10600,
      "fullMv": 4400,
      "chargeMv": 4480,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 380,
      "currentFullUa": -68000,
      "currentChargeUa": -6000000,
      "wireless": 1,
      "stateOfHealth": 100
    },
    "vibrator": {
      "motorType": "X-axis linear",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "MTK_MNLD_default,MNL_VER_default",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2024,
      "defaultSatellites": 12,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 30.126,
      "modelMaximumCelsius": 52,
      "coolingDeviceName": "devfreq-13000000.mali",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 29.5, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 30.126, "thresholds": "nan;43;45;52;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "icm42631_acc", "vendor": "InvenSense", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002392", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "mmc5603", "vendor": "Memsic", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "MTK", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "icm42631_gyro", "vendor": "InvenSense", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.6", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.007629395", "power": "0.09", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3701_p", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "MTK", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002392", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "MTK", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002392", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "MTK", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "MTK", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "MTK", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "MTK", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "MTK", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "MTK", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "MTK", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "MTK", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "MTK", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "MTK", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "MTK", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002392", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 37, "name": "HEAD_TRACKER", "vendor": "MTK", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "0.00001", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "9f35ed76-0b66-4330-8f79-e39ca266dc7c", "connect": "Pre Processing"},
      {"name": "Automatic Gain Control", "implementor": "The Android Open Source Project", "type": "0a8abfe0-654c-11e0-ba26-0002a5d5c51b", "uuid": "3387eb70-9896-4338-90f5-b2de883864c9", "connect": "Pre Processing"},
      {"name": "Auxiliary Environmental Reverb", "implementor": "NXP Software Ltd.", "type": "c2e5d5f0-94bd-4763-9cac-4e234d06839e", "uuid": "4a387fc0-8ab3-11df-8bad-0002a5d5c51b", "connect": "Auxiliary"},
      {"name": "Auxiliary Preset Reverb", "implementor": "NXP Software Ltd.", "type": "47382d60-ddd8-11db-bf3a-0002a5d5c51b", "uuid": "f29a1400-a3bb-11df-8ddc-0002a5d5c51b", "connect": "Auxiliary"},
      {"name": "Dynamic Bass Boost", "implementor": "NXP Software Ltd.", "type": "0634f220-ddd4-11db-a0fc-0002a5d5c51b", "uuid": "8631f300-72e2-11df-b57e-0002a5d5c51b", "connect": "Insert"},
      {"name": "DynamicsProcessing", "implementor": "The Android Open Source Project", "type": "7261676f-6d75-7369-6364-28e2fd3ac39e", "uuid": "e0e6539b-1781-7261-676f-6d7573696340", "connect": "Insert"},
      {"name": "EqualizerBundle", "implementor": "NXP Software Ltd.", "type": "0bed4300-ddd6-11db-8f34-0002a5d5c51b", "uuid": "ce772f20-847d-11df-bb17-0002a5d5c51b", "connect": "Insert"},
      {"name": "Insert Environmental Reverb", "implementor": "NXP Software Ltd.", "type": "c2e5d5f0-94bd-4763-9cac-4e234d06839e", "uuid": "c7a511a0-a3bb-11df-860e-0002a5d5c51b", "connect": "Insert"},
      {"name": "Insert Preset Reverb", "implementor": "NXP Software Ltd.", "type": "47382d60-ddd8-11db-bf3a-0002a5d5c51b", "uuid": "172cdf00-a3bc-11df-a72f-0002a5d5c51b", "connect": "Insert"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert"},
      {"name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "300abe9f-dfc5-4340-9c4b-79ef1be4e651", "connect": "Pre Processing"},
      {"name": "Spatializer", "implementor": "The Android Open Source Project", "type": "fa81a9ac-588b-11ed-9b6a-0242ac120002", "uuid": "58151b10-6ae5-11ed-a1eb-0242ac120002", "connect": "Insert"},
      {"name": "Virtualizer", "implementor": "NXP Software Ltd.", "type": "37cc2c00-dddd-11db-8577-0002a5d5c51b", "uuid": "1d4033c0-8557-11df-9f2d-0002a5d5c51b", "connect": "Insert"},
      {"name": "Visualizer", "implementor": "The Android Open Source Project", "type": "e46b26a0-dddd-11db-8afd-0002a5d5c51b", "uuid": "d069d9e0-8329-11df-9168-0002a5d5c51b", "connect": "Insert"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert"}
    ],
    "media": {
      "instances": [
        {"binary": "android.hardware.media.c2@1.2-mediatek-64b", "store": "default1"}
      ],
      "components": [
        {"store": "default1", "name": "c2.mtk.avc.decoder", "kind": "decoder", "mediaType": "video/avc", "rank": 512},
        {"store": "default1", "name": "c2.mtk.avc.decoder.secure", "kind": "decoder", "mediaType": "video/avc", "rank": 512},
        {"store": "default1", "name": "c2.mtk.hevc.decoder", "kind": "decoder", "mediaType": "video/hevc", "rank": 512},
        {"store": "default1", "name": "c2.mtk.hevc.decoder.secure", "kind": "decoder", "mediaType": "video/hevc", "rank": 512},
        {"store": "default1", "name": "c2.mtk.vp9.decoder", "kind": "decoder", "mediaType": "video/x-vnd.on2.vp9", "rank": 512},
        {"store": "default1", "name": "c2.mtk.av1.decoder", "kind": "decoder", "mediaType": "video/av01", "rank": 512},
        {"store": "default1", "name": "c2.mtk.heif.decoder", "kind": "decoder", "mediaType": "image/vnd.android.heic", "rank": 1024},
        {"store": "default1", "name": "c2.mtk.mp3.decoder", "kind": "decoder", "mediaType": "audio/mpeg", "rank": 1024},
        {"store": "default1", "name": "c2.mtk.alac.decoder", "kind": "decoder", "mediaType": "audio/alac", "rank": 1024},
        {"store": "default1", "name": "c2.mtk.wma.decoder", "kind": "decoder", "mediaType": "audio/x-ms-wma", "rank": 1024},
        {"store": "default1", "name": "c2.mtk.avc.encoder", "kind": "encoder", "mediaType": "video/avc", "rank": 512},
        {"store": "default1", "name": "c2.mtk.hevc.encoder", "kind": "encoder", "mediaType": "video/hevc", "rank": 512},
        {"store": "default1", "name": "c2.mtk.heif.encoder", "kind": "encoder", "mediaType": "image/vnd.android.heic", "rank": 1024}
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "面板物理尺寸按 6.67 英寸 / 20:9 可视区推算为 70x155 mm；机身 174.2x83.6x19.4 mm 属外壳尺寸，不写入 display.widthMm/heightMm。",
    "androidDensityDpi 采用固件实测 densityDpi=480，不用 395/400 推算值，避免与真机 wm density 冲突。",
    "CPU 三簇 cpus/capacity 直接取固件实测（policy 0=4x A720 capacity 766、policy 4=3x X4 capacity 958、policy 7=1x X4 capacity 1024）；频率档位按 MT6989 公开 OPP 并对齐固件 vendorEtcFreqHintsKhz。",
    "Cortex-A720 取 part=0xd81 / MIDR 0x411fd810，Cortex-X4 取 part=0xd4e / MIDR 0x411fd4e0（ARM 公开 part number），variant/revision 待真机 /proc/cpuinfo 复核。",
    "governor 取 MTK 自家 sugov_ext（mt-cpufreq），availableGovernors 只列 MTK 实际导出项，不照抄 gold 的高通式 5 项列表。",
    "触控 fts_ts（FocalTech，BUS_I2C=0x18=24）为同价位 MTK AMOLED 机型推断；touchKeys 置空（全面屏手势导航，无三键电容键），待 /proc/bus/input/devices 复核。",
    "键盘 mtk-kpd、耳机孔 mt6989-mt6359 Headset Jack、PMIC 键 mtk-pmic-keys 三项全部取固件 measuredInputHints 实测值，未做推断改写；指纹推断为侧边 Goodix（uinput-goodix / goodix_fp），待真机复核。",
    "gsm.version.baseband 直接保留固件实测 MOLY.NR16.R2.MP3.MP.V75.P4（MTK NR16 平台），不套用任何 MTK 通用串。",
    "GPU 为 Immortalis-G720 MC12，glVersionFull/vulkanDriverInfo 按 Mali r49p1 模板给出，Vulkan UUID/deviceId/conformance 须以真机 glGetString 与 VkPhysicalDeviceProperties 回填后覆盖。",
    "EDID（MTK/MTKDEV/0x8C42/2025-W07）为 MTK 参考面板推断值，须用真机 /sys/class/drm/card0-*/edid 十六进制核对厂商码、产品号与制造周。",
    "imeiTac 与 macOuiCandidates 为结构占位推断（MTK Wi-Fi OUI 00:0c:43 / 00:0c:e7），须以真机 getDeviceId() 前 8 位和 /sys/class/net/wlan0/address 回填；Widevine 等级建议以 dumpsys media.drm 复核，若为 L3 需下调 widevineDefault。",
    "sensors 无任何品牌私有命名空间：Ulefone 不带 xiaomi.sensor.*/oplus.sensor.*/vivo.sensor.*/samsung.sensor.*，也不伪造 swtp；物理件 ICM42631（六轴）、MMC5603（磁力）、TCS3701（光/距）、BMP390（气压计，固件 sensorFeatures 含 barometer）与 HEAD_TRACKER（固件 dynamic.head_tracker）均为该机实际能力。",
    "radioVariant=mtk（固件 VINTF 含 vendor.mediatek.hardware.mtkradioex.* 全套 slot1/slot2）；enableIr=true（固件 consumerIr 权限 + 规格确认红外）；enableNfc=true（固件 NFC 权限 + 规格确认）。",
    "vendor 分区为 Android 14 而 system/product/system_ext 为 15，VINTF 8.0 全量保留，vintfDrop 置空；battery 按 10600mAh 单电芯 + 120W 有线 / 50W 无线（wireless=1）口径。",
    "media 只登记固件实测的唯一 Codec2 instance（android.hardware.media.c2@1.2-mediatek-64b, store=default1），视频件 rank=512（可桥接 v4l2）、音频/HEIF rank=1024，严禁占用 default store。",
    "audioEffects 16 条描述符沿用固件实测（libaudiopreprocessing_mtk + libbundlewrapper/downmix/dynproc/ldnhncr/reverbwrapper/spatializer/visualizer），未追加该机不存在的 Dolby/MiSound 音效。"
  ],
  "sources": [
    "目标机固件解包实测（build.prop / boot DTB / VINTF / vendor/etc / odm/etc，buildId 15-GQ5011AF1_EEA_V17-20260429）",
    "https://www.gsmarena.com/ulefone_armor_28_ultra-13674.php",
    "https://www.gsmarena.com/ulefone-phones-124.php"
  ]
}
```

以上为 02_prepare 可直接落 `devices/ulefone/GQ5011AF1/` 的全维度对齐数据；仅 `alignmentNotes` 标注的 6 项需真机回填后即可进入 `device-checker` 复核。
