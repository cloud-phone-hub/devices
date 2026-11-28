# Samsung Galaxy S25 Ultra（`samsung/pa3q` / One UI 8 Android 16）全栈对齐：音频多路并发录音、三星原生相机 NV21 真彩色预览与 VirGL `is_mem_yv12` 补齐、6 GiB ZRAM、未插电电池及 OOBE 自动直达桌面（#362）

- **设备 / 机型**：Samsung Galaxy S25 Ultra（`samsung/pa3q` / `SM-S9380`，基线 `16-AP3A.240905.015.A2-20260812`，One UI 8 / Android 16，Lineage 22.2 + 内核 `6.6`）
- **关联条目**：[../issue-oneui-ril-bt-keymint-moneta-wallpaper/](../issue-oneui-ril-bt-keymint-moneta-wallpaper/)（#338）、[../issue-oneui-mobile-network-menu-csc-and-preload-apps/](../issue-oneui-mobile-network-menu-csc-and-preload-apps/)（#339）、[../issue-oneui-chromium-vulkan-venus-hang-and-hyper-sepolicy/](../issue-oneui-chromium-vulkan-venus-hang-and-hyper-sepolicy/)（#341）、[../../common/issue-virgl-yv12-plane-layout-and-v4l2-hevc-wallpaper/](../../common/issue-virgl-yv12-plane-layout-and-v4l2-hevc-wallpaper/)（#328）

## 1. 问题

对存量盘集 `pa3q_16-AP3A.240905.015.A2-20260812` 执行冷启动全维度真机对齐验收时，暴露以下 6 项卡点（见 `log-fail.txt`、`home-before.png`、`camera-preview-before.png`）：

1. **三星原生相机（`com.sec.android.app.camera`）录像模式打开即崩溃 / 无法并发录音**：One UI 后台 Bixby 语音唤醒（`HOTWORD`）常驻占用第 1 路 `AudioRecord`，打开相机录像或语音快门请求第 2 路 `openInputStream` 时，自研音频 HAL 直接打印 `openInputStream: primary REJECTED stream busy` 并返回 `EX_ILLEGAL_STATE`，导致录像失败。
2. **原生相机照片模式取景框预览异常（先报 `-EINVAL` 黑屏，解交错后仍呈四段式纹理）**：
   - 三星相机照片模式预览 `SurfaceView` 固定申请 `HAL_PIXEL_FORMAT_YCrCb_420_SP`（`17 = 0x11`，`NV21`）且 `usage=0x20900`（`CAMERA_OUTPUT | HW_COMPOSER | GPU_TEXTURE`，不含 `CPU_READ/WRITE`）；
   - 自研 `libcore2nativeutil.so` 调用单平面 `GraphicBuffer::lock(SW_WRITE)` 向 `NV21` 缓冲区写入交错 `[V0, U0, V1, U1, ...]`，初期既触发 Android 16 `cros_gralloc_driver::lock()` 非 `CPU_*` usage `-EINVAL` 门控，又因 `NV21` 交错色度与宿主 VirGL 三平面 `YVU420_ANDROID` 失配，且宿主 `virglrenderer` 未为该缓冲区建立 `aux_plane_gl_id[0..2]`，导致取景框呈“右 `1/2` Y 平面 + `1/8` V 棋盘格 + `1/8` U 棋盘格 + 左 `1/4` 纯绿”四段式纹理。
3. **三星相机专有 Vendor Tag 缺失告警**：`camera-service` 的 `samsung` 扩展表缺少 `cameraClient`、`cameraClientHint`、`cameraRunningDebugInfo`、`meteringMode`、`unihal.versionInfo` 等 `samsung.android.*` 标签。
4. **冷启动停留在开机引导 / 首次插卡弹窗**：全新实例首启被 `SecSetupWizard` 条款页、`rubin` 个性化服务及双卡就绪后自动弹出的 `SimCardMgrActivity` 拦截，无法零干预直达主桌面；且 `SMD-daemon`（`/system/bin/smdexe`）在无物理 `/dev/smd*` 时周期拉起。
5. **6 GiB `zram0` 未激活（或无 swap 回读校验）与虚拟电池插电口径偏差**：`battery_config.xml` 配置为 `ac="1" level="100" capacity_level="FULL"`（常插 AC 满电），不符合云机默认未插电自然放电口径。
6. **设备清单 `pa3q.json` 缺 `"host-hvc-nfc": "hvc11"` 持久化声明**：虽然历史手动构建 `dist/device.json` 曾写入，但唯一真相源 `devices/manifest/devices/samsung/pa3q.json` 的 `extra.hostHvc` 漏写了 `"host-hvc-nfc": "hvc11"`。

