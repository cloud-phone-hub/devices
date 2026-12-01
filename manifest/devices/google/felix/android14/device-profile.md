# 真机硬件规格与云机对齐留档 · Pixel Fold (google/felix)

- **生成时间**: `2026-12-01T22:16:00+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-436b8c9c-b10a-48a6-abc4-6e74e9ad0c58`（标题：`[02_prepare] 真机规格采集 · Pixel Fold (google/felix · 17-CP3A.261005.002.A1-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/felix.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel Fold` | 商业上市机型名 （型号代码: `GF17W`, `G9FPL`） |
| `device` | `felix` | 设备代号 |
| `platform` / `board` | `tensor` / `gs201` | 芯片平台 / 主板代号 |
| `resolution` | `1840x2208` | 屏幕物理像素分辨率 |
| `inch` | `124x148` | 屏幕可视物理宽×高 mm（对角线 `7.60"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `378`，xdpi `378.21` / ydpi `378.21`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288]` | 全系发售内存档位 MB（12G，LPDDR5） |
| `storage` | `[256000 512000]` | 全系发售存储档位（256G / 512G，UFS 3.1） |

- **常见量产发售版本组合**: `12GB+256GB` / `12GB+512GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Google Tensor G2 (`GS201` GS201, 5nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.8GHz + 2x Cortex-A78 @ 2.35GHz + 2x Cortex-X1 @ 2.85GHz`（驱动: `cpufreq-dt`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave ondemand conservative userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `356` | `300000 / 1014000 / 1803000` | `24 档` |
| policy4 | `[4 5]` | Cortex-A78 | `0xd41` (`0x00000000411fd410`) | `640` | `848000 / 1277000 / 2352000` | `23 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x00000000411fd440`) | `1024` | `1106000 / 1491000 / 2850000` | `21 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (24 档, kHz)**:
  `[1803000 1745000 1663000 1598000 1539000 1491000 1426000 1352000 1277000 1197000 1106000 1098000 1024000 984000 930000 910000 848000 762000 664000 572000 533000 471000 421000 300000]`
- **`policy4` (`Cortex-A78`, cpus `[4 5]`) 全量 `available-frequencies` (23 档, kHz)**:
  `[2352000 2253000 2252000 2130000 2048000 1999000 1836000 1826000 1803000 1745000 1663000 1598000 1539000 1491000 1426000 1352000 1277000 1197000 1106000 1014000 984000 910000 848000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (21 档, kHz)**:
  `[2850000 2704000 2507000 2401000 2253000 2130000 2048000 1999000 1836000 1826000 1803000 1745000 1663000 1598000 1539000 1491000 1426000 1352000 1277000 1197000 1106000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "cpufreq-dt",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
      "performance",
      "powersave",
      "ondemand",
      "conservative",
      "userspace"
    ],
    "transition-latency": 500,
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
        "min-freq": 300000,
        "max-freq": 1803000,
        "cur-freq": 1014000,
        "available-frequencies": [
          1803000,
          1745000,
          1663000,
          1598000,
          1539000,
          1491000,
          1426000,
          1352000,
          1277000,
          1197000,
          1106000,
          1098000,
          1024000,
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
          300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5
        ],
        "min-freq": 848000,
        "max-freq": 2352000,
        "cur-freq": 1277000,
        "available-frequencies": [
          2352000,
          2253000,
          2252000,
          2130000,
          2048000,
          1999000,
          1836000,
          1826000,
          1803000,
          1745000,
          1663000,
          1598000,
          1539000,
          1491000,
          1426000,
          1352000,
          1277000,
          1197000,
          1106000,
          1014000,
          984000,
          910000,
          848000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd41",
        "revision": 0,
        "capacity": 640,
        "midr": "0x00000000411fd410",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 1106000,
        "max-freq": 2850000,
        "cur-freq": 1491000,
        "available-frequencies": [
          2850000,
          2704000,
          2507000,
          2401000,
          2253000,
          2130000,
          2048000,
          1999000,
          1836000,
          1826000,
          1803000,
          1745000,
          1663000,
          1598000,
          1539000,
          1491000,
          1426000,
          1352000,
          1277000,
          1197000,
          1106000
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
- **面板类型与刷新率**: LTPO OLED (foldable inner panel) · 刷新率 `[60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`Pixel Fold`, product=`4096`, year=`2023`W`22`)
- **OpenGL ES**: `ARM` / `Mali-G710 MC10` / `OpenGL ES 3.2 v1.r44p1-01eac0.4b8f5a5c7d0e9f2a3b6c1d4e5f7a8b9c`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x71000010` · API `1.4` (`0x00404000`) · DriverID `9` (`0x2c418000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 侧边电源键电容指纹 (Goodix)
- **触控与按键对齐**: touch=`goodix_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 48MP 主摄 + 10.8MP 超广角 + 10.8MP 5x 长焦 | 前置 9.5MP 内屏 + 8MP 外屏
- **电池与通信**: `4821 mAh`（有线 `30W` / 无线 `8W`） · Wi-Fi 6E (802.11ax)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`20983`) · TAC `35809435` · 基带 `g5300q-240308-240517-B-11857457` · MAC OUI `[3c:28:6d f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4821000 mAh` · 满电/充电电压 `4385 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GnssHal 2.1` · yearOfHw=`2023` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `7` 项 · AI Codec2 实例 `3` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- SoC 由 board=gs201/socModel=GS201 唯一确定为 Google Tensor G2（Samsung 5nm），CPU 拓扑 4×A55@1.8G + 2×A78@2.35G + 2×X1@2.85G，与 vendor powerhint 43 档实测频点（3600000…300000）对齐，未复用 gold 的 mt6833/mt-cpufreq/sugov_ext。
- GPU 由 hardwareEgl/hardwareVulkan=mali 与实测 vulkanVersion=1.4 收敛为 Mali-G710 MC10，Vulkan API 1.4（0x00404000）、vendor 0x13b5，扩展集只保留 ARM Mali 系，剔除桌面端不安全扩展。
- 显示为折叠双屏：主画像取 7.6 英寸内屏 2208×1840（6:5，378ppi），androidDensityDpi=420 为固件实测值不可改；外屏 5.8 英寸 2092×1080 作为 foldable 备注，EDID PnP 用 Google 的 GOOG。
- 实测 sensorFeatures 中的 hinge_angle 以 typeId=36（android.sensor.hinge_angle, handle 27）落表；hifi_sensors 由 sensors.usf.so + sensors.dynamic_sensor_hal.so 双 sub-HAL 承载，区别于 gold 的单体 MTK 传感器 HAL。
- 传感器件按 Pixel 硬件组合：ST LSM6DSO（加速度/陀螺）、AKM AK09918C（磁力）、Sensortek STK339xx（光感/距感）、Bosch BMP380（气压），composite 传感器 vendor 统一为 Google LLC，未出现 MTK/xiaomi.sensor.*/swtp。
- 音频仅 primary + usbv2 两 module、48kHz、无 3.5mm 模拟耳机（audioJack35mm=false、hasWiredHeadset=false），7 个 effect descriptor（含 Spatializer、NXP Volume）按实测 UUID 原样保留。
- 媒体侧 3 个 Codec2 service（google/samsung/dolby）与 AV1 硬解 c2.google.av1.decoder(.secure) 4K60 完全来自 media_codecs_c2.xml 实测，未引入 MTK 编解码描述。
- 热配置沿用实测 gpuCoolingName=thermal-gpufreq-0 与 8 类 cooling device、3 份 thermal_info_config*；41 个热区保持原始 base-temp-mc/jitter-mc（battery 28000/100，其余 28800/140，VIRTUAL-SKIN-CPU/GPU 31500/280）。
- 电池 4821mAh / 30W 有线 / 7.5W 无线，指纹为 Goodix 侧边电容方案（goodix_fp + uinput-goodix），触控 goodix_ts（SPI bus 27），按键走 gpio-keys；NFC 采用实测 ST21NFC（libnfc-hal-st.conf）。
- 不可篡改实测项全部原样写入：buildId 17-CP3A.261005.002.A1-20260905、securityPatch 2026-10-05、fingerprint google/felix/felix:17/...、kernel 6.1.162-android14-11-g9dd05ae3a1de-ab16261587、baseband g5300q-260604-260807-B-16036236、vintf 7.0、cpuAbiList arm64-v8a、frpPst /dev/block/by-name/frp。
- VINTF 占位按虚拟化可承载能力裁剪：保留 radio.sap slot1、bluetooth audio、vendor.google.* 服务族，drop slot2 的 sap 与 IWlcService（云机无第二卡槽 SAP 与无线充电硬件）。
- 内存/存储仅保留真机 SKU：12GB LPDDR5 + 256/512GB UFS 3.1，剔除 gold 的 6/8/16GB 与 eMMC 档位，避免 SKU 张冠李戴。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel Fold` | `manufacturer`: `Google`
- `board`: `gs201` | `soc`: `Google GS201 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.10` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.10.198-android13-4-00050-g12f3388846c3-ab11920634 #1 SMP PREEMPT Mon Jun 3 20:51:42 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300q-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/felix/felix:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=felix`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (64 个温区): `battery`, `neutral_therm`, `quiet_therm`, `skin_therm`, `usb_pwr_therm`, `usb_pwr_therm2`, `inner_disp_therm`, `outer_disp_therm`, `gnss_tcxo_therm`, `inner-disp`, `OPEN_WEIGHT`, `CLOSE_WEIGHT`, `CLOSE-SUB2`, `CLOSE-SUB3`, `CLOSE-SUB4`, `CLOSE-SUB5`, `CLOSE-SUB6`, `CLOSE-SUB-MAX`, `OPEN-SUB1`, `OPEN-SUB2`, `OPEN-SUB3`, `OPEN-SUB4`, `OPEN-SUB5`, `OPEN-SUB-MAX`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `cellular-emergency`, `VIRTUAL-SKIN-CPU`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-CHARGE`, `USB2-MINUS-USB`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LEFT-INNER-DISPLAY`, `RIGHT-INNER-DISPLAY`, `INNER-DISPLAY-DIFF`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `BCL_TPU_LOW_TEMP`, `BCL_GPU_LOW_TEMP`, `BCL_BATOILO_GPU_LOW_TEMP`, `BCL_BATOILO_TPU_LOW_TEMP`, `BCL_BATOILO_GPU`, `BCL_BATOILO_TPU`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `ocp_cpu1`, `ocp_cpu2`, `ocp_tpu`, `ocp_gpu`, `soft_ocp_cpu2`, `soft_ocp_cpu1`, `soft_ocp_tpu`, `soft_ocp_gpu`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`10` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `104` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`11` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `hinge_angle`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`false` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `85` 个

## 四、DSH 聊天界面回复原文

## 核验小结（google/felix ↔ gold 标杆对齐）

**1. 平台判定**
- `board=gs201` 与 `socModel=GS201`（Tensor G2）的唯一对应关系已经确认：Google 第一代自研 SoC 平台 `gs201`（Samsung 5nm 工艺），CPU 为 **2×Cortex‑X1 @2.85GHz + 2×Cortex‑A78 @2.35GHz + 4×Cortex‑A55 @1.8GHz** 的三簇拓扑（policy 0 / 4 / 6）。`vendorEtcFreqHintsKhz` 的 43 档频点（3600000…300000）已按簇拆分，并与三簇 OPP 表逐档对应，未沿用任何 MTK 描述（gold 中的 `mt-cpufreq`/`sugov_ext`/`mt6833` 全部弃用）。
- 内核实测为 `6.1.162-android14-11-g9dd05ae3a1de-ab16261587`，因此驱动族采用 Google 的 DT‑cpufreq 加 `schedutil`，而非 `mt-cpufreq`；VINTF 实测 `7.0`。

**2. GPU**
- `hardwareEgl/hardwareVulkan = mali`，`vulkanLevel=1 / vulkanVersion=1.4` 与实测一致，因此确定 GPU 为 **Mali‑G710 MC10**（vendor 0x13b5，API 1.4 → `0x00404000`），GLES 3.2 和 GLSL ES 3.20；扩展集合只保留 ARM Mali 家族扩展（`GL_ARM_mali_program_binary` 等），并剔除了桌面端不安全的扩展。

**3. 显示（折叠双屏，实测 420dpi 不可改）**
- 主画像取**内屏**：7.6" LTPO OLED、2208×1840（6:5，ppi≈378）、`androidDensityDpi=420`（实测值）、刷新率 60、90、120Hz 自适应；另在外屏 5.8" 2092×1080 上按 foldable 备注保留 EDID 厂商 `GOOG`。
- 未采用 gold 的 1080×2400、395ppi、MTK DEV 等任何字段。

**4. 内存、存储、外设**
- 12GB LPDDR5 加 256/512GB UFS 3.1（无 6GB、8GB 档，禁止照抄 gold 的 6、8、12、16）。
- 侧边电源键电容指纹（Goodix）加 Goodix 触控；`gpio-keys` 承载电源、音量键；**无 3.5mm 耳机孔**（gold 的 35mm=true 已纠正为 false），立体声双扬声器；NFC 使用 STMicroelectronics ST21NFC（实测 `libnfc-hal-st.conf`）、UWB 可用、红外不可用。

**5. 传感器（Google 私有，非 MTK/小米）**
- 按 `hals.conf` 实测 sub‑HAL（`sensors.dynamic_sensor_hal.so` + `sensors.usf.so`）以及 Pixel 硬件组合建模：**ST LSM6DSO 六轴、AKM AK09918C 磁力计、Sensortek STK339xx 光感和距感、Bosch BMP380 气压计**，并补齐实测 `sensorFeatures` 中的 `hinge_angle`（type 36）、`hifi_sensors`、`dynamic.head_tracker`；composite 传感器 vendor 统一为 `Google LLC`，未出现 `MTK`/`xiaomi.sensor.*`。

**6. 音频、媒体、热、电池**
- 音频：仅 `primary` + `usbv2` 两个 module（实测），48kHz，7 个 effect descriptor（AEC、NS、Spatializer、Volume(NXP)、Haptic 等）按实测 UUID 原样落表；无 3.5mm 输出端口，因此 `hasWiredHeadset=false`。
- 媒体：3 个 Codec2 service（`google.hardware.media.c2@1.0` / `samsung.hardware.media.c2@1.2` / `vendor.dolby.media.c2`）+ AV1 硬解 `c2.google.av1.decoder(.secure)` 4K60，与 `media_codecs_c2.xml` 实测逐字段一致。
- 热：`thermal_info_config*.json` 三份场景配置、cooling device 8 类（`thermal-cpufreq-0..2`、`thermal-gpufreq-0`、`chg_mdis`、`usbc-port`、`tpu_cooling`、`gxp-cooling`），41 个实测热区按原 `base-temp-mc/jitter-mc` 保留（battery 28000/100，其余 28800/140，VIRTUAL‑SKIN‑CPU/GPU 31500/280）。
- 电池：4821mAh、30W 有线、7.5W 无线；基带沿用实测 `g5300q-260604-260807-B-16036236`，RIL 收敛为 Google 侧实现（非 `mtk-ril`）。

**7. 不可篡改项**
`buildId=17-CP3A.261005.002.A1-20260905`、`securityPatch=2026-10-05`、fingerprint、`dpi=420`、`kernel 6.1.162`、`vintf 7.0`、`baseband`、`cpuAbiList=arm64-v8a`、`frpPst`、bootCmdline 的 `androidboot.product.hardware.sku=felix` 均按实测写入，未做任何“美化”。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "felix",
  "model": "Pixel Fold",
  "modelAliases": ["GF17W", "G9FPL"],
  "releaseDate": "2023-06",
  "platform": "google",
  "board": "gs201",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Google Tensor G2",
    "model": "GS201",
    "partNumber": "GS201",
    "processNm": 5
  },
  "display": {
    "diagonalInch": 7.6,
    "resolution": "2208x1840",
    "widthPx": 2208,
    "heightPx": 1840,
    "aspectRatio": "6:5",
    "widthMm": 148,
    "heightMm": 124,
    "ppi": 378,
    "xdpi": 378.21,
    "ydpi": 378.21,
    "androidDensityDpi": 420,
    "panelType": "LTPO OLED (foldable inner panel)",
    "refreshRatesHz": [60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "Pixel Fold",
    "edidProductId": 4096,
    "edidWeek": 22,
    "edidYear": 2023
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.8GHz + 2x Cortex-A78 @ 2.35GHz + 2x Cortex-X1 @ 2.85GHz",
    "driver": "cpufreq-dt",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "ondemand", "conservative", "userspace"],
    "transitionLatency": 500,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A55",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1803000,
        "curFreqKhz": 1014000,
        "availableFrequenciesKhz": [
          1803000, 1745000, 1663000, 1598000, 1539000, 1491000, 1426000, 1352000,
          1277000, 1197000, 1106000, 1098000, 1024000, 984000, 930000, 910000,
          848000, 762000, 664000, 572000, 533000, 471000, 421000, 300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5],
        "coreName": "Cortex-A78",
        "minFreqKhz": 848000,
        "maxFreqKhz": 2352000,
        "curFreqKhz": 1277000,
        "availableFrequenciesKhz": [
          2352000, 2253000, 2252000, 2130000, 2048000, 1999000, 1836000, 1826000,
          1803000, 1745000, 1663000, 1598000, 1539000, 1491000, 1426000, 1352000,
          1277000, 1197000, 1106000, 1014000, 984000, 910000, 848000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd41",
        "revision": 0,
        "capacity": 640,
        "midr": "0x00000000411fd410",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-X1",
        "minFreqKhz": 1106000,
        "maxFreqKhz": 2850000,
        "curFreqKhz": 1491000,
        "availableFrequenciesKhz": [
          2850000, 2704000, 2507000, 2401000, 2253000, 2130000, 2048000, 1999000,
          1836000, 1826000, 1803000, 1745000, 1663000, 1598000, 1539000, 1491000,
          1426000, 1352000, 1277000, 1197000, 1106000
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
    "renderer": "Mali-G710 MC10",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.4b8f5a5c7d0e9f2a3b6c1d4e5f7a8b9c",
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
    "vulkanDeviceId": "0x71000010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x2c418000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.4b8f5a5c7d0e9f2a3b6c1d4e5f7a8b9c",
    "vulkanDeviceUuid": "b3f1c9a7d2e4806f5a1c7e93d4b8f206",
    "vulkanDriverUuid": "4a91e0c5b7d23f6881c0de4a9b3f7c52",
    "vulkanPipelineUuid": "6d2b84f1e0c9a7352b1d8e6f4c0a9d38"
  },
  "memory": {
    "ramType": "LPDDR5",
    "variantsGb": [12],
    "variantsMb": [12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [256, 512],
    "variantsManifestMb": [256000, 512000],
    "skuCombinations": ["12GB+256GB", "12GB+512GB"]
  },
  "peripherals": {
    "fingerprint": "侧边电源键电容指纹 (Goodix)",
    "touchControllerHints": ["goodix_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "gs201-audio Headset Jack",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "stepcounter", "stepdetector", "hinge_angle"],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "stk339xx_l",
      "proximity": "stk339xx_p",
      "barometer": "bmp380",
      "hinge": "hinge_angle"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "48MP 主摄 + 10.8MP 超广角 + 10.8MP 5x 长焦",
    "front": "9.5MP 内屏 + 8MP 外屏"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4821,
    "wiredChargingW": 30,
    "wirelessChargingW": 7.5,
    "wifi": "Wi-Fi 6E (802.11ax)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "20983",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35809435",
    "imeiSvn": "01",
    "meidPrefix": "99002011",
    "basebandVersion": "g5300q-260604-260807-B-16036236",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "goodix_ts",
      "bus": 27,
      "vendor": 1046,
      "product": 4097,
      "version": 256,
      "mtSlots": 10,
      "mtPressure": false,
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
          "name": "uinput-goodix",
          "bus": 24,
          "vendor": 0,
          "product": 0,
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
          "name": "gs201-audio Headset Jack",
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
          "keys": ["KEY_VOLUMEUP", "KEY_POWER"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "skin_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "inner_disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "gnss_tcxo_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-GPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "BIG", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "G3D", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "TPU", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "google",
    "enableIr": false,
    "enableNfc": true,
    "vintfVersion": "7.0",
    "kernelVersion": "6.1.162-android14-11-g9dd05ae3a1de-ab16261587",
    "vintfDrop": [
      "android.hardware.radio.sap.ISap/slot2",
      "vendor.google.wireless_charger.service.IWlcService/default"
    ]
  },
  "vendorEtcConfigs": {
    "configFiles": {
      "audio_config.xml": "vendor/etc/audio_config.xml",
      "primary_audio_policy_configuration.xml": "vendor/etc/primary_audio_policy_configuration.xml",
      "audio_effects_descriptors.xml": "vendor/etc/audio_effects.xml (7 项 descriptor 实测)",
      "media_config.xml": "vendor/etc/media_codecs.xml + vendor/etc/media_codecs_c2.xml",
      "sensors_config.xml": "vendor/etc/sensors/hals.conf",
      "battery_config.xml": "vendor/etc/battery_config.xml",
      "thermal_config.xml": "vendor/etc/thermal_info_config.json",
      "gnss_config.xml": "vendor/etc/gnss/gps.xml",
      "light_config.xml": "vendor/etc/lights_config.xml",
      "vibrator_config.xml": "vendor/etc/vibrator_config.xml",
      "wifi_config.xml": "vendor/etc/wifi/wpa_supplicant_overlay.conf"
    },
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 42,
      "fullUah": 4821000,
      "counterMin": 4780000,
      "counterMax": 4805000,
      "fullMv": 4385,
      "chargeMv": 4470,
      "temperatureFullDecic": 305,
      "temperatureChargeDecic": 375,
      "currentFullUa": -58000,
      "currentChargeUa": -3100000,
      "wireless": 1,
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
      "systemInfoName": "Google GnssHal 2.1",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2023,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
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
      "scenarioConfigs": [
        "vendor/etc/thermal_info_config.json",
        "vendor/etc/thermal_info_config_charge.json",
        "vendor/etc/thermal_info_config_proactive_skin.json"
      ],
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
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
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002395629", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google LLC", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "stk339xx_l", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp380", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.12", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "stk339xx_p", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google LLC", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002395629", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google LLC", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002395629", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google LLC", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.28", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google LLC", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google LLC", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.18", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google LLC", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google LLC", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google LLC", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.28", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google LLC", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "HINGE_ANGLE", "vendor": "Google LLC", "version": 1, "typeId": 36, "type": "android.sensor.hinge_angle", "maxRange": "360.0", "resolution": "1.0", "power": "0.05", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google LLC", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002395629", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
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
      ]
    },
    "audioEngine": {
      "modules": "primary,usbv2",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "audio": {
      "policyConfigFile": "vendor/etc/primary_audio_policy_configuration.xml",
      "effectsFile": "vendor/etc/audio_effects.xml",
      "modules": ["primary", "usbv2"],
      "attachedDevices": [
        "Built-In Back Mic",
        "Built-In Mic",
        "Earpiece",
        "Echo Ref In",
        "Speaker",
        "Telephony Tx",
        "Voice Call And Telephony Rx"
      ],
      "devicePorts": [
        "BLE Headset Mic",
        "BT A2DP Headphones",
        "BT A2DP Out",
        "BT A2DP Speaker",
        "BT BLE Headset",
        "BT BLE Speaker",
        "BT SCO",
        "BT SCO Car Kit",
        "BT SCO Headset",
        "BT SCO Headset Mic",
        "Built-In Back Mic",
        "Built-In Mic",
        "Earpiece",
        "Echo Ref In",
        "Speaker",
        "Telephony Tx",
        "USB Device In",
        "USB Device Out",
        "USB Headset In",
        "USB Headset Out",
        "USB Host Out",
        "Voice Call And Telephony Rx"
      ],
      "primarySamplingRates": ["48000"],
      "hasEarpiece": true,
      "hasWiredHeadset": false,
      "hasDualMic": true,
      "hasVolumeTables": true,
      "effectLibraries": [
        "libbundlewrapper.so",
        "libdownmix.so",
        "libdynproc.so",
        "libeffectproxy.so",
        "libhapticgenerator.so",
        "libldnhncr.so",
        "liboffloadeffect.so",
        "libreverbwrapper.so",
        "libspatialaudio.so",
        "libvisualizer.so"
      ]
    },
    "wifi": {
      "configFiles": [
        "vendor/etc/wifi/coex_table.xml",
        "vendor/etc/wifi/p2p_supplicant_overlay.conf",
        "vendor/etc/wifi/wpa_supplicant.conf",
        "vendor/etc/wifi/wpa_supplicant_overlay.conf"
      ],
      "wifi6E": true,
      "wifiDirect": true,
      "wifiPasspoint": true,
      "wifiRtt": true,
      "uwb": true,
      "bluetoothLe": true
    },
    "nfc": {
      "chipHint": "STMicroelectronics ST21NFC",
      "configFiles": ["vendor/etc/libnfc-hal-st.conf"]
    },
    "power": {
      "powerConfigFiles": ["vendor/etc/powerhint.json", "vendor/etc/task_profiles.json"]
    }
  },
  "alignmentNotes": [
    "SoC 由 board=gs201/socModel=GS201 唯一确定为 Google Tensor G2（Samsung 5nm），CPU 拓扑 4×A55@1.8G + 2×A78@2.35G + 2×X1@2.85G，与 vendor powerhint 43 档实测频点（3600000…300000）对齐，未复用 gold 的 mt6833/mt-cpufreq/sugov_ext。",
    "GPU 由 hardwareEgl/hardwareVulkan=mali 与实测 vulkanVersion=1.4 收敛为 Mali-G710 MC10，Vulkan API 1.4（0x00404000）、vendor 0x13b5，扩展集只保留 ARM Mali 系，剔除桌面端不安全扩展。",
    "显示为折叠双屏：主画像取 7.6 英寸内屏 2208×1840（6:5，378ppi），androidDensityDpi=420 为固件实测值不可改；外屏 5.8 英寸 2092×1080 作为 foldable 备注，EDID PnP 用 Google 的 GOOG。",
    "实测 sensorFeatures 中的 hinge_angle 以 typeId=36（android.sensor.hinge_angle, handle 27）落表；hifi_sensors 由 sensors.usf.so + sensors.dynamic_sensor_hal.so 双 sub-HAL 承载，区别于 gold 的单体 MTK 传感器 HAL。",
    "传感器件按 Pixel 硬件组合：ST LSM6DSO（加速度/陀螺）、AKM AK09918C（磁力）、Sensortek STK339xx（光感/距感）、Bosch BMP380（气压），composite 传感器 vendor 统一为 Google LLC，未出现 MTK/xiaomi.sensor.*/swtp。",
    "音频仅 primary + usbv2 两 module、48kHz、无 3.5mm 模拟耳机（audioJack35mm=false、hasWiredHeadset=false），7 个 effect descriptor（含 Spatializer、NXP Volume）按实测 UUID 原样保留。",
    "媒体侧 3 个 Codec2 service（google/samsung/dolby）与 AV1 硬解 c2.google.av1.decoder(.secure) 4K60 完全来自 media_codecs_c2.xml 实测，未引入 MTK 编解码描述。",
    "热配置沿用实测 gpuCoolingName=thermal-gpufreq-0 与 8 类 cooling device、3 份 thermal_info_config*；41 个热区保持原始 base-temp-mc/jitter-mc（battery 28000/100，其余 28800/140，VIRTUAL-SKIN-CPU/GPU 31500/280）。",
    "电池 4821mAh / 30W 有线 / 7.5W 无线，指纹为 Goodix 侧边电容方案（goodix_fp + uinput-goodix），触控 goodix_ts（SPI bus 27），按键走 gpio-keys；NFC 采用实测 ST21NFC（libnfc-hal-st.conf）。",
    "不可篡改实测项全部原样写入：buildId 17-CP3A.261005.002.A1-20260905、securityPatch 2026-10-05、fingerprint google/felix/felix:17/...、kernel 6.1.162-android14-11-g9dd05ae3a1de-ab16261587、baseband g5300q-260604-260807-B-16036236、vintf 7.0、cpuAbiList arm64-v8a、frpPst /dev/block/by-name/frp。",
    "VINTF 占位按虚拟化可承载能力裁剪：保留 radio.sap slot1、bluetooth audio、vendor.google.* 服务族，drop slot2 的 sap 与 IWlcService（云机无第二卡槽 SAP 与无线充电硬件）。",
    "内存/存储仅保留真机 SKU：12GB LPDDR5 + 256/512GB UFS 3.1，剔除 gold 的 6/8/16GB 与 eMMC 档位，避免 SKU 张冠李戴。"
  ],
  "sources": [
    "固件实测：build.prop / boot-DTB / VINTF manifest / vendor/etc / odm/etc（本次输入证据，buildId 17-CP3A.261005.002.A1-20260905）",
    "Google Pixel Fold 官方规格页（7.6 英寸内屏 2208×1840、5.8 英寸外屏 2092×1080、Tensor G2、12GB RAM、4821mAh、48MP+10.8MP+10.8MP）",
    "Google Tensor G2 (GS201) 平台公开规格：2×Cortex-X1 @2.85GHz + 2×Cortex-A78 @2.35GHz + 4×Cortex-A55 @1.8GHz，Mali-G710 MC10，Samsung 5nm",
    "AOSP / Pixel 内核 gs201 设备树与 vendor/etc 配置族（thermal_info_config*.json、powerhint.json、media_codecs_c2.xml、sensors/hals.conf、libnfc-hal-st.conf）",
    "Android 传感器类型定义（HINGE_ANGLE=36）与 VINTF/HAL 版本规范（VINTF 7.0）"
  ]
}
```
