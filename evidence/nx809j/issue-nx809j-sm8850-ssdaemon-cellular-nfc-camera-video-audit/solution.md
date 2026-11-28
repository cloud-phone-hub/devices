# #360 REDMAGIC 11 Pro（`redmagic/NX809J` / 骁龙 8 Elite Gen 5 `SM8850` / Android 16）`ssdaemon` 单核死循环、`vendorcfgd` 重启风暴、NFC/纯蜂窝/6GiB ZRAM 与红魔原生相机录像全链路打通

- **设备/机型**：REDMAGIC 11 Pro（`redmagic/NX809J`，系统关于本机名称 `REDMAGIC 11S Pro`，第五代骁龙 8 至尊版 `SM8850` / `canoe`，Android 16 / REDMAGIC OS 11.0）
- **基线版本**：`16-BQ2A.250705.001-BP2A.250605.031.A3-20260527`（`lineage-23.2` + `kernel 6.12.81-4k-cdh`）
- **状态**：已闭环（2026-11-27，全新干净实例全维度实测通过）
- **最终产物**：
  - `out/devices/dist/redmagic/NX809J/16-BQ2A.250705.001-BP2A.250605.031.A3-20260527/patch.img`（`sha256: 02a55112304ebbc7a3801692422c97e83832a2ad3eadb8ae5223469f4ef9b7a3`）
  - `out/devices/dist/redmagic/NX809J/16-BQ2A.250705.001-BP2A.250605.031.A3-20260527/vda.img`（原位写入最新 `vendor_boot.img` 至 `vendor_boot_a`/`vendor_boot_b`，`sha256: da6601f72b0b8ef310bc9f22cafd819304d6fa52f4da192ee7a5de1b3c8f6b84`）
  - `out/devices/dist/redmagic/NX809J/16-BQ2A.250705.001-BP2A.250605.031.A3-20260527/device.json`（`sha256: 0f5052f22482c423ac8a705b9bf43a9ed0989dd377a33badf12d5f14bb8ef37b`）

---

## 一、问题

在对镜像库 `#29 redmagic/NX809J`（`16-BQ2A.250705.001-BP2A.250605.031.A3-20260527`）执行全维度修前审计时，定位出 8 项问题（详见同目录 [`log-fail.txt`](log-fail.txt) 与 [`home-before.png`](home-before.png)）：

1. **红魔肩键守护进程 `ssdaemon` 单核死循环**：`/system_ext/bin/ssdaemon` 持续占用 `96.2%` CPU，导致桌面静置 CPU 空闲率跌至 `689%idle / 800%cpu`。
2. **`[init.svc.vendorcfgd]: [restarting]` 无限重启风暴**：`/system_ext/bin/vendorcfgdeamon` 反复退出重启，触发 `updatable_crashing_process_name=vendorcfgd` 与 65 条 `E/init`、11 条 `E/bootrescue` 日志风暴。
3. **违规加载 `kernelsu.ko`**：`lsmod` 含 `kernelsu`，违反合规交付红线。
4. **内存统计倒挂且缺失 6 GiB ZRAM**：修前 `MemTotal=7760724 kB < MemAvailable=7903428 kB`，且 `/proc/swaps` 为空（`SwapTotal=0 kB`）。
5. **关 Wi-Fi 纯蜂窝移动数据 `ccmni1` 100% 丢包**：关闭 Wi-Fi 后 `ccmni1` (`100.64.155.15/24`) `ping 223.5.5.5` 100% 丢包。
6. **真机具备 ST54L NFC 但 `com.android.nfc` 开机自禁用**：`service check nfc` 报 `Can't find service: nfc`，桌面状态栏无 NFC 能力，`/api/nfc/tap` 无法连通。
7. **蓝牙默认关闭、电池容量单位缩小 1000 倍且存在 SELinux 占位噪声**：蓝牙初始为 `OFF`；`battery_config.xml` 将 `full_uah` 误写为 `7500`（实应为 `7500000` µAh）且常挂无线充电闪电图标（`wireless="1", level="100"`）；`cdh_nn_placeholders.txt` 中的 `IQasr` 与 `ISupplicantVendor` 产生 `avc: denied { add }`。
8. **红魔原生相机 `NubiaCamera`（`com.android.camera`）切换「视频（Video）」模式必闪退**：前后摄拍照正常，但一点切 `Video` Tab 立即 `NullPointerException` 闪退回桌面。