## 2. 根因

1. **音频 HAL 单输入流硬限制与 `maxOpenStreamCount=0` 声明自相矛盾**：
   - `devices/hardware/android.hardware.audio/src/ModuleImpl.{h,cpp}` 原先用单个指针 `std::shared_ptr<VdacStreamIn> mInStream` 保存活跃输入流，一旦非空且 `channel() != nullptr` 即拒绝后续 `openInputStream`；而 `makeMixExt` 对外声明支持多路并发输入流，导致后台语音唤醒与前台相机录像冲突。
2. **三星相机 `NV21 (17)` 预览管线的三层契约链路**：
   - **生产端写锁契约**：三星 `libcore2nativeutil.so` 通过 `ImageReader` 读取相机 HAL 产出的 2-plane `NV12`（`format=35`，不含 `BO_USE_TEXTURE`），处理后按 `<system/graphics.h>` 的 `NV21` 契约调用单平面 `GraphicBuffer::lock(WRITE)` 将交错 `[V, U]`（步幅 `y_stride`）写入 `SurfaceView` 缓冲区 `base + y_stride * height`；若底层借道 3-plane `DRM_FORMAT_YVU420_ANDROID` 分配而不在 `unlock()` 上传前解交错，色度平面数据排布不匹配。
   - **宿主 `virglrenderer` `is_mem_yv12()` 绑定标志门控（四段式画面根因）**：`SurfaceView` 申请该 `NV21` 缓冲时 `origUsage = 0x20900`（`CAMERA_OUTPUT | HW_COMPOSER | GPU_TEXTURE`）。当 `cdh_os_option_wrap.cpp` 在 `__wrap_drv_resolve_format_and_use_flags` 中剥离 `BO_USE_SCANOUT | BO_USE_CAMERA_WRITE` 提升为 `DRM_FORMAT_YVU420_ANDROID` 时，`cand_flags` 仅剩 `BO_USE_TEXTURE | BO_USE_LINEAR`，不含 `BO_USE_SW_READ_OFTEN | BO_USE_SW_WRITE_OFTEN`。宿主 `15-vrend-emulated-yuv-and-system-memory-fallback.patch` 中的 `is_mem_yv12()` 要求 `(bind & (VIRGL_BIND_MINIGBM_SW_{READ,WRITE}_* | VIDEO_*)) != 0` 才会调用 `alloc_yuv_tex()` 创建 `aux_plane_gl_id[0..2]`；缺失 SW 读写标志使 `gr->aux_plane_gl_id[0] == 0`，`set_yuv_type()` 直接早退，`SurfaceFlinger` 采样器退回绑定整张 `1440×2160` 模拟 `R8` 纹理（`0..1080` Y 占 `1/2`、`1080..1350` V 占 `1/8`、`1350..1620` U 占 `1/8`、`1620..2160` 零填充占 `1/4` 在 YUV 着色器下呈纯绿）。
   - **Gralloc0 兜底完整度**：上游 `gralloc0.cc` 未映射 `HAL_PIXEL_FORMAT_YCrCb_420_SP (0x11)`，在低版本走 `gralloc0` 路径的机型上 `lock_ycbcr` 会返回 `-EINVAL`。
3. **OOBE / `SMD-daemon` / 电池 / NFC 清单漂移**：
   - 未内置 `cph_pa3q_setup.sh` 在 `post-fs-data` 与 `sys.user.0.ce_available=true` 时幂等初始化 `zram0`（`6442450944` 字节）及置位 `device_provisioned=1` / `user_setup_complete=1`、禁用 `SecSetupWizard`/`rubin` 并收起首次 `SimCardMgrActivity`；
   - `cdh-fabric-crypto.rc` 未同步 `stop SMD-daemon`；`battery_config.xml` 仍为 `ac="1" level="100"`；`pa3q.json` 缺 `"host-hvc-nfc": "hvc11"`。

## 3. 证据

- **修前日志与实测状态（`log-fail.txt`）**：
  - 虚拟电池呈常插满电：`AC powered: true, level: 100, Capacity level: 5, mSecPlugTypeSummary: 1`；
  - 冷启动停留在引导页（`home-before.png`），`ps` 可见 `smdexe`、`SecSetupWizard`；
  - 照片模式取景框呈四段式错位绿边纹理（`camera-preview-before.png`）：`dumpsys SurfaceFlinger` 实测图层 `77b93a SurfaceView[com.sec.android.app.camera/...] w/h:1440x1080, usage: 0x20900, req fmt:17, fourcc/mod:842094169/0`。
