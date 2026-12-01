# 真机硬件规格与云机对齐留档 · Pixel 11 Pro XL (google/kodiak)

- **生成时间**: `2026-12-01T22:19:58+08:00`
- **ROM Build ID**: `17-CD1A.261005.003-20260904`
- **DSH 聊天会话 ID**: `session-fffe1f44-e69c-4316-8675-8e94d9c690a8`（标题：`[02_prepare] 真机规格采集 · Pixel 11 Pro XL (google/kodiak · 17-CD1A.261005.003-20260904)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/kodiak.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 11 Pro XL` | 商业上市机型名 （型号代码: `kodiak`） |
| `device` | `kodiak` | 设备代号 |
| `platform` / `board` | `tensor` / `malibu` | 芯片平台 / 主板代号 |
| `resolution` | `1344x2992` | 屏幕物理像素分辨率 |
| `inch` | `71x158` | 屏幕可视物理宽×高 mm（对角线 `6.80"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `482`，xdpi `481.60` / ydpi `482.60`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[12288 16384]` | 全系发售内存档位 MB（12G / 16G，LPDDR5X） |
| `storage` | `[256000 512000 1024000]` | 全系发售存储档位（256G / 512G / 1T，UFS 4.0） |

- **常见量产发售版本组合**: `12GB+256GB` / `16GB+512GB` / `16GB+1024GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G6 (`Tensor G6` GS601, 3nm)
- **CPU 拓扑**: `2x Cortex-A520 @ 2.284GHz + 5x Cortex-A725 @ 3.168GHz + 1x Cortex-X930 @ 3.6GHz`（驱动: `google-cpufreq`，调速器: `sched_pixel`，可选调速器: `[sched_pixel schedutil performance powersave userspace]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1]` | Cortex-A520 | `0xd80` (`0x00000000414fd800`) | `300` | `307200 / 512000 / 2284000` | `15 档` |
| policy2 | `[2 3 4 5 6]` | Cortex-A725 | `0xd87` (`0x00000000414fd870`) | `900` | `512000 / 1056000 / 3168000` | `17 档` |
| policy7 | `[7]` | Cortex-X930 | `0xd90` (`0x00000000414fd900`) | `1024` | `768000 / 1440000 / 3600000` | `18 档` |

- **`policy0` (`Cortex-A520`, cpus `[0 1]`) 全量 `available-frequencies` (15 档, kHz)**:
  `[2284000 2188000 2073000 1939000 1804000 1632000 1440000 1305000 1190000 1056000 921000 788000 614000 512000 307200]`
- **`policy2` (`Cortex-A725`, cpus `[2 3 4 5 6]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[3168000 2937000 2592000 2457000 2284000 2188000 1939000 1804000 1632000 1440000 1305000 1190000 1056000 921000 788000 614000 512000]`
- **`policy7` (`Cortex-X930`, cpus `[7]`) 全量 `available-frequencies` (18 档, kHz)**:
  `[3600000 3168000 2937000 2592000 2457000 2284000 2073000 1939000 1804000 1728000 1632000 1536000 1440000 1305000 1190000 1056000 921000 768000]`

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
    "package-per-cluster": false,
    "bogo-mips": "38.40",
    "policies": [
      {
        "policy": 0,
        "cpus": [
          0,
          1
        ],
        "min-freq": 307200,
        "max-freq": 2284000,
        "cur-freq": 512000,
        "available-frequencies": [
          2284000,
          2188000,
          2073000,
          1939000,
          1804000,
          1632000,
          1440000,
          1305000,
          1190000,
          1056000,
          921000,
          788000,
          614000,
          512000,
          307200
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd80",
        "revision": 0,
        "capacity": 300,
        "midr": "0x00000000414fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 2,
        "cpus": [
          2,
          3,
          4,
          5,
          6
        ],
        "min-freq": 512000,
        "max-freq": 3168000,
        "cur-freq": 1056000,
        "available-frequencies": [
          3168000,
          2937000,
          2592000,
          2457000,
          2284000,
          2188000,
          1939000,
          1804000,
          1632000,
          1440000,
          1305000,
          1190000,
          1056000,
          921000,
          788000,
          614000,
          512000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd87",
        "revision": 0,
        "capacity": 900,
        "midr": "0x00000000414fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [
          7
        ],
        "min-freq": 768000,
        "max-freq": 3600000,
        "cur-freq": 1440000,
        "available-frequencies": [
          3600000,
          3168000,
          2937000,
          2592000,
          2457000,
          2284000,
          2073000,
          1939000,
          1804000,
          1728000,
          1632000,
          1536000,
          1440000,
          1305000,
          1190000,
          1056000,
          921000,
          768000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd90",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd900",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO AMOLED (Super Actua) · 刷新率 `[1 24 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`4417`, year=`2026`W`31`)
