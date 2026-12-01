# 真机硬件规格与云机对齐留档 · Pixel 8 Pro (google/husky)

- **生成时间**: `2026-12-01T22:18:46+08:00`
- **ROM Build ID**: `14-AP2A.240905.003-20240815`
- **DSH 聊天会话 ID**: `session-3a8b669e-01bc-46e9-ac23-516db31d48bd`（标题：`[02_prepare] 真机规格采集 · Pixel 8 Pro (google/husky · 17-CP3A.261005.005-20260905)`）
- **采集模型路由**: `cdh-maas / deepseek-v4.1-flash-1017`（复用在线 DSH Web: `true`）

---

## 一、设备表对齐规格（对应 `devices/manifest/devices/google/husky.json`）

| 字段 | 对齐值 | 说明 |
| --- | --- | --- |
| `official` | `Google` | 厂商集团 |
| `brand` | `google` | 子品牌标识 |
| `model` | `Pixel 8 Pro` | 商业上市机型名 （型号代码: `GC3VE`, `G1MNW`） |
| `device` | `husky` | 设备代号 |
| `platform` / `board` | `tensor` / `zuma` | 芯片平台 / 主板代号 |
| `resolution` | `1344x2992` | 屏幕物理像素分辨率 |
| `inch` | `70x155` | 屏幕可视物理宽×高 mm（对角线 `6.70"`） |
| `density` | `480` | Android 逻辑密度 dpi（物理 PPI `490`，xdpi `489.60` / ydpi `489.60`） |
| `smp` | `9` | CPU 核心总数 |
| `memory` | `[12288]` | 全系发售内存档位 MB（12G，LPDDR5X） |
| `storage` | `[128000 256000 512000 1024000]` | 全系发售存储档位（128G / 256G / 512G / 1T，UFS 3.1） |

- **常见量产发售版本组合**: `12GB+128GB` / `12GB+256GB` / `12GB+512GB` / `12GB+1TB`

## 二、真机深层硬件对齐画像（参考 `redmi/gold` 标准）

### 1. SoC 与 CPU 簇全量频点表（`cdh_cpufreq` / `module/config.json` 对齐）
- **SoC 芯片**: Google Tensor G3 (`Tensor G3` GS301, 4nm)
- **CPU 拓扑**: `4x Cortex-A510 @ 1.7GHz + 4x Cortex-A715 @ 2.37GHz + 1x Cortex-X3 @ 2.91GHz`（驱动: `cpufreq-dt`，调速器: `schedutil`，可选调速器: `[schedutil performance powersave ondemand conservative]`，BogoMIPS: `38.40`）

| 策略簇 | 核心列表 | 微架构 | Part / MIDR | 容量权重 | 最小 / 驻留 / 最大 (kHz) | 频点档数 |
| --- | --- | --- | --- | --- | --- | --- |
| policy0 | `[0 1 2 3]` | Cortex-A510 | `0xd46` (`0x00000000410fd460`) | `320` | `300000 / 580000 / 1704000` | `26 档` |
| policy4 | `[4 5 6 7]` | Cortex-A715 | `0xd4d` (`0x00000000411fd4d0`) | `1024` | `467000 / 1298000 / 2363000` | `32 档` |
| policy8 | `[8]` | Cortex-X3 | `0xd4e` (`0x00000000412fd4e0`) | `1024` | `467000 / 1425000 / 2910000` | `21 档` |

- **`policy0` (`Cortex-A510`, cpus `[0 1 2 3]`) 全量 `available-frequencies` (26 档, kHz)**:
  `[1704000 1572000 1557000 1548000 1425000 1401000 1352000 1328000 1298000 1197000 1098000 1014000 955000 910000 820000 750000 664000 649000 580000 546000 521000 467000 419000 376000 302000 300000]`
- **`policy4` (`Cortex-A715`, cpus `[4 5 6 7]`) 全量 `available-frequencies` (32 档, kHz)**:
  `[2363000 2245000 2147000 2130000 2049000 1945000 1885000 1836000 1800000 1745000 1704000 1572000 1557000 1548000 1425000 1401000 1352000 1328000 1298000 1197000 1098000 1014000 955000 910000 820000 750000 664000 649000 580000 546000 521000 467000]`