- **源码与反汇编交叉定位**：
  - 反汇编 `/vendor/lib64/egl/libEGL_mesa.so`（`0x331cc..0x33460`）确认 Gralloc5（`MapperVersion=5 > 3`）走 `u_gralloc_imapper`，直接读取 `IMapper` 的 `PIXEL_FORMAT_FOURCC`（`842094169 = YV12`）与 3-plane `PLANE_LAYOUTS`；
  - 核对宿主 `qemu/patch/virglrenderer/15-vrend-emulated-yuv-and-system-memory-fallback.patch` 第 `393~420` 行 `is_mem_yv12()` 与第 `758~761` 行 `vrend_renderer_transfer_internal()`，确认缺少 `VIRGL_BIND_MINIGBM_SW_{READ,WRITE}_*` 时宿主跳过 `alloc_yuv_tex()`。

## 4. 改动

1. **音频 HAL 多路并发录音支持（Android 13~17 通用）**：
   - `devices/hardware/android.hardware.audio/src/ModuleImpl.h`、`ModuleImpl.cpp`：将单指针 `mInStream` 改为 `std::vector<std::shared_ptr<VdacStreamIn>> mInStreams`（上限 `kMaxConcurrentInputStreams = 16`），每次 `openInputStream` 自动回收已关闭流（`channel() == nullptr`）并允许新流并存。
2. **Minigbm Allocator/Mapper `NV21` 解交错与宿主 `is_mem_yv12()` SW 标志补齐（Android 13~17 通用）**：
   - `devices/hardware/android.hardware.graphics.allocator/src/cdh_os_option_wrap.cpp`：
     - 在 `__wrap_drv_resolve_format_and_use_flags` 将非编解码纹理采样 `FLEX_YCbCr_420_888` 提升为 `DRM_FORMAT_YVU420_ANDROID` 时，同步并入 `BO_USE_LINEAR | BO_USE_SW_READ_OFTEN | BO_USE_SW_WRITE_OFTEN`，确保无 `CPU_*` 原始标志（如 `0x20900`）的相机预览缓冲在宿主 `virglrenderer` 满足 `is_mem_yv12()` 并建立 `aux_plane_gl_id[0..2]`；
     - 新增 `--wrap=_ZN19cros_gralloc_buffer4lockEPK9rectanglejPPh` 与 `--wrap=_ZN19cros_gralloc_buffer6unlockEv`，对 `droid_format == 17 (NV21)` 且底层为 3-plane `DRM_FORMAT_YVU420_ANDROID` 的写锁缓冲，在最后一次 `unlock()` 触发 `TRANSFER_TO_HOST` 前自动执行 `cdh_deinterleave_nv21_to_yvu420` 将交错 `[V, U]` 解交错至 `Plane 1 (V, c_stride)` 与 `Plane 2 (U, c_stride)`（无需任何进程名硬编码）。
   - `devices/hardware/android.hardware.graphics.allocator/src/CdhAllocator.h`：`fmt == 17` 借道 `format=35` 分配时默认并入 `0x33ULL`（`CPU_READ_OFTEN | CPU_WRITE_OFTEN`）。
   - `devices/hardware/android.hardware.graphics.allocator/src/gralloc_proxy.c`：补齐 `gralloc0` 路径 `HAL_PIXEL_FORMAT_YCrCb_420_SP (0x11)` 的 `lock_ycbcr` 分支。
   - `agent/modules/pipeline/stages/08_build_hardware/modules/{,android13/}android.hardware.graphics.allocator.json`：追加 `cros_gralloc_buffer::{lock,unlock}` 链接期 `--wrap` 标志，重编 `out/agent/dist/pipeline` 与 Android `13..17` 全版本 `allocator`。
3. **三星相机 Vendor Tag 补齐**：
   - `devices/hardware/android.hardware.camera/src/samsung/camera_samsung_ext.cpp`：新增 `cameraClient`、`cameraClientHint`、`cameraRunningDebugInfo`、`meteringMode`、`unihal.versionInfo` 标签定义与默认静态元数据回填。
