# Issue: oriole A14（5.10 内核）在 OrangePi Linux KVM（vhost-user-gpu）无法启动——`cap set 2` 超时清零 capsets 致 `SurfaceFlinger` 循环 `SIGABRT` + 缺失 `cdh-mediaserver` 重定向阻塞首启 100s

- 设备: Google Pixel 6（`google/oriole`，`14-AP2A.240905.003.F1-20240815`，lineage-21.0 底座 + 官方 A14 固件，内核 `5.10`）
- 宿主: OrangePi 6 Plus（`192.168.31.205`，Linux ARM64 `6.6.89-cix` KVM + `vhost-user-gpu` + `virgl_render_server`）
- 状态: **已闭环**（2026-11-29）：新增 5.10 内核补丁 `devices/kernels/patches/5.10/0003-virtio-gpu-capset-fallback.patch` 并在 `devices/manifest/configs/google/oriole/oriole-android14/module/config.json` 补齐 `/system/bin/mediaserver -> /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` 重定向规则；全量重编并同步至 `192.168.31.205` 干净盘冷启复测，**85.1s** 达成 `sys.boot_completed=1`（`ams_ready 80.0s → enable_screen 84.6s`），`surfaceflinger` / `zygote` 崩溃归零，OpenGL ES 3.2 @ 90 Hz 清晰出图。

---

## 一、问题

在 `192.168.31.205`（OrangePi 6 Plus Linux KVM + `vhost-user-gpu`）上实测 `oriole_14-AP2A.240905.003.F1-20240815`（真实 `5.10` 内核）时，出现两层串联启动卡点：

1. **第一层（修复前完全无法启动，无限重启循环）**：
   - 此前 11-24/25 的 `6.1.138-4k-cdh` 历史实例 `#1~#3` 均在 `76.7~83.3s` 正常达成 `sys.boot_completed=1`；
   - 切换真实 `5.10` 内核（`5.10.272-4k-cdh`）后，历史实例 `#4` 与本轮新建实例 `#6` 均永远无法到达 `sys.boot_completed=1`：内核串口报 `[drm:virtio_gpu_get_capsets] *ERROR* timed out waiting for cap set 2`，随后 `surfaceflinger` 每次启动存活约 `0.22s` 即收 `signal 6 (SIGABRT)`（实例 `#4` 累计 `1053` 次），连坐 `init` 通过 `onrestart` 每 5 秒 `SIGKILL` 杀掉 `zygote` / `netd` / `audioserver` / `cameraserver` 陷入死循环。
2. **第二层（仅修 5.10 内核 capset 补丁后暴露）**：
   - `surfaceflinger` 与 `zygote` 崩溃全部归零，硬件 `GLES: ARM, Mali-G78, OpenGL ES 3.2` 正常初始化，顶部状态栏已渲染；
   - 但首次冷启在 `boot_progress_ams_ready (81.6s)` 到 `boot_progress_enable_screen (183.3s)` 之间阻塞整整 **101.7s**（触发 `WindowManagerService` 100s `BOOT_TIMEOUT`），且屏幕主区域黑屏、`mCurrentFocus=null`、`mFocusedApp` 卡在 `com.google.android.pixel.setupwizard/.user.WelcomeActivity`。

---

## 二、根因

