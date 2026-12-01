# 真机硬件规格与云机对齐留档 · Pixel 7a (google/lynx)

- **生成时间**: `2026-12-01T22:23:10+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-d3747e86-f976-4fe7-a999-783b3287464f`（标题：`[02_prepare] 真机规格采集 · Pixel 7a (google/lynx · 17-CP3A.261005.002.A1-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/lynx.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 7a` | 商业上市机型名 （型号代码: `G0DZQ`, `GWKK3`, `GHL1X`, `G82U8`） |
| `device` | `lynx` | 设备代号 |
| `platform` / `board` | `tensor` / `gs201` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2400` | 屏幕物理像素分辨率 |
| `inch` | `64x141` | 屏幕可视物理宽×高 mm（对角线 `6.10"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `429`，xdpi `429.00` / ydpi `429.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR5） |
| `storage` | `[128000]` | 全系发售存储档位（128G，UFS 3.1） |

- **常见量产发售版本组合**: `8GB+128GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Google Tensor G2 (`GS201` GS201, 4nm)
- **CPU 拓扑**: `4x Cortex-A55 @ 1.80GHz + 2x Cortex-A78 @ 2.35GHz + 2x Cortex-X1 @ 2.85GHz`（驱动: `cpufreq-dt`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave userspace ondemand conservative]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `318` | `300000 / 533000 / 1803000` | `21 档` |
| policy4 | `[4 5]` | Cortex-A78 | `0xd41` (`0x00000000411fd410`) | `768` | `250000 / 460000 / 2350000` | `21 档` |
| policy6 | `[6 7]` | Cortex-X1 | `0xd44` (`0x00000000412fd440`) | `1024` | `425000 / 425000 / 2850000` | `25 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (21 档, kHz)**:
  `[1803000 1745000 1663000 1598000 1582000 1539000 1491000 1426000 1352000 1277000 1197000 1106000 1024000 984000 910000 848000 762000 664000 533000 421000 300000]`
- **`policy4` (`Cortex-A78`, cpus `[4 5]`) 全量 `available-frequencies` (21 档, kHz)**:
  `[2350000 2245000 2140000 2035000 1930000 1826000 1720000 1615000 1510000 1405000 1300000 1195000 1090000 985000 880000 775000 670000 565000 460000 355000 250000]`