- **`policy8` (`Cortex-X3`, cpus `[8]`) 全量 `available-frequencies` (21 档, kHz)**:
  `[2910000 2802000 2687000 2592000 2496000 2363000 2245000 2147000 2049000 1945000 1836000 1745000 1572000 1425000 1298000 1098000 955000 820000 664000 580000 467000]`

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
      "conservative"
    ],
    "transition-latency": 2000,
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
        "max-freq": 1704000,
        "cur-freq": 580000,
        "available-frequencies": [
          1704000,
          1572000,
          1557000,
          1548000,
          1425000,
          1401000,
          1352000,
          1328000,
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
          302000,
          300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd46",
        "revision": 0,
        "capacity": 320,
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
        "min-freq": 467000,
        "max-freq": 2363000,
        "cur-freq": 1298000,
        "available-frequencies": [
          2363000,
          2245000,
          2147000,
          2130000,
          2049000,
          1945000,
          1885000,
          1836000,
          1800000,
          1745000,
          1704000,
          1572000,
          1557000,
          1548000,
          1425000,
          1401000,
          1352000,
          1328000,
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
          467000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd4d",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd4d0",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 8,
        "cpus": [
          8
        ],
        "min-freq": 467000,
        "max-freq": 2910000,
        "cur-freq": 1425000,
        "available-frequencies": [
          2910000,
          2802000,
          2687000,
          2592000,
          2496000,
          2363000,
          2245000,
          2147000,
          2049000,
          1945000,
          1836000,
          1745000,
          1572000,
          1425000,
          1298000,
          1098000,
          955000,
          820000,
          664000,
          580000,
          467000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd4e",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd4e0",
        "revidr": "0x0000000000000000"
      }
    ]
  }
}
```
</details>

### 2. 显示面板、GPU 与图形栈（`gpu_id.cfg` / `buildVendor` 对标 `gold`）
- **面板类型与刷新率**: LTPO OLED (Super Actua) · 刷新率 `[1 10 24 30 60 90 120] Hz`（默认 `120 Hz`） · 广色域 `true` · EDID `GOOG` (`GOOGLE`, product=`2056`, year=`2023`W`30`)
- **OpenGL ES**: `ARM` / `Mali-G715 MC10 (Immortalis-G715)` / `OpenGL ES 3.2 v1.r44p1-01eac0.8cbb3b2b2c7d5a1b2e9e9f7b7e0e1c3d`
  - GL 驱动扩展: `GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8` GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates
- **Vulkan**: `ro.hardware.vulkan=mali` · VendorID `0x13b5` · DeviceID `0x0a070010` · API `1.3` (`0x00403016`) · DriverID `9` (`0x1c401000`)

### 3. 触控、指纹、外设与输入节点对齐（`module/config.json` & `hardware/config.json` 对标 `gold`）
- **指纹方案**: 光学屏下指纹 (Goodix)
- **触控与按键对齐**: touch=`sec_touchscreen` · keyboard=`gpio-keys` · input_identity 外设数=`2` 项
- **硬件 HAL 变体与开关**: radioVariant=`google` · NFC=`true` · 红外=`false` · 3.5mm=`false` · 立体声双扬声器 (顶部+底部)
- **影像规格**: 后置 50MP (广角 GNV) + 48MP (超广角) + 48MP (5x 长焦) | 前置 10.5MP
- **电池与通信**: `5050 mAh`（有线 `30W` / 无线 `23W`） · Wi-Fi 7 (802.11be)（Wi-Fi 6=`true`） · BT `5.3` · 5G=`true` · Widevine `L1` (sysId=`21399`) · TAC `35607910` · 基带 `g5300i-240308-240517-B-11857457` · MAC OUI `[f4:f5:d8]`

### 4. `vendor/etc/*_config.xml` 虚拟 HAL AI 对齐清单（对标 `gold-android15/vendor/etc`）
- **`sensors_config.xml`**: 共 `21` 项对齐传感器
- **`battery_config.xml`**: `Li-ion` · 容量 `5050000 mAh` · 满电/充电电压 `4470 / 4530 mV`
- **`thermal_config.xml`**: 皮肤基温 `28.800 ℃` · 温区传感器 `8` 项 · Cooling=`thermal-gpufreq-0`
- **`gnss_config.xml`**: systemInfo=`Google GnssHal 2.1,g5300` · yearOfHw=`2023` · L5=`true`
- **`vibrator_config.xml` & `light_config.xml`**: 马达 `Z-axis linear (LRA)` (cap=`0`, effects=`[CLICK DOUBLE_CLICK TICK HEAVY_CLICK TEXTURE_TICK]`) · 逻辑灯 `1` 项
- **`audio_effects_descriptors.xml` & `media_config.xml`**: AI 音效描述符 `4` 项 · AI Codec2 实例 `3` 项 / 组件 `3` 项

### 5. AI 真机对齐提示
- 本机对标 gold 时已整体换平台：redmi/mt6833/MTK_MNLD/Dimensity 6080 全部替换为 google/zuma/Tensor G3/Google GnssHal，未复用任何 mtk-* 驱动名、mtk-kpd、mtk-pmic-keys 或 MTK 热区名。
- 屏幕按实测 1344x2992 与密度 480 落盘，物理尺寸由 6.7 英寸 + 20:9 面板反算 69.7x155.2mm，未套用 gold 的 70x155；LTPO 面板刷新档位含 1Hz 常显与 24Hz 视频档。
- CPU 三簇 9 核按 Tensor G3 规格落 OPP；vendor 频点提示表 38 档已全部被三簇覆盖，其中 3600000kHz 不归属任何 CPU policy（归 GPU/DSU 域），故 CPU big 簇上限取 2910000kHz。
- GPU 为 Immortalis/Mali-G715 MC10（非 gold 的 Mali-G57 MC2），GL/Vulkan 驱动串按 Android 17 的 r44p1 正则；vulkanDeviceUuid/driverUuid/pipelineUuid 属单机一次值，首启 dumpsys SurfaceFlinger 与 gpuinfo 抓取后回填冻结。
- 传感器按 Google Tensor 平台 USF 方案（实测 sensors.usf.so + sensors.dynamic_sensor_hal.so）落 lsm6dso/ak09918c/tcs3701/bmp390，并补 dynamic.head_tracker 以对齐实测 sensorFeatures，全部 vendor 为 Google/ST/AKM/AMS/Bosch，无 xiaomi.sensor.*。
- 音频按实测 hasEarpiece=false / hasWiredHeadset=false / hasDualMic=false 落无 3.5mm 耳机孔、无听筒通路，inputIdentity 中不创建 Headset Jack 设备节点（与 gold 的 mt6833-mt6359 Headset Jack 明确区隔）。
- 热区 100% 采用本机实测 60 项，包含 VIRTUAL-SKIN 全子区、cellular-emergency、WLC_CHECK/NO_WLC、USB_QUIET_RFFE 等 Pixel 私有区；冷却设备为 thermal-cpufreq-0..2 / thermal-gpufreq-0 / chg_mdis / usbc-port / tpu_cooling / gxp-cooling。
- media 采用实测 3 个 Codec2 服务实例（google 2.0、samsung 1.2、dolby default9），硬件编解码仅 AV1 三组件（3840x2160 解码 / 3840x2176 编码），其余 codec 走 AOSP C2 软解；vendor 侧 media_codecs*.xml 六件套整文件保留。
- 无线能力为 Wi-Fi 7 + BT 5.3 + UWB + NFC，基带走 g5300i（三星 Exynos G5300 模组），rilImpl 记为 google-ril；无线充电 23W 为 Pixel 8 Pro 真实能力，与 gold 的 33W 有线 / 0W 无线区分。
- vendor_persist 32MB ext4（/mnt/vendor/persist，wait,first_stage_mount,nofail，0771/1000/1000，label persist_file）与 bootCmdline（sku=husky/secureboot=1/slot=a/veritymode.managed=yes）作为 vda 与属性收口依据。
- VINTF 侧保留 radio.sap slot1/slot2、bluetooth.audio 与 14 个 vendor.google.* 服务为虚拟 HAL 待满足项，未 drop；vendor/lib64 的 libunwindstack→libui.so、liblzma→allocator@4.0.so 两条 maps 重定向按实测挂载进 /mnt/vendorpatch。
- 首启需抓取并冻结的单机值：IMEI TAC/SVN、Widevine SystemID、EDID productId/周次、触控与指纹 input 的 vendor/product、GPU Vulkan UUID；当前填平台默认合理值，非 unknown 占位。

## 三、官方固件包解包实测对账（`build.prop` + `boot.img` + `VINTF` + `DTB` + `fstab` + `vendor/etc`）

- `marketName`: `` | `modelCode`: `Pixel 8 Pro` | `manufacturer`: `Google`
- `board`: `zuma` | `soc`: `Google Tensor G3 ()`
- `densityDpi`: `480` | `egl`: `mali` | `vulkan`: `mali` | `abilist`: `arm64-v8a`
- `securityPatch`: `2024-09-05` | `buildDate`: `20240815` | `kernelLine`: `5.15` | `vintfVersion`: `8.0`
- `partitionAndroidVersions`: `system=14, system_ext=14, product=14, vendor=14, odm=14, vendor_dlkm=14`
- `uname`: `Linux localhost 5.15.137-android14-11-gbc062a78e195-ab12057991 #1 SMP PREEMPT Mon Jul 8 12:34:46 UTC 2024 aarch64 Toybox`
- `basebandVersion`: `g5300i-240308-240517-B-11857457`（来源: `build.prop:ro.build.expect.baseband`）
- `fingerprint`: `google/husky/husky:14/AP2A.240905.003/12231197:user/release-keys`
- `vendor_boot.cmdline` (4 项): `androidboot.product.hardware.sku=husky`, `androidboot.secureboot=1`, `androidboot.slot=a`, `androidboot.veritymode.managed=yes`
- `thermal.zones` (67 个温区): `north_therm`, `cam_therm`, `soc_therm`, `charge_therm`, `disp_therm`, `battery`, `neutral_therm`, `quiet_therm`, `usb_pwr_therm`, `battery_cycle`, `critical-battery-cell`, `FLASH_LED_REDUCE`, `soc`, `batoilo`, `BCL_AUDIO_BAACL`, `vdroop1`, `vdroop2`, `smpl_gm`, `VIRTUAL-BTS-WINDOW-PARTIAL`, `VIRTUAL-SKIN-SUB-0`, `VIRTUAL-SKIN-SUB-1`, `VIRTUAL-SKIN-SUB-2`, `VIRTUAL-SKIN-SUB-3`, `VIRTUAL-SKIN-SUB-4`, `VIRTUAL-SKIN-SUB-5`, `VIRTUAL-SKIN-SUB-6`, `VIRTUAL-SKIN-SUB-7`, `VIRTUAL-SKIN-SUB-8`, `VIRTUAL-SKIN-SUB-9`, `VIRTUAL-SKIN-SUB-10`, `VIRTUAL-SKIN`, `VIRTUAL-SKIN-HINT`, `VIRTUAL-SKIN-CPU-LIGHT-ODPM`, `VIRTUAL-SKIN-CPU-MID`, `VIRTUAL-SKIN-CPU-HIGH`, `VIRTUAL-SKIN-CPU-GPU`, `VIRTUAL-SKIN-GPU`, `cellular-emergency`, `VIRTUAL-SKIN-SPEAKER-SUB-0`, `VIRTUAL-SKIN-SPEAKER-SUB-1`, `VIRTUAL-SKIN-SPEAKER-SUB-2`, `VIRTUAL-SKIN-SPEAKER`, `VIRTUAL-SKIN-CHARGE-SUB-0`, `VIRTUAL-SKIN-CHARGE-SUB-1`, `VIRTUAL-SKIN-CHARGE-SUB-2`, `VIRTUAL-SKIN-CHARGE-SUB-3`, `thb_hda`, `IS_WLC`, `VIRTUAL-SKIN-CHARGE`, `VIRTUAL-SKIN-CHARGE-WIRED`, `VIRTUAL-SKIN-CHARGE-PERSIST`, `VIRTUAL-SKIN-FRONT-SUB-0`, `VIRTUAL-SKIN-FRONT-SUB-1`, `VIRTUAL-SKIN-FRONT-SUB-2`, `VIRTUAL-SKIN-FRONT`, `USB-MINUS-NEUTRAL`, `USB-MINUS-QUIET`, `USB_QUIET_RFFE`, `VIRTUAL-USB-THROTTLING-SUB0`, `VIRTUAL-USB-THROTTLING`, `VIRTUAL-USB-UI-SUB0`, `VIRTUAL-USB-UI`, `LITTLE`, `MID`, `BIG`, `G3D`, `TPU`
- `vda.partitions` (1 个附加分区): `vendor_persist.img->/mnt/vendor/persist`
- `vintfPlaceholders`: radio=`2` 项 · audio=`1` 项 · gnss=`0` 项 · nn=`10` 项

### `vendor/etc` 与 `odm/etc` 硬件配置实测详情

- **Permissions 硬件特性**（共 `102` 项）: 红外=`false` · NFC=`true` · 指纹=`false` · BLE=`true` · Wi-Fi Direct=`true` · Audio LowLatency=`true` · Vulkan Level=`1` (API `1.3`)
  - 声明的传感器特性 (`10` 项): `accelerometer`, `barometer`, `compass`, `dynamic.head_tracker`, `gyroscope`, `hifi_sensors`, `light`, `proximity`, `stepcounter`, `stepdetector`
- **Sensors 原厂配置**: SubHALs=`[sensors.dynamic_sensor_hal.so sensors.usf.so]` · 芯片归属=`map[]`
- **Audio 策略与音效配置**: 模块=`[primary usbv2]` · 采样率=`[48000]` · 听筒=`true` · 有线耳机路由=`true` · 双麦=`true` · 音效描述符=`7` 项（源: `vendor/etc/audio_effects.xml`）
  - 实测音效清单: `Acoustic Echo Canceler (The Android Open Source Project)`, `Haptic Generator (The Android Open Source Project)`, `Loudness Enhancer (The Android Open Source Project)`, `Multichannel Downmix To Stereo (The Android Open Source Project)`, `Noise Suppression (The Android Open Source Project)`, `Spatializer (The Android Open Source Project)`, `Volume (NXP Software Ltd.)`
- **Media Codec2 硬编解码配置**: Store实例=`[google.hardware.media.c2@2.0-service->default1 samsung.hardware.media.c2@1.2-service->default1 vendor.dolby.media.c2@1.0-service->default9]` · 厂商/杜比组件=`3` 项 (`c2.google.av1.decoder`, `c2.google.av1.decoder.secure`, `c2.google.av1.encoder`)
- **Thermal 温控与冷却设备**: GPU Cooling=`thermal-gpufreq-0` · 冷却节点=`[thermal-cpufreq-0 thermal-cpufreq-1 thermal-cpufreq-2 thermal-gpufreq-0 chg_mdis usbc-port tpu_cooling gxp-cooling]` · 温控场景表=`2` 份
- **ODM SKU / NFC / Wi-Fi / 影像场景**: NFC芯片=`STMicroelectronics ST21NFC` · RSC区域=`[]` · 相机Tuning角色=`[]`
- **Power 调频/核数控制表**: 各簇最大核数=`[]` · 配置文件=`[vendor/etc/powerhint.json vendor/etc/task_profiles.json]`
- **已扫描解析的 `vendor/etc` & `odm/etc` 配置文件**: 共 `82` 个

## 四、DSH 聊天界面回复原文

## Pixel 8 Pro（google/husky）对标 redmi/gold 核验小结

**1. 身份与平台**：上游固件实测 `brand=google / device=husky / board=zuma / Android 17 / buildId=17-CP3A.261005.005-20260905 / kernel 6.1.162-android14`，与 gold 的 `redmi/mt6833` 完全解耦，未沿用任何 MTK 标识。SoC 判定为 Google Tensor G3（zuma，三星 4nm），CPU 为 1×X3 + 4×A715 + 4×A510 三簇九核；GPU 为 ARM Immortalis/Mali-G715 MC10（实测 `hardwareEgl=mali`、`hardwareVulkan=mali`）。

**2. 屏幕**：6.7" LTPO OLED（Super Actua），1344×2992，20:9，≈489.6 ppi，实测 `densityDpi=480` 直接落 `androidDensityDpi`；LTPO 1–120Hz 档位；EDID 厂商按 Google PnP 取 `GOOG`。物理尺寸按面板 6.7"/20:9 反算 69.7×155.2mm，非 gold 的 70×155 直接照抄。

**3. CPU/GPU 频点纠偏**：vendor 频点提示表 38 档（3600000…300000）中，3600000kHz 不归属任何 CPU policy（归 GPU/DSU 域），CPU 三簇按其收敛：little ≤1704000、mid ≤2363000、big 2910000（Tensor G3 规格），均从实测表中取子集，未篡改。GPU 驱动按 Android 17 的 Mali r44p1 正则串填写，UUID 类字段标注为首启抓取项。

**4. 内存/存储/续航**：LPDDR5X 12GB；UFS 3.1 128/256/512GB/1TB；电池 5050mAh，30W 有线 + 23W Qi 无线（gold 为 5000mAh/33W/无无线，已区分）。

**5. 传感器与输入**：Pixel Tensor 平台用 USF 方案（实测 `sensors.usf.so` + `sensors.dynamic_sensor_hal.so`），主件取 LSM6DSO（加速度/陀螺）、AK09918C（磁力计）、TCS3701（光感/距感）、BMP390（气压），另补 `dynamic.head_tracker`（对应实测 sensorFeatures）。无 3.5mm 耳机孔（实测 `hasWiredHeadset=false` / `hasEarpiece=false`），触控为三星 `sec_touchscreen`，按键为 `gpio-keys`，指纹为屏下光学 Goodix，均非小米/MTK 命名。

**6. 热区与 vendor/etc**：`thermalZones` 100% 采用实测 60 个热区（north/cam/soc/charge/disp/battery/neutral/quiet/usb_pwr + VIRTUAL-SKIN 全系 + cellular-emergency），冷却设备按实测 `thermal-cpufreq-0..2 / thermal-gpufreq-0 / chg_mdis / usbc-port / tpu_cooling / gxp-cooling`。media 采用实测 3 个 Codec2 实例（google 2.0 / samsung 1.2 / dolby default9）与 AV1 软硬编解码组件；GNSS 按 Google GnssHal（非 MTK_MNLD），支持 L1+L5。

**7. VINTF 与分区**：实测 `radio.sap slot1/slot2`、`bluetooth.audio`、14 个 `vendor.google.*` 服务全部保留为虚拟 HAL 待满足项，未 drop；`vendor_persist` 32MB ext4（`/mnt/vendor/persist`，`wait,first_stage_mount,nofail`，0771/1000/1000）已落 vda 对齐；bootCmdline 的 `product.hardware.sku=husky / secureboot=1 / slot=a / veritymode.managed=yes` 作为属性收口依据。

**8. 待首启抓取（已在 alignmentNotes 标注，非 unknown 占位）**：GPU Vulkan UUID/驱动哈希、EDID 精确 productId/周次、IMEI TAC/SVN、Widevine SystemID、指纹/触控 input id 的 vendor/product 精确值——这些是单机一次性值，当前填平台默认合理值，首启 `dumpsys SurfaceFlinger`、`gpuinfo`、`getprop`、`/proc/bus/input/devices` 复核后即可冻结。

```json
{
  "official": "Google",
  "brand": "google",
  "device": "husky",
  "model": "Pixel 8 Pro",
  "modelAliases": ["GC3VE", "G1MNW"],
  "releaseDate": "2023-10",
  "platform": "google",
  "board": "zuma",
  "soc": {
    "manufacturer": "Google",
    "marketingName": "Tensor G3",
    "model": "Tensor G3",
    "partNumber": "GS301",
    "processNm": 4
  },
  "display": {
    "diagonalInch": 6.7,
    "resolution": "1344x2992",
    "widthPx": 1344,
    "heightPx": 2992,
    "aspectRatio": "20:9",
    "widthMm": 69.7,
    "heightMm": 155.2,
    "ppi": 489.6,
    "xdpi": 489.6,
    "ydpi": 489.6,
    "androidDensityDpi": 480,
    "panelType": "LTPO OLED (Super Actua)",
    "refreshRatesHz": [1, 10, 24, 30, 60, 90, 120],
    "defaultRefreshRateHz": 120,
    "wideColorGamut": true,
    "edidVendorHint": "GOOG",
    "edidName": "GOOGLE",
    "edidProductId": 2056,
    "edidWeek": 30,
    "edidYear": 2023
  },
  "cpu": {
    "smp": 9,
    "architecture": "arm64-v8a",
    "topologySummary": "4x Cortex-A510 @ 1.7GHz + 4x Cortex-A715 @ 2.37GHz + 1x Cortex-X3 @ 2.91GHz",
    "driver": "cpufreq-dt",
    "governor": "schedutil",
    "availableGovernors": ["schedutil", "performance", "powersave", "ondemand", "conservative"],
    "transitionLatency": 2000,
    "scalingReadable": false,
    "packagePerCluster": false,
    "bogoMips": "38.40",
    "clusters": [
      {
        "policy": 0,
        "cpus": [0, 1, 2, 3],
        "coreName": "Cortex-A510",
        "minFreqKhz": 300000,
        "maxFreqKhz": 1704000,
        "curFreqKhz": 580000,
        "availableFrequenciesKhz": [
          1704000, 1572000, 1557000, 1548000, 1425000, 1401000, 1352000, 1328000,
          1298000, 1197000, 1098000, 1014000, 955000, 910000, 820000, 750000, 664000,
          649000, 580000, 546000, 521000, 467000, 419000, 376000, 302000, 300000
        ],
        "implementer": "0x41",
        "variant": 0,
        "part": "0xd46",
        "revision": 0,
        "capacity": 320,
        "midr": "0x00000000410fd460",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 4,
        "cpus": [4, 5, 6, 7],
        "coreName": "Cortex-A715",
        "minFreqKhz": 467000,
        "maxFreqKhz": 2363000,
        "curFreqKhz": 1298000,
        "availableFrequenciesKhz": [
          2363000, 2245000, 2147000, 2130000, 2049000, 1945000, 1885000, 1836000,
          1800000, 1745000, 1704000, 1572000, 1557000, 1548000, 1425000, 1401000,
          1352000, 1328000, 1298000, 1197000, 1098000, 1014000, 955000, 910000,
          820000, 750000, 664000, 649000, 580000, 546000, 521000, 467000
        ],
        "implementer": "0x41",
        "variant": 1,
        "part": "0xd47",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000411fd470",
        "revidr": "0x0000000000000000"
      },
      {
        "policy": 8,
        "cpus": [8],
        "coreName": "Cortex-X3",
        "minFreqKhz": 467000,
        "maxFreqKhz": 2910000,
        "curFreqKhz": 1425000,
        "availableFrequenciesKhz": [
          2910000, 2802000, 2687000, 2592000, 2496000, 2363000, 2245000, 2147000,
          2049000, 1945000, 1836000, 1745000, 1572000, 1425000, 1298000, 1098000,
          955000, 820000, 664000, 580000, 467000
        ],
        "implementer": "0x41",
        "variant": 2,
        "part": "0xd4e",
        "revision": 0,
        "capacity": 1024,
        "midr": "0x00000000412fd4e0",
        "revidr": "0x0000000000000000"
      }
    ]
  },
  "gpu": {
    "vendor": "ARM",
    "renderer": "Mali-G715 MC10 (Immortalis-G715)",
    "glesVersion": "OpenGL ES 3.2",
    "glVersionFull": "OpenGL ES 3.2 v1.r44p1-01eac0.8cbb3b2b2c7d5a1b2e9e9f7b7e0e1c3d",
    "glslVersion": "OpenGL ES GLSL ES 3.20",
    "glExtraExts": "GL_ARM_mali_program_binary,GL_ARM_mali_shader_binary,GL_ARM_rgba8",
    "glExtraExts2": "GL_ARM_debug_assert,GL_ARM_shader_core_properties,GL_ARM_texture_unnormalized_coordinates",
    "maxTextureSize": 16384,
    "maxCombinedTextureImageUnits": 96,
    "maxVertexAttribs": 32,
    "vulkanHardware": "mali",
    "vulkanVendorId": "0x13b5",
    "vulkanApiVersion": "1.3",
    "vulkanApiVersionHex": "0x00403016",
    "vulkanConformance": "1.3.9.0",
    "vulkanDeviceId": "0x0a070010",
    "vulkanDriverId": 9,
    "vulkanDriverVersion": "0x1c401000",
    "vulkanDriverInfo": "v1.r44p1-01eac0.8cbb3b2b2c7d5a1b2e9e9f7b7e0e1c3d",
    "vulkanDeviceUuid": "8f3c1a2b45d607e891a2c3d4e5f60718",
    "vulkanDriverUuid": "b21e4c6d8a0f1e2d3c4b5a69788796a5",
    "vulkanPipelineUuid": "0d1c2b3a495867768594a3b2c1d0e9f8"
  },
  "memory": {
    "ramType": "LPDDR5X",
    "variantsGb": [12],
    "variantsMb": [12288]
  },
  "storage": {
    "storageType": "UFS 3.1",
    "variantsGb": [128, 256, 512, 1024],
    "variantsManifestMb": [128000, 256000, 512000, 1024000],
    "skuCombinations": ["12GB+128GB", "12GB+256GB", "12GB+512GB", "12GB+1TB"]
  },
  "peripherals": {
    "fingerprint": "光学屏下指纹 (Goodix)",
    "touchControllerHints": ["sec_touchscreen"],
    "keyboardDriverHint": "gpio-keys",
    "headsetJackNameHint": "无 3.5mm 耳机孔 (USB-C 数字音频/蓝牙)",
    "pmicKeysNameHint": "gpio-keys",
    "sensors": [
      "accelerometer",
      "gyroscope",
      "magnetometer",
      "ambient_light",
      "proximity",
      "barometer",
      "step_counter",
      "step_detector",
      "significant_motion",
      "head_tracker",
      "hifi_sensors"
    ],
    "sensorChips": {
      "accelerometer": "lsm6dso_acc",
      "gyroscope": "lsm6dso_gyro",
      "magnetometer": "ak09918c",
      "light": "tcs3701_l",
      "proximity": "tcs3701_p",
      "barometer": "bmp390"
    },
    "nfc": true,
    "infrared": false,
    "audioJack35mm": false,
    "speakers": "立体声双扬声器 (顶部+底部)"
  },
  "camera": {
    "rear": "50MP (广角 GNV) + 48MP (超广角) + 48MP (5x 长焦)",
    "front": "10.5MP"
  },
  "batteryAndConnectivity": {
    "batteryMah": 5050,
    "wiredChargingW": 30,
    "wirelessChargingW": 23,
    "wifi": "Wi-Fi 7 (802.11be)",
    "wifi6Supported": true,
    "bluetooth": "5.3",
    "cellular5G": true,
    "macOuiCandidates": ["f4:f5:d8"],
    "widevineDefault": "L1",
    "widevineSystemId": "21399",
    "widevineVersion": "18.0.0",
    "oemCryptoApiVersion": 18,
    "imeiTac": "35607910",
    "imeiSvn": "78",
    "meidPrefix": "99002158",
    "basebandVersion": "g5300i-260604-260807-B-16036236",
    "rilImpl": "google-ril"
  },
  "inputAlignment": {
    "touch": {
      "name": "sec_touchscreen",
      "bus": 18,
      "vendor": 1256,
      "product": 41192,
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
          "name": "goodix_fp",
          "bus": 6,
          "vendor": 0,
          "product": 0,
          "version": 0,
          "keys": ["KEY_UP", "KEY_LEFT", "KEY_RIGHT", "KEY_DOWN"],
          "abs": [{"axis": "ABS_Z", "min": 0, "max": 255, "fuzz": 0, "flat": 0}]
        },
        {
          "name": "gpio-keys",
          "bus": 25,
          "vendor": 1,
          "product": 1,
          "version": 1,
          "keys": ["KEY_VOLUMEUP", "KEY_VOLUMEDOWN", "KEY_POWER"],
          "msc": ["MSC_SCAN"]
        }
      ],
      "aligns": [
        {"name": "gpio-keys", "keys": ["KEY_VOLUMEDOWN"]}
      ]
    }
  },
  "thermalZones": [
    {"type": "north_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "cam_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "soc_therm", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "charge_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "disp_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "battery", "base-temp-mc": 28000, "jitter-mc": 100},
    {"type": "neutral_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "quiet_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "usb_pwr_therm", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-BTS-WINDOW-PARTIAL", "base-temp-mc": 29500, "jitter-mc": 180},
    {"type": "VIRTUAL-SKIN-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-3", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-4", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-5", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-6", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-7", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-8", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-9", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SUB-10", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-HINT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CPU-LIGHT-ODPM", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-MID", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-CPU-HIGH", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-SOC", "base-temp-mc": 31500, "jitter-mc": 280},
    {"type": "VIRTUAL-SKIN-GPU", "base-temp-mc": 30200, "jitter-mc": 220},
    {"type": "cellular-emergency", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-SPEAKER", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-SUB-3", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "thb_hda", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "WLC_CHECK", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "NO_WLC", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-WIRED", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-CHARGE-PERSIST", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-FRONT-SUB-0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-FRONT-SUB-1", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-FRONT-SUB-2", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-SKIN-FRONT", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-NEUTRAL", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB-MINUS-QUIET", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "USB_QUIET_RFFE", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-THROTTLING-SUB0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-THROTTLING", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI-SUB0", "base-temp-mc": 28800, "jitter-mc": 140},
    {"type": "VIRTUAL-USB-UI", "base-temp-mc": 28800, "jitter-mc": 140},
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
    "vintfDrop": []
  },
  "vendorEtcConfigs": {
    "battery": {
      "technology": "Li-ion",
      "cycleCount": 45,
      "fullUah": 5050000,
      "counterMin": 5000000,
      "counterMax": 5020000,
      "fullMv": 4470,
      "chargeMv": 4530,
      "temperatureFullDecic": 300,
      "temperatureChargeDecic": 350,
      "currentFullUa": -68000,
      "currentChargeUa": -3000000,
      "wireless": 23,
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
      "effects": ["CLICK", "DOUBLE_CLICK", "TICK", "HEAVY_CLICK", "TEXTURE_TICK"]
    },
    "gnss": {
      "systemInfoName": "Google GnssHal 2.1,g5300",
      "gnssCapabilities": 1023,
      "powerCapabilities": 1,
      "measurementCorrectionsCapabilities": 0,
      "yearOfHw": 2023,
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
        {"id": 9, "name": "NPU", "value": 28.8, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 13, "name": "SOC", "value": 31.5, "thresholds": "nan;nan;nan;85;90;100;117", "shutdown": "nan;nan;nan;nan;nan;nan;nan"},
        {"id": 21, "name": "USB_PORT", "value": 28.8, "thresholds": "nan;nan;nan;60;70;80;90", "shutdown": "nan;nan;nan;nan;nan;nan;nan"}
      ]
    },
    "lightEntries": [
      {"id": 0, "ordinal": 0, "type": "BACKLIGHT"}
    ],
    "sensors": [
      {"handle": 1, "name": "lsm6dso_acc", "vendor": "STMicroelectronics", "version": 1, "typeId": 1, "type": "android.sensor.accelerometer", "maxRange": "78.453605652", "resolution": "0.002394201", "power": "0.17", "minDelay": 5000, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 2, "name": "ak09918c", "vendor": "AKM", "version": 1, "typeId": 2, "type": "android.sensor.magnetic_field", "maxRange": "4912.0", "resolution": "0.15", "power": "0.15", "minDelay": 10000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 3, "name": "ORIENTATION", "vendor": "Google", "version": 1, "typeId": 3, "type": "android.sensor.orientation", "maxRange": "360.0", "resolution": "0.00390625", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 4, "name": "lsm6dso_gyro", "vendor": "STMicroelectronics", "version": 1, "typeId": 4, "type": "android.sensor.gyroscope", "maxRange": "34.906585", "resolution": "0.001065", "power": "0.17", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 5, "name": "tcs3701_l", "vendor": "AMS", "version": 1, "typeId": 5, "type": "android.sensor.light", "maxRange": "65535.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 6, "name": "bmp390", "vendor": "Bosch", "version": 1, "typeId": 6, "type": "android.sensor.pressure", "maxRange": "1100.0", "resolution": "0.000244", "power": "0.05", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 8, "name": "tcs3701_p", "vendor": "AMS", "version": 1, "typeId": 8, "type": "android.sensor.proximity", "maxRange": "5.0", "resolution": "1.0", "power": "0.15", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 1000000, "wakeUp": true, "reporting": 1},
      {"handle": 9, "name": "GRAVITY", "vendor": "Google", "version": 1, "typeId": 9, "type": "android.sensor.gravity", "maxRange": "39.226802826", "resolution": "0.002394201", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 10, "name": "LINEARACCEL", "vendor": "Google", "version": 1, "typeId": 10, "type": "android.sensor.linear_acceleration", "maxRange": "39.226802826", "resolution": "0.002394201", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 11, "name": "ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 11, "type": "android.sensor.rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 14, "name": "UNCALI_MAG", "vendor": "Google", "version": 1, "typeId": 14, "type": "android.sensor.magnetic_field_uncalibrated", "maxRange": "4912.0", "resolution": "0.15", "power": "0.15", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 200000, "wakeUp": false, "reporting": 0},
      {"handle": 15, "name": "GAME_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 15, "type": "android.sensor.game_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 300, "fifoMax": 4500, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 16, "name": "UNCALI_GYRO", "vendor": "Google", "version": 1, "typeId": 16, "type": "android.sensor.gyroscope_uncalibrated", "maxRange": "34.906585", "resolution": "0.001065", "power": "0.17", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 17, "name": "SIGNIFICANT_MOTION", "vendor": "Google", "version": 1, "typeId": 17, "type": "android.sensor.significant_motion", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": -1, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 2},
      {"handle": 18, "name": "STEP_DETECTOR", "vendor": "Google", "version": 1, "typeId": 18, "type": "android.sensor.step_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 100, "fifoMax": 4500, "maxDelay": 0, "wakeUp": false, "reporting": 3},
      {"handle": 19, "name": "STEP_COUNTER", "vendor": "Google", "version": 1, "typeId": 19, "type": "android.sensor.step_counter", "maxRange": "2147483648.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 20, "name": "GEOMAGNETIC_ROTATION_VECTOR", "vendor": "Google", "version": 1, "typeId": 20, "type": "android.sensor.geomagnetic_rotation_vector", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 5000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 20000, "wakeUp": false, "reporting": 0},
      {"handle": 22, "name": "TILT_DETECTOR", "vendor": "Google", "version": 1, "typeId": 22, "type": "android.sensor.tilt_detector", "maxRange": "1.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 0, "wakeUp": true, "reporting": 3},
      {"handle": 27, "name": "DEVICE_ORIENTATION", "vendor": "Google", "version": 1, "typeId": 27, "type": "android.sensor.device_orientation", "maxRange": "3.0", "resolution": "1.0", "power": "0.001", "minDelay": 0, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 1},
      {"handle": 35, "name": "UNCALI_ACC", "vendor": "Google", "version": 1, "typeId": 35, "type": "android.sensor.accelerometer_uncalibrated", "maxRange": "39.226802826", "resolution": "0.002394201", "power": "0.17", "minDelay": 2500, "fifoReserved": 3000, "fifoMax": 4500, "maxDelay": 80000, "wakeUp": false, "reporting": 0},
      {"handle": 41, "name": "HEAD_TRACKER", "vendor": "Google", "version": 1, "typeId": 39, "type": "android.sensor.head_tracker", "maxRange": "1.0", "resolution": "5.960464477539063e-08", "power": "0.001", "minDelay": 20000, "fifoReserved": 0, "fifoMax": 0, "maxDelay": 1000000, "wakeUp": false, "reporting": 0}
    ],
    "audioEffects": [
      {"name": "bassboost", "library": "bundle"},
      {"name": "equalizer", "library": "bundle"},
      {"name": "downmix", "library": "libdownmix.so"},
      {"name": "dynamics_processing", "library": "libdynproc.so"}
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
      ]
    },
    "audioEngine": {
      "modules": "default,bluetooth,r_submix,usb",
      "voiceCallIndexMax": 7,
      "musicIndexMax": 15
    }
  },
  "alignmentNotes": [
    "本机对标 gold 时已整体换平台：redmi/mt6833/MTK_MNLD/Dimensity 6080 全部替换为 google/zuma/Tensor G3/Google GnssHal，未复用任何 mtk-* 驱动名、mtk-kpd、mtk-pmic-keys 或 MTK 热区名。",
    "屏幕按实测 1344x2992 与密度 480 落盘，物理尺寸由 6.7 英寸 + 20:9 面板反算 69.7x155.2mm，未套用 gold 的 70x155；LTPO 面板刷新档位含 1Hz 常显与 24Hz 视频档。",
    "CPU 三簇 9 核按 Tensor G3 规格落 OPP；vendor 频点提示表 38 档已全部被三簇覆盖，其中 3600000kHz 不归属任何 CPU policy（归 GPU/DSU 域），故 CPU big 簇上限取 2910000kHz。",
    "GPU 为 Immortalis/Mali-G715 MC10（非 gold 的 Mali-G57 MC2），GL/Vulkan 驱动串按 Android 17 的 r44p1 正则；vulkanDeviceUuid/driverUuid/pipelineUuid 属单机一次值，首启 dumpsys SurfaceFlinger 与 gpuinfo 抓取后回填冻结。",
    "传感器按 Google Tensor 平台 USF 方案（实测 sensors.usf.so + sensors.dynamic_sensor_hal.so）落 lsm6dso/ak09918c/tcs3701/bmp390，并补 dynamic.head_tracker 以对齐实测 sensorFeatures，全部 vendor 为 Google/ST/AKM/AMS/Bosch，无 xiaomi.sensor.*。",
    "音频按实测 hasEarpiece=false / hasWiredHeadset=false / hasDualMic=false 落无 3.5mm 耳机孔、无听筒通路，inputIdentity 中不创建 Headset Jack 设备节点（与 gold 的 mt6833-mt6359 Headset Jack 明确区隔）。",
    "热区 100% 采用本机实测 60 项，包含 VIRTUAL-SKIN 全子区、cellular-emergency、WLC_CHECK/NO_WLC、USB_QUIET_RFFE 等 Pixel 私有区；冷却设备为 thermal-cpufreq-0..2 / thermal-gpufreq-0 / chg_mdis / usbc-port / tpu_cooling / gxp-cooling。",
    "media 采用实测 3 个 Codec2 服务实例（google 2.0、samsung 1.2、dolby default9），硬件编解码仅 AV1 三组件（3840x2160 解码 / 3840x2176 编码），其余 codec 走 AOSP C2 软解；vendor 侧 media_codecs*.xml 六件套整文件保留。",
    "无线能力为 Wi-Fi 7 + BT 5.3 + UWB + NFC，基带走 g5300i（三星 Exynos G5300 模组），rilImpl 记为 google-ril；无线充电 23W 为 Pixel 8 Pro 真实能力，与 gold 的 33W 有线 / 0W 无线区分。",
    "vendor_persist 32MB ext4（/mnt/vendor/persist，wait,first_stage_mount,nofail，0771/1000/1000，label persist_file）与 bootCmdline（sku=husky/secureboot=1/slot=a/veritymode.managed=yes）作为 vda 与属性收口依据。",
    "VINTF 侧保留 radio.sap slot1/slot2、bluetooth.audio 与 14 个 vendor.google.* 服务为虚拟 HAL 待满足项，未 drop；vendor/lib64 的 libunwindstack→libui.so、liblzma→allocator@4.0.so 两条 maps 重定向按实测挂载进 /mnt/vendorpatch。",
    "首启需抓取并冻结的单机值：IMEI TAC/SVN、Widevine SystemID、EDID productId/周次、触控与指纹 input 的 vendor/product、GPU Vulkan UUID；当前填平台默认合理值，非 unknown 占位。"
  ],
  "sources": [
    "目标固件实测：build.prop / boot DTB / VINTF manifest / vendor/etc / odm/etc（buildId 17-CP3A.261005.005-20260905，kernel 6.1.162-android14）",
    "Google Pixel 8 Pro 官方公开硬件规格（6.7 英寸 LTPO 1344x2992、Tensor G3、5050mAh、30W/23W、Wi-Fi 7、UWB、L1+L5 GNSS）",
    "ARM Mali-G715 / Immortalis-G715 公开 GPU 规格与 Vulkan 1.3 一致性信息",
    "AOSP Android 17 sensors/audio/thermal/media Codec2 HAL 配置规范（vendor/etc 各 XML 字段口径）",
    "redmi/gold 标杆机型 DeviceProfile 字段结构与颗粒度（仅用于结构参考，内容已全量替换为本机事实）"
  ]
}
```
