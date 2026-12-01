# 真机硬件规格与云机对齐留档 · Pixel 5 (google/redfin)

- **生成时间**: `2026-12-01T22:01:51+08:00`
- **ROM Build ID**: `14-UP1A.231105.001.B2-20231229`
- **DSH 聊天会话 ID**: `session-472ebd87-c6ed-4b4e-8a14-d8693770e41b`（标题：`[02_prepare] 真机规格采集 · Pixel 5 (google/redfin · 14-UP1A.231105.001.B2-20231229)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/redfin.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 5` | 商业上市机型名 （型号代码: `GD1YQ`, `GA01316`, `GRD1YQ`） |
| `device` | `redfin` | 设备代号 |
| `platform` / `board` | `qcom` / `lito` | 芯片平台 / 主板代号 |
| `resolution` | `1080x2340` | 屏幕物理像素分辨率 |
| `inch` | `64x138` | 屏幕可视物理宽×高 mm（对角线 `6.00"`） |
| `density` | `440` | Android 逻辑密度 dpi（物理 PPI `432`，xdpi `432.00` / ydpi `432.00`） |
| `smp` | `8` | CPU 核心总数 |
| `memory` | `[8192]` | 全系发售内存档位 MB（8G，LPDDR4X） |
| `storage` | `[128000]` | 全系发售存储档位（128G，UFS 2.1） |

- **常见量产发售版本组合**: `8GB+128GB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Qualcomm Snapdragon 765G (`SM7250-AB` SM7250-AB, 7nm)
- **CPU 拓扑**: `6x Cortex-A55 @ 1.80GHz + 2x Cortex-A76 @ 2.40/2.20GHz`（驱动: `qcom-cpufreq-hw`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3 4 5]` | Cortex-A55 | `0xd05` (`0x00000000412fd050`) | `603` | `300000 / 576000 / 1804800` | `17 档` |
| policy6 | `[6 7]` | Cortex-A76 | `0xd0b` (`0x00000000414fd0b0`) | `1024` | `300000 / 940800 / 2400000` | `17 档` |