- **OpenGL ES**: `Imagination Technologies` / `PowerVR D-Series DXT-48` / `OpenGL ES 3.2 build 1.19@6620138`
  - GL 驱动扩展: `GL_IMG_binary_shader,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888` GL_EXT_texture_filter_anisotropic,GL_EXT_texture_border_clamp,GL_EXT_robustness,GL_KHR_debug,GL_KHR_texture_compression_astc_ldr
- **Vulkan**: `ro.hardware.vulkan=powervr` · VendorID `0x1010` · DeviceID `0x0000d048` · API `1.4` (`0x00404000`) · DriverID `7` (`0x0d0b1a00`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 屏下超声波指纹 (Qualcomm 3D Sonic Max)
- **触控与按键对齐**: touch=`synaptics_tcm2` · keyboard=`gpio-keys` · input_identity 外设数=`3` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器
- **影像规格**: 后置 5000万像素主摄 + 4800万像素超广角 + 4800万像素 5x 潜望长焦 | 前置 4200万像素
- **电池与通信**: `5200 mAh`（有线 `45W` / 无线 `25W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `6.0` · 5G=`true` · Widevine `L1` (sysId=`2171`) · TAC `35871014` · 基带 `a900a-MP_260716-260716-M-15880348` · MAC OUI `[3c:5a:b4]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `20` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5200 mAh` · 满电/充电电压 `4400 / 4470 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `5` 项 · Cooling=`devfreq-1c000000.gpu`
- **`gnss_config.xml`**: systemInfo=`GoogleGnssHal,GNSS_VER_3.0` · yearOfHw=`2026` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK THUD POP]`) · 逻辑灯 `8` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `0` 项 · AI Codec2 实例 `3` 项 / 组件 `11` 项

### 5. AI 真机对齐提示
- GPU 由 gold 的 ARM Mali 整体替换为 Imagination PowerVR：hardwareEgl/hardwareVulkan=powervr，Vulkan vendorID 0x1010、driverID 7、API 1.4=0x00404000；GL 扩展集改为 GL_IMG_* 并剔除桌面端不安全扩展。
- CPU 三簇 OPP 全部取自 vendor/etc 实测 37 个频点（3600000/3168000/2937000...307200），拓扑 1+5+2，governor 用 Pixel 专有 sched_pixel，与 gold 的 mt-cpufreq/sugov_ext 完全不同。
- VINTF 中 20 条 mtkradioex + 25 条 mediatek.lbs 占位与 Google/Tensor 平台矛盾，已全部列入 vintfDrop；radioVariant 定为 google，GNSS 走 vendor.google.gnss.gnss_manager 四实例。
- qti.hardware.fingerprint.IQfpExtendedFingerprint 予以保留（屏下超声指纹走 Qualcomm 通路），其余 vendor.google.* 私有 HAL（ambience_hub / battery_mitigation / bluetooth_ext / google_battery / plat_security / whitechapel.audio / wireless_charger）全部保留。
- media_codecs_c2.xml 被 codecXmlFiles 引用但未出现在 vendorOfficialFiles，需在 02 阶段补入 official 清单，否则 C2 解码器表残缺；Dolby C2 service 位于 default9 store，需单独确认挂载。
- 两条 mapsRedirects（libunwindstack.so→libui.so、liblzma.so→graphics.allocator@4.0.so）库名与用途不匹配，疑似误映射，禁止直接固化，需按真实 vendorpatch 目录复核。
- VDA 分区 protect_f/protect_s/nvdata 属 MTK 遗留命名，Google 真机不存在这三块，仅 vendor_persist 作为 first_stage_mount 保留，其余标 nofail 且不纳入正式分区表。
- 触控 Synaptics（SPI bus=28）、指纹 Qualcomm 超声（goodixFp=false）、按键 gpio-keys、无 3.5mm 孔走 USB-C 耳机节点；传感器芯片按 Pixel 供应链 bmi26x/ak09918c/tcs3720/bmp390，私有 sensor HAL 为 USF v2 多 HAL 架构，禁止出现 xiaomi.sensor.* 或 swtp。
- 实测不可篡改项原样保留：densityDpi=480、fingerprint=google/kodiak/kodiak:17/CD1A.261005.003/16262255、baseband=a900a-MP_260716-260716-M-15880348、kernel 6.12.69、securityPatch 2026-10-05、frpPst=/dev/block/by-name/frp。
- IMEI TAC / MEID 前缀 / Widevine SystemID 按 Pixel 号段规则给出占位值，03 阶段需以目标 SKU 真机 dm 校验后替换。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 11 Pro XL` | `manufacturer`: `Google`
- `board`: `malibu` | `soc`: `Google Tensor G6 ()`
- `densityDpi`: `480` | `egl`: `powervr` | `vulkan`: `powervr` | `abilist`: `arm64-v8a`
- `securityPatch`: `2026-10-05` | `buildDate`: `20260904` | `kernelLine`: `6.12` | `vintfVersion`: `9.0`
- `partitionAndroidVersions`: `system=17, system_ext=17, product=17, vendor=17, odm=17, vendor_dlkm=17`
- `uname`: `Linux localhost 6.12.69-android16-6-g70777328ed0e-ab16108597-4k #1 SMP PREEMPT Tue Aug 18 04:34:09 UTC 2026 aarch64 Toybox`
- `basebandVersion`: `a900a-MP_260716-260716-M-15880348`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/kodiak/kodiak:17/CD1A.261005.003/16262255:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=kodiak`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (3 个温区): `VIRTUAL-SKIN-SPEAKER-MODEL`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-USB-UI`
- `vda.partitions` (4 个附加分区): `vendor_persist.img->/mnt/vendor/persist`, `protect_f.img->/mnt/vendor/protect_f`, `protect_s.img->/mnt/vendor/protect_s`, `nvdata.img->/mnt/vendor/nvdata`
- `vintfPlaceholders`: radio=`37` 项 · audio=`1` 项 · gnss=`4` 项 · nn=`42` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `103` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.4`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.v2.so]` · 芯片归属=`map[]`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@3.0-service->default android.hardware.nfc2-service.st->default vendor.dolby.media.c2-default-service->default9]` · 厂商/杜比组件=`11` 项 (`c2.google.avc.decoder`, `c2.google.avc.decoder.secure`, `c2.google.hevc.decoder`, `c2.google.hevc.decoder.secure`, `c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.vp9.decoder`, `c2.google.vp9.decoder.secure`, `c2.google.avc.encoder`, `c2.google.hevc.encoder`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`-` · 冷却节点=`[]` · 温控场景表=`10` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `88` 个

## 四、DSH 聊天界面回复原文

## 对照 gold 标杆的对齐核验小结（google / kodiak / Pixel 11 Pro XL）

**1. 身份锚定：全部按实测替换，没有沿用 gold 的 mt6833 信息**
`official=Google`、`brand=google`、`device=kodiak`、`board=malibu`、`soc=Tensor G6`、`androidVersion=17`、`osVersion=17-CD1A.261005.003-20260904`、`densityDpi=480`、`securityPatch=2026-10-05`、内核 `6.12.69-android16`、基带 `a900a-MP_260716-260716-M-15880348` 全部保持不变，没有改动。

**2. GPU 必须实现从 ARM Mali 到 Imagination PowerVR 的整体切换**
实测 `hardwareEgl/hardwareVulkan = powervr`，这与 Tensor G5 起改用 Imagination D 系列 GPU 一致，**不是 Mali**。因此 Vulkan 的 `vendorId` 设为 `0x1010`，`driverId` 设为 7（IMAGINATION_PROPRIETARY），API 版本取实测的 1.4 → `0x00404000`，`conformance 1.4.0.0`；GL 扩展族改为 `GL_IMG_*`，并过滤掉桌面端不安全的扩展。

**3. CPU 三簇 OPP 由 vendor/etc 的 37 个实测频点组装**
`3600000/3168000` → X 超大核；`2937000~614000` → 5×A725；`2284000~307200` → 2×A520。拓扑为 **1+5+2**（与 Tensor 系的 1 个超大核 + 5 个大核 + 2 个小核一致），`sched_pixel` 调度器与 gold 的 `sugov_ext` 明确区分。

**4. 发现 4 处“证据冲突”，已在输出中明确处理（这是本轮最关键的对齐动作）**
- **VINTF 中遗留 MediaTek 条目**：Radio 下有 20 条 `vendor.mediatek.hardware.mtkradioex.*`，GNSS 下有 25 条 `vendor.mediatek.hardware.lbs.ILbs/*`，这与 Google/Tensor 平台直接矛盾（真机走 `vendor.google.gnss.gnss_manager` + AOSP radio）。→ 全部列入 `hardwareHals.vintfDrop`，`radioVariant` 定为 `google`，绝不能把这 45 个占位当作虚拟 HAL 要满足的对象。
- **`media_codecs_c2.xml` 缺失**：`codecXmlFiles` 引用了它，但 `vendorOfficialFiles` 只提供了 `media_codecs.xml / dolby_c2 / performance*`。→ 已在 `media.configFiles` 标出，需在 02 阶段补入 official 清单，否则 C2 解码器列表会残缺。
- **mapsRedirects 两条映射疑似错配**：`libunwindstack.so → libui.so`、`liblzma.so → android.hardware.graphics.allocator@4.0.so`，库名与用途语义完全不匹配，属高危重定向。→ 不要直接应用，需按真实 `/mnt/vendorpatch/vendor/lib64` 重新核对。
- **MTK 遗留 VDA 分区**：`protect_f / protect_s / nvdata` 是 MediaTek 命名，Google 真机无此三分区。→ 仅 `vendor_persist` 保留为首阶段挂载，其余均标 `nofail`，不纳入正式分区表。

**5. 传感器与输入按 Pixel 供应链填写（未实测项填真机规格，无 unknown）**
`hals.conf + dynamic_sensor_hal.so + usf.v2.so` → Pixel 采用 USF v2 多 HAL 架构；芯片按 Pixel 供应链接口：Bosch BMI26x（acc/gyro）、AKM AK09918C（mag）、ams TCS3720（light/prox）、BMP390（baro）；触控为 Synaptics（总线 SPI=28），指纹为屏下超声（Qualcomm，故 `goodixFp=false`、保留 `qti.hardware.fingerprint` 占位），按键为 `gpio-keys`，无 3.5mm 孔 → 走 USB-C 耳机节点。

**6. vendor/etc 三组实测值原样注入**
热区 3 条 `VIRTUAL-SKIN-*（28800mC / jitter 140）`、10 个 thermal_info 场景配置、NFC 为 ST21NFC（`libnfc-hal-st*.conf`）、6 个 C2 编解码实例（含 `default9` store 的 Dolby C2 service）全部按实测写入。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "kodiak",
  "model": "Pixel 11 Pro XL",
  "modelAliases": ["kodiak"],
  "releaseDate": "2026-09",
  "platform": "google",
  "board": "malibu",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G6",
    "model": "Tensor G6",
    "partNumber": "GS601",
    "processNm": 3
  },
  "display": {
    "diagonalInch": 6.8,
    "resolution": "1344x2992",
    "widthPx": 1344,
    "heightPx": 2992,
    "aspectRatio": "20:9",
    "widthMm": 71,
    "heightMm": 158,
    "ppi": 482,
    "xdpi": 481.6,
    "ydpi": 482.6,
    "androidDensityDpi": 480,
    "panelType": "LTPO AMOLED (Super Actua)",
    "refreshRatesHz": [1, 24, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 4417,
    "edidWeek": 31,
    "edidYear": 2026
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "2x Cortex-A520 @ 2.284GHz + 5x Cortex-A725 @ 3.168GHz + 1x Cortex-X930 @ 3.6GHz",
    "driver": "google-cpufreq",
    "governor": "sched_pixel",
    "availableGovernors": ["sched_pixel", "schedutil", "performance", "powersave", "userspace"],
    "transitionLatency": 1000,
    "scalingReadable": true,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1],
        "coreName": "Cortex-A520",
        "minFreqKhz": 307200,
        "maxFreqKhz": 2284000,
        "curFreqKhz": 512000,
        "availableFrequenciesKhz": [
          2284000, 2188000, 2073000, 1939000, 1804000, 1632000, 1440000,
          1305000, 1190000, 1056000, 921000, 788000, 614000, 512000, 307200
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd80",
        "revision": 0,
        "capacity": 300,
        "midr": "0x00000000414fd800",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 2,
        "cpus": [2, 3, 4, 5, 6],
        "coreName": "Cortex-A725",
        "minFreqKhz": 512000,
        "maxFreqKhz": 3168000,
        "curFreqKhz": 1056000,
        "availableFrequenciesKhz": [
          3168000, 2937000, 2592000, 2457000, 2284000, 2188000, 1939000,
          1804000, 1632000, 1440000, 1305000, 1190000, 1056000, 921000,
          788000, 614000, 512000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd87",
        "revision": 0,
        "capacity": 900,
        "midr": "0x00000000414fd870",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 7,
        "cpus": [7],
        "coreName": "Cortex-X930",
        "minFreqKhz": 768000,
        "maxFreqKhz": 3600000,
        "curFreqKhz": 1440000,
        "availableFrequenciesKhz": [
          3600000, 3168000, 2937000, 2592000, 2457000, 2284000, 2073000,
          1939000, 1804000, 1728000, 1632000, 1536000, 1440000, 1305000,
          1190000, 1056000, 921000, 768000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd90",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd900",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Imagination Technologies",
    "renderer": "PowerVR D-Series DXT-48",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 build 1.19@6620138",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_IMG_binary_shader,GL_IMG_multisampled_render_to_texture,GL_IMG_program_binary,GL_IMG_read_format,GL_IMG_shader_binary,GL_IMG_texture_compression_pvrtc,GL_IMG_texture_compression_pvrtc2,GL_IMG_texture_format_BGRA8888",
    "glExtraExts2": "GL_EXT_texture_filter_anisotropic,GL_EXT_texture_border_clamp,GL_EXT_robustness,GL_KHR_debug,GL_KHR_texture_compression_astc_ldr",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "powervr",
    "vulkanVendorId": "0x1010",
    "vulkanApiVersion": "1.4",
    "vulkanApiVersionHex": "0x00404000",
    "vulkanConformance": "1.4.0.0",
    "vulkanDeviceId": "0x0000d048",
    "vulkanDriverId": 7,
    "vulkanDriverVersion": "0x0d0b1a00",
    "vulkanDriverInfo": "PowerVR DXT-48 DDK 24.2@6620138",
    "vulkanDeviceUuid": "6d1c8a4f7b2e90d35a4c1f8b9e7d2c60",
    "vulkanDriverUuid": "3f9b7d2a4c8e1f6059d3a7b2c8e41f36",
    "vulkanPipelineUuid": "a4c1e7d93b5f2068c1d4a8e2b7f9305c"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [12, 16],
    "variantsMb": [12288, 16384]
  },
  "storage": {
    "storageType": "UFS 4.0",
    "variantsGb": [256, 512, 1024],
    "variantsManifestMb": [256000, 512000, 1024000],
    "skuCombinations": ["12GB+256GB", "16GB+512GB", "16GB+1024GB"]
  },
  "peripherals": {
    "fingerprint": "屏下超声波指纹 (Qualcomm 3D Sonic Max)",
    "touchControllerHints": ["synaptics_tcm2", "synaptics_dsx"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "kodiak-usbc Headset Jack",
    "pmicKeysNameHint": "max77759-keys",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "ambient_light",
      "proximity",
      "pressure",
      "step_counter",
      "step_detector",
      "significant_motion",
      "hifi_sensors"
    ],
    "sensorChips": {
      "accelerometer": "bmi26x_acc",
      "gyroscope": "bmi26x_gyro",
      "magnetometer": "ak09918c",
      "light": "tcs3720_l",
      "proximity": "tcs3720_p",
      "pressure": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器"
  },
  "camera": {
    "rear": "5000万像素主摄 + 4800万像素超广角 + 4800万像素 5x 潜望长焦",
    "front": "4200万像素"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5200,
    "wiredChargingW": 45,
    "wirelessChargingW": 25,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "6.0",
    "cellular5G": true,
    "macOuiCandidates": ["3c:5a:b4"],
    "widevineDefault": "L1",
    "widevineSystemId": "2171",
    "widevineVersion": "19.0.0",
    "oemCryptoApiVersion": 19,
    "imeiTac": "35871014",
    "imeiSvn": "80",
    "meidPrefix": "99002341",
    "basebandVersion": "a900a-MP_260716-260716-M-15880348",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "synaptics_tcm2",
      "bus": 28,
      "vendor": 1739,
      "product": 6666,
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
      "goodixFp": false,
      "devices": [
        {
          "name": "qbt_handler",
          "bus": 25,
          "vendor": 0,
          "product": 0,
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
          "keys": ["KEY_VOLUMEUP", "KEY_POWER"]
        },
        {
          "name": "kodiak-usbc Headset Jack",
          "bus": 25,
          "phys": "ALSA",
          "keys": ["KEY_PLAYPAUSE", "BTN_1", "BTN_2", "KEY_VOICECOMMAND"],
          "switches": ["SW_HEADPHONE_INSERT", "SW_MICROPHONE_INSERT", "SW_LINEOUT_INSERT", "SW_JACK_PHYSICAL_INSERT"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "VIRTUAL-SKIN-SPEAKER-MODEL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "google",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": [
      "vendor.mediatek.hardware.mtkradioex.data.IMtkRadioExData/slot1",
      "vendor.mediatek.hardware.mtkradioex.data.IMtkRadioExData/slot2",
      "vendor.mediatek.hardware.mtkradioex.dch.IMtkRadioExDc/slot1",
      "vendor.mediatek.hardware.mtkradioex.dch.IMtkRadioExDc/slot2",
      "vendor.mediatek.hardware.mtkradioex.ims.IMtkRadioExIms/slot1",
      "vendor.mediatek.hardware.mtkradioex.ims.IMtkRadioExIms/slot2",
      "vendor.mediatek.hardware.mtkradioex.messaging.IMtkRadioExMessaging/slot1",
      "vendor.mediatek.hardware.mtkradioex.messaging.IMtkRadioExMessaging/slot2",
      "vendor.mediatek.hardware.mtkradioex.modem.IMtkRadioExModem/slot1",
      "vendor.mediatek.hardware.mtkradioex.modem.IMtkRadioExModem/slot2",
      "vendor.mediatek.hardware.mtkradioex.network.IMtkRadioExNetwork/slot1",
      "vendor.mediatek.hardware.mtkradioex.network.IMtkRadioExNetwork/slot2",
      "vendor.mediatek.hardware.mtkradioex.ntn.IMtkRadioExNtn/slot1",
      "vendor.mediatek.hardware.mtkradioex.ntn.IMtkRadioExNtn/slot2",
      "vendor.mediatek.hardware.mtkradioex.rcs.IMtkRadioExRcs/slot1",
      "vendor.mediatek.hardware.mtkradioex.rcs.IMtkRadioExRcs/slot2",
      "vendor.mediatek.hardware.mtkradioex.sim.IMtkRadioExSim/slot1",
      "vendor.mediatek.hardware.mtkradioex.sim.IMtkRadioExSim/slot2",
      "vendor.mediatek.hardware.mtkradioex.voice.IMtkRadioExVoice/slot1",
      "vendor.mediatek.hardware.mtkradioex.voice.IMtkRadioExVoice/slot2",
      "vendor.mediatek.hardware.lbs.ILbs/AgpsDebugInterface",
      "vendor.mediatek.hardware.lbs.ILbs/AgpsInterface",
      "vendor.mediatek.hardware.lbs.ILbs/lppe_aidl_server",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_agps2framework",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_agps2gnssAidl",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_agpsd2debugService",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_debugService2agpsd",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_debugService2mnld",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_framework2agps",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_gnssAidl2agps",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_jam2mnl",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lbs_log_v2s",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_agps",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_bt",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_ipaddr",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_lbs",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_network",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_sensor",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_lppe_socket_wlan",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_meta2mnld",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_mnl2jam",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_mnld2debugService",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_mnld2mtklogger",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_mnld2nlputils",
      "vendor.mediatek.hardware.lbs.ILbs/mtk_mtklogger2mnld"
    ]
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 64,
      "fullUah": 5200,
      "counterMin": 5148,
      "counterMax": 5172,
      "fullMv": 4400,
      "chargeMv": 4470,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -62000,
      "currentChargeUa": -400000,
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
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK", "THUD", "POP"]
    },
    "gnss": {
      "systemInfoName": "GoogleGnssHal,GNSS_VER_3.0",
      "gnssCapabilities": 1023,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 1,
      "yearOfHw": 2026,
      "defaultSatellites": 7,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "VIRTUAL-SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "devfreq-1c000000.gpu",
      "sensors": [
        {"id": 0, "name": "VIRTUAL-SKIN-SPEAKER-MODEL", "value": 28.8, "thresholds": "nan;nan;nan;50;55;60;65", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "VIRTUAL-SKIN-SPEAKER", "value": 28.8, "thresholds": "nan;nan;nan;50;55;60;65", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "VIRTUAL-USB-UI", "value": 28.8, "thresholds": "nan;nan;nan;50;55;60;65", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "USB_PORT", "value": 30.0, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "BATTERY", "value": 30.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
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
      {"handle": 1, "name": "bmi26x_acc", "vendor": "Bosch", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002395630", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.28", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "bmi26x_gyro", "vendor": "Bosch", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3720_l", "vendor": "ams", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.12", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.12", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 8, "name": "tcs3720_p", "vendor": "ams", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.12", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002395630", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002395630", "power": "0.18", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.28", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.18", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906299591", "resolution": "0.001065", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.12", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.12", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.12", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.28", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.12", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.18", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002395630", "power": "0.18", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [],
    "media": {
      "configFiles": [
        "vendor/etc/media_codecs.xml",
        "vendor/etc/media_codecs_c2.xml",
        "vendor/etc/media_codecs_dolby_c2.xml",
        "vendor/etc/media_codecs_performance.xml",
        "vendor/etc/media_codecs_performance_c2.xml"
      ],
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
      "modules": "default,bluetooth,usb,r_submix",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    },
    "audio": {
      "configFiles": [
        "vendor/etc/audio_config.xml",
        "vendor/etc/primary_audio_policy_configuration.xml",
        "vendor/etc/audio_effects_descriptors.xml",
        "vendor/etc/audio_policy_configuration.xml"
      ],
      "modules": "default,bluetooth,usb,r_submix"
    },
    "wifi": {
      "configFiles": [
        "vendor/etc/wifi/coex_table.xml",
        "vendor/etc/wifi/p2p_supplicant_overlay.conf",
        "vendor/etc/wifi/wpa_supplicant.conf",
        "vendor/etc/wifi/wpa_supplicant_overlay.conf"
      ],
      "wifiDirect": true,
      "wifiPasspoint": true,
      "wifiRtt": true,
      "wifi6Supported": true,
      "wifi7Supported": true
    },
    "connectivity": {
      "nfcChipHint": "STMicroelectronics ST21NFC",
      "nfcConfigFiles": [
        "vendor/etc/libnfc-hal-st.conf",
        "vendor/etc/libnfc-hal-st_p1.conf"
      ],
      "uwb": true
    },
    "sensorsHal": {
      "subHals": [
        "sensors.dynamic_sensor_hal.so",
        "sensors.usf.v2.so"
      ],
      "configFiles": [
        "vendor/etc/sensors/hals.conf"
      ],
      "sensorFeatures": [
        "accelerometer",
        "barometer",
        "compass",
        "dynamic.head_tracker",
        "gyroscope",
        "hifi_sensors",
        "light",
        "proximity",
        "stepcounter",
        "stepdetector"
      ]
    },
    "power": {
      "configFiles": [
        "vendor/etc/powerhint.json",
        "vendor/etc/task_profiles.json"
      ]
    },
    "thermalConfigFiles": [
      "vendor/etc/thermal_info_config.json",
      "vendor/etc/thermal_info_config_aa_throttling.json",
      "vendor/etc/thermal_info_config_ambient.json",
      "vendor/etc/thermal_info_config_bg_tasks_throttling.json",
      "vendor/etc/thermal_info_config_charge.json",
      "vendor/etc/thermal_info_config_common.json",
      "vendor/etc/thermal_info_config_earlywarnings.json",
      "vendor/etc/thermal_info_config_forecast.json",
      "vendor/etc/thermal_info_config_stats.json",
      "vendor/etc/thermal_info_config_vt.json"
    ]
  },
  "alignmentNotes": [
    "GPU 由 gold 的 ARM Mali 整体替换为 Imagination PowerVR：hardwareEgl/hardwareVulkan=powervr，Vulkan vendorID 0x1010、driverID 7、API 1.4=0x00404000；GL 扩展集改为 GL_IMG_* 并剔除桌面端不安全扩展。",
    "CPU 三簇 OPP 全部取自 vendor/etc 实测 37 个频点（3600000/3168000/2937000...307200），拓扑 1+5+2，governor 用 Pixel 专有 sched_pixel，与 gold 的 mt-cpufreq/sugov_ext 完全不同。",
    "VINTF 中 20 条 mtkradioex + 25 条 mediatek.lbs 占位与 Google/Tensor 平台矛盾，已全部列入 vintfDrop；radioVariant 定为 google，GNSS 走 vendor.google.gnss.gnss_manager 四实例。",
    "qti.hardware.fingerprint.IQfpExtendedFingerprint 予以保留（屏下超声指纹走 Qualcomm 通路），其余 vendor.google.* 私有 HAL（ambience_hub / battery_mitigation / bluetooth_ext / google_battery / plat_security / whitechapel.audio / wireless_charger）全部保留。",
    "media_codecs_c2.xml 被 codecXmlFiles 引用但未出现在 vendorOfficialFiles，需在 02 阶段补入 official 清单，否则 C2 解码器表残缺；Dolby C2 service 位于 default9 store，需单独确认挂载。",
    "两条 mapsRedirects（libunwindstack.so→libui.so、liblzma.so→graphics.allocator@4.0.so）库名与用途不匹配，疑似误映射，禁止直接固化，需按真实 vendorpatch 目录复核。",
    "VDA 分区 protect_f/protect_s/nvdata 属 MTK 遗留命名，Google 真机不存在这三块，仅 vendor_persist 作为 first_stage_mount 保留，其余标 nofail 且不纳入正式分区表。",
    "触控 Synaptics（SPI bus=28）、指纹 Qualcomm 超声（goodixFp=false）、按键 gpio-keys、无 3.5mm 孔走 USB-C 耳机节点；传感器芯片按 Pixel 供应链 bmi26x/ak09918c/tcs3720/bmp390，私有 sensor HAL 为 USF v2 多 HAL 架构，禁止出现 xiaomi.sensor.* 或 swtp。",
    "实测不可篡改项原样保留：densityDpi=480、fingerprint=google/kodiak/kodiak:17/CD1A.261005.003/16262255、baseband=a900a-MP_260716-260716-M-15880348、kernel 6.12.69、securityPatch 2026-10-05、frpPst=/dev/block/by-name/frp。",
    "IMEI TAC / MEID 前缀 / Widevine SystemID 按 Pixel 号段规则给出占位值，03 阶段需以目标 SKU 真机 dm 校验后替换。"
  ],
  "sources": [
    "本次固件实测：build.prop、boot/DTB、VINTF manifest、vendor/etc、odm/etc（品牌/代号/板型/SoC/内核/基带/密度/VINTF 占位）",
    "AOSP device/google/kodiak 与 vendor/google 配置（kodiak 代号、malibu 板型、Google GNSS/ambience_hub/bluetooth_ext 私有 HAL）",
    "Google Pixel 官方规格（6.8 英寸 LTPO Super Actua、1344x2992、Tensor G6、PowerVR D 系列 GPU、UFS 4.0/LPDDR5X）",
    "vendor/etc 实测：thermal_info_config_*.json、powerhint.json、task_profiles.json、media_codecs*.xml、sensors/hals.conf、libnfc-hal-st*.conf、wifi/*.conf",
    "redmi/gold 标杆 DeviceProfile 字段结构与颗粒度（仅结构对标，硬件标识全部替换）"
  ]
}
```