| 层 | 现象 | 精确根因 |
| :--- | :--- | :--- |
| 1 | `5.10` 在 `vhost-user-gpu` 下 `timed out waiting for cap set 2`，`surfaceflinger` 启动 0.22s 即 `SIGABRT`（macOS HVF 则可正常启动） | ① `qemu/source/contrib/vhost-user-gpu/vhost-user-gpu.c:1214` 的 `vg_get_config()` 按宿主机全量特性 `vg_get_features(dev)` 计算 `num_capsets`（返回 `3`：VIRGL `1`、VIRGL2 `2`、VENUS `4`）；而 `virgl.c:278` 的 `virgl_cmd_get_capset_info()` 按协商后的 Guest 特性 `g->dev.parent.features` 查找。<br>② Linux `5.10` 的 `virtio_gpu`（`virtgpu_drv.c:158-169`）仅协商 `VIRGL | EDID | RESOURCE_UUID`，不含 `RESOURCE_BLOB` 与 `CONTEXT_INIT`，导致宿主对 `capset_index=2`（Venus）回复 `VIRTIO_GPU_RESP_OK_CAPSET_INFO` 且 `capset_id=0`。<br>③ `5.10` 的 `virtgpu_kms.c:79-88` 在 `wait_event_timeout(..., vgdev->capsets[i].id > 0, 5 * HZ)` 中因 `id == 0` 死等 5 秒超时，并在超时分支直接执行 `kfree(vgdev->capsets); vgdev->capsets = NULL; return;`，把已成功获取的 `VIRGL (id=1)` 与 `VIRGL2 (id=2)` 一并清零（`vgdev->num_capsets = 0`），导致 Mesa virgl / `SurfaceFlinger` 失去全部 3D 能力而立即 `SIGABRT`。（macOS 上内置 `virtio-gpu-gl-pci` 只上报 2 个 capset，故未触发。） |
| 2 | 仅修第 1 层后首启阻塞 100s 超时且主区域黑屏 | ① 官方 Pixel 6 A14 `/system/bin/mediaserver` 为 32 位可执行文件，在纯 64 位云机上报 `Exec format error`（`[init.svc.media]: [restarting]`），`media.player` 服务始终不存在。<br>② 流水线 `08_build_hardware` 已将 64 位替代服务 `/mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` 编入 `patch.img`，且 `09_build_vendor/pack.go:146` 已自动配好 SELinux 标签，但 `oriole-android14/module/config.json` 遗漏了 `/system/bin/mediaserver` 的重定向规则。<br>③ 首启拉起的 `com.google.android.pixel.setupwizard/.user.WelcomeActivity.onCreate()` 在主线程创建 `MediaPlayer`，无限阻塞在 `ServiceManagerCppClient: Waiting for service 'media.player'`，无法创建窗口（`BLASTSyncEngine: Sync group 2 timeout`），把 `WindowManagerService.performEnableScreen()` 拖满 100s 启动超时。 |

---

## 三、证据

- `log-fail.txt`：
  - 第 1 节：修复前 `192.168.31.205` 实例 `#4`（`5.10.272-4k-cdh`）与历史实例 `#1~#3`（`6.1.138-4k-cdh`）对照，含 `timed out waiting for cap set 2`、`surfaceflinger signal 6`（1053 次）与 `zygote` 循环重启日志；
  - 第 2 节：仅应用内核补丁 `0003` 后复测日志（`cap set 2 unavailable (id 0), keeping 2 cap sets`、`sf_sig6=0`，但 `ams_ready 81590 -> enable_screen 183253` 阻塞 101.7s、`WelcomeActivity.onCreate` 调 `MediaPlayer`、`Waiting for service 'media.player'`、`screencap` 22 KB 仅状态栏有画面）。
- `log-pass.txt`：两层均修复后在 `192.168.31.205` 新建实例 `#6` 的完整验收日志（`85.1s` `sys.boot_completed=1`、`ams_ready 80020 -> enable_screen 84643`、`sf_sig6=0`、`zygote_sig9=0`、`Service media.player: found`、`GLES: ARM, Mali-G78, OpenGL ES 3.2`、90 Hz、SELinux Enforcing、ZRAM 6 GiB、BT/NFC/蜂窝/外网 ping 全绿）。
- `screen-pass.png`：修复后在 `192.168.31.205` 实抓的 1080×2400 截屏（142 KB），完整清晰渲染 Pixel 6 欢迎引导界面与顶部 LTE/信号/电量状态栏。

---

## 四、改动

1. **新增 5.10 内核补丁** [0003-virtio-gpu-capset-fallback.patch](../../../kernels/patches/5.10/0003-virtio-gpu-capset-fallback.patch)（同步登记于 [5.10/README.md](../../../kernels/patches/5.10/README.md)）：
   - `drivers/gpu/drm/virtio/virtgpu_drv.h`：`struct virtio_gpu_device` 增加 `bool capset_info_pending;`；
   - `drivers/gpu/drm/virtio/virtgpu_vq.c`：`virtio_gpu_cmd_get_capset_info()` 入队前设 `capset_info_pending = true`，回调 `virtio_gpu_cmd_get_capset_info_cb()` 写完字段后清零并唤醒 `resp_wq`，消除 5 秒超时等待；
   - `drivers/gpu/drm/virtio/virtgpu_kms.c`：`virtio_gpu_get_capsets()` 等待 `!vgdev->capset_info_pending`，当某项超时或返回 `id == 0` 且 `i > 0` 时，**不再释放 `vgdev->capsets`**，记录 `cap set %d unavailable (id 0), keeping %d cap sets` 并将 `vgdev->num_capsets = i` 返回（保留 `VIRGL` 与 `VIRGL2`）。