---

## 二、根因

1. **`ssdaemon` 与 `vendorcfgdeamon` 缺乏云机物理节点**：
   - `/system_ext/etc/init/ssdaemon.rc` 与 `vendorcfgd.rc` 分别拉起红魔游戏肩键/高刷触控守护进程 `/system_ext/bin/ssdaemon` 与配置守护进程 `/system_ext/bin/vendorcfgdeamon`；前者因无物理肩键节点无休眠空转吃满单核，后者初始化失败退出后被 `init` 每 4 秒重启一次。
2. **存量载体镜像滞后于最新 `6.12` 内核模块与 `radio@qti` 二进制**：
   - 存量 `patch.img`（2026-11-23）仍打包旧版 `cdh_device_info.ko` 与旧版 `android.hardware.radio-service`（将真实 `virtio-net-pci` 错绑至 `ccmni2` 而把 `ccmni1` 建成 `dummy` 黑洞网卡）。最新 `out/devices/kernel/6.12/modules/cdh_device_info.ko` 与 `out/devices/vendor/android16/qti/bin/hw/android.hardware.radio-service` 已修复动态 12 GB `MemTotal`、`nfc_support` sysfs 及 `ccmni1` 绑定。
3. **`NfcBootCompletedReceiver` 因缺权限声明将 `com.android.nfc` 置为 `COMPONENT_ENABLED_STATE_DISABLED`**：
   - 反编译 `/system_ext/app/Nfc_st/Nfc_st.apk` 证实：`/system_ext/lib64/libstnfc_nci_jni.so` 标准对接 `android.hardware.nfc.INfc/default` AIDL，但 `NfcBootCompletedReceiver` 开机检查 `hasSystemFeature("android.hardware.nfc.any")`；旧版缺 NFC 权限 XML 与 `host-hvc-nfc: hvc11` 导致应用自禁用。
4. **红魔原生相机 `Video` 模式闪退的双重根因**：
   - **第一重（`CamcorderProfile` 缺 `1080p`）**：`lineage-23.2` 底包默认 `media_profiles_vendor.xml` 不含 `1080p` 档位（且 `"720p "` 含尾随空格），导致 `CamcorderProfile.get(0, QUALITY_1080P)` 抛 `RuntimeException`；
   - **第二重（缺失 `cn.nubia.camera.feature.config` 静态 Vendor Tag 触发 `VideoFragment` NPE）**：`dexdump` 字节码分析证实，`ListPreferenceFilter.filterVideoOptions` 调用 `Config.getInstance().has1080p_60fpsVideo()`；当 Camera `"0"` 未返回静态 Vendor Tag `cn.nubia.camera.feature.config`（`0x84000001u`, `TYPE_BYTE`）或其中 `1080p_60fpsVideo` 为 `false` 时，`supportedFps` 仅剩 `["30"]`（长度 `<= 1`），`filterUnsupportedOptions` 遂从 `PreferenceGroup` 移除 `"pref_back_video_fps_tab_key"`，随后 `VideoFragment.is4kOr60fpsOrHigher()` 未判空直接调用 `fpsTab.getValue()` 触发 `NullPointerException` 崩溃。而 `devices/hardware/android.hardware.camera/src/nubia/camera_nubia_ext.cpp` 原先 `AppendVendorStaticMetadata` 与 `AppendVendorCharacteristicKeys` 均为空实现。

---

## 三、证据

- **修前失败基线**：[`log-fail.txt`](log-fail.txt) 与 [`home-before.png`](home-before.png)（`ssdaemon` 占 `96.2%` CPU、`init.svc.vendorcfgd=restarting`、`kernelsu` 在载、`MemTotal < MemAvailable`、`/proc/swaps` 为空、`ccmni1` 100% 丢包、无 NFC 服务、100% 假无线充电图标、相机切 `Video` 闪退）。
- **修中字节码与协议实证**：
  - `NubiaCamera.apk` 的 `Config.getConfigs()` 读取 Camera `"0"` 的 `ExternalKeys$CharacteristicKeys.KEY_NUBIA_CONFIG`（`0x84000001u`），由 `MarshalQueryableString` 按 `\0` 结尾解码后以 `";"` 与 `":"` 切分键值对；
  - 在 `camera_nubia_ext.cpp` 补齐 `"1080p_60fpsVideo:true;720p_60fpsVideo:true;"`（含结尾 `\0`）并放入官方 `media_profiles_V1_0.xml`（`maxFrameRate="60"`）后，原生相机切入 `Video` 模式零异常。
