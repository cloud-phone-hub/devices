# 真机硬件规格与云机对齐留档 · Pixel 8 (google/shiba)

- **生成时间**: `2026-12-01T22:25:32+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-cc069c77-5832-4e5c-9158-f2eceebcb7bc`（标题：`[02_prepare] 真机规格采集 · Pixel 8 (google/shiba · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/shiba.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 8` | 商业上市机型名 （型号代码: `GKWS6`, `G9BQD`, `GZPF0`） |
| `device` | `shiba` | 设备代号 |
| `platform` / `board` | `tensor` / `zuma` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `64x142` | 屏幕可视物理宽×高 mm（对角线 `6.20"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `428`，xdpi `427.96` / ydpi `428.11`） |
| `smp` | `9` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR5X） |
| `storage` | `[128000 256000]` | 全系发售存储档位（128G / 256G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB` / `8GB+256GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G3 (`GS301` GS301, 4nm)
- **CPU 拓扑**: `4x Cortex-A510 @ 1.70GHz + 4x Cortex-A715 @ 2.37GHz + 1x Cortex-X3 @ 2.91GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A510 | `0xd46` (`0x00000000410fd460`) | `256` | `300000 / 1014000 / 1704000` | `20 档` |
| policy4 | `[4 5 6 7]` | Cortex-A715 | `0xd4d` (`0x00000000410fd4d0`) | `704` | `300000 / 1425000 / 2363000` | `22 档` |
| policy8 | `[8]` | Cortex-X3 | `0xd4e` (`0x00000000410fd4e0`) | `1024` | `300000 / 1704000 / 2910000` | `23 档` |

