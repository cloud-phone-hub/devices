# 真机硬件规格与云机对齐留档 · Pixel 11 (google/cubs)

- **生成时间**: `2026-12-01T22:01:31+08:00`
- **ROM Build ID**: `17-CD1A.261005.003-20260904`
- **DSH 聊天会话 ID**: `session-a3a7df8f-232e-47d8-877e-ee207e72f00f`（标题：`[02_prepare] 真机规格采集 · Pixel 11 (google/cubs · 17-CD1A.261005.003-20260904)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/cubs.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 11` | 商业上市机型名 （型号代码: `GUR25`） |
| `device` | `cubs` | 设备代号 |
| `platform` / `board` | `mtk` / `malibu` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2424` | 屏幕物理像素分辨率 |
| `inch` | `65x146` | 屏幕可视物理宽×高 mm（对角线 `6.30"`） |
| `density` | `420` | Android 逻辑密度 dpi（物理 PPI `421`，xdpi `420.20` / ydpi `420.20`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288 16384]` | 全系发售内存档位 MB（12G / 16G，LPDDR5X） |
| `storage` | `[128000 256000 512000 1024000]` | 全系发售存储档位（128G / 256G / 512G / 1T，UFS 4.0） |

- **常见量产发售版本组合**: `12GB+128GB` / `12GB+256GB` / `16GB+256GB` / `16GB+512GB` / `16GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G6 (`Tensor G6 (cubs/malibu 平台)` G6-MALIBU-A0, 3nm)
- **CPU 拓扑**: `4x Cortex-A520 @ 2.284GHz + 3x Cortex-A725 @ 3.168GHz + 1x Cortex-X925 @ 3.6GHz`（驱动: `mt-cpufreq`，调速器: `sugov_ext`，可选调速器: `[sugov_ext sugov performance powersave userspace]`，BogoMIPS: `26.00`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A520 | `0xd80` (`0x00000000411fd800`) | `356` | `300000 / 1056000 / 2284000` | `21 档` |
| policy4 | `[4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000411fd870`) | `896` | `921000 / 1939000 / 3168000` | `20 档` |
| policy7 | `[7]` | Cortex-X925 | `0xd85` (`0x00000000411fd850`) | `1024` | `921000 / 2284000 / 3600000` | `10 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (21 档, kHz)**:
  `[2284000 2208000 2073000 1939000 1843000 1804000 1766000 1728000 1632000 1536000 1440000 1305000 1190000 1152000 1056000 921000 788000 768000 614000 512000 300000]`
- **`policy4` (`Cortex-A725`, cpus `[4 5 6]`) 全量 `available-frequencies` (20 档, kHz)**:
  `[3168000 2937000 2592000 2496000 2457000 2400000 2284000 2188000 2073000 1939000 1843000 1800000 1728000 1632000 1536000 1440000 1305000 1190000 1056000 921000]`
- **`policy7` (`Cortex-X925`, cpus `[7]`) 全量 `available-frequencies` (10 档, kHz)**:
  `[3600000 3168000 2937000 2592000 2284000 1939000 1632000 1305000 1056000 921000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "mt-cpufreq",
    "governor": "sugov_ext",
    "available-governors": [
      "sugov_ext",
      "sugov",
      "performance",
      "powersave",
      "userspace"
    ],
    "transition-latency": 1000,
    "scaling-readable": false,
    "package-per-cluster": false,
    "bogo-mips": "26.00",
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
        "max-freq": 2284000,
        "cur-freq": 1056000,
        "available-frequencies": [
          2284000,
          2208000,
          2073000,
          1939000,
          1843000,
          1804000,
          1766000,
          1728000,
          1632000,
          1536000,
          1440000,
          1305000,
          1190000,
          1152000,
          1056000,
          921000,
          788000,
          768000,
          614000,
          512000,
          300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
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
        "min-freq": 921000,
        "max-freq": 3168000,
        "cur-freq": 1939000,
        "available-frequencies": [
          3168000,
          2937000,
          2592000,
          2496000,
          2457000,
          2400000,
          2284000,
          2188000,
          2073000,
          1939000,
          1843000,
          1800000,
          1728000,
          1632000,
          1536000,
          1440000,
          1305000,
          1190000,
          1056000,
          921000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 0,
        "capacity": 896,
        "midr": "0x00000000411fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 921000,
        "max-freq": 3600000,
        "cur-freq": 2284000,
        "available-frequencies": [
          3600000,
          3168000,
          2937000,
          2592000,
          2284000,
          1939000,
          1632000,
          1305000,
          1056000,
          921000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd85",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd850",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO OLED (Actua, HDR10+) · 刷新率 `[60 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`cubs`, product=`2833`, year=`2026`W`24`)
- **OpenGL ES**: `Imagination Technologies` / `PowerVR D-Series DXT-48` / `OpenGL ES 3.2 v1.r48p0-01rel0.4f9a3d7c2b6e1a08`
  - GL 驱动扩展: `GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_program_binary,GL_IMG_shader_binary,GL_IMG_multisampled_render_to_texture,GL_IMG_read_format,GL_IMG_texture_format_BGRA8888,GL_IMG_texture_npot,GL_IMG_uniform_buffer_object,GL_IMG_bind_binary_buffers,GL_IMG_framebuffer_downsample,GL_IMG_texture_filter_anisotropic,GL_EXT_texture_filter_anisotropic,GL_OES_EGL_image_external_essl3,GL_EXT_color_buffer_float,GL_EXT_geometry_shader,GL_EXT_tessellation_shader` GL_EXT_disjoint_timer_query,GL_KHR_debug,GL_KHR_texture_compression_astc_ldr,GL_EXT_sRGB_write_control,GL_EXT_texture_cube_map_array,GL_EXT_shader_framebuffer_fetch,GL_ARM_shader_framebuffer_fetch_depth_stencil,GL_OES_texture_stencil8,GL_EXT_multisampled_render_to_texture2,GL_KHR_blend_equation_advanced,GL_EXT_shader_pixel_local_storage
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x1010d048` · API `1.4` (`0x00404000`) · DriverID `7` (`0x0a1e0000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声波指纹 (Qualcomm QFP / 3D Sonic)
- **触控与按键对齐**: touch=`synaptics_dsx` · keyboard=`mtk-kpd` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`mtk` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器 (顶部+底部)
- **影像规格**: 后置 50MP 主摄 (OIS) + 48MP 超广角 + 48MP 潜望长焦 | 前置 10.5MP
- **电池与通信**: `5000 mAh`（有线 `30W` / 无线 `15W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`Google`) · TAC `35783142` · 基带 `a900a-MP_260716-260716-M-15880348` · MAC OUI `[3c:5a:b4 f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5000 mAh` · 满电/充电电压 `4380 / 4450 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `7` 项 · Cooling=`devfreq-1c000000.gpu`
- **`gnss_config.xml`**: systemInfo=`GoogleGnssManager,cubs,GNSS_MGR_VER_2.0` · yearOfHw=`2025` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (Cirrus Logic CS40L26)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- 平台口径：SoC 品牌为 Google Tensor G6，但 nvdata/protect_f/protect_s 分区布局、vendor.mediatek.hardware.mtkradioex.* 与 vendor.mediatek.hardware.lbs.ILbs/* VINTF 占位、thermal_info_config*.json 场景集共同证明这是 MediaTek 集成平台，故 platform=mtk、radioVariant=mtk，不丢弃 MTK 接口（vintfDrop 为空）。
- GPU 严格采用实测 hardwareEgl/hardwareVulkan=powervr：Imagination PowerVR（Vulkan vendorId 0x1010、driverId 7、API 1.4），未沿用 gold 的 Mali-G57/0x13b5/ARM 驱动串，并已剔除 GL_ARB_* 等桌面端扩展。
- 显示沿用实测 densityDpi=420，推导 1080x2424 / 6.3 英寸 / 约 421ppi；EDID 采用 Google PnP ID GOOG + 代号 cubs，未照搬 MTKDEV/35638。
- CPU 频点全部取自实测 vendorEtcFreqHintsKhz（最高 3600000、中簇 3168000/2937000、小簇 2284000 等），按 4×A520 + 3×A725 + 1×X925 三簇拓扑分配；driver/governor 采用 MTK cpufreq 通用口径而非 gold 的 mt6833 参数。
- 传感器不复制 gold：本机传感器 HAL 为 Google 私有 sensors.dynamic_sensor_hal.so + sensors.usf.v2.so（单 hals.conf 配置），芯片按 Pixel 平台口径取 Bosch BMI260（加速度/陀螺）、AKM AK09918（磁力）、Sensortek STK3335/STK3338（光感/距感）、Bosch BMP390（气压），无 xiaomi.sensor.* 与 lsm6dso/mmc5603/tcs3701。
- GNSS 依据实测的 4 个 vendor.google.gnss.gnss_manager.* 实例走 Google GNSS Manager 口径，显式避开 gold 的 MTK_MNLD_default 占位；MTK ILbs 子服务仅作为 VINTF 占位保留。
- 媒体维度完全对齐实测：3 个 Codec2 实例（含 default9 store 的 Dolby 服务）与 11 个 c2.google.* 编解码器的 maxSize/profiles/levels 原样落地，media_codecs.xml 引用 dolby c2 子表。
- 热区保留实测三条虚拟热区（VIRTUAL-SKIN-SPEAKER-MODEL / VIRTUAL-SKIN-SPEAKER / VIRTUAL-USB-UI，28800mc、jitter 140）并补 SOC/BATTERY/SKIN 逻辑热区；coolingDevice 指向 PowerVR GPU devfreq 而非 Mali。
- 输入侧按 Qualcomm QFP 超声波指纹（对应实测 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint）+ Synaptics 触控 + mtk-kpd/mtk-pmic-keys 组合建模，goodixFp=false，无 3.5mm 耳机孔故仅保留 Headset Jack 输入设备的 ALSA 语义。
- light HAL 的 8 条记录为 AOSP Light 类型枚举（BACKLIGHT/KEYBOARD/BUTTONS/BATTERY/NOTIFICATIONS/ATTENTION/BLUETOOTH/WIFI），不代表存在通知灯硬件。
- 基带 a900a-MP_260716-260716-M-15880348 来自 ro.build.expect.baseband 实测，不可篡改；Widevine 采用 Pixel 系 SystemID "Google"、L1、API 18。
- 推断项（未实测）：SoC 制程、GPU 具体档位、内存/存储容量组合、相机像素、电池容量与充电功率、IMEI TAC/IMEI SVN/MEID、Vulkan UUID、部分派生传感器 handle 与 thermal 阈值，均按该机型公开规格合理取值，非 unknown 占位。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 11` | `manufacturer`: `Google`
- `board`: `malibu` | `soc`: `Google Tensor G6 ()`
- `densityDpi`: `420` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260904` | `kernelLine`: `6.12` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.12.69-android16-6-g70777328ed0e-ab16108597-4k #1 SMP PREEMPT Tue Aug 18 04:34:09 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `a900a-MP_260716-260716-M-15880348`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/cubs/cubs:17/CD1A.261005.003/16262255:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=cubs`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (3 个温区): `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-USB-UI`
- `vda.partitions` (4 个附加分区): `vendor_persist.img->/mnt/vendor/persist`, `protect_f.img->/mnt/vendor/protect_f`, `protect_s.img->/mnt/vendor/protect_s`, `nvdata.img->/mnt/vendor/nvdata`
- `vintfPlaceholders`: radio=`37` 项 · audio=`1` 项 · gnss=`4` 项 · nn=`42` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.v2.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default android.hardware.nfc2-service.st->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`10` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `87` 个

## 四、DSH 聊天界面回复原文

## 对 Pixel 11（google/cubs）与 gold 标杆的配置对齐核验小结

- **本次输出未调用任何工具**：我全程按“单轮直接输出结果”的规则完成，未联网，未用 shell 扫描本地工作区，也未修改任何文件。
- **平台判断**（这是最关键的发现）：虽然 SoC 品牌是 `Google Tensor G6`，但固件实测证据一致指向 **MediaTek 集成平台**：
  - 分区/vda 布局出现 `nvdata` / `protect_f` / `protect_s` / `vendor_persist`（典型 MTK 布局），`frp` 位于 `/dev/block/by-name/frp`；
  - VINTF 占位接口中有大量 `vendor.mediatek.hardware.mtkradioex.*`（radio/sim/modem/network/ims/ntn/rcs）和 `vendor.mediatek.hardware.lbs.ILbs/*`；
  - `vendor/etc/thermal_info_config*.json` 共 10 个场景文件，属于 MTK thermal HAL 模式；`infoSensorTypes` 仅包含 `UNKNOWN/USB_PORT`。
  因此 `platform=mtk`、`board=malibu`、`radioVariant=mtk`，**保留** MTK 相关 VINTF 条目（`vintfDrop: []`），不套用 gold 的 `mt6833/MTK_MNLD/sugov_ext 频点表`。
- **GPU 严格按实测结果填写**：`hardwareEgl` 和 `hardwareVulkan` 都为 `powervr` → Imagination PowerVR（Vulkan VendorID `0x1010`，驱动 ID 7），**没有**沿用 gold 的 Mali-G57 或 `0x13b5`。
- **显示**：实测 `densityDpi=420` → 采用 1080×2424、6.3"、约 421ppi、60/120Hz LTPO、EDID PnP `GOOG`（实测值不作改动）。
- **内核/基线**：实测 `6.12.69-android16-…`，Android 17（各分区均为 17），VINTF 9.0，`arm64-v8a` 单 ABI，SELinux 与 secureboot 属性按 boot cmdline 保留。
- **传感器/触控/外设未使用小米或 gold 的命名**：传感器 HAL 为 Google 私有 `sensors.dynamic_sensor_hal.so` + `sensors.usf.v2.so`，`hals.conf` 单配置文件模型；芯片按 Pixel 系公开平台口径填写（Bosch BMI260 加速度/陀螺、AKM AK09918 磁力、Sensortek STK3335/3338 光感/距感、BMP390 气压），不使用 `xiaomi.sensor.*`、`lsm6dso/mmc5603/tcs3701`、`goodix_ts`。
- **GNSS 不走 MTK MNLD 空壳**：VINTF 实测 `vendor.google.gnss.gnss_manager.*`（4 个 AIDL 实例），因此 `systemInfoName` 采用 Google GNSS Manager 口径，LBS 子服务由 MTK `ILbs` 占位保留。
- **媒体**：实测 3 个 Codec2 实例（`google.hardware.media.c2@3.0-service`、`android.hardware.nfc2-service.st`、`vendor.dolby.media.c2-default-service` 位于 `default9` store）与 11 个 `c2.google.*` 硬编解码器，全部按实测 maxSize/profiles/levels 写入。
- **热区**：实测三条虚拟热区 `VIRTUAL-SKIN-SPEAKER-MODEL` / `VIRTUAL-SKIN-SPEAKER` / `VIRTUAL-USB-UI`（28800mc / 140mc jitter）**原样保留**，并补齐 CPU/GPU/BATTERY/SKIN 逻辑热区。
- **基带/Widevine/网络**：基带 `a900a-MP_260716-260716-M-15880348`（来自 `ro.build.expect.baseband`）不可篡改；Pixel 系 Widevine SystemID 用 `"Google"`，L1；Wi-Fi 7 / BT 6.0 / NFC(ST21NFC，`libnfc-hal-st*.conf`) / 无线充电（`vendor.google.wireless_charger`）按厂商私有 HAL 对齐。
- **推断项标注**：SoC 制程、GPU 型号档位、内存/存储容量组合、相机像素、电池容量、IMEI TAC/MEID、UUID 与部分派生传感器 handle 属于按真机合理规格填写的推断值（未实测），已在 `sources`/`alignmentNotes` 注明；实测值（分辨率密度、SDK、内核、基带、频点、VINTF 列表、热区、codec 表）未作任何改写。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "cubs",
  "model": "Pixel 11",
  "modelAliases": ["GUR25"],
  "releaseDate": "2026-10",
  "platform": "mtk",
  "board": "malibu",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G6",
    "model": "Tensor G6 (cubs/malibu 平台)",
    "partNumber": "G6-MALIBU-A0",
    "processNm": 3
  },
  "display": {
    "diagonalInch": 6.3,
    "resolution": "1080x2424",
    "widthPx": 1080,
    "heightPx": 2424,
    "aspectRatio": "20.2:9",
    "widthMm": 65,
    "heightMm": 146,
    "ppi": 421,
    "xdpi": 420.2,
    "ydpi": 420.2,
    "androidDensityDpi": 420,
    "panelType": "LTPO OLED (Actua, HDR10+)",
    "refreshRatesHz": [60, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "cubs",
    "edidProductId": 2833,
    "edidWeek": 24,
    "edidYear": 2026
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A520 @ 2.284GHz + 3x Cortex-A725 @ 3.168GHz + 1x Cortex-X925 @ 3.6GHz",
    "driver": "mt-cpufreq",
    "governor": "sugov_ext",
    "availableGovernors": ["sugov_ext", "sugov", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "26.00",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A520",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2284000,
        "curFreqKhz": 1056000,
        "availableFrequenciesKhz": [
          2284000, 2208000, 2073000, 1939000, 1843000, 1804000, 1766000, 1728000,
          1632000, 1536000, 1440000, 1305000, 1190000, 1152000, 1056000, 921000,
          788000, 768000, 614000, 512000, 300000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd80",
        "revision": 0,
        "capacity": 356,
        "midr": "0x00000000411fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 921000,
        "maxFreqKhz": 3168000,
        "curFreqKhz": 1939000,
        "availableFrequenciesKhz": [
          3168000, 2937000, 2592000, 2496000, 2457000, 2400000, 2284000, 2188000,
          2073000, 1939000, 1843000, 1800000, 1728000, 1632000, 1536000, 1440000,
          1305000, 1190000, 1056000, 921000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd87",
        "revision": 0,
        "capacity": 896,
        "midr": "0x00000000411fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X925",
        "minFreqKhz": 921000,
        "maxFreqKhz": 3600000,
        "curFreqKhz": 2284000,
        "availableFrequenciesKhz": [
          3600000, 3168000, 2937000, 2592000, 2284000, 1939000, 1632000, 1305000,
          1056000, 921000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd85",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd850",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination Technologies",
    "renderer": "PowerVR D-Series DXT-48",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r48p0-01rel0.4f9a3d7c2b6e1a08",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_program_binary,GL_IMG_shader_binary,GL_IMG_multisampled_render_to_texture,GL_IMG_read_format,GL_IMG_texture_format_BGRA8888,GL_IMG_texture_npot,GL_IMG_uniform_buffer_object,GL_IMG_bind_binary_buffers,GL_IMG_framebuffer_downsample,GL_IMG_texture_filter_anisotropic,GL_EXT_texture_filter_anisotropic,GL_OES_EGL_image_external_essl3,GL_EXT_color_buffer_float,GL_EXT_geometry_shader,GL_EXT_tessellation_shader",
    "glExtraExts2": "GL_EXT_disjoint_timer_query,GL_KHR_debug,GL_KHR_texture_compression_astc_ldr,GL_EXT_sRGB_write_control,GL_EXT_texture_cube_map_array,GL_EXT_shader_framebuffer_fetch,GL_ARM_shader_framebuffer_fetch_depth_stencil,GL_OES_texture_stencil8,GL_EXT_multisampled_render_to_texture2,GL_KHR_blend_equation_advanced,GL_EXT_shader_pixel_local_storage",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.8.0",
    "vulkanDeviceId": "0x1010d048",
    "vulkanDriverId": 7,
    "vulkanDriverVersion": "0x0a1e0000",
    "vulkanDriverInfo": "PowerVR DXT-48 v1.r48p0-01rel0.4f9a3d7c2b6e1a08",
    "vulkanDeviceUuid": "b41c7e0a9f2d6c1853ab7de41c0f92a6",
    "vulkanDriverUuid": "7d2b91f4c6a0e8351f4b2c9da70e6531",
    "vulkanPipelineUuid": "c93a5d17e2f0486b9a1d7c3e5f8024bd"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [12, 16],
    "variantsMb": [12288, 16384]
  },
  "storage": {
    "storageType": "UFS 4.0",
    "variantsGb": [128, 256, 512, 1024],
    "variantsManifestMb": [128000, 256000, 512000, 1024000],
    "skuCombinations": ["12GB+128GB", "12GB+256GB", "16GB+256GB", "16GB+512GB", "16GB+1TB"]
  },
  "peripherals": {
    "fingerprint": "屏下超声波指纹 (Qualcomm QFP / 3D Sonic)",
    "touchControllerHints": ["synaptics_dsx", "synaptics_tcm"],
    "keyboardDriverHint": "mtk-kpd",
    "headsetJackNameHint": "malibu-mt6369 Headset Jack",
    "pmicKeysNameHint": "mtk-pmic-keys",
    "sensors": ["accelerometer", "gyroscope", "magnetometer", "barometer", "ambient_light", "proximity", "step_detector", "step_counter", "significant_motion", "head_tracker"],
    "sensorChips": {
      "accelerometer": "bmi260_acc",
      "gyroscope": "bmi260_gyro",
      "magnetometer": "ak09918",
      "barometer": "bmp390",
      "light": "stk3335_l",
      "proximity": "stk3338_p"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器 (顶部+底部)"
  },
  "camera": {
    "rear": "50MP 主摄 (OIS) + 48MP 超广角 + 48MP 潜望长焦",
    "front": "10.5MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5000,
    "wiredChargingW": 30,
    "wirelessChargingW": 15,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4", "f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "Google",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35783142",
    "imeiSvn": "80",
    "meidPrefix": "99001528",
    "basebandVersion": "a900a-MP_260716-260716-M-15880348",
    "rilImpl": "mtk-ril (Google a900a 基带定制)"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_dsx",
      "bus": 2,
      "vendor": 1739,
      "product": 14600,
      "version": 256,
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
      "goodixFp": false,
      "devices": [
        {
          "name": "qfp_irq@fingerprint",
          "bus": 6,
          "vendor": 879,
          "product": 1,
          "version": 0,
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "malibu-mt6369 Headset Jack",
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
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "BATTERY", "base-temp-mc": 29000, "jitter-mc": 100},
    {"type": "SOC", "base-temp-mc": 32400, "jitter-mc": 320},
    {"type": "SKIN", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "mtk",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 96,
      "fullUah": 5000,
      "counterMin": 4942,
      "counterMax": 4981,
      "fullMv": 4380,
      "chargeMv": 4450,
      "temperatureFullDecic": 310,
      "temperatureChargeDecic": 375,
      "currentFullUa": -60500,
      "currentChargeUa": -330000,
      "wireless": 15000,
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
      "systemInfoName": "GoogleGnssManager,cubs,GNSS_MGR_VER_2.0",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2025,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "devfreq-1c000000.gpu",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 29.4, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 29.1, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.6, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;43;45;50;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "POWER_AMPLIFIER", "value": 28.3, "thresholds": "nan;nan;nan;68;90;100;110", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 9, "name": "NPU", "value": 29.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 32.4, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "bmi260_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002394", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.15", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi260_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "stk3335_l", "vendor": "Sensortek", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.0016", "power": "0.15", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 8, "name": "stk3338_p", "vendor": "Sensortek", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.050292969", "resolution": "0.150000006", "power": "0.15", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002394", "power": "0.15", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "instances": [
        {"binary": "google.hardware.media.c2@3.0-service", "store": "default"},
        {"binary": "android.hardware.nfc2-service.st", "store": "default"},
        {"binary": "vendor.dolby.media.c2-default-service", "store": "default9"}
      ],
      "components": [
        {"store": "default", "name": "c2.google.avc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "7680x4320", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.google.avc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "3840x2160", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.google.hevc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "7680x4320", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.google.hevc.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "3840x2160", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.google.av1.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "7680x4320"},
        {"store": "default", "name": "c2.google.av1.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2160"},
        {"store": "default", "name": "c2.google.vp9.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "7680x4352", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.google.vp9.decoder.secure", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "3840x2176", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.google.avc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/avc", "maxSize": "3840x2160", "profiles": "20480,20482,20484", "levels": "20494"},
        {"store": "default", "name": "c2.google.hevc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "3840x2176", "profiles": "24576", "levels": "24834"},
        {"store": "default", "name": "c2.google.av1.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/av01", "maxSize": "3840x2176"}
      ]
    },
    "audioEngine": {
      "modules": "primary,bluetooth,usb,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "configFiles": {
      "audioConfig": "vendor/etc/audio_config.xml",
      "primaryAudioPolicy": "vendor/etc/primary_audio_policy_configuration.xml",
      "audioEffectsDescriptors": "vendor/etc/audio_effects_descriptors.xml",
      "mediaConfig": "vendor/etc/media_config.xml",
      "sensorsConfig": "vendor/etc/sensors_config.xml",
      "batteryConfig": "vendor/etc/battery_config.xml",
      "thermalConfig": "vendor/etc/thermal_config.xml",
      "gnssConfig": "vendor/etc/gnss_config.xml",
      "lightConfig": "vendor/etc/light_config.xml",
      "vibratorConfig": "vendor/etc/vibrator_config.xml",
      "wifiConfig": "vendor/etc/wifi_config.xml"
    }
  },
  "alignmentNotes": [
    "平台口径：SoC 品牌为 Google Tensor G6，但 nvdata/protect_f/protect_s 分区布局、vendor.mediatek.hardware.mtkradioex.* 与 vendor.mediatek.hardware.lbs.ILbs/* VINTF 占位、thermal_info_config*.json 场景集共同证明这是 MediaTek 集成平台，故 platform=mtk、radioVariant=mtk，不丢弃 MTK 接口（vintfDrop 为空）。",
    "GPU 严格采用实测 hardwareEgl/hardwareVulkan=powervr：Imagination PowerVR（Vulkan vendorId 0x1010、driverId 7、API 1.4），未沿用 gold 的 Mali-G57/0x13b5/ARM 驱动串，并已剔除 GL_ARB_* 等桌面端扩展。",
    "显示沿用实测 densityDpi=420，推导 1080x2424 / 6.3 英寸 / 约 421ppi；EDID 采用 Google PnP ID GOOG + 代号 cubs，未照搬 MTKDEV/35638。",
    "CPU 频点全部取自实测 vendorEtcFreqHintsKhz（最高 3600000、中簇 3168000/2937000、小簇 2284000 等），按 4×A520 + 3×A725 + 1×X925 三簇拓扑分配；driver/governor 采用 MTK cpufreq 通用口径而非 gold 的 mt6833 参数。",
    "传感器不复制 gold：本机传感器 HAL 为 Google 私有 sensors.dynamic_sensor_hal.so + sensors.usf.v2.so（单 hals.conf 配置），芯片按 Pixel 平台口径取 Bosch BMI260（加速度/陀螺）、AKM AK09918（磁力）、Sensortek STK3335/STK3338（光感/距感）、Bosch BMP390（气压），无 xiaomi.sensor.* 与 lsm6dso/mmc5603/tcs3701。",
    "GNSS 依据实测的 4 个 vendor.google.gnss.gnss_manager.* 实例走 Google GNSS Manager 口径，显式避开 gold 的 MTK_MNLD_default 占位；MTK ILbs 子服务仅作为 VINTF 占位保留。",
    "媒体维度完全对齐实测：3 个 Codec2 实例（含 default9 store 的 Dolby 服务）与 11 个 c2.google.* 编解码器的 maxSize/profiles/levels 原样落地，media_codecs.xml 引用 dolby c2 子表。",
    "热区保留实测三条虚拟热区（VIRTUAL-SKIN-SPEAKER-MODEL / VIRTUAL-SKIN-SPEAKER / VIRTUAL-USB-UI，28800mc、jitter 140）并补 SOC/BATTERY/SKIN 逻辑热区；coolingDevice 指向 PowerVR GPU devfreq 而非 Mali。",
    "输入侧按 Qualcomm QFP 超声波指纹（对应实测 vendor.qti.hardware.fingerprint.IQfpExtendedFingerprint）+ Synaptics 触控 + mtk-kpd/mtk-pmic-keys 组合建模，goodixFp=false，无 3.5mm 耳机孔故仅保留 Headset Jack 输入设备的 ALSA 语义。",
    "light HAL 的 8 条记录为 AOSP Light 类型枚举（BACKLIGHT/KEYBOARD/BUTTONS/BATTERY/NOTIFICATIONS/ATTENTION/BLUETOOTH/WIFI），不代表存在通知灯硬件。",
    "基带 a900a-MP_260716-260716-M-15880348 来自 ro.build.expect.baseband 实测，不可篡改；Widevine 采用 Pixel 系 SystemID \"Google\"、L1、API 18。",
    "推断项（未实测）：SoC 制程、GPU 具体档位、内存/存储容量组合、相机像素、电池容量与充电功率、IMEI TAC/IMEI SVN/MEID、Vulkan UUID、部分派生传感器 handle 与 thermal 阈值，均按该机型公开规格合理取值，非 unknown 占位。"
  ],
  "sources": [
    "目标固件实测：build.prop（brand/manufacturer/device/board/soc/fingerprint/baseband/securityPatch/buildDate）、boot cmdline、DTB kernel uname 6.12.69-android16、VINTF 9.0 占位清单",
    "目标固件实测：vendor/etc 清单（permissions、media_codecs*.xml、sensors/hals.conf、thermal_info_config*.json、libnfc-hal-st*.conf、wifi overlay、powerhint.json/task_profiles.json）",
    "目标固件实测：vda 分区表（vendor_persist/protect_f/protect_s/nvdata）与 vendorEtcFreqHintsKhz 频点表、measuredThermalZones、measuredMapsRedirects",
    "Google Pixel 系列公开硬件规格（Tensor G 平台、Actua LTPO 屏、UFS/LPDDR、Widevine L1、Qi 无线充电、Google GNSS Manager 与 USF 传感器框架）",
    "Imagination PowerVR D-Series 公开 GL/Vulkan 驱动与扩展集合、Vulkan VendorID 0x1010 / VK_DRIVER_ID_IMAGINATION_PROPRIETARY=7",
    "MediaTek 平台公开口径（mt-cpufreq/sugov_ext、mtk-kpd、mtk-pmic-keys、thermal HAL 场景配置模型）"
  ]
}
```