- **修后全绿证据**：[`log-pass.txt`](log-pass.txt) 及全部经人工逐张审阅的实屏截图与实拍原图：
  - [`home-pass.png`](home-pass.png)：144Hz 干净桌面，右上角状态栏正常显示 NFC `N` 图标、Wi-Fi、双卡信号与 `82%` 未插电电量；
  - [`about-pass.png`](about-pass.png)：关于本机完整呈现 `REDMAGIC 11`、`Android 版本 16`、`REDMAGIC 11S Pro`、`12 GB` 运行内存、`226 GB/256 GB` 存储、型号 `NX809J`、`第五代骁龙®8至尊版移动平台`、屏幕 `2688*1216`、电池容量 `7500 mAh` 与双 IMEI；
  - [`camera-rear-preview.png`](camera-rear-preview.png) / [`camera-front-preview.png`](camera-front-preview.png)：红魔原生相机后摄（23mm）与前摄真彩色实时预览；
  - [`camera-video-preview.png`](camera-video-preview.png) / [`camera-video-recording.png`](camera-video-recording.png)：红魔原生相机 `视频` 模式 `1080·30` 真彩色预览与录制进行中实屏画面（零崩溃）；
  - [`capture-rear.jpg`](capture-rear.jpg)（后摄 `24mm f/1.7` 红魔相框水印真彩色样张）/ [`capture-front.jpg`](capture-front.jpg)（前摄 `26mm f/2.4` 红魔相框水印真彩色样张）；
  - [`photos-grid-clean.png`](photos-grid-clean.png) / [`video-play.png`](video-play.png)：Google 相册网格展示前后摄照片与 `0:04` 视频缩略图，全屏播放器通过 `c2.v4l2.avc.decoder` 硬解流畅播放 1080p H.264 实录视频（103 帧真彩色无偏色）。

---

## 四、改动

1. **补齐 `camera@nubia` 静态元数据扩展（`devices/hardware/android.hardware.camera/src/nubia/camera_nubia_ext.cpp`）**：
   - 在 `AppendVendorStaticMetadata` 向 `0x84000001u`（`cn.nubia.camera.feature.config`）写入 `"1080p_60fpsVideo:true;720p_60fpsVideo:true;"`（含 `\0` 终结符），并在 `AppendVendorCharacteristicKeys` 登记该 Tag；重编 `android16` `android.hardware.camera@nubia`。
2. **清单与真机档案修正（`devices/manifest/devices/redmagic/NX809J.json` & `NX809J/device-profile.json`）**：
   - `NX809J.json` 对齐 `model: "REDMAGIC 11 Pro"` 并在 `extra.hostHvc` 补齐 `"host-hvc-nfc": "hvc11"`；
   - `device-profile.json` 修正真实物理分辨率 `1216x2688`、7500 mAh 电池微安时参数（`fullUah: 7500000`, `wireless: 0`），并移除产生 SELinux 拒绝的 `IQasr` 与 `ISupplicantVendor` 占位。
3. **机型配置收口（`devices/manifest/configs/redmagic/NX809J/NX809J-android16/`）**：
   - `module/config.json`：从 `external` 移除 `"kernelsu"`；在 `redirect` 新增 `/system_ext/bin/ssdaemon` 与 `/system_ext/bin/vendorcfgdeamon` 文件屏蔽规则（共 17 条，`<= 32`）；
   - `vendor/config.json`：`files` 新增从官方 `vendor` 提取 `etc/libnfc-hal-st.conf` 与 `etc/libnfc-nci.conf`；
   - `vendor/etc/battery_config.xml`：改为 `full_uah="7500000" counter_min="6140000" counter_max="6160000"`、未插电 `level="82" capacity_level="NORMAL"`；
   - `vendor/etc/cdh_nn_placeholders.txt`：移除 `vendor.qti.hardware.qasr.IQasr/default` 与 `vendor.qti.hardware.wifi.supplicant.ISupplicantVendor/default`；
   - `vendor/etc/media_profiles_vendor.xml` & `media_profiles_V1_0.xml`：落盘官方完整 `CamcorderProfiles`（含 480p/720p/1080p，`VideoEncoderCap` `maxFrameRate="60"`）；
   - 新增 `vendor/etc/init/cph_nx809j_setup.rc` 与 `vendor/bin/cph_nx809j_setup.sh`（`0755`）：`post-fs-data` 创建 `/data/vendor/nfc` 与 `/data/nfc`（`0770 nfc nfc`），开机激活 6 GiB `/dev/block/zram0` 并幂等启用 `com.android.nfc`、NFC 与蓝牙服务。