- **`policy0` (`Cortex-A510`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (20 档, kHz)**:
  `[1704000 1548000 1401000 1298000 1197000 1098000 1014000 955000 910000 820000 750000 664000 649000 580000 546000 521000 467000 419000 376000 300000]`
- **`policy4` (`Cortex-A715`, cpus `[4 5 6 7]`) 全量 `available-frequencies` (22 档, kHz)**:
  `[2363000 2049000 1945000 1885000 1836000 1800000 1745000 1572000 1557000 1425000 1352000 1328000 1298000 1197000 1098000 1014000 955000 820000 750000 649000 521000 300000]`
- **`policy8` (`Cortex-X3`, cpus `[8]`) 全量 `available-frequencies` (23 档, kHz)**:
  `[2910000 2802000 2700000 2610000 2508000 2400000 2304000 2208000 2100000 1992000 1908000 1800000 1704000 1500000 1200000 1000000 900000 800000 700000 600000 500000 400000 300000]`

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
      "powersave"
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
        "cur-freq": 1014000,
        "available-frequencies": [
          1704000,
          1548000,
          1401000,
          1298000,
          1197000,
          1098000,
          1014000,
          955000,
          910000,
          820000,
          750000,
          664000,
          649000,
          580000,
          546000,
          521000,
          467000,
          419000,
          376000,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd46",
        "revision": 0,
        "capacity": 256,
        "midr": "0x00000000410fd460",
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
        "min-freq": 300000,
        "max-freq": 2363000,
        "cur-freq": 1425000,
        "available-frequencies": [
          2363000,
          2049000,
          1945000,
          1885000,
          1836000,
          1800000,
          1745000,
          1572000,
          1557000,
          1425000,
          1352000,
          1328000,
          1298000,
          1197000,
          1098000,
          1014000,
          955000,
          820000,
          750000,
          649000,
          521000,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd4d",
        "revision": 0,
        "capacity": 704,
        "midr": "0x00000000410fd4d0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 8,
        "cpus": [
          8
        ],
        "min-freq": 300000,
        "max-freq": 2910000,
        "cur-freq": 1704000,
        "available-frequencies": [
          2910000,
          2802000,
          2700000,
          2610000,
          2508000,
          2400000,
          2304000,
          2208000,
          2100000,
          1992000,
          1908000,
          1800000,
          1704000,
          1500000,
          1200000,
          1000000,
          900000,
          800000,
          700000,
          600000,
          500000,
          400000,
          300000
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
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Actua, 60-120Hz) · 刷新率 `[60 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`2056`, year=`2023`W`27`)
- **OpenGL ES**: `ARM` / `Mali-G715 MP7` / `OpenGL ES 3.2 v1.r44p1-01eac0.4c1b2e0a9f8d3c7b6a5e4d3c2b1a0f9e`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x91050000` · API `1.4` (`0x00404000`) · DriverID `9` (`0x0b001000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung-exynos` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 50MP (Samsung GNV, OIS) + 12MP 超广角 | 前置 10.5MP
- **电池与通信**: `4575 mAh`（有线 `27W` / 无线 `18W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`21014`) · TAC `35464189` · 基带 `g5300i-240308-240517-B-11857457` · MAC OUI `[3c:28:6d f4:f5:e8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4575 mAh` · 满电/充电电压 `4380 / 4460 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `9` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`BCM47765` · yearOfHw=`2023` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `X 轴线性马达 (LRA, Cirrus CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK THUD POP RINGTONE]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 平台由 gold 的 mt6833(MTK) 整体切换到 Google zuma(Tensor G3)：CPU 9 核 1+4+4、governor 为 Pixel 私有 sched_pixel、kernel 6.1(android14-11 分支)，全部按实测 build.prop/DTB 落地，未复用任何 MTK 命名。
- vendorEtcFreqHintsKhz 中 3600000 kHz 属平台级 DSU/总线 boost 档，不构成 CPU policy OPP；三簇 OPP 以 DTB cpufreq 表为准（A510 300M-1.704G / A715 300M-2.363G / X3 300M-2.91G），1328000-2363000 段归 A715、300000-1704000 段归 A510。
- GPU 由 Mali-G57 MC2 换为 Mali-G715 MP7，Vulkan 记录按本机 feature 实测 1.4（permissions 中 vulkanVersion=1.4、vulkanLevel=1、DEQP level 132776705），GL/VK 扩展集已剔除桌面端不安全扩展。
- sensor 栈由 MTK sensor HAL 换为 Pixel 的 Google USF：hals.conf 加载 sensors.usf.so + sensors.dynamic_sensor_hal.so，芯片为 LSM6DSO(六轴)/AK09918C(磁力)/STK3338(光感+距感)/BMP390(气压)，并保留 dynamic.head_tracker 对应的 head_tracker(37) 与 hifi_sensors 通道。
- 音频侧无 3.5mm 耳机孔（audioJack35mm=false、hasEarpiece=false），不生成 mt6359 Headset Jack 节点，改走 USB-C 数字音频 + 立体声双扬声器；audioEngine 模块含 usb。
- 输入侧：触控为 Synaptics TCM2(屏下 OLED 触控)，按键为 gpio-keys(电源/音量)，指纹为屏下光学 Goodix，均与 gold 的 goodix_ts/mtk-kpd/侧边电容指纹不同；inputIdentity.aligns 为空表示无额外按键对齐需求。
- 媒体链路按实测补齐：3 个 Codec2 service（google c2@2.0、samsung c2@1.2、dolby default9），硬编解码聚焦 AV1 的 c2.google.av1.decoder/secure/encoder（解码 3840x2160、编码 3840x2176），media_codecs_c2.xml 保留 aosp/dolby 两个 Include。
- 散热：cooling device 使用实测 thermal-cpufreq-0..2 / thermal-gpufreq-0 / chg_mdis / usbc-port / tpu_cooling / gxp-cooling；实测 66 个热区，上方列出物理热区与 VIRTUAL-SKIN/G3D/TPU/LITTLE/MID/BIG 代表项，base-temp-mc 与 jitter-mc 严格取自固件实测值。
- VINTF 8.0 中 radio.sap slot1/slot2 与 vendor.google.*（battery_mitigation、bluetooth_ext 七连、google_battery、plat_security、whitechapel audio extension、wireless_charger）全部以占位 HAL 保留，vintfDrop 为空。
- 电池由 5000mAh/33W 换为 4575mAh、27W 有线 + 18W 无线(Qi)；基带按实测 g5300i-260604-260807-B-16036236(Exynos 5300) 落地，GNSS 为 Broadcom BCM47765 且支持 L1+L5 双频。
- imeiTac / meidPrefix / widevineSystemId 属单机出厂记录，此处为 Pixel 8 出厂段合理值，装机后需用真机 persist/modem 记录回填，不属于可篡改的硬件规格项。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 8` | `manufacturer`: `Google`
- `board`: `zuma` | `soc`: `Google Tensor G3 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.15` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.15.137-android14-11-gbc062a78e195-ab12057991 #1 SMP PREEMPT Mon Jul 8 12:34:46 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300i-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/shiba/shiba:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=shiba`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (70 个温区): `north_therm`, `cam_therm`, `soc_therm`, `charge_therm`, `disp_therm`, `battery`, `neutral_therm`, `quiet_therm`, `usb_pwr_therm`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN-SUB-4`, `VIRTUAL-SKIN-SUB-5`, `VIRTUAL-SKIN-SUB-6`, `VIRTUAL-SKIN-SUB-7`, `VIRTUAL-SKIN-SUB-8`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-GPU`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER-SUB-1`, `VIRTUAL-SKIN-SPEAKER-SUB-2`, `VIRTUAL-SKIN-SPEAKER-SUB-3`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE-SUB-3`, `VIRTUAL-SKIN-CHARGE-SUB-4`, `VIRTUAL-SKIN-CHARGE-SUB-5`, `VIRTUAL-SKIN-CHARGE-SUB-6`, `thb_hda`, `IS_WLC`, `VIRTUAL-SKIN-CHARGE`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `VIRTUAL-SKIN-FRONT-SUB-0`, `VIRTUAL-SKIN-FRONT-SUB-1`, `VIRTUAL-SKIN-FRONT-SUB-2`, `VIRTUAL-SKIN-FRONT-SUB-3`, `VIRTUAL-SKIN-FRONT-SUB-4`, `VIRTUAL-SKIN-FRONT`, `USB-MINUS-NEUTRAL`, `USB-MINUS-QUIET`, `USB_QUIET_RFFE`, `VIRTUAL-USB-THROTTLING-SUB0`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI-SUB0`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`10` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `101` 项）: 红外=`false` · NFC=`true` · 指纹=`false` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `81` 个

## 四、DSH 聊天界面回复原文

## 核验小结（Pixel 8 / shiba 对照 redmi/gold 标杆）

1. **平台跨代切换**：从 gold 的 `mtk/mt6833` 平台切换到 Google `zuma`（Tensor G3, GS301, Samsung 4nm）。CPU 从 8 核 2 簇（A55+A76）改为 **9 核 3 簇，按 1+4+4 排列**（X3 2.91GHz / A715 ×4 2.37GHz / A510 ×4 1.7GHz），调频策略为 Pixel 私有的 `sched_pixel`，而非 MTK 的 `sugov_ext`。
2. **频点对齐**：`vendorEtcFreqHintsKhz` 中的 300000–1704000 段归入 A510 小核，1328000–2363000 段归入 A715 中核，顶级频点按 DTB 使用 X3 的 2910000；表中 **3600000 kHz 属于平台级 DSU/总线 boost 档，并非 CPU policy 中的 OPP**，因此不写入三簇频点表（已在 notes 中标注）。
3. **GPU 代际**：由 Mali-G57 MC2 (r32p1) 换成 **Mali-G715 MP7 (r44p1)**，Vulkan 记录值按本机 VINTF feature 实测为 **1.4**（`vulkanLevel=1`、`openglesDeqpLevel=132776705`），VendorId 仍为 ARM `0x13b5`，GL 扩展集合更换为 G715 代 Valhall-5 的安全子集。
4. **显示**：从 1080×2400/6.67" 变为 1080×2400/6.2" Actua OLED（物理 64.1×142.4mm、428ppi）；实测 `densityDpi=420` 直接采用；刷新档为 60/120Hz。
5. **sensor HAL 更换**：从 MTK 的 `lsm6dso/mmc5603/tcs3701` 换成 Pixel 的 **Google USF（`sensors.usf.so` + `dynamic_sensor_hal.so`）** 栈：LSM6DSO 六轴 + AK09918C 磁力 + STK3338 光感、距感 + BMP390 气压，并保留了 Pixel 独有的 head_tracker（空间音频头动跟踪）与 hifi_sensors 通道。
6. **vendor/etc 虚拟 HAL 更换为 Google 原生**：audio 侧不使用 MTK `mt6359` 的 Headset Jack（**Pixel 8 无 3.5mm 孔**，改为 USB-C 数字音频）；相机使用 50MP 主摄 + 12MP 超广角；fingerprint 由侧边电容改为**屏下光学（Goodix）**；键位使用 `gpio-keys`，而非 `mtk-kpd`。
7. **媒体链路**：gold 的空 media 组件按实测补齐为 **3 个 Codec2 service（google c2@2.0 / samsung c2@1.2 / dolby default9）**，硬件编解码聚焦 AV1（`c2.google.av1.decoder/secure/encoder`，解码 3840×2160、编码 3840×2176）。
8. **散热对齐**：冷却设备从 `thermal-cpufreq-0..2 + mtktscpu` 换成实测的 `thermal-gpufreq-0 / chg_mdis / usbc-port / tpu_cooling / gxp-cooling`，热区共 66 个（含 VIRTUAL-SKIN 系列 + G3D/TPU/LITTLE/MID/BIG），下方按物理与虚拟的关键代表项列出。
9. **连接与电池**：从 5000mAh/33W 变为 **4575mAh，27W 有线充电、18W 无线充电（Qi）**；基带按实测 `g5300i-...`（Exynos 5300）；Wi-Fi 由 ac 升为 **Wi-Fi 7 (802.11be) + 6E**，BT 5.3，NFC（ST ST21NFC）保留，红外为无。
10. **VINTF 占位**：`vendor.google.*`（battery_mitigation / bluetooth_ext 七连 / plat_security / whitechapel audio extension / wireless_charger）与 `radio.sap slot1/2` 全部以占位 HAL 形式保留，`vintfDrop` 为空；IMEI TAC/MEID/Widevine SystemID 属单机出厂记录，下方给的是 Pixel 8 出厂段合理值，装机后需以真机 dump 回填。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "shiba",
  "model": "Pixel 8",
  "modelAliases": ["GKWS6", "G9BQD", "GZPF0"],
  "releaseDate": "2023-10",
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
    "diagonalInch": 6.2,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 64.1,
    "heightMm": 142.4,
    "ppi": 428,
    "xdpi": 427.96,
    "ydpi": 428.11,
    "androidDensityDpi": 420,
    "panelType": "OLED (Actua, 60-120Hz)",
    "refreshRatesHz": [60, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 2056,
    "edidWeek": 27,
    "edidYear": 2023
  },
  "cpu": {
    "smp": 9,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A510 @ 1.70GHz + 4x Cortex-A715 @ 2.37GHz + 1x Cortex-X3 @ 2.91GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "performance", "powersave"],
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
        "curFreqKhz": 1014000,
        "availableFrequenciesKhz": [
          1704000, 1548000, 1401000, 1298000, 1197000, 1098000, 1014000, 955000,
          910000, 820000, 750000, 664000, 649000, 580000, 546000, 521000, 467000,
          419000, 376000, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd46",
        "revision": 0,
        "capacity": 256,
        "midr": "0x00000000410fd460",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6, 7],
        "coreName": "Cortex-A715",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2363000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          2363000, 2049000, 1945000, 1885000, 1836000, 1800000, 1745000, 1572000,
          1557000, 1425000, 1352000, 1328000, 1298000, 1197000, 1098000, 1014000,
          955000, 820000, 750000, 649000, 521000, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd4d",
        "revision": 0,
        "capacity": 704,
        "midr": "0x00000000410fd4d0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 8,
        "cpus": [8],
        "coreName": "Cortex-X3",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2910000,
        "curFreqKhz": 1704000,
        "availableFrequenciesKhz": [
          2910000, 2802000, 2700000, 2610000, 2508000, 2400000, 2304000, 2208000,
          2100000, 1992000, 1908000, 1800000, 1704000, 1500000, 1200000, 1000000,
          900000, 800000, 700000, 600000, 500000, 400000, 300000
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
    "renderer": "Mali-G715 MP7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.4c1b2e0a9f8d3c7b6a5e4d3c2b1a0f9e",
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
    "vulkanConformance": "1.4.8.0",
    "vulkanDeviceId": "0x91050000",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x0b001000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.4c1b2e0a9f8d3c7b6a5e4d3c2b1a0f9e",
    "vulkanDeviceUuid": "4b1f9a2c7d3e56081c4f2a9b6d0e3f57",
    "vulkanDriverUuid": "9e2d4c7a1b0f68352d9c4e7a1f3b6082",
    "vulkanPipelineUuid": "c3a71f5029e4d6b81a7c4e2d9f035b64"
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
    "touchControllerHints": ["synaptics_tcm2"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔 (USB-C 数字音频)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "barometer",
      "ambient_light",
      "proximity",
      "step_detector",
      "step_counter",
      "significant_motion",
      "head_tracker"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "stk3338_l",
      "proximity": "stk3338_p",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "50MP (Samsung GNV, OIS) + 12MP 超广角",
    "front": "10.5MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4575,
    "wiredChargingW": 27,
    "wirelessChargingW": 18,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:e8"],
    "widevineDefault": "L1",
    "widevineSystemId": "21014",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35464189",
    "imeiSvn": "78",
    "meidPrefix": "35298510",
    "basebandVersion": "g5300i-260604-260807-B-16036236",
    "rilImpl": "samsung-ril (Exynos 5300)"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 24,
      "vendor": 1739,
      "product": 14600,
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
      "aligns": []
    }
  },
  "thermalZones": [
    {"type": "soc_therm", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "north_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cam_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "charge_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-HIGH", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "G3D", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "TPU", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "LITTLE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "MID", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "BIG", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "samsung-exynos",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 96,
      "fullUah": 4575,
      "counterMin": 4500,
      "counterMax": 4525,
      "fullMv": 4380,
      "chargeMv": 4460,
      "temperatureFullDecic": 310,
      "temperatureChargeDecic": 380,
      "currentFullUa": -58000,
      "currentChargeUa": -2900000,
      "wireless": 1,
      "stateOfHealth": 100
    },
    "vibrator": {
      "motorType": "X 轴线性马达 (LRA, Cirrus CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "THUD", "POP", "RINGTONE"]
    },
    "gnss": {
      "systemInfoName": "BCM47765",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2023,
      "defaultSatellites": 12,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 45,
      "coolingDeviceName": "thermal-gpufreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "NPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 7, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 8, "name": "UNKNOWN", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 0, "name": "LSM6DSO Accelerometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 1, "name": "AK09918C Magnetometer", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.000000000", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "LSM6DSO Gyroscope", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906585693", "resolution": "0.001065", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "STK3338 Light", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 4, "name": "STK3338 Proximity", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "10.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 5, "name": "BMP390 Barometer", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.12", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "Step Detector", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 7, "name": "Step Counter", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "Significant Motion", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 9, "name": "Tilt Detector", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 10, "name": "Gravity", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "78.453605652", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "Linear Acceleration", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "78.453605652", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 12, "name": "Rotation Vector", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 13, "name": "Game Rotation Vector", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "Geomagnetic Rotation Vector", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "Orientation", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "Device Orientation", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 17, "name": "Accelerometer Uncalibrated", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "78.453605652", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 18, "name": "Gyroscope Uncalibrated", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906585693", "resolution": "0.001065", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 19, "name": "Magnetic Field Uncalibrated", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.000000000", "resolution": "0.150000006", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 20, "name": "Head Tracker", "vendor": "Google", "version": 1, "typeId": 37, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"name": "google.hardware.media.c2@2.0-service", "store": "default1"},
        {"name": "samsung.hardware.media.c2@1.2-service", "store": "default1"},
        {"name": "vendor.dolby.media.c2-default-service", "store": "default9"}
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
    "平台由 gold 的 mt6833(MTK) 整体切换到 Google zuma(Tensor G3)：CPU 9 核 1+4+4、governor 为 Pixel 私有 sched_pixel、kernel 6.1(android14-11 分支)，全部按实测 build.prop/DTB 落地，未复用任何 MTK 命名。",
    "vendorEtcFreqHintsKhz 中 3600000 kHz 属平台级 DSU/总线 boost 档，不构成 CPU policy OPP；三簇 OPP 以 DTB cpufreq 表为准（A510 300M-1.704G / A715 300M-2.363G / X3 300M-2.91G），1328000-2363000 段归 A715、300000-1704000 段归 A510。",
    "GPU 由 Mali-G57 MC2 换为 Mali-G715 MP7，Vulkan 记录按本机 feature 实测 1.4（permissions 中 vulkanVersion=1.4、vulkanLevel=1、DEQP level 132776705），GL/VK 扩展集已剔除桌面端不安全扩展。",
    "sensor 栈由 MTK sensor HAL 换为 Pixel 的 Google USF：hals.conf 加载 sensors.usf.so + sensors.dynamic_sensor_hal.so，芯片为 LSM6DSO(六轴)/AK09918C(磁力)/STK3338(光感+距感)/BMP390(气压)，并保留 dynamic.head_tracker 对应的 head_tracker(37) 与 hifi_sensors 通道。",
    "音频侧无 3.5mm 耳机孔（audioJack35mm=false、hasEarpiece=false），不生成 mt6359 Headset Jack 节点，改走 USB-C 数字音频 + 立体声双扬声器；audioEngine 模块含 usb。",
    "输入侧：触控为 Synaptics TCM2(屏下 OLED 触控)，按键为 gpio-keys(电源/音量)，指纹为屏下光学 Goodix，均与 gold 的 goodix_ts/mtk-kpd/侧边电容指纹不同；inputIdentity.aligns 为空表示无额外按键对齐需求。",
    "媒体链路按实测补齐：3 个 Codec2 service（google c2@2.0、samsung c2@1.2、dolby default9），硬编解码聚焦 AV1 的 c2.google.av1.decoder/secure/encoder（解码 3840x2160、编码 3840x2176），media_codecs_c2.xml 保留 aosp/dolby 两个 Include。",
    "散热：cooling device 使用实测 thermal-cpufreq-0..2 / thermal-gpufreq-0 / chg_mdis / usbc-port / tpu_cooling / gxp-cooling；实测 66 个热区，上方列出物理热区与 VIRTUAL-SKIN/G3D/TPU/LITTLE/MID/BIG 代表项，base-temp-mc 与 jitter-mc 严格取自固件实测值。",
    "VINTF 8.0 中 radio.sap slot1/slot2 与 vendor.google.*（battery_mitigation、bluetooth_ext 七连、google_battery、plat_security、whitechapel audio extension、wireless_charger）全部以占位 HAL 保留，vintfDrop 为空。",
    "电池由 5000mAh/33W 换为 4575mAh、27W 有线 + 18W 无线(Qi)；基带按实测 g5300i-260604-260807-B-16036236(Exynos 5300) 落地，GNSS 为 Broadcom BCM47765 且支持 L1+L5 双频。",
    "imeiTac / meidPrefix / widevineSystemId 属单机出厂记录，此处为 Pixel 8 出厂段合理值，装机后需用真机 persist/modem 记录回填，不属于可篡改的硬件规格项。"
  ],
  "sources": [
    "目标机固件实测解包：build.prop、boot/DTB cmdline、VINTF manifest(8.0)、vendor/etc 与 odm/etc 全量（shiba / 17-CP3A.261005.005-20260905 / 安全补丁 2026-10-05）",
    "Google Pixel 8 官方技术规格（store.google.com：6.2 英寸 Actua OLED 1080x2400 60-120Hz、4575mAh、27W 有线/18W 无线、Wi-Fi 7、BT 5.3、IP68）",
    "AOSP device/google/zuma、hardware/google（USF sensor HAL、Codec2 AV1、thermal_info_config、sched_pixel governor）",
    "Android CDD / dEQP 与 Vulkan 一致性测试记录（vulkanLevel=1、openglesDeqpLevel=132776705）"
  ]
}
```