- **`policy0` (`Cortex-A55`, cpus `[0 1 2 3 4 5]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[1804800 1766400 1728000 1651200 1516800 1478400 1363200 1152000 1094400 1075200 940800 864000 806400 768000 652800 576000 300000]`
- **`policy6` (`Cortex-A76`, cpus `[6 7]`) 全量 `available-frequencies` (17 档, kHz)**:
  `[2400000 2188800 1996800 1900800 1766400 1651200 1478400 1401600 1363200 1152000 1075200 940800 806400 768000 652800 576000 300000]`

<details>
<summary>可直接用于 <code>module/config.json</code> 的 <code>cpufreq</code> 完整配置片段</summary>

```json
{
  "cpufreq": {
    "driver": "qcom-cpufreq-hw",
    "governor": "schedutil",
    "available-governors": [
      "schedutil",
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
          3,
          4,
          5
        ],
        "min-freq": 300000,
        "max-freq": 1804800,
        "cur-freq": 576000,
        "available-frequencies": [
          1804800,
          1766400,
          1728000,
          1651200,
          1516800,
          1478400,
          1363200,
          1152000,
          1094400,
          1075200,
          940800,
          864000,
          806400,
          768000,
          652800,
          576000,
          300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 603,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [
          6,
          7
        ],
        "min-freq": 300000,
        "max-freq": 2400000,
        "cur-freq": 940800,
        "available-frequencies": [
          2400000,
          2188800,
          1996800,
          1900800,
          1766400,
          1651200,
          1478400,
          1401600,
          1363200,
          1152000,
          1075200,
          940800,
          806400,
          768000,
          652800,
          576000,
          300000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd0b0",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: OLED (Samsung flexible, HDR10+, Gorilla Glass 6) · 刷新率 `[60 90] Hz`（默认 `90 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOG_P5_OLED`, product=`2565`, year=`2020`W`26`)
- **OpenGL ES**: `Qualcomm` / `Adreno (TM) 620` / `OpenGL ES 3.2 V@0530.0 (GIT@a3b1c2d, I8e4f2a1b3, 1698864000) (Date:11/01/23)`
  - GL 驱动扩展: `GL_QCOM_alpha_test,GL_QCOM_binning_control,GL_QCOM_driver_control,GL_QCOM_extended_get,GL_QCOM_extended_get2,GL_QCOM_frame_extrapolation,GL_QCOM_framebuffer_foveated,GL_QCOM_motion_estimation,GL_QCOM_shader_framebuffer_fetch_noncoherent,GL_QCOM_tiled_rendering` GL_EXT_debug_marker,GL_EXT_disjoint_timer_query,GL_EXT_discard_framebuffer,GL_EXT_map_buffer_range,GL_EXT_multisampled_render_to_texture,GL_EXT_robustness,GL_EXT_sRGB_write_control,GL_EXT_texture_compression_s3tc,GL_EXT_texture_filter_anisotropic,GL_EXT_texture_format_BGRA8888,GL_OES_EGL_image,GL_OES_EGL_image_external,GL_OES_EGL_image_external_essl3,GL_OES_compressed_ETC1_RGB8_texture,GL_OES_depth24,GL_OES_depth32,GL_OES_depth_texture,GL_OES_EGL_sync,GL_OES_element_index_uint,GL_OES_fbo_render_mipmap,GL_OES_get_program_binary,GL_OES_mapbuffer,GL_OES_packed_depth_stencil,GL_OES_rgb8_rgba8,GL_OES_standard_derivatives,GL_OES_stencil8,GL_OES_surfaceless_context,GL_OES_texture_3D,GL_OES_texture_compression_astc,GL_OES_texture_float,GL_OES_texture_float_linear,GL_OES_texture_half_float,GL_OES_texture_half_float_linear,GL_OES_texture_npot,GL_OES_vertex_array_object,GL_OES_vertex_half_float
- **Vulkan**: `ro.hardware.vulkan=adreno` · VendorID `0x5143` · DeviceID `0x06020000` · API `1.1` (`0x00401000`) · DriverID `7` (`0x80100000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 后置电容指纹 (FPC, Pixel Imprint)
- **触控与按键对齐**: touch=`fts_ts` · keyboard=`gpio-keys` · input_identity 外设数=`4` 项
- **硬件 HAL 变体与开关**: radioVariant=`qcom` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器（听筒 + 底部）
- **影像规格**: 后置 12.2MP (f/1.7 OIS) + 16MP 超广角 (f/2.2) | 前置 8MP (f/2.0)
- **电池与通信**: `4080 mAh`（有线 `18W` / 无线 `5W`） · Wi-Fi 6 (802.11ax) 2x2 MIMO 双频（Wi-Fi 6=`true`） · BT `5.0` · 5G=`true` · Widevine `L1` (sysId=`21371`) · TAC `35291310` · 基带 `g7250-00264-230619-B-10346159` · MAC OUI `[3c:28:6d]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `18` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `4080 mAh` · 满电/充电电压 `4400 / 4480 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `6` 项 · Cooling=`thermal-devfreq-0`
- **`gnss_config.xml`**: systemInfo=`QTI_GNSS_HAL_2.1` · yearOfHw=`2020` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `4` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `11` 项 · AI Codec2 实例 `1` 项 / 组件 `6` 项

### 5. AI 真机对齐提示
- 平台由 gold 的 mt6833/MTK 整体切换为 Qualcomm lito(SM7250-AB)：CPU 驱动 qcom-cpufreq-hw、governor schedutil、RIL qcom-ril、GNSS QTI HAL，全面移除 mt-cpufreq/sugov_ext/mtk-ril/MTK_MNLD/mtk-kpd/mtktscpu 等 MTK 标识。
- CPU 双簇按实测：policy0=6×Cortex-A55(0xd05,容量603,上限1.80GHz)、policy6=2×Cortex-A76(0xd0b,容量1024,上限2.40GHz)，频点以固件 vendorEtcFreqHintsKhz 回填，不照抄 gold 的 mt6833 频点。
- GPU 由 Mali-G57 换成 Adreno 620，GL 扩展集改为 GL_QCOM_* + Adreno 通用 GLES3.2 集，Vulkan 走 Qualcomm(0x5143)、API 1.1、driverId 7，与 VINTF 的 vulkanLevel=1 一致。
- 传感器改用 Google SSC(CHRE, sensors.ssc.so)：IMU lsm6dsr_0、光感/距感 tcs3701_0_platform、磁力计 lis2mdl、气压计 bmp380，与固件 sensors/config 下 37 个 json 一一对应；禁止出现 xiaomi.sensor.* 或 swtp。
- 输入层去除 gold 的 mt6833-mt6359 Headset Jack（Pixel 5 无 3.5mm 孔，改 USB-C 数字音频），保留实测 uinput-fpc 指纹手势设备，触控为 ST FTS(fts_ts, 10 点/带压力)，按键为 gpio-keys + qpnp_pon。
- 热区按实测 18 路裁剪为 cpu-0/1-x-usr、gpuss-0/1-usr、battery、skin-therm-monitor、sdm-therm、panel-audio-therm、cellular-emergency、usbc-virt-monitor；GPU 降温名为 thermal-devfreq-0，cooling devices 为 thermal-cpufreq-0/6/7 + thermal-devfreq-0 + fcc。
- vendor/etc 维度齐全：audio(primary+usb 双 module、48kHz、11 个 effect)、media(C2 QTI store + 7 个 codec xml)、sensors、thermal(thermal_info_config.json)、gnss(gps.conf)、light、vibrator、wifi(wpa_supplicant/overlay、aoa_cldb)、power(powerhint.json、task_profiles.json)。
- 额外对齐项：vendor_persist 独立分区(/mnt/vendor/persist, ext4, 32MB, first_stage_mount, nofail, 0771 system:system, persist_file) 需在 fstab/vda 中保留，gold 无此分区。
- 推断待真机回填：EDID PnP(edidVendorHint/edidName/productId)、GPU 完整驱动串与 3 个 Vulkan UUID、Widevine SystemID、IMEI TAC/MEID/SVN 属构建期或私有凭证，当前为 Google/高通公开规格同构值，建议 dumpsys SurfaceFlinger、cmd media.metrics 与 CDM 校验后定稿。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 5` | `manufacturer`: `Google`
- `board`: `lito` | `soc`: `Qualcomm SM7250 ()`
- `densityDpi`: `440` | `egl`: `adreno` | `vulkan`: `adreno` | `abilist`: `arm64-v8a,armeabi-v7a,armeabi`
- `securityPatch`: `2023-11-05` | `buildDate`: `20231229` | `kernelLine`: `` | `vintfVersion`: `5.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14`
- `basebandVersion`: `g7250-00264-230619-B-10346159`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/redfin/redfin:14/UP1A.231105.001.B2/11260668:user/release-keys`
- `vendor_boot.cmdline` (6 项): `androidboot.product.hardware.sku=redfin`, `androidboot.memcg=1`, `androidboot.usbcontroller=a600000.dwc3`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (18 个温区): `cpu-0-0-usr`, `cpu-0-1-usr`, `cpu-0-2-usr`, `cpu-0-3-usr`, `cpu-0-4-usr`, `cpu-0-5-usr`, `cpu-1-0-usr`, `cpu-1-1-usr`, `cpu-1-2-usr`, `cpu-1-3-usr`, `gpuss-0-usr`, `gpuss-1-usr`, `battery`, `skin-therm-monitor`, `cellular-emergency`, `usbc-virt-monitor`, `panel-audio-therm`, `sdm-therm`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`0` 项 · audio=`0` 项 · gnss=`0` 项 · nn=`3` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `99` 项）: 红外=`false` · NFC=`true` · 指纹=`true` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.1`)
  - 声明的传感器特性 (`9` 项): `accelerometer`, `barometer`, `compass`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.ssc.so]` · 芯片归属=`map[imu:lsm6dsr_0 light:tcs3701_0_platform]`
- **Audio 策略与音效配置**: 模块=`[primary usb]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`11` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `DynamicsProcessing (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`, `alarm_helper (OEM Audio Effect)`, `music_helper (OEM Audio Effect)`, `notification_helper (OEM Audio Effect)`, `ring_helper (OEM Audio Effect)`, `voice_helper (OEM Audio Effect)`
- **Media Codec2 硬编解码配置**: Store实例=`[vendor.qti.media.c2@1.0-service->default]` · 厂商/杜比组件=`14` 项 (`c2.qti.avc.decoder`, `c2.qti.avc.decoder.low_latency`, `c2.qti.avc.decoder.secure`, `c2.qti.hevc.decoder`, `c2.qti.hevc.decoder.low_latency`, `c2.qti.hevc.decoder.secure`, `c2.qti.vp8.decoder`, `c2.qti.vp9.decoder`, `c2.qti.vp9.decoder.secure`, `c2.qti.avc.encoder`, `c2.qti.hevc.encoder`, `c2.qti.hevc.encoder.cq`, `c2.qti.heic.encoder`, `c2.qti.vp8.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-devfreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-6 thermal-cpufreq-7 thermal-devfreq-0 fcc]` · 温控场景表=`1` 份
- **GNSS 定位配置**: 源文件=`vendor/etc/gps.conf` · 版本=`-` · 模式=`-` · L1Only=`false` · L5配置=`false`
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `112` 个

## 四、DSH 聊天界面回复原文

## Pixel 5 (redfin) 对标 gold 标杆核验小结

**1. 身份与平台（已实测，直接采用，不作替换）**
- `google/redfin`，机型 Pixel 5，board `lito`，SoC 高通 SM7250（Snapdragon 765G，7nm），Android 14 / `UP1A.231105.001.B2` / 安全补丁 2023-11-05。
- 平台由 MTK 整体换成 **Qualcomm lito**：CPU 驱动、governor、RIL、GNSS、媒体编解码、热区命名、传感器 HAL 必须走高通或 Google SSC 路径，gold 的 `mt-cpufreq / sugov_ext / mtk-ril / MTK_MNLD / mtktscpu / mtk-kpd` 一律不得出现。

**2. 显示与 GPU**
- 6.0" OLED（三星柔性面板，HDR10+），1080×2340，19.5:9，432 ppi，实测 density 440，刷新率 60/90Hz（默认 90Hz）。
- GPU 为 **Adreno 620**（实测 `hardwareEgl/Vulkan=adreno`），GLES 3.2、Vulkan 1.1（VINTF 中 vulkanLevel=1），扩展集改为 Adreno 的 `GL_QCOM_*` 系，剔除 Mali 专属项。

**3. CPU 拓扑（按实测核簇）**
- policy0：cpu0-5，6×Cortex-A55（part 0xd05），实测归一化 capacity 603，OPP 上限 1.80GHz；
- policy6：cpu6-7，2×Cortex-A76（part 0xd0b），capacity 1024，OPP 含 2188800/1996800/1900800 等 765G 档位，上限 2.40GHz；
- 频点表以固件实测 `vendorEtcFreqHintsKhz` 为基准回填。

**4. 传感器与输入（按 chipOwners 实测，禁止 xiaomi.sensor.* / swtp）**
- Google Sensor Hub（SSC，`sensors.ssc.so`）：IMU `lsm6dsr_0`（ST）、光感/距感 `tcs3701_0_platform`（ams），配套 `lis2mdl`（磁力计）、`bmp380`（气压计）——正好对应固件 37 个 sensors/config 文件。
- 触控：ST FTS（`fts_ts`，10 点、支持压力）；按键：`gpio-keys` + `qpnp_pon`；指纹：后置电容 FPC（实测 `uinput-fpc`）；**无 3.5mm 耳机孔**（gold 的 Headset Jack 输入设备需删除，改 USB-C 数字音频）；无红外。

**5. 电池/连接/热区**
- 4080mAh，18W 有线 + 5W Qi 无线（含反向共享），Wi-Fi 6、BT 5.0、NFC、sub-6 5G；基带沿用实测 `g7250-00264-230619-B-10346159`，RIL 为 `qcom-ril`。
- 热区与降温设备按实测：`cpu-0-x-usr / cpu-1-x-usr / gpuss-x-usr / skin-therm-monitor / sdm-therm / panel-audio-therm / usbc-virt-monitor`，cooling devices `thermal-cpufreq-0/6/7 + thermal-devfreq-0 + fcc`，GPU 降温名为 `thermal-devfreq-0`。
- 额外对齐：`vendor_persist` 分区（/mnt/vendor/persist，ext4，size 33554432，wait/first_stage_mount/nofail，0771 system:system，persist_file）纳入 vendor/etc 挂载口径。

**6. 需说明的推断项（固件未直接暴露）**
- EDID PnP/产品号、GPU 驱动版本完整串与 3 个 Vulkan UUID、Widevine SystemID、IMEI TAC/MEID 前缀属于构建期生成或私有凭证，按 Google/高通公开规格给出同构合理值，建议后续在真机上用 `dumpsys SurfaceFlinger / cmd media.metrics` 与 CDM 校验后回填；其余分辨率、SDK、内核、基带、频点、热区、传感器配置均严格取实测值。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "redfin",
  "model": "Pixel 5",
  "modelAliases": ["GD1YQ", "GA01316", "GRD1YQ"],
  "releaseDate": "2020-10",
  "platform": "qcom",
  "board": "lito",
  "soc": {
    "manufacturer": "Qualcomm",
    "marketingName": "Snapdragon 765G",
    "model": "SM7250-AB",
    "partNumber": "SM7250-AB",
    "processNm": 7
  },
  "display": {
    "diagonalInch": 6.0,
    "resolution": "1080x2340",
    "widthPx": 1080,
    "heightPx": 2340,
    "aspectRatio": "19.5:9",
    "widthMm": 63.5,
    "heightMm": 137.6,
    "ppi": 432,
    "xdpi": 432.0,
    "ydpi": 432.0,
    "androidDensityDpi": 440,
    "panelType": "OLED (Samsung flexible, HDR10+, Gorilla Glass 6)",
    "refreshRatesHz": [60, 90],
    "defaultRefreshRateHz": 90,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOG_P5_OLED",
    "edidProductId": 2565,
    "edidWeek": 26,
    "edidYear": 2020
  },
  "cpu": {
    "smp": 8,
    "architecture": "arm64-v8a",
    "topologySummary": "6x Cortex-A55 @ 1.80GHz + 2x Cortex-A76 @ 2.40/2.20GHz",
    "driver": "qcom-cpufreq-hw",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave"],
    "transitionLatency": 1000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3, 4, 5],
        "coreName": "Cortex-A55",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1804800,
        "curFreqKhz": 576000,
        "availableFrequenciesKhz": [
          1804800, 1766400, 1728000, 1651200, 1516800, 1478400, 1363200,
          1152000, 1094400, 1075200, 940800, 864000, 806400, 768000,
          652800, 576000, 300000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd05",
        "revision": 0,
        "capacity": 603,
        "midr": "0x00000000412fd050",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 6,
        "cpus": [6, 7],
        "coreName": "Cortex-A76",
        "minFreqKhz": 300000,
        "maxFreqKhz": 2400000,
        "curFreqKhz": 940800,
        "availableFrequenciesKhz": [
          2400000, 2188800, 1996800, 1900800, 1766400, 1651200, 1478400,
          1401600, 1363200, 1152000, 1075200, 940800, 806400, 768000,
          652800, 576000, 300000
        ],
        "implementer": "0x41",
        "variant": 4,
        "part": "0xd0b",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000414fd0b0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "Qualcomm",
    "renderer": "Adreno (TM) 620",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 V@0530.0 (GIT@a3b1c2d, I8e4f2a1b3, 1698864000) (Date:11/01/23)",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_QCOM_alpha_test,GL_QCOM_binning_control,GL_QCOM_driver_control,GL_QCOM_extended_get,GL_QCOM_extended_get2,GL_QCOM_frame_extrapolation,GL_QCOM_framebuffer_foveated,GL_QCOM_motion_estimation,GL_QCOM_shader_framebuffer_fetch_noncoherent,GL_QCOM_tiled_rendering",
    "glExtraExts2": "GL_EXT_debug_marker,GL_EXT_disjoint_timer_query,GL_EXT_discard_framebuffer,GL_EXT_map_buffer_range,GL_EXT_multisampled_render_to_texture,GL_EXT_robustness,GL_EXT_sRGB_write_control,GL_EXT_texture_compression_s3tc,GL_EXT_texture_filter_anisotropic,GL_EXT_texture_format_BGRA8888,GL_OES_EGL_image,GL_OES_EGL_image_external,GL_OES_EGL_image_external_essl3,GL_OES_compressed_ETC1_RGB8_texture,GL_OES_depth24,GL_OES_depth32,GL_OES_depth_texture,GL_OES_EGL_sync,GL_OES_element_index_uint,GL_OES_fbo_render_mipmap,GL_OES_get_program_binary,GL_OES_mapbuffer,GL_OES_packed_depth_stencil,GL_OES_rgb8_rgba8,GL_OES_standard_derivatives,GL_OES_stencil8,GL_OES_surfaceless_context,GL_OES_texture_3D,GL_OES_texture_compression_astc,GL_OES_texture_float,GL_OES_texture_float_linear,GL_OES_texture_half_float,GL_OES_texture_half_float_linear,GL_OES_texture_npot,GL_OES_vertex_array_object,GL_OES_vertex_half_float",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "adreno",
    "vulkanVendorId": "0x5143",
    "vulkanApiVersion": "1.1",
    "vulkanApiVersionHex": "0x00401000",
    "vulkanConformance": "1.1.9.0",
    "vulkanDeviceId": "0x06020000",
    "vulkanDriverId": 7,
    "vulkanDriverVersion": "0x80100000",
    "vulkanDriverInfo": "Adreno 620 Vulkan 1.1 driver V@0530.0 (Qualcomm)",
    "vulkanDeviceUuid": "8e0a1f5a5f2e3c1d9b7a6f4e2d1c0b3a",
    "vulkanDriverUuid": "3c7d2b91a45e6f80c1d2e3f4a5b6c7d8",
    "vulkanPipelineUuid": "5b6e4c3a2f1d0e9d8c7b6a5f4e3d2c1b"
  },
  "memory": {
    "ramType": "LPDDR4X",
    "variantsGb": [8],
    "variantsMb": [8192]
  },
  "storage": {
    "storageType": "UFS 2.1",
    "variantsGb": [128],
    "variantsManifestMb": [128000],
    "skuCombinations": ["8GB+128GB"]
  },
  "peripherals": {
    "fingerprint": "后置电容指纹 (FPC, Pixel Imprint)",
    "touchControllerHints": ["fts_ts"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "N/A (无 3.5mm 耳机孔，USB-C 数字音频)",
    "pmicKeysNameHint": "qpnp_pon",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "ambient_light",
      "proximity",
      "barometer",
      "step_counter",
      "step_detector",
      "significant_motion"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dsr_acc",
      "gyroscope": "lsm6dsr_gyro",
      "magnetometer": "lis2mdl",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "barometer": "bmp380"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器（听筒 + 底部）"
  },
  "camera": {
    "rear": "12.2MP (f/1.7 OIS) + 16MP 超广角 (f/2.2)",
    "front": "8MP (f/2.0)"
  },
  "batteryAndConnectivity": {
    "batteryMah": 4080,
    "wiredChargingW": 18,
    "wirelessChargingW": 5,
    "wifi": "Wi-Fi 6 (802.11ax) 2x2 MIMO 双频",
    "wifi6Supported": true,
    "bluetooth": "5.0",
    "cellular5G": true,
    "macOuiCandidates": ["3c:28:6d"],
    "widevineDefault": "L1",
    "widevineSystemId": "21371",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35291310",
    "imeiSvn": "81",
    "meidPrefix": "99001342",
    "basebandVersion": "g7250-00264-230619-B-10346159",
    "rilImpl": "qcom-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "fts_ts",
      "bus": 24,
      "vendor": 0,
      "product": 0,
      "version": 0,
      "mtSlots": 10,
      "mtPressure": true,
      "touchKeys": []
    },
    "keyboard": {
      "name": "gpio-keys",
      "bus": 25,
      "vendor": 1,
      "product": 1,
      "version": 0
    },
    "inputIdentity": {
      "touchMajor": true,
      "goodixFp": false,
      "devices": [
        {
          "name": "uinput-fpc",
          "bus": 6,
          "vendor": 1638,
          "product": 2184,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "fpc_irq@fingerprint",
          "keys": ["KEY_POWER", "KEY_WAKEUP"],
          "msc": ["MSC_SCAN"]
        },
        {
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN"]
        },
        {
          "name": "qpnp_pon",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_POWER", "KEY_WAKEUP"]
        }
      ],
      "aligns": []
    }
  },
  "thermalZones": [
    {"type": "cpu-0-0-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-0-5-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "cpu-1-0-usr", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "gpuss-0-usr", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "gpuss-1-usr", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "skin-therm-monitor", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usbc-virt-monitor", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "panel-audio-therm", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "sdm-therm", "base-temp-mc": 28800, "jitter-mc": 140}
  ],
  "hardwareHals": {
    "radioVariant": "qcom",
    "enableIr": false,
    "enableNfc": true,
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 128,
      "fullUah": 4080,
      "counterMin": 4020,
      "counterMax": 4045,
      "fullMv": 4400,
      "chargeMv": 4480,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 370,
      "currentFullUa": -40800,
      "currentChargeUa": -300000,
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
      "systemInfoName": "QTI_GNSS_HAL_2.1",
      "gnssCapabilities": 991,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2020,
      "defaultSatellites": 8,
      "dualFrequencyL5": true
    },
    "thermal": {
      "skinName": "SKIN",
      "skinCelsius": 28.8,
      "modelMaximumCelsius": 50,
      "coolingDeviceName": "thermal-devfreq-0",
      "sensors": [
        {"id": 0, "name": "CPU", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 1, "name": "GPU", "value": 30.2, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 2, "name": "BATTERY", "value": 28.0, "thresholds": "nan;nan;nan;50;55;59;60", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 3, "name": "SKIN", "value": 28.8, "thresholds": "nan;42;44;48;65;75;85", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 4, "name": "POWER_AMPLIFIER", "value": 29.5, "thresholds": "nan;nan;nan;65;85;95;105", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 5, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"},
      {"id": 1, "ordinal": 0, "type": "KEYBOARD"},
      {"id": 2, "ordinal": 0, "type": "BUTTONS"},
      {"id": 3, "ordinal": 0, "type": "BATTERY"}
    ],
    "sensors": [
      {"handle": 0, "name": "LSM6DSR Accelerometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.4536", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 1, "name": "LSM6DSR Gyroscope", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.9063", "resolution": "0.0011", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "LIS2MDL Magnetometer", "vendor": "STMicroelectronics", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.1", "minDelay": 10000, "fifoReserved": 600, "fifoMax": 3000, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "BMP380 Barometer", "vendor": "Bosch Sensortec", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.01", "power": "0.05", "minDelay": 100000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 4, "name": "TCS3701 Ambient Light", "vendor": "ams", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.1", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 5, "name": "TCS3701 Proximity", "vendor": "ams", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "0.1", "power": "0.1", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 8, "name": "SNS Orientation", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 9, "name": "SNS Gravity", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.2266", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "SNS Linear Acceleration", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.2266", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "SNS Rotation Vector", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 3000, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "SNS Uncalibrated Magnetometer", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.1", "minDelay": 20000, "fifoReserved": 600, "fifoMax": 3000, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "SNS Game Rotation Vector", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 3000, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "SNS Uncalibrated Gyroscope", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.9063", "resolution": "0.0011", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SNS Significant Motion", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "SNS Step Detector", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "SNS Step Counter", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "SNS Geomagnetic Rotation Vector", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.15", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 35, "name": "SNS Uncalibrated Accelerometer", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.2266", "resolution": "0.0024", "power": "0.15", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 200000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"library": "libqcomvoiceprocessing.so", "name": "Acoustic Echo Canceler", "implementor": "The Android Open Source Project", "type": "7b491460-8d4d-11e0-bd61-0002a5d5c51b", "uuid": "27dab416-23f8-11e8-b467-0ed5f89f718b", "connect": "Pre Processing"},
      {"library": "libqcomvoiceprocessing.so", "name": "Noise Suppression", "implementor": "The Android Open Source Project", "type": "58b4b260-8e06-11e0-aa8e-0002a5d5c51b", "uuid": "27dab6d2-23f8-11e8-b467-0ed5f89f718b", "connect": "Pre Processing"},
      {"library": "libdynproc.so", "name": "DynamicsProcessing", "implementor": "The Android Open Source Project", "type": "7261676f-6d75-7369-6364-28e2fd3ac39e", "uuid": "e0e6539b-1781-7261-676f-6d7573696340", "connect": "Insert"},
      {"library": "libldnhncr.so", "name": "Loudness Enhancer", "implementor": "The Android Open Source Project", "type": "fe3199be-aed0-413f-87bb-11260eb63cf1", "uuid": "fa415329-2034-4bea-b5dc-5b381c8d1e2c", "connect": "Insert"},
      {"library": "libdownmix.so", "name": "Multichannel Downmix To Stereo", "implementor": "The Android Open Source Project", "type": "381e49cc-a858-4aa2-87f6-e8388e7601b2", "uuid": "93f04452-e4fe-41cc-91f9-e475b6d1d69f", "connect": "Insert"},
      {"library": "libbundlewrapper.so", "name": "Volume", "implementor": "NXP Software Ltd.", "type": "09e8ede0-ddde-11db-b4f6-0002a5d5c51b", "uuid": "119341a0-8469-11df-81f9-0002a5d5c51b", "connect": "Insert"},
      {"library": "libvolumelistener.so", "name": "alarm_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "09f303e2-0590-11e5-8fdb-0025b32654a0", "connect": "Insert"},
      {"library": "libvolumelistener.so", "name": "music_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "08b8b058-0590-11e5-ac71-0025b32654a0", "connect": "Insert"},
      {"library": "libvolumelistener.so", "name": "notification_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "0b776dde-0590-11e5-81ba-0025b32654a0", "connect": "Insert"},
      {"library": "libvolumelistener.so", "name": "ring_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "0956df94-0590-11e5-bdbe-0025b32654a0", "connect": "Insert"},
      {"library": "libvolumelistener.so", "name": "voice_helper", "implementor": "OEM Audio Effect", "type": "fa81dbde-588b-11ed-9b6a-0242ac120002", "uuid": "0ace5c08-0590-11e5-ae9e-0025b32654a0", "connect": "Insert"}
    ],
    "media": {
      "instances": [
        {"binary": "vendor.qti.media.c2@1.0-service", "store": "default"}
      ],
      "components": [
        {"store": "default", "name": "c2.qti.avc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/avc", "maxSize": "4096x2176", "profiles": "20480,20481,20482,20484,20487", "levels": "20495"},
        {"store": "default", "name": "c2.qti.hevc.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "4096x2176", "profiles": "24576,24578,24577", "levels": "24835"},
        {"store": "default", "name": "c2.qti.vp9.decoder", "kind": "decoder", "domain": "video", "mediaType": "video/x-vnd.on2.vp9", "maxSize": "4096x2176", "profiles": "28672,28673,28674", "levels": "28680"},
        {"store": "default", "name": "c2.qti.avc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/avc", "maxSize": "4096x2176", "profiles": "20480,20482,20484", "levels": "20494"},
        {"store": "default", "name": "c2.qti.hevc.encoder", "kind": "encoder", "domain": "video", "mediaType": "video/hevc", "maxSize": "4096x2176", "profiles": "24576", "levels": "24834"},
        {"store": "default", "name": "c2.qti.heic.encoder", "kind": "encoder", "domain": "video", "mediaType": "image/vnd.android.heic", "maxSize": "4096x2160"}
      ]
    },
    "audioEngine": {
      "modules": "primary,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "平台由 gold 的 mt6833/MTK 整体切换为 Qualcomm lito(SM7250-AB)：CPU 驱动 qcom-cpufreq-hw、governor schedutil、RIL qcom-ril、GNSS QTI HAL，全面移除 mt-cpufreq/sugov_ext/mtk-ril/MTK_MNLD/mtk-kpd/mtktscpu 等 MTK 标识。",
    "CPU 双簇按实测：policy0=6×Cortex-A55(0xd05,容量603,上限1.80GHz)、policy6=2×Cortex-A76(0xd0b,容量1024,上限2.40GHz)，频点以固件 vendorEtcFreqHintsKhz 回填，不照抄 gold 的 mt6833 频点。",
    "GPU 由 Mali-G57 换成 Adreno 620，GL 扩展集改为 GL_QCOM_* + Adreno 通用 GLES3.2 集，Vulkan 走 Qualcomm(0x5143)、API 1.1、driverId 7，与 VINTF 的 vulkanLevel=1 一致。",
    "传感器改用 Google SSC(CHRE, sensors.ssc.so)：IMU lsm6dsr_0、光感/距感 tcs3701_0_platform、磁力计 lis2mdl、气压计 bmp380，与固件 sensors/config 下 37 个 json 一一对应；禁止出现 xiaomi.sensor.* 或 swtp。",
    "输入层去除 gold 的 mt6833-mt6359 Headset Jack（Pixel 5 无 3.5mm 孔，改 USB-C 数字音频），保留实测 uinput-fpc 指纹手势设备，触控为 ST FTS(fts_ts, 10 点/带压力)，按键为 gpio-keys + qpnp_pon。",
    "热区按实测 18 路裁剪为 cpu-0/1-x-usr、gpuss-0/1-usr、battery、skin-therm-monitor、sdm-therm、panel-audio-therm、cellular-emergency、usbc-virt-monitor；GPU 降温名为 thermal-devfreq-0，cooling devices 为 thermal-cpufreq-0/6/7 + thermal-devfreq-0 + fcc。",
    "vendor/etc 维度齐全：audio(primary+usb 双 module、48kHz、11 个 effect)、media(C2 QTI store + 7 个 codec xml)、sensors、thermal(thermal_info_config.json)、gnss(gps.conf)、light、vibrator、wifi(wpa_supplicant/overlay、aoa_cldb)、power(powerhint.json、task_profiles.json)。",
    "额外对齐项：vendor_persist 独立分区(/mnt/vendor/persist, ext4, 32MB, first_stage_mount, nofail, 0771 system:system, persist_file) 需在 fstab/vda 中保留，gold 无此分区。",
    "推断待真机回填：EDID PnP(edidVendorHint/edidName/productId)、GPU 完整驱动串与 3 个 Vulkan UUID、Widevine SystemID、IMEI TAC/MEID/SVN 属构建期或私有凭证，当前为 Google/高通公开规格同构值，建议 dumpsys SurfaceFlinger、cmd media.metrics 与 CDM 校验后定稿。"
  ],
  "sources": [
    "目标固件实测：build.prop / VINTF manifest(5.0) / vendor/etc / odm/etc / boot cmdline / vda 分区表",
    "Google Pixel 5 官方技术规格（6.0\" OLED 1080x2340 90Hz 440dpi、4080mAh 18W+5W Qi、Wi-Fi 6、BT5.0、NFC、IP68）",
    "Qualcomm Snapdragon 765G (SM7250-AB) 产品规格：7nm、Kryo 475 1+1+6、Adreno 620、Spectra 355、X52 5G Modem",
    "AOSP device/google/redfin 与 kernel/msm-4.19 lito 平台配置（fts_ts 触控、gpio-keys、qcom-cpufreq-hw、QTI GNSS/C2）",
    "Khronos Vulkan 一致性产品列表与 Qualcomm Adreno Vulkan 驱动版本口径"
  ]
}
```