4. **`pa3q` 机型配置、6 GiB ZRAM、OOBE 直达桌面与未插电电池对齐**：
   - `devices/manifest/devices/samsung/pa3q.json`：`extra.hostHvc` 补齐 `"host-hvc-nfc": "hvc11"`；
   - `devices/manifest/configs/samsung/pa3q/pa3q-android15/vendor/etc/battery_config.xml`：调整为 `ac="0" usb="0" wireless="0" level="85" capacity_level="NORMAL" charging_state="NORMAL"`、`full_uah="5000000"`、`counter_min="4240000"`、`counter_max="4260000"`；
   - `devices/manifest/configs/samsung/pa3q/pa3q-android15/vendor/etc/init/cdh-fabric-crypto.rc`：追加 `stop SMD-daemon`；
   - 新增 `vendor/etc/init/cph_pa3q_setup.rc` 与 `vendor/bin/cph_pa3q_setup.sh`（并在 `vendor/config.json` 登记 `bin/cph_pa3q_setup.sh` SELinux 标签）：开机激活 6 GiB `/dev/block/zram0` 并幂等跳过 `SecSetupWizard` / `rubin` / 首次 `SimCardMgrActivity` 直达 One UI 主桌面。

## 5. 验证

基于更新后的干净无 `kernelsu` 盘集（`patch.img` `sha256: cb8acd757c123ffe03035dd1d6d04d41a60803d544799dd4fa0a29aeb307eb5b`、`vda.img` `sha256: 159f0eb9e17008ee8c47a2f02660aefcea28cf1d261d17d676fbf964af3a1811`）删除旧实例并执行全新冷启动，全维度实测通过（见 `log-pass.txt` 与同目录截图/样张）：

- **冷启动桌面与系统健康**：`114.5s` 冷启零干预直达干净国行 One UI 主桌面（`home-after.png`，`provisioned=1 setup=1`）；关于手机显示 `Galaxy S25 Ultra` / `SM-S9380` / 中国联通双 IMEI（`about-phone.png`）；`getenforce=Enforcing`、`lsmod` 无 `kernelsu`、`restarting_count=0`（`SMD-daemon` 与 `fabric_crypto` 均 `stopped`）、`crash_lines=0`。
- **内存、ZRAM 与电池**：`MemTotal: 11661120 kB`（12 GiB），`/dev/block/zram0` `6291452 kB`（6 GiB）已挂载启用；`dumpsys battery` 为 `AC powered: false, status: 3, level: 85, Charge counter: 4257133`（5000 mAh 未插电自然放电）。
- **蓝牙、Wi-Fi、纯蜂窝与 NFC**：
  - 蓝牙开机自动启用 `state: ON`（`Bluetooth crashed 0 times`）；
  - Wi-Fi 连接 `wlan0` (`192.168.20.100/24`) 并扫出周边 7+ AP，`ping 223.5.5.5` 0% 丢包；
  - 关闭 Wi-Fi 切换纯蜂窝 `ccmni1` (`100.64.155.15/24`)：`ping -c 4 -I ccmni1 223.5.5.5` **0% packet loss (`avg 0.433 ms`)**；
  - NFC `mState=on`，`POST /api/nfc/tap` 返回 `ok: true, connected: true, discovering: true, cardUid: "04112233445566"`。
- **原生相机全链路、并发录音、C2 V4L2 硬解回放与后台休眠**：
  - 后摄照片预览（`camera-rear-preview.png`）与前摄照片预览（`camera-front-preview.png`）均呈现 100% 标准 SMPTE 真彩色条，四段式纹理彻底消失；
  - 后摄快门实拍 `20261128_074945.jpg`（`16 KB`）与前摄快门实拍 `20261128_075040.jpg`（`12 KB`）真彩色准确，三星相册预览正常（`gallery-preview.png`）；
  - 视频模式双路并发录音成功（`cdh_audio: openInputStream: primary OK ... active=2`，`camera-video-recording.png` 顶部摄像头+麦克风绿标同时点亮），生成 `20261128_075048.mp4`（`1920x1080` HEVC + `48000 Hz` 立体声 AAC）；
  - 三星原生视频播放器 `MoviePlayer` 调用 `c2.v4l2.hevc.decoder`（`isSoftware(0)`）全屏真彩色硬解回放（`video-playback.png`）；
  - `Gralloc5_lock_err=0`、`NonYUV_err=0`、`produceFrameWithYuv420_err=0`、`AudioRecord_crash=0`；退回桌面后宿主 `framesSent: 1501 -> 1501` 严格冻结。

## 6. 遗留

- 三星国行相机与三星相册首次冷启打开时会各弹一次中国区本地合规数据访问确认框（点选后即持久化，不影响核心功能）；
- 三星相机运行期仍会查询少量非阻塞式可选扩展 tag（如 `lensDirtyDetect`、`brightnessValue`、`dynamicShotCondition`），日志仅输出 `lookupTag` 未命中提示，不影响预览、拍照与录像。