4. **增量构建与盘集原位发布**：
   - 依次执行 `build_hardware` → `build_vendor_boot` → `build_odm` → `build_vendor` → `build_vendor_dlkm`（清空 495 个基座 `.ko` 并回读复核 0 残留、依赖闭包成立）→ `build_patch`，按 GPT 表将新 `vendor_boot.img` 原位写入 `dist/.../vda.img` 的 `vendor_boot_a`/`vendor_boot_b`，并同步更新 `dist/.../patch.img` 与 `device.json`。

---

## 五、验证

全新冷启动实例（`NX809J_16-BQ2A.250705.001-BP2A.250605.031.A3-20260527` 实例 1，`12GB+256GB`）逐项验收全绿（详见 [`log-pass.txt`](log-pass.txt)）：

- **安全、服务与静置负载**：`getenforce=Enforcing`、`init.svc.*` `restarting=0`、`lsmod` 无 `kernelsu`、`ssdaemon` 与 `vendorcfgd` 完全静默，`IQasr`/`ISupplicantVendor` `avc` 归零；桌面亮屏静置 `top` 达 **`790%idle / 800%cpu`（98.75% 空闲率）**，`dropbox` 零 Crash / 零 ANR。
- **内存、ZRAM 与电池**：`MemTotal=11649272 kB > MemAvailable=7508232 kB`（12 GiB 无倒挂）；`/dev/block/zram0` 激活 `6291452 kB`（6 GiB）；`dumpsys battery` 呈 `AC/USB/Wireless=false, status=3, level=82, voltage=8901, Charge counter=6154567`（7500 mAh 双电芯未插电自然放电状态）。
- **蓝牙、Wi-Fi 与纯蜂窝外网**：蓝牙 `enabled: true, state: ON` 稳定运行 `00:01:58+`（`Bluetooth crashed 0 times`）；Wi-Fi 连接正常并扫描出 11 个 AP；关闭 Wi-Fi 后经纯蜂窝 `ccmni1` (`100.64.155.15/24`) `ping -c 4 223.5.5.5` **4 发 4 收，0% packet loss，rtt avg = 0.265 ms**。
- **NFC 全栈**：`android.hardware.nfc{.any,.ese,.hce,.hcef,.uicc}` 特性齐全，`dumpsys nfc` 显示 `mState=on, mScreenState=ON_UNLOCKED, pollTech=0x2f`；宿主机 `POST /api/nfc/tap` 返回 `ok: true, connected: true, initialized: true, discovering: true, cardPresent: true, cardUid: "04112233445566", rxCommands: 84, txResponses: 128`。
- **红魔原生相机与 C2 V4L2 硬编硬解**：
  - 后摄照片模式、前摄自拍模式与视频模式均呈满屏真彩色预览；
  - 后摄快门产出 `IMG_20261127_192653.jpg`（21 KB, 带 `REDMAGIC 11S Pro 24mm f/1.7` 官方相框水印），前摄快门产出 `自拍/IMG_20261127_192659.jpg`（16 KB, 带 `26mm f/2.4` 官方水印）；
  - 切换 `视频` 模式稳定无崩溃，录制 1080p 视频产出 `视频/VID_20261127_192708.mp4`（559 KB, 1920×1080 H.264, `c2.v4l2.avc.encoder` 20 Mbps）；
  - Google 相册全屏回放命中 `c2.v4l2.avc.decoder`（1920×1080, 103 帧流畅硬解）；
  - 退回桌面触发 `CDCM_PAUSE`，宿主 `framesSent` 严格冻结（`1326 -> 1326`、`2087 -> 2087`）。

---

## 六、遗留

无遗留问题。`camera_nubia_ext.cpp` 的 `cn.nubia.camera.feature.config` 静态元数据支持已沉淀至 `android.hardware.camera@nubia` 公共变体，后续努比亚/红魔高通机型可直接复用。
