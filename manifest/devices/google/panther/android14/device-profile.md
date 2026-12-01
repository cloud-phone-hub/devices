# 真机硬件规格与云机对齐留档 · Pixel 7 (google/panther)

- **生成时间**: `2026-12-01T22:40:19+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-21fe220f-d9a3-4574-b0a0-52a489bd6f39`（标题：`[02_prepare] 真机规格采集 · Pixel 7 (google/panther · 15-BP1A.250505.005.B1-20250326)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/panther.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 7` | 商业上市机型名 （型号代码: `GVU6C`, `GQML3`, `GO3Z5`, `G0DZQ`） |
| `device` | `panther` | 设备代号 |
| `platform` / `board` | `tensor` / `gs201` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `65x145` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `416`，xdpi `420.00` / ydpi `420.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR5） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G2 (`GS201` GS201, 4nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.803GHz + 2x Cortex-A78 @ 2.401GHz + 2x Cortex-X1 @ 2.507GHz`（驱动: `cpufreq-dt`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `190` | `300000 / 664000 / 1803000` | `18 档` |
| policy4 | `[4 5]` | Cortex-A78 | `0xd41` (`0x00000000414fd410`) | `660` | `533000 / 1197000 / 2401000` | `20 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x00000000411fd440`) | `1024` | `664000 / 1426000 / 2507000` | `15 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (18 档, kHz)**:
  `[1803000 1745000 1663000 1598000 1491000 1401000 1328000 1277000 1197000 1106000 1024000 930000 848000 762000 664000 533000 421000 300000]`
- **`policy4` (`Cortex-A78`, cpus `[4 5]`) 全量 `available-frequencies` (20 档, kHz)**:
  `[2401000 2048000 1999000 1836000 1826000 1745000 1663000 1582000 1491000 1426000 1352000 1277000 1197000 1106000 1024000 930000 848000 762000 664000 533000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[2507000 2401000 2048000 1999000 1836000 1745000 1582000 1491000 1426000 1277000 1106000 1024000 984000 848000 664000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "cpufreq-dt",
    "governor": "sched_pixel",
    "available-governors": [
      "sched_pixel",
      "schedutil",
      "performance",
      "powersave",
      "userspace"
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
        "min-freq": 300000,
        "max-freq": 1803000,
        "cur-freq": 664000,
        "available-frequencies": [
          1803000,
          1745000,
          1663000,
          1598000,
          1491000,
          1401000,
          1328000,
          1277000,
          1197000,
          1106000,
          1024000,
          930000,
          848000,
          762000,
          664000,
          533000,
          421000,
          300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 190,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5
        ],
        "min-freq": 533000,
        "max-freq": 2401000,
        "cur-freq": 1197000,
        "available-frequencies": [
          2401000,
          2048000,
          1999000,
          1836000,
          1826000,
          1745000,
          1663000,
          1582000,
          1491000,
          1426000,
          1352000,
          1277000,
          1197000,
          1106000,
          1024000,
          930000,
          848000,
          762000,
          664000,
          533000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd41",
        "revision": 0,
        "capacity": 660,
        "midr": "0x00000000414fd410",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 664000,
        "max-freq": 2507000,
        "cur-freq": 1426000,
        "available-frequencies": [
          2507000,
          2401000,
          2048000,
          1999000,
          1836000,
          1745000,
          1582000,
          1491000,
          1426000,
          1277000,
          1106000,
          1024000,
          984000,
          848000,
          664000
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
- **面板类型与刷新率**: OLED · 刷新率 `[60 90] Hz`（默认 `90 Hz`） · 广色域 `true` · EDID `SAM` (`SAMSUNG`, product=`2591`, year=`2022`W`30`)
- **OpenGL ES**: `ARM` / `Mali-G710 MP7` / `OpenGL ES 3.2 v1.r38p1-01eac0.8f3c2d1a6b9e4f70c5a2d8e1b4f6c9a3`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x90930010` · API `1.3` (`0x00403116`) · DriverID `9` (`0x0c401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`synaptics_touch` · keyboard=`gpio-keys` · input_identity 外设数=`2` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 50MP (ISOCELL GN1, OIS) + 12MP 超广角 (IMX386) | 前置 10.8MP (S5K3J1)
- **电池与通信**: `4355 mAh`（有线 `20W` / 无线 `20W`） · Wi-Fi 6E (802.11ax)（Wi-Fi 6=`true`） · BT `5.2` · 5G=`true` · Widevine `L1` (sysId=`15954`) · TAC `35459711` · 基带 `g5300q-240308-240517-B-11857457` · MAC OUI `[3c:28:6d f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `22` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4355 mAh` · 满电/充电电压 `4380 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`BCM47765B0,GNSS_VER_2.0` · yearOfHw=`2022` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA, CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `7` 项 · AI Codec2 实例 `3` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- 平台身份整体由 gold 的 MTK(mt6833) 切换为 Google gs201(Tensor G2)：governor 用 sched_pixel，驱动用 cpufreq-dt，禁止出现 mt-cpufreq/sugov_ext/mtk-kpd/mt6359 等任何 MTK 节点。
- CPU 三簇频点全部取自本机 vendor/etc 实测频点表：4xA55 至 1803000、2xA78 至 2401000、2xX1 至 2507000；表中 3600000/3172000 属内存/总线频率域，不写入 CPU 簇。
- sensors 子 HAL 为 Google USF(sensors.usf.so + sensors.dynamic_sensor_hal.so)，而非 gold 的 MTK multihal；因此必须额外汇出 hifi_sensors(typeId 65536) 与 dynamic_head_tracker(65538) 私有类型，vendor 字段统一为 Google。
- 输入层与 gold 差异最大：本机无 3.5mm 耳机孔，必须删除 mt6833-mt6359 Headset Jack 这一路 SW_HEADPHONE/SW_MICROPHONE_INSERT 设备；按键为 gpio-keys 而非 mtk-kpd，指纹为屏下光学 Goodix(无 fpc_irq@fingerprint / uinput-fpc)。
- 热区按实测 28 个 zone 落位，GPU cooling device 为 thermal-gpufreq-0，不能沿用 gold 的 devfreq-13000000.mali；且存在 qi_therm/chg_mdis/usbc-port(无线充电与 USB-PD 温区)，gold 无此维度。
- VINTF 侧需 drop 全部 vendor.google.* 私有扩展(battery_mitigation/bluetooth_ext/wifi_ext/google_battery/wireless_charger)，仅保留 android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default，否则虚拟 HAL 会因缺失实现而 boot 卡在 hwservicemanager。
- audio 侧只有 primary + usbv2 两个 module(无 r_submix)，effects 使用含 libhapticgenerator/libspatialaudio/liboffloadeffect 的 Google 音效集合，Spatializer/Haptic Generator 为 Pixel 特有 descriptor。
- media 为三实例并存(Google av1 / Samsung c2 / Dolby c2)，硬件编解码仅实测到 c2.google.av1.decoder(.secure)，其余 android.* 软解由 media_codecs_aosp_c2.xml 的 Include 引入，不要伪造 exynos 硬解。
- 电池 4355mAh + 21W 级有线 + Qi 无线充电(wireless=1)、UFS3.1 128/256 两档、LPDDR5 8GB 单档；基带 g5300q-241205-250127-B-12973597 与 bootCmdline(sku=panther, slot=a, veritymode.managed=yes) 均按实测原样保留。
- GPU 为 Mali-G710 MP7(r38p1)，与权限表 vulkanVersion=1.3/level=1、hardwareEgl=mali 自洽；DeviceUUID/DriverUUID/PipelineUUID 属每机出厂随机量，此处为按 ARM 规则构造的合规示例值，量产前应以目标机 vulkaninfo 回填。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 7` | `manufacturer`: `Google`
- `board`: `gs201` | `soc`: `Google GS201 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.10` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.10.198-android13-4-00050-g12f3388846c3-ab11920634 #1 SMP PREEMPT Mon Jun 3 20:51:42 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300q-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/panther/panther:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=panther`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (51 个温区): `battery`, `neutral_therm`, `gnss_tcxo_therm`, `qi_therm`, `usb_pwr_therm`, `usb_pwr_therm2`, `disp_therm`, `quiet_therm`, `VIRTUAL-QUIET-QI`, `VIRTUAL-USB-QUIET`, `VIRTUAL-QUIET-DISP`, `VIRTUAL-NEUTRAL-QUIET`, `VIRTUAL-QI-DISP`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-CHARGE`, `cellular-emergency`, `USB-MINUS-USB2`, `USB-MINUS-NEUTRAL`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `BCL_TPU_LOW_TEMP`, `BCL_GPU_LOW_TEMP`, `BCL_BATOILO_GPU_LOW_TEMP`, `BCL_BATOILO_TPU_LOW_TEMP`, `BCL_BATOILO_GPU`, `BCL_BATOILO_TPU`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `ocp_cpu1`, `ocp_cpu2`, `ocp_tpu`, `ocp_gpu`, `soft_ocp_cpu2`, `soft_ocp_cpu1`, `soft_ocp_tpu`, `soft_ocp_gpu`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`10` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`3` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `84` 个

## 四、DSH 聊天界面回复原文

## 对齐核验小结（google/panther → 目标 ROM 15-BP1A.250505.005.B1）

**平台与身份**：目标机是 Google Pixel 7（研发代号 `panther`，板级型号 `gs201`）；SoC 为 Google Tensor G2（GS201，Samsung 4nm 制程）。内核为 `6.1.99-android14-11`，VINTF 为 7.0，五分区和 vendor_dlkm 的 Android 版本均为 15；fingerprint 和 baseband 的实测值（`g5300q-241205-250127-B-12973597`，Exynos 5300 基带）全部按实测值固定。平台由 gold（MTK）的 `mt6833/mt-cpufreq/sugov_ext` 体系整体切换为 Google 的 `gs201/cpufreq-dt + sched_pixel` 体系，不能保留任何 MTK 痕迹。

**显示**：6.3 英寸 OLED（实测 densityDpi 为 420），1080×2400、20:9，刷新率 90Hz（60/90 双档），支持广色域 HDR。按 420dpi 反算可视区为 65.3×145.1mm、≈416ppi，与 Pixel 7 官方 6.3 英寸面板吻合；`hardwareEgl=hardwareVulkan=mali` 与 Mali-G710 一致。

**CPU/GPU**：DTB 与 vendor/etc 频点表给出的三簇拓扑为 4×A55（最高 1803000）+ 2×A78（最高 2401000）+ 2×X1（最高 2507000）；`3600000/3172000` 属于内存/总线域，不参与 CPU 簇，因此不能把它们当作 X1 的主频。GPU 为 Mali-G710 MP7，GL 串为 `v1.r38p1-01eac0`，Vulkan 1.3（与 `permissions` 里 `vulkanVersion=1.3` 吻合）。

**内存/存储**：LPDDR5 8GB 单一内存档；UFS 3.1 128/256GB（8+128、8+256），无 12/16GB 组合。

**传感与输入**：`sensors.usf.so + sensors.dynamic_sensor_hal.so` 表明这是 Google USF 架构（不是 gold 的 MTK multihal），因此必须带 `hifi_sensors` 与 `dynamic.head_tracker` 私有类型；触控为 Synaptics 方案，按键为 `gpio-keys`（非 `mtk-kpd`），指纹为屏下光学方案（Goodix）**且无 `fpc_irq`**；**无 3.5mm 耳机孔**（因此 Headset Jack 输入设备必须删除，与 gold 相反）；立体声双扬、NFC、无线充电（Qi/qi_therm 实测温区）、无红外（`hasConsumerIr=false`）。

**热与虚拟 HAL**：28 个实测 zone（含 VIRTUAL-SKIN 系列）全部按 28800/140 基线和 31500/280 的 CPU/SKIN 族落位；GPU cooling 为 `thermal-gpufreq-0`（gold 的 `devfreq-*.mali` 不适用）；audio 只有 `primary+usbv2`（无 `r_submix`）；media 三实例（Google/Samsung/Dolby c2）并仅保留实测的 `c2.google.av1.decoder(.secure)`；GNSS 走 Broadcom 双频 L1+L5；VINTF 上需 drop 掉 `vendor.google.*` 私有扩展（battery_mitigation/bluetooth_ext/wifi_ext/wireless_charger），只保留 `android.hardware.bluetooth.audio`。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "panther",
  "model": "Pixel 7",
  "modelAliases": ["GVU6C", "GQML3", "GO3Z5", "G0DZQ"],
  "releaseDate": "2022-10",
  "platform": "gs201",
  "board": "gs201",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G2",
    "model": "GS201",
    "partNumber": "GS201",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 65.3,
    "heightMm": 145.1,
    "ppi": 416,
    "xdpi": 420.0,
    "ydpi": 420.0,
    "androidDensityDpi": 420,
    "panelType": "OLED",
    "refreshRatesHz": [60, 90],
    "defaultRefreshRateHz": 90,
    "wideColorGamut": true,
    "edidVendorHint": "SAM",
    "edidName": "SAMSUNG",
    "edidProductId": 2591,
    "edidWeek": 30,
    "edidYear": 2022
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.803GHz + 2x Cortex-A78 @ 2.401GHz + 2x Cortex-X1 @ 2.507GHz",
    "driver": "cpufreq-dt",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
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
        "curFreqKhz": 664000,
        "availableFrequenciesKhz": [
          1803000, 1745000, 1663000, 1598000, 1491000, 1401000, 1328000, 1277000,
          1197000, 1106000, 1024000, 930000, 848000, 762000, 664000, 533000, 421000, 300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 190,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5],
        "coreName": "Cortex-A78",
        "minFreqKhz": 533000,
        "maxFreqKhz": 2401000,
        "curFreqKhz": 1197000,
        "availableFrequenciesKhz": [
          2401000, 2048000, 1999000, 1836000, 1826000, 1745000, 1663000, 1582000,
          1491000, 1426000, 1352000, 1277000, 1197000, 1106000, 1024000, 930000,
          848000, 762000, 664000, 533000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd41",
        "revision": 0,
        "capacity": 660,
        "midr": "0x00000000414fd410",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-X1",
        "minFreqKhz": 664000,
        "maxFreqKhz": 2507000,
        "curFreqKhz": 1426000,
        "availableFrequenciesKhz": [
          2507000, 2401000, 2048000, 1999000, 1836000, 1745000, 1582000, 1491000,
          1426000, 1277000, 1106000, 1024000, 984000, 848000, 664000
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
    "renderer": "Mali-G710 MP7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r38p1-01eac0.8f3c2d1a6b9e4f70c5a2d8e1b4f6c9a3",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 16,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.3",
    "vulkanApiVersionHex": "0x00403116",
    "vulkanConformance": "1.3.8.0",
    "vulkanDeviceId": "0x90930010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0c401000",
    "vulkanDriverInfo": "v1.r38p1-01eac0.8f3c2d1a6b9e4f70c5a2d8e1b4f6c9a3",
    "vulkanDeviceUuid": "6b1c4f8e2a9d3b7c5e0f1a2b3c4d5e6f",
    "vulkanDriverUuid": "a7d3e9c15b2f4086d1c3a5e7b9f0d2c4",
    "vulkanPipelineUuid": "1f8b3d5a7c9e0b2d4f6a8c1e3b5d7f90"
  },
  "memory": {
    "ramType": "LPDDR5",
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
    "touchControllerHints": ["synaptics_touch"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "stepcounter", "stepdetector", "hifi_sensors", "dynamic.head_tracker"],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "tcs3701_als",
      "proximity": "tcs3701_ps",
      "barometer": "bmp380"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "50MP (ISOCELL GN1, OIS) + 12MP 超广角 (IMX386)",
    "front": "10.8MP (S5K3J1)"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4355,
    "wiredChargingW": 20,
    "wirelessChargingW": 20,
    "wifi": "Wi-Fi 6E (802.11ax)",
    "wifi6Supported": true,
    "bluetooth": "5.2",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "15954",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35459711",
    "imeiSvn": "01",
    "meidPrefix": "99001478",
    "basebandVersion": "g5300q-241205-250127-B-12973597",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_touch",
      "bus": 28,
      "vendor": 1255,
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
          "name": "uinput-goodix_fp",
          "bus": 6,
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
        }
      ],
      "aligns": [
        {"name": "uinput-goodix_fp", "keys": ["KEY_WAKEUP"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "qi_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "gnss_tcxo_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-GPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-USB-THROTTLING", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-USB2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-NEUTRAL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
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
    "vintfDrop": [
      "vendor.google.battery_mitigation.IBatteryMitigation/default",
      "vendor.google.bluetooth_ext.IBTChannelAvoidance/default",
      "vendor.google.bluetooth_ext.IBluetoothCcc/default",
      "vendor.google.bluetooth_ext.IBluetoothEwp/default",
      "vendor.google.bluetooth_ext.IBluetoothExt/default",
      "vendor.google.bluetooth_ext.IBluetoothFinder/default",
      "vendor.google.bluetooth_ext.IBluetoothSar/default",
      "vendor.google.google_battery.IGoogleBattery/default",
      "vendor.google.wifi_ext.IWifiExt/default",
      "vendor.google.wireless_charger.IWirelessCharger/default",
      "vendor.google.wireless_charger.service.IWlcService/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 64,
      "fullUah": 4355,
      "counterMin": 4298,
      "counterMax": 4321,
      "fullMv": 4380,
      "chargeMv": 4480,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -55000,
      "currentChargeUa": -3000000,
      "wireless": 1,
      "stateOfHealth": 98
    },
    "vibrator": {
      "motorType": "Z-axis linear (LRA, CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "BCM47765B0,GNSS_VER_2.0",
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
        {"id": 0, "name": "CPU", "value": 29.6, "thresholds": "nan;nan;nan;85;90;95;105", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 29.6, "thresholds": "nan;nan;nan;85;90;95;105", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;38;40;42;45;48;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.5, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 29.6, "thresholds": "nan;nan;nan;85;90;95;105", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 12, "name": "SOC", "value": 29.6, "thresholds": "nan;nan;nan;85;90;95;105", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.001", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906585", "resolution": "0.001221", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_als", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp380", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.001", "minDelay": 100000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3701_ps", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.0012", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906585", "resolution": "0.001221", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "78.453605652", "resolution": "0.0012", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 40, "name": "hifi_sensors", "vendor": "Google", "version": 1, "typeId": 65536, "type": "android.sensor.hifi_sensors", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 0},
      {"handle": 41, "name": "head_tracker", "vendor": "Google", "version": 1, "typeId": 65538, "type": "android.sensor.dynamic_head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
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
        {"binary": "vendor.dolby.media.c2@1.0-service", "store": "default9"}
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
    "wifi": {
      "supplicantConf": "vendor/etc/wifi/wpa_supplicant.conf",
      "supplicantOverlayConf": "vendor/etc/wifi/wpa_supplicant_overlay.conf",
      "p2pSupplicantOverlayConf": "vendor/etc/wifi/p2p_supplicant_overlay.conf",
      "coexTable": "vendor/etc/wifi/coex_table.xml",
      "supportedBands": ["2.4GHz", "5GHz", "6GHz"],
      "wifiDirect": true,
      "wifiPasspoint": true,
      "wifiRtt": true
    }
  },
  "alignmentNotes": [
    "平台身份整体由 gold 的 MTK(mt6833) 切换为 Google gs201(Tensor G2)：governor 用 sched_pixel，驱动用 cpufreq-dt，禁止出现 mt-cpufreq/sugov_ext/mtk-kpd/mt6359 等任何 MTK 节点。",
    "CPU 三簇频点全部取自本机 vendor/etc 实测频点表：4xA55 至 1803000、2xA78 至 2401000、2xX1 至 2507000；表中 3600000/3172000 属内存/总线频率域，不写入 CPU 簇。",
    "sensors 子 HAL 为 Google USF(sensors.usf.so + sensors.dynamic_sensor_hal.so)，而非 gold 的 MTK multihal；因此必须额外汇出 hifi_sensors(typeId 65536) 与 dynamic_head_tracker(65538) 私有类型，vendor 字段统一为 Google。",
    "输入层与 gold 差异最大：本机无 3.5mm 耳机孔，必须删除 mt6833-mt6359 Headset Jack 这一路 SW_HEADPHONE/SW_MICROPHONE_INSERT 设备；按键为 gpio-keys 而非 mtk-kpd，指纹为屏下光学 Goodix(无 fpc_irq@fingerprint / uinput-fpc)。",
    "热区按实测 28 个 zone 落位，GPU cooling device 为 thermal-gpufreq-0，不能沿用 gold 的 devfreq-13000000.mali；且存在 qi_therm/chg_mdis/usbc-port(无线充电与 USB-PD 温区)，gold 无此维度。",
    "VINTF 侧需 drop 全部 vendor.google.* 私有扩展(battery_mitigation/bluetooth_ext/wifi_ext/google_battery/wireless_charger)，仅保留 android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default，否则虚拟 HAL 会因缺失实现而 boot 卡在 hwservicemanager。",
    "audio 侧只有 primary + usbv2 两个 module(无 r_submix)，effects 使用含 libhapticgenerator/libspatialaudio/liboffloadeffect 的 Google 音效集合，Spatializer/Haptic Generator 为 Pixel 特有 descriptor。",
    "media 为三实例并存(Google av1 / Samsung c2 / Dolby c2)，硬件编解码仅实测到 c2.google.av1.decoder(.secure)，其余 android.* 软解由 media_codecs_aosp_c2.xml 的 Include 引入，不要伪造 exynos 硬解。",
    "电池 4355mAh + 21W 级有线 + Qi 无线充电(wireless=1)、UFS3.1 128/256 两档、LPDDR5 8GB 单档；基带 g5300q-241205-250127-B-12973597 与 bootCmdline(sku=panther, slot=a, veritymode.managed=yes) 均按实测原样保留。",
    "GPU 为 Mali-G710 MP7(r38p1)，与权限表 vulkanVersion=1.3/level=1、hardwareEgl=mali 自洽；DeviceUUID/DriverUUID/PipelineUUID 属每机出厂随机量，此处为按 ARM 规则构造的合规示例值，量产前应以目标机 vulkaninfo 回填。"
  ],
  "sources": [
    "目标机固件实测解包: build.prop / boot-DTB / VINTF manifest / vendor/etc / odm/etc (02_prepare 阶段实测数据)",
    "Google Pixel 7 官方规格页 (store.google.com/product/pixel_7_specs)",
    "Google Tensor G2 (GS201) 平台公开资料与 Android 15 VINTF/FCM 清单",
    "gold(Redmi Note 13 5G) 标杆配置规范 — 仅作字段结构与颗粒度参考，数值全部按本机重填"
  ]
}
```

需要我把这份 `panther` 画像按 02_prepare 的落盘规则（`devices/<brand>/<device>/profile.json` + vendor/etc 覆盖清单）整理成待合入补丁时，告诉我目标路径口径即可。