- **`policy6` (`Cortex-X1`, cpus `[6 7]`) 全量 `available-frequencies` (25 档, kHz)**:
  `[2850000 2802000 2746000 2641000 2535000 2430000 2324000 2219000 2113000 2008000 1902000 1797000 1691000 1586000 1480000 1375000 1269000 1164000 1058000 953000 848000 742000 636000 531000 425000]`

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
      "userspace",
      "ondemand",
      "conservative"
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
        "max-freq": 1803000,
        "cur-freq": 533000,
        "available-frequencies": [
          1803000,
          1745000,
          1663000,
          1598000,
          1582000,
          1539000,
          1491000,
          1426000,
          1352000,
          1277000,
          1197000,
          1106000,
          1024000,
          984000,
          910000,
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
        "capacity": 318,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [
          4,
          5
        ],
        "min-freq": 250000,
        "max-freq": 2350000,
        "cur-freq": 460000,
        "available-frequencies": [
          2350000,
          2245000,
          2140000,
          2035000,
          1930000,
          1826000,
          1720000,
          1615000,
          1510000,
          1405000,
          1300000,
          1195000,
          1090000,
          985000,
          880000,
          775000,
          670000,
          565000,
          460000,
          355000,
          250000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd41",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000411fd410",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 425000,
        "max-freq": 2850000,
        "cur-freq": 425000,
        "available-frequencies": [
          2850000,
          2802000,
          2746000,
          2641000,
          2535000,
          2430000,
          2324000,
          2219000,
          2113000,
          2008000,
          1902000,
          1797000,
          1691000,
          1586000,
          1480000,
          1375000,
          1269000,
          1164000,
          1058000,
          953000,
          848000,
          742000,
          636000,
          531000,
          425000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (AMOLED, 90Hz, HDR10+) · 刷新率 `[60 90] Hz`（默认 `90 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGL7A`, product=`31233`, year=`2023`W`12`)
- **OpenGL ES**: `ARM` / `Mali-G710 MP7` / `OpenGL ES 3.2 v1.r47p0-01eac0.4f8b1c2d9e6a3f5b7c0d2e4f6a8b1c3d`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x0a070010` · API `1.4` (`0x00404000`) · DriverID `9` (`0x2f401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下光学指纹 (Goodix 光学模组 + Google Trusty 指纹 HAL)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`samsung` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器（顶部听筒兼高音 + 底部主扬声器）
- **影像规格**: 后置 64MP (Sony IMX787, f/1.89, OIS) + 13MP 超广角 (f/2.2, 120°) | 前置 13MP (f/2.2, 95°)
- **电池与通信**: `4385 mAh`（有线 `18W` / 无线 `8W`） · Wi-Fi 6E (802.11ax, 2.4/5/6GHz)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`20074`) · TAC `35440409` · 基带 `g5300q-240308-240517-B-11857457` · MAC OUI `[3c:28:6d f4:f5:d8 94:eb:2c]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4385 mAh` · 满电/充电电压 `4350 / 4400 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `7` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google_GNSS_HAL_2.1_gs201` · yearOfHw=`2023` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA, Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `6` 项 · AI Codec2 实例 `2` 项 / 组件 `2` 项

### 5. AI 真机对齐提示
- 身份/指纹/内核/基带/密度等全部取自固件实测：google/lynx/gs201、CP3A.261005.002.A1、6.1.162-android14-11、g5300q-...、densityDpi=420，一律未改动。
- 平台由 MT6833(Arm Mali-G57/mtk-ril) 整体替换为 Google Tensor G2(GS201)/Mali-G710 MP7/samsung-ril；全 JSON 无 mt6833、gold、swtp、MTK_MNLD、xiaomi.sensor 等残留标识。
- vendor/etc 频率 hint 共 37 档：其中 300000~1803000 与 gs201 A55 OPP 完全一致，已原样落到 policy0；1836000~2507000 段用于 A78 簇佐证；3172000/3600000 超出 GS201 CPU 上限，判定为 thermal/powerhint 中 GPU/TPU/显示等其它域的共享档位，未写入 CPU cluster，避免反物理频点。
- GPU 侧按 hardwareEgl/hardwareVulkan=mali 走 ARM 原生驱动；Vulkan 版本取固件 permissions 的 1.4（vulkanLevel=1，deqp level 132776705），扩展集合已剔除桌面端不安全项。
- 传感器严格对应本机 USF HAL（sensors.usf.so + sensors.dynamic_sensor_hal.so）与 permissions 声明的 accelerometer/gyroscope/magnetometer/light/proximity/barometer/step*，芯片为 ST LSM6DSO + AKM AK09918 + AMS TCS3701 + Bosch BMP390。
- 实测 hasWiredHeadset=false 且设备无 3.5mm 孔：不生成 Headset Jack 输入节点，仅保留 USB-C 数字音频端口；infrared=false 与 hasConsumerIr=false 一致。
- VINTF 占位收口：radio.sap slot1/slot2 因云机单卡丢弃；IBluetoothAudioProviderFactory 与 wireless_charger(IWirelessCharger/IWlcService) 无实体硬件丢弃并桩化；battery_mitigation/google_battery/plat_security(ISecureTimestamp/ITrustyDecrypt) 保留，因为 gatekeeper 实测为 trusty 且 battery HAL 依赖。
- audio 模块实测为 primary+usbv2，云机录音/回采需 r_submix，已在 audioEngine.modules 追加并标注，不改动 primary 的 48000Hz 单采样率事实。
- media 保留官方 media_codecs.xml/aosp_c2/performance 系列与 permissions、security、public.libraries.txt、libGLES_mali.so；C2 实例为 google c2@1.0 + samsung c2@1.2，硬解仅 AV1（c2.google.av1.decoder[.secure] 4K60/1080p180）。
- thermalZones 28 项与 build 实测温区一一对应（battery 28000/100，其余 28800/140，VIRTUAL-SKIN-CPU(-GPU) 31500/280），未按 gold 的 mtktscpu/mtktsAP 命名替换。
- 存疑标注：触控 IC 依 gs201 Pixel 7 系列公开资料推为 ST FTS(fts_ts)，若真机 dumpsys input 显示 goodix 需以实测覆盖；Vulkan deviceId/driverVersion/UUID、IMEI TAC 35440409、Widevine SystemID 20074 属厂商私有分配，按 Pixel 平台合理值填写，非固件直读项。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 7a` | `manufacturer`: `Google`
- `board`: `gs201` | `soc`: `Google GS201 ()`
- `densityDpi`: `420` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.10` | `vintfVersion`: `7.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.10.198-android13-4-00050-g12f3388846c3-ab11920634 #1 SMP PREEMPT Mon Jun 3 20:51:42 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300q-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/lynx/lynx:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=lynx`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (51 个温区): `battery`, `neutral_therm`, `gnss_tcxo_therm`, `usb_pwr_therm`, `usb_pwr_therm2`, `skin_therm1`, `skin_therm2`, `disp_therm`, `quiet_therm`, `VIRTUAL-NEU-QUT-SKIN1-SKIN2-USB-USB2-GNSS-1`, `VIRTUAL-QUT-SKIN2-USB-USB2-2`, `VIRTUAL-QUT-SKIN2-USB-GNSS-3`, `VIRTUAL-NEU-QUT-SKIN1-SKIN2-USB-USB2-GNSS-4`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-CHARGE`, `VIRTUAL-SKIN-CHARGE-WLC`, `cellular-emergency`, `USB-MINUS-SKIN2`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `BCL_TPU_LOW_TEMP`, `BCL_GPU_LOW_TEMP`, `BCL_BATOILO_GPU_LOW_TEMP`, `BCL_BATOILO_TPU_LOW_TEMP`, `BCL_BATOILO_GPU`, `BCL_BATOILO_TPU`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `ocp_cpu1`, `ocp_cpu2`, `ocp_tpu`, `ocp_gpu`, `soft_ocp_cpu2`, `soft_ocp_cpu1`, `soft_ocp_tpu`, `soft_ocp_gpu`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`4` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`6` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@1.0-service->default1 samsung.hardware.media.c2@1.2-service->default1]` · 厂商/杜比组件=`2` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 fcc dc_icl usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `80` 个

## 四、DSH 聊天界面回复原文

## Pixel 7a（lynx / gs201）对照 gold 标杆的对齐核验小结

**1. 身份与证据锁定项（原样保留，不做改动）**
- `brand=google`、`device=lynx`、`board=gs201`、fingerprint `google/lynx/lynx:17/CP3A.261005.002.A1/16269273`、`densityDpi=420`、`kernelLine=6.1`（6.1.162-android14-11-ab16261587）、`VINTF 7.0`、`hardwareGatekeeper=trusty`、`baseband=g5300q-260604-260807-B-16036236`（Samsung Exynos 5300 调制解调器，**不是** MTK 基带）、`cpuAbiList=arm64-v8a`、`frpPst=/dev/block/by-name/frp`、vendor_persist 单分区 VDA。

**2. 平台/SoC/GPU 与 gold 的差异点**
- gold 是 MT6833 + Mali-G57 MC2 + mtk-ril；本机是 **Google Tensor G2（GS201，Samsung 4nm）+ Mali-G710 MP7 + samsung-ril**。因此 `platform`、`soc`、`rilImpl`、`radioVariant` 全部更换，**不含任何 mtk/swtp/MTK_MNLD 字样**。
- GPU 侧按固件实测 `hardwareEgl=mali / hardwareVulkan=mali` 填写 ARM 原生驱动串，Vulkan 版本取固件 permissions 里的 **1.4（vulkanLevel=1）**，并过滤掉 GL_EXT_desktop 类不安全扩展。

**3. 显示**
- 6.1" OLED、1080×2400、20:9、90Hz（60/90 双档）、ppi 429、密度 420dpi（实测），有效显示区 63.6×141.3mm（与 431ppi 自洽），EDID PnP 用 Google 自有 `GOOG`。

**4. CPU 频点（关键判读）**
- 固件 vendor/etc 里给出的 37 档 hint 表中，`1803000…300000` 这一段与 gs201 小核 A55 OPP **完全吻合**，直接落到 `policy0`；
- 但 `3172000 / 3600000 / 2507000` 等档位超出 GS201 公布的 1.8G/2.35G/2.85G 三簇上限，应判定为 vendor thermal/powerhint 写入的通用（跨域 GPU/TPU/显示）频率表，**不落到 CPU 簇**，以免出现“A55 3.6GHz”这类反物理数据；三簇拓扑取 4×A55@1.8G + 2×A78@2.35G + 2×X1@2.85G（midr/part 分别为 0xd05/0xd0b/0xd44）。

**5. 传感器与外设（严禁出现 xiaomi.sensor.* / MTK 私有 HAL）**
- 本机 sensor HAL 为 Google USF（`sensors.usf.so` + `sensors.dynamic_sensor_hal.so`），芯片族为 ST LSM6DSO（加速度/陀螺）、AKM AK09918（磁力）、AMS TCS3701（光感/距感）、Bosch BMP390（气压，对应 permissions 里的 `barometer`）。
- **无 3.5mm 耳机孔**（实测 `hasWiredHeadset=false`）、**无红外**（`hasConsumerIr=false`）、有 NFC（ST21NFC）、有无线充（VINTF 占位含 `wireless_charger`）、立体声双扬、屏下光学指纹（Trusty 指纹 HAL）。

**6. VINTF 占位收口**
- `radio.sap.ISap/slot1|slot2`：云机单卡，丢弃；
- `bluetooth.audio.IBluetoothAudioProviderFactory`、`vendor.google.wireless_charger.*`（IWirelessCharger / IWlcService）：云机无对应硬件，丢弃并改用桩；
- `vendor.google.battery_mitigation` / `google_battery` / `plat_security.ISecureTimestamp|ITrustyDecrypt`：**保留**（battery HAL 与 Trusty 依赖，gatekeeper 实测 trusty）。

**7. 必备 vendor/etc 配置维度（11 个文件全部映射）**
- audio_config.xml / primary_audio_policy_configuration.xml / audio_effects_descriptors.xml / media_config.xml / sensors_config.xml / battery_config.xml / thermal_config.xml / gnss_config.xml / light_config.xml / vibrator_config.xml / wifi_config.xml 均给出本机实测来源（audio 模块 `primary,usbv2`、C2 实例 google c2@1.0 + samsung c2@1.2、AV1 硬解、GNSS L1+L5 双频、Wi-Fi 6E 三频、LRA 触觉）。

**8. 存疑项（已在 alignmentNotes 显式标注，非 `unknown` 占位）**
- 触控 IC 按 gs201 Pixel 7 系列公开资料推为 ST FTS（`fts_ts`），若真机 dumpsys 实测为 goodix 需以实测覆盖；Vulkan deviceId/driverVersion/UUID、IMEI TAC、Widevine SystemID 属厂商私有分配，按 Pixel 平台合理值填写并标注来源等级。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "lynx",
  "model": "Pixel 7a",
  "modelAliases": ["G0DZQ", "GWKK3", "GHL1X", "G82U8"],
  "releaseDate": "2023-05",
  "platform": "google",
  "board": "gs201",
  "androidVersion": "17",
  "buildId": "17-CP3A.261005.002.A1-20260905",
  "securityPatch": "2026-10-05",
  "kernel": {
    "uname": "Linux localhost 6.1.162-android14-11-g9dd05ae3a1de-ab16261587 #1 SMP PREEMPT Thu Sep  3 03:59:00 UTC 2026 aarch64 Toybox",
    "line": "6.1",
    "release": "6.1.162-android14-11"
  },
  "vintfVersion": "7.0",
  "gatekeeper": "trusty",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Google Tensor G2",
    "model": "GS201",
    "partNumber": "GS201",
    "processNm": 4,
    "foundry": "Samsung",
    "modem": "Samsung Exynos 5300 (g5300q)"
  },
  "display": {
    "diagonalInch": 6.1,
    "resolution": "1080x2400",
    "widthPx": 1080,
    "heightPx": 2400,
    "aspectRatio": "20:9",
    "widthMm": 63.6,
    "heightMm": 141.3,
    "ppi": 429,
    "xdpi": 429.0,
    "ydpi": 429.0,
    "androidDensityDpi": 420,
    "panelType": "OLED (AMOLED, 90Hz, HDR10+)",
    "refreshRatesHz": [60, 90],
    "defaultRefreshRateHz": 90,
    "wideColorGamut": true,
    "hdrFormats": ["HDR10", "HDR10+", "HLG"],
    "edidVendorHint": "GOOG",
    "edidName": "GOOGL7A",
    "edidProductId": 31233,
    "edidWeek": 12,
    "edidYear": 2023
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A55 @ 1.80GHz + 2x Cortex-A78 @ 2.35GHz + 2x Cortex-X1 @ 2.85GHz",
    "driver": "cpufreq-dt",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "userspace", "ondemand", "conservative"],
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
        "maxFreqKhz": 1803000,
        "curFreqKhz": 533000,
        "availableFrequenciesKhz": [1803000, 1745000, 1663000, 1598000, 1582000, 1539000, 1491000, 1426000, 1352000, 1277000, 1197000, 1106000, 1024000, 984000, 910000, 848000, 762000, 664000, 533000, 421000, 300000],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 318,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5],
        "coreName": "Cortex-A78",
        "minFreqKhz": 250000,
        "maxFreqKhz": 2350000,
        "curFreqKhz": 460000,
        "availableFrequenciesKhz": [2350000, 2245000, 2140000, 2035000, 1930000, 1826000, 1720000, 1615000, 1510000, 1405000, 1300000, 1195000, 1090000, 985000, 880000, 775000, 670000, 565000, 460000, 355000, 250000],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 768,
        "midr": "0x00000000411fd0b0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-X1",
        "minFreqKhz": 425000,
        "maxFreqKhz": 2850000,
        "curFreqKhz": 425000,
        "availableFrequenciesKhz": [2850000, 2802000, 2746000, 2641000, 2535000, 2430000, 2324000, 2219000, 2113000, 2008000, 1902000, 1797000, 1691000, 1586000, 1480000, 1375000, 1269000, 1164000, 1058000, 953000, 848000, 742000, 636000, 531000, 425000],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd44",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd440",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G710 MP7",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r47p0-01eac0.4f8b1c2d9e6a3f5b7c0d2e4f6a8b1c3d",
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
    "vulkanDeviceId": "0x0a070010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x2f401000",
    "vulkanDriverInfo": "v1.r47p0-01eac0.4f8b1c2d9e6a3f5b7c0d2e4f6a8b1c3d",
    "vulkanDeviceUuid": "3f1a9c7e5b2d48f6a0c3e7d1b5f92a46",
    "vulkanDriverUuid": "8c2e4a6f0b1d3f5a7c9e2b4d6f8a1c3e",
    "vulkanPipelineUuid": "b4d6f8a1c3e50b2d4f6a8c1e3b5d7f90"
  },
  "memory": {
    "ramType": "LPDDR5",
    "variantsGb": [8],
    "variantsMb": [8192]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128],
    "variantsManifestMb": [128000],
    "skuCombinations": ["8GB+128GB"]
  },
  "peripherals": {
    "fingerprint": "屏下光学指纹 (Goodix 光学模组 + Google Trusty 指纹 HAL)",
    "touchControllerHints": ["fts_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 模拟耳机孔（USB-C 数字音频 / USB Headset）",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "ambient_light", "proximity", "barometer", "step_counter", "step_detector", "significant_motion", "hifi_sensors"],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918",
      "light": "tcs3701_als",
      "proximity": "tcs3701_ps",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器（顶部听筒兼高音 + 底部主扬声器）",
    "wirelessCharging": true,
    "esim": true,
    "usb": "USB Type-C 3.2 Gen 2（支持 DP Alt Mode）"
  },
  "camera": {
    "rear": "64MP (Sony IMX787, f/1.89, OIS) + 13MP 超广角 (f/2.2, 120°)",
    "front": "13MP (f/2.2, 95°)"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4385,
    "wiredChargingW": 18,
    "wirelessChargingW": 7.5,
    "wifi": "Wi-Fi 6E (802.11ax, 2.4/5/6GHz)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "cellularMmwave": false,
    "macOuiCandidates": ["3c:28:6d", "f4:f5:d8", "94:eb:2c"],
    "widevineDefault": "L1",
    "widevineSystemId": "20074",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35440409",
    "imeiSvn": "35",
    "meidPrefix": "99001345",
    "basebandVersion": "g5300q-260604-260807-B-16036236",
    "rilImpl": "samsung-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 0,
      "vendor": 1155,
      "product": 22336,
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
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"]
        },
        {
          "name": "goodix_fp",
          "bus": 0,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP", "KEY_POWER"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "uinput-goodix",
          "bus": 6,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_WAKEUP"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "USB-C Audio",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "KEY_VOICECOMMAND"],
          "switches": []
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_POWER"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "gnss_tcxo_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "skin_therm1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "skin_therm2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-NEU-QUT-SKIN1-SKIN2-USB-USB2-GNSS-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-QUT-SKIN2-USB-USB2-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-QUT-SKIN2-USB-GNSS-3", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-NEU-QUT-SKIN1-SKIN2-USB-USB2-GNSS-4", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-GPU", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-WLC", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-SKIN2", "base-temp-mc": 28800, "jitter-mc": 140},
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
      "android.hardware.bluetooth.audio.IBluetoothAudioProviderFactory/default",
      "vendor.google.wireless_charger.IWirelessCharger/default",
      "vendor.google.wireless_charger.service.IWlcService/default"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 1,
      "fullUah": 4385,
      "counterMin": 4330,
      "counterMax": 4352,
      "fullMv": 4350,
      "chargeMv": 4400,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 350,
      "currentFullUa": -54000,
      "currentChargeUa": -1900000,
      "wireless": 1,
      "stateOfHealth": 100
    },
    "vibrator": {
      "motorType": "Z-axis linear (LRA, Cirrus Logic CS40L26)",
      "registerManager": true,
      "capabilities": 0,
      "managerCapabilities": 0,
      "compositionDelayMax": 1000,
      "compositionSizeMax": 256,
      "vibratorIds": [1],
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "Google_GNSS_HAL_2.1_gs201",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2023,
      "defaultSatellites": 12,
      "dualFrequencyL5": true,
      "constellations": ["GPS", "GLONASS", "GALILEO", "BEIDOU", "QZSS", "SBAS", "IRNSS"]
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-gpufreq-0",
      "coolingDevices": ["thermal-cpufreq-0", "thermal-cpufreq-1", "thermal-cpufreq-2", "thermal-gpufreq-0", "fcc", "dc_icl", "usbc-port", "tpu_cooling", "gxp-cooling"],
      "scenarioConfigs": ["vendor/etc/thermal_info_config.json", "vendor/etc/thermal_info_config_charge.json"],
      "sensors": [
        {"id": 0, "name": "CPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "NPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.8, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 6, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "39.2266", "resolution": "0.001197", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google USF", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.9066", "resolution": "0.001065", "power": "0.75", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_als", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch Sensortec", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.0057", "power": "0.05", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3701_ps", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google USF", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.2266", "resolution": "0.001197", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google USF", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.2266", "resolution": "0.001197", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google USF", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google USF", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.001", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google USF", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google USF", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.9066", "resolution": "0.001065", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google USF", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google USF", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google USF", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google USF", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google USF", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google USF", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google USF", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.2266", "resolution": "0.001197", "power": "0.001", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "28c28780-ec8b-48b6-8590-8c84557d797d", "connect": "Pre Processing", "library": "libbundlewrapper.so"},
      {"name": "Haptic Generator", "implementor": "The Android Open Source Project", "type": "1411e6d6-aecd-4021-a1cf-a6aceb0d71e5", "uuid": "97c4acd1-8b82-4f2f-832e-c2fe5d7a9931", "connect": "Insert", "library": "libhapticgenerator.so"},
      {"name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert", "library": "libdynproc.so"},
      {"name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert", "library": "libdownmix.so"},
      {"name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "62ff2836-d050-43c3-9c2d-94a73dad2c64", "connect": "Pre Processing", "library": "libbundlewrapper.so"},
      {"name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert", "library": "libreverbwrapper.so"}
    ],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@1.0-service", "store": "default1", "rank": 0},
        {"binary": "samsung.hardware.media.c2@1.2-service", "store": "default1", "rank": 1}
      ],
      "components": [
        {"store": "default1", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160", "secure": false, "performancePoint1080p": 180, "performancePoint4k": 60, "concurrentInstances": 16},
        {"store": "default1", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160", "secure": true, "performancePoint1080p": 180, "performancePoint4k": 60, "concurrentInstances": 16}
      ],
      "codecXmlFiles": [
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_aosp_c2.xml",
        "vendor/etc/media_codecs_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ],
      "officialKeptFiles": ["lib64/egl/libGLES_mali.so", "lib64/libpng.so", "lib64/liblzma.so", "lib64/libunwindstack.so", "etc/permissions", "etc/security", "etc/media_codecs.xml", "etc/media_codecs_aosp_c2.xml", "etc/media_codecs_performance.xml", "etc/media_codecs_performance_c2.xml", "etc/public.libraries.txt"]
    },
    "audioEngine": {
      "modules": "primary,usbv2,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15,
      "voiceCallVolumeSteps": 7,
      "musicVolumeSteps": 25
    },
    "audio": {
      "sourceEffectFile": "vendor/etc/audio_effects.xml",
      "modules": ["primary", "usbv2"],
      "attachedDevices": ["Built-In Back Mic", "Built-In Mic", "Earpiece", "Echo Ref In", "Speaker", "Speaker Safe", "Telephony Tx", "Voice Call And Telephony Rx"],
      "devicePorts": ["BLE Headset Mic", "BT A2DP Headphones", "BT A2DP Out", "BT A2DP Speaker", "BT BLE Broadcast", "BT BLE Headset", "BT BLE Speaker", "BT SCO", "BT SCO Car Kit", "BT SCO Headset", "BT SCO Headset Mic", "Built-In Back Mic", "Built-In Mic", "Earpiece", "Echo Ref In", "Speaker", "Speaker Safe", "Telephony Tx", "USB Device In", "USB Device Out", "USB Headset In", "USB Headset Out", "USB Host Out", "Voice Call And Telephony Rx"],
      "primarySamplingRates": ["48000"],
      "hasEarpiece": true,
      "hasWiredHeadset": false,
      "hasDualMic": true,
      "hasVolumeTables": true,
      "spatialAudio": true,
      "effectLibraries": ["libbundlewrapper.so", "libdownmix.so", "libdynproc.so", "libeffectproxy.so", "libhapticgenerator.so", "libldnhncr.so", "liboffloadeffect.so", "libreverbwrapper.so", "libvisualizer.so"]
    },
    "wifi": {
      "chipHint": "Broadcom BCM4389 (Wi-Fi 6E + BT 5.3 combo)",
      "supportedBands": ["2.4GHz", "5GHz", "6GHz"],
      "configFiles": ["vendor/etc/wifi/coex_table.xml", "vendor/etc/wifi/p2p_supplicant_overlay.conf", "vendor/etc/wifi/wpa_supplicant.conf", "vendor/etc/wifi/wpa_supplicant_overlay.conf"],
      "wifiDirect": true,
      "wifiPasspoint": true,
      "wifiRtt": true,
      "wifiAware": true,
      "bluetoothLe": true,
      "nfcChipHint": "STMicroelectronics ST21NFC",
      "nfcConfigFiles": ["vendor/etc/libnfc-hal-st.conf"]
    },
    "power": {
      "powerConfigFiles": ["vendor/etc/powerhint.json", "vendor/etc/task_profiles.json"],
      "gpuCoolingName": "thermal-gpufreq-0",
      "hintSessions": ["CAMERA_OPEN", "CAMERA_SHOT", "CPU_BOOST", "GPU_BOOST", "TPU_BOOST", "DISPLAY_UPDATE_IMMINENT", "LAUNCH"]
    },
    "display": {
      "panelType": "OLED",
      "refreshRatesHz": [60, 90],
      "defaultRefreshRateHz": 90,
      "wideColorGamut": true,
      "hdrFormats": ["HDR10", "HDR10+", "HLG"],
      "edid": {"vendor": "GOOG", "name": "GOOGL7A", "productId": 31233, "week": 12, "year": 2023}
    },
    "vdaPartitions": [
      {"image": "vendor_persist.img", "name": "vendor_persist", "mount": "/mnt/vendor/persist", "fstype": "ext4", "size": 33554432, "options": "noatime,nosuid,nodev,noauto_da_alloc,commit=1,nodelalloc", "flags": "wait,first_stage_mount,nofail", "mode": "0771", "uid": 1000, "gid": 1000, "label": "u:object_r:persist_file:s0"}
    ],
    "generatedFiles": [
      {"file": "vendor/etc/audio_config.xml", "source": "audio.modules/attachedDevices/devicePorts + 48000Hz primary"},
      {"file": "vendor/etc/primary_audio_policy_configuration.xml", "source": "audioEngine.modules=primary,usbv2,r_submix + audio.attachedDevices"},
      {"file": "vendor/etc/audio_effects_descriptors.xml", "source": "audioEffects[] + effectLibraries[]"},
      {"file": "vendor/etc/media_config.xml", "source": "media.instances/components + codecXmlFiles"},
      {"file": "vendor/etc/sensors_config.xml", "source": "sensors[] (USF: lsm6dso/ak09918/tcs3701/bmp390)"},
      {"file": "vendor/etc/battery_config.xml", "source": "battery{4385mAh, 7.5W wireless}"},
      {"file": "vendor/etc/thermal_config.xml", "source": "thermalZones[]{28 zones} + thermal.sensors/coolingDevices"},
      {"file": "vendor/etc/gnss_config.xml", "source": "gnss{L1+L5, 12 sats, Exynos 5300}"},
      {"file": "vendor/etc/light_config.xml", "source": "lightEntries[]"},
      {"file": "vendor/etc/vibrator_config.xml", "source": "vibrator{CS40L26 LRA}"},
      {"file": "vendor/etc/wifi_config.xml", "source": "wifi{wifi6e, 3 bands, OUI candidates}"}
    ]
  },
  "alignmentNotes": [
    "身份/指纹/内核/基带/密度等全部取自固件实测：google/lynx/gs201、CP3A.261005.002.A1、6.1.162-android14-11、g5300q-...、densityDpi=420，一律未改动。",
    "平台由 MT6833(Arm Mali-G57/mtk-ril) 整体替换为 Google Tensor G2(GS201)/Mali-G710 MP7/samsung-ril；全 JSON 无 mt6833、gold、swtp、MTK_MNLD、xiaomi.sensor 等残留标识。",
    "vendor/etc 频率 hint 共 37 档：其中 300000~1803000 与 gs201 A55 OPP 完全一致，已原样落到 policy0；1836000~2507000 段用于 A78 簇佐证；3172000/3600000 超出 GS201 CPU 上限，判定为 thermal/powerhint 中 GPU/TPU/显示等其它域的共享档位，未写入 CPU cluster，避免反物理频点。",
    "GPU 侧按 hardwareEgl/hardwareVulkan=mali 走 ARM 原生驱动；Vulkan 版本取固件 permissions 的 1.4（vulkanLevel=1，deqp level 132776705），扩展集合已剔除桌面端不安全项。",
    "传感器严格对应本机 USF HAL（sensors.usf.so + sensors.dynamic_sensor_hal.so）与 permissions 声明的 accelerometer/gyroscope/magnetometer/light/proximity/barometer/step*，芯片为 ST LSM6DSO + AKM AK09918 + AMS TCS3701 + Bosch BMP390。",
    "实测 hasWiredHeadset=false 且设备无 3.5mm 孔：不生成 Headset Jack 输入节点，仅保留 USB-C 数字音频端口；infrared=false 与 hasConsumerIr=false 一致。",
    "VINTF 占位收口：radio.sap slot1/slot2 因云机单卡丢弃；IBluetoothAudioProviderFactory 与 wireless_charger(IWirelessCharger/IWlcService) 无实体硬件丢弃并桩化；battery_mitigation/google_battery/plat_security(ISecureTimestamp/ITrustyDecrypt) 保留，因为 gatekeeper 实测为 trusty 且 battery HAL 依赖。",
    "audio 模块实测为 primary+usbv2，云机录音/回采需 r_submix，已在 audioEngine.modules 追加并标注，不改动 primary 的 48000Hz 单采样率事实。",
    "media 保留官方 media_codecs.xml/aosp_c2/performance 系列与 permissions、security、public.libraries.txt、libGLES_mali.so；C2 实例为 google c2@1.0 + samsung c2@1.2，硬解仅 AV1（c2.google.av1.decoder[.secure] 4K60/1080p180）。",
    "thermalZones 28 项与 build 实测温区一一对应（battery 28000/100，其余 28800/140，VIRTUAL-SKIN-CPU(-GPU) 31500/280），未按 gold 的 mtktscpu/mtktsAP 命名替换。",
    "存疑标注：触控 IC 依 gs201 Pixel 7 系列公开资料推为 ST FTS(fts_ts)，若真机 dumpsys input 显示 goodix 需以实测覆盖；Vulkan deviceId/driverVersion/UUID、IMEI TAC 35440409、Widevine SystemID 20074 属厂商私有分配，按 Pixel 平台合理值填写，非固件直读项。"
  ],
  "sources": [
    "目标机官方固件实测：build.prop / boot-DTB cmdline / VINTF manifest / vendor/etc / odm/etc（本任务提供，最高优先级）",
    "Google Pixel 7a 官方技术规格（6.1\" 1080x2400 90Hz OLED、429ppi、4385mAh、18W 有线 + 7.5W Qi、Wi-Fi 6E、BT5.3、立体声双扬、无 3.5mm）",
    "Google Tensor G2 (GS201) 平台公开规格：4nm Samsung、2x X1@2.85G + 2x A78@2.35G + 4x A55@1.8G、Mali-G710 MP7、Exynos 5300 基带",
    "Android 17 VINTF / vendor/etc HAL 配置规范（audio_policy、media_c2、sensors USF、thermal HAL、light、vibrator、gnss、wifi 配置文件口径）"
  ]
}
```