2. **补齐 64 位 `mediaserver` 重定向** [oriole-android14/module/config.json](../../../manifest/configs/google/oriole/oriole-android14/module/config.json)：
   - 在 `redirect` 列表的 `dir /vendor/bin` 规则之前新增：
     `{"from": "/system/bin/mediaserver", "to": "/mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver", "type": "file"}`（共 11 条规则，`cdh_redirect.rules` 677 B）。

---

## 五、验证

1. 补丁校验：对 `devices/kernels/patches/5.10/*.patch`（`0001`/`0002`/`0003`）执行独立 `git apply --check` 与顺序 `git apply`，全部通过。
2. 构建：`pipeline device build oriole --manifest 14-AP2A.240905.003.F1-20240815 --refresh --jobs 2`（重编 `5.10.270-4k-cdh` 内核，日志确认应用 3 个补丁）+ 补齐重定向后重打 `build_vendor_boot` 与 `pack_vda`，全部 EXIT=0。
3. 远端 `192.168.31.205`（OrangePi 6 Plus Linux KVM + `vhost-user-gpu`）实测：
   - `rsync --inplace` 增量同步盘集至 `/home/orangepi/cpd/images/google/oriole/14-AP2A.240905.003.F1-20240815/`；
   - 新建干净实例 `#6` 冷启：
     - 内核串口：`[drm] cap set 0: id 1`、`[drm] cap set 1: id 2`、`[drm] cap set 2 unavailable (id 0), keeping 2 cap sets`（零超时）；
     - `cdh_redirect: 已加载：11 条规则`；
     - `boot_progress_ams_ready: 80020` → `boot_progress_enable_screen: 84643` → **`sys.boot_completed=1` @ `85.10s`**；
     - `sf_sig6=0`、`zygote_sig9=0`、`init.svc.media=running`、`Service media.player: found`；
     - `GLES: ARM, Mali-G78, OpenGL ES 3.2`、`Display 0 activeMode=90.00 Hz`、`SELinux=Enforcing`、ZRAM `6291452 kB`、电池 `80%`、蓝牙 `ON`（`Pixel 6`，0 crash）、NFC `mState=on`、`ccmni1 UP 100.64.155.15/24`、`ping 223.5.5.5` 3/3 0% 丢包（`0.689~3.98ms`）；
     - `screen-pass.png`（1080×2400，142 KB）视觉核验完整清晰。
   - 验收后已 `stop` + `delete` 清理测试实例 `#6`，宿主机上运行中的 `oriole_15/#2` 全程未受影响。

---

## 六、遗留

- **5.15 内核同源隐患**：核查 `devices/kernels/5.15/drivers/gpu/drm/virtio/virtgpu_drv.c` 发现 5.15 仅协商 `RESOURCE_BLOB` 而同样缺少 `CONTEXT_INIT`，若后续在 Linux `vhost-user-gpu` 宿主上跑 5.15 内核机型，建议同步移植 `0003-virtio-gpu-capset-fallback.patch`，或在宿主侧 `qemu/source/contrib/vhost-user-gpu/vhost-user-gpu.c:1214` 的 `vg_get_config()` 在已协商 `dev->features` 后按协商特性计算 `num_capsets`。
- **已知非致命遗留**：首启界面上的 Chrome 崩溃提示（官方 `product_a.img` 预置 Chrome 壳包缺 `libmonochrome.so`，见 [#105](../issue-oriole14-hwc-drm/solution.md)）及 `drm` / `edgetpu_app_service` / `vendor-dolby-media-c2-hal` 等非致命后台重试项属既有基线遗留，不影响启动与使用。
