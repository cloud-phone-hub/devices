# #381 RK3588（207）部署 Note 13 / Xiaomi 17：RKMPP 静止断流、4 核 kCFI Oops 与 Mali-G610 Android 17 黑屏闭环

## 问题

在 OrangePi 5 Plus（RK3588，`192.168.31.207`，`CDH_QEMU_CPUS=4-7` / `CDH_QEMU_MAX_SMP=4` + 原生 Mali-G610 `libmali` + RK3588 VPU `libv4l-rkmpp`）上持续压测与部署 Redmi Note 13 5G（`redmi/gold`，`15-OS3.0.11.0.VNQCNXM`）和 Xiaomi 17 Pro Max（`xiaomi/popsicle`，`17-OS4.0.5.0.XPBCN`）最新版时，依次暴露三个阻塞卡点：

1. **RKMPP 静止约 12 秒断流**：`scrcpy --video-encoder=c2.v4l2.avc.encoder --max-fps=60` 画面静止约 12 秒后，宿主误判 `CAPTURE stalled`，Guest 侧 `MediaCodec` 报 `java.lang.IllegalStateException: Pending dequeue output buffer request cancelled` 断开。
2. **4 核宿主机 `cdh_device_info.ko` kCFI Oops 整机死锁**：在 `CDH_QEMU_MAX_SMP=4` 下，`redmi/gold`（6.6）与 `xiaomi/popsicle`（6.12）开机加载 `cdh_device_info.ko` 时返回 `-ENODEV` 并触发 `Internal error: Oops - CFI`，随后 CPU 软死锁。
3. **Xiaomi 17 Pro Max（Android 17 / HyperOS 4 / Mesa 25.3.3）在原生 Mali-G610 硬件 GPU 上全黑屏（后续阶段并暴露桌面无图标、壁纸纯绿）**：同机在 `llvmpipe` 下正常显示 1.3 MB 清晰桌面，Note 13（Android 15 / Mesa 24.3.4）在同颗 Mali-G610 上正常，但 Xiaomi 17 在 `vendor=arm-mali` 下 `screencap` 与 `scrcpy` 持续黑屏（12 KB）。

## 根因

1. **RKMPP 静止断流**：`vhost-device-media`（`v4l2_device_proxy.rs`）中 `EncWork::dqbuf_with_mode` 对 `is_rkmpp` 编码器 CAPTURE 出队条件过于严格，在静止无新输入帧期间误将合法的空转/状态标志视作异常并触发 `CAPTURE stalled` 取消在飞出队请求。
2. **`cdh_device_info.ko` `-smp 4` kCFI Oops**：
   - `cpu/midr_sysfs.c`、`cpu/topology.c`、`cpu/cache_sysfs.c` 硬编码按 `8` 核遍历，在 `-smp 4` 下 `cpu4` 缺失导致 `midr_sysfs` 返回 `-ENODEV`，同时 `topology.c` 越界读写 `cpu_topology[4..7]`；
   - `core/main.c` 在可失败子模块（`midr`）之前就调用了 `cdh_cpu_display_init()` 注册不可注销的 GKI restricted vendor hook（`android_rvh_cpuinfo_c_show`）；当 `init` 最终返回 `-ENODEV` 时内核释放模块 `.text` 段，留下悬空回调指针，首个读取 `/proc/cpuinfo` 的进程（`app_process32`）立即命中 kCFI 崩溃。
3. **Xiaomi 17 Mali-G610 黑屏 + 无桌面图标 + 纯绿壁纸（四环相扣）**：
   - **环 1（永久毒化 `surfaceflinger` 上下文）**：Rockchip 闭源 `libmali` 的 `armsoc` GBM 垫片不支持完整 Android minigbm 平面/线性语义，无可用 `gbm_bo`。Android 17 `SurfaceFlinger` / `miwallpaper` 分配带 `VIRGL_BIND_SAMPLER_VIEW`（无 `video_access` 标记，`bind=0x50500008`）的 `VIRGL_FORMAT_YV12 (163)` 资源时，被 `vrend_guest_mem()` 拒绝落入 `Unknown format is 163`；即便放行，若未分配有效的 `gr->gl_id`，`vrend_decode_create_sampler_view` 仍在 `if (!res || !res->gl_id)` 处上报 `Illegal resource 17`，将 `surfaceflinger`（ctx #4）永久置位 `ctx->in_error = true`，导致后续所有合成指令被直接丢弃（全黑屏）。
   - **环 2（`minigbm` `stride-in-level` 未解包导致桌面图标缺失）**：Linux `virtgpu_drm` ioctl 无 `stride` 字段，Android `minigbm` 在单层共享 2D 纹理传输时将行跨度放在 `info->level`（例如 `com.miui.home` Impeller/Vulkan `1.raster` 上传 `1200×2608` RGBA 时传 `level=4800`）。`llvmpipe` 走 `virgl_gbm_transfer()` 内置了该解包逻辑，而无 GBM 的 Mali GL 路径直接进入 `resource_contains_box(..., level=4800 > last_level=0)` 报错 `IOV data size exceeds resource capacity`，导致 `com.miui.home` 桌面图层完全无法上传。
   - **环 3（guest-memory 平面 YUV 未上传导致动态壁纸纯绿）**：`miwallpaper`（`Thread-6`）的 `1200×2608` `YV12 (163)` 视频壁纸仅创建了零初始化的平面纹理（`Y=0, U=0, V=0` 经 YUV→RGB 恰呈纯暗绿色），未在 `TRANSFER_TO_HOST` 时按 `virgl_gbm_transfer` 布局写入 `aux_plane_gl_id[0..2]`。
   - **环 4（Mali TBDR 共享上下文切换缺同步）**：`vrend_finish_context_switch()` 与 `vrend_renderer_set_sub_ctx()` 仅在 `#ifdef __APPLE__` 下执行 `glFlush()`，在 Linux ARM64 Mali TBDR `use_gles` 下缺少 `vrend_sync_make_current()` 跨上下文 fence/flush 同步，易引发 `16×16` 瓦片未回写残留。

## 证据

- 失败日志见 [log-fail.txt](log-fail.txt)。
- 通过日志见 [log-pass.txt](log-pass.txt)。
- 实机审图截图：
  - Redmi Note 13 5G Mali-G610 桌面：[note13_pass.png](note13_pass.png)（2.7 MB，1080×2400，HyperOS 3 完整桌面锐利清晰）
  - Xiaomi 17 Pro Max Mali-G610 + RKMPP 60fps `scrcpy` 录屏抽帧：[xiaomi17_pass.png](xiaomi17_pass.png)（1.1 MB，1200×2608，HyperOS 4 全彩动态壁纸、天气组件、毛玻璃文件夹、12 枚桌面图标完整锐利）

## 改动

1. **RKMPP 静止断流修复**：
   - `qemu/backend/media-device-linux/device/src/devices/v4l2_device_proxy.rs`：`EncWork::dqbuf_with_mode` 放宽 `is_rkmpp` 标志过滤，重编并原子部署 `vhost-device-media`（SHA256 `5322383f...`）至 `207`。
2. **`cdh_device_info` 4 核兼容与永久 hook 初始化顺序**：
   - `devices/modules/device_info/core/main.c`：将不可注销的 `cdh_cpu_display_init()` 后移至所有可失败子模块之后；
   - `devices/modules/device_info/cpu/{midr_sysfs.c,topology.c,cache_sysfs.c}`：按 `min(CDH_CPU_CORES_MAX, nr_cpu_ids)` 与 `cpu_possible(cpu)` 收敛遍历边界并精准回滚；
   - 增量重编 `redmi/gold`（6.6）与 `xiaomi/popsicle`（6.12）的 `04_build_modules -> 10_build_vendor_dlkm -> 11_build_patch`，更新 `dist-arm64+arm32` 并 SHA256 强校验推送两份新 `patch.img` 至 `207`。
3. **`virglrenderer` Mali GLES / Android 17 适配**：
   - 新增/完善 `qemu/patch/virglrenderer/31-vrend-gles-mali-sync-and-fbfetch.patch`（上游只读仓 `qemu/external/virglrenderer` 零修改）：
     - `vrend_gbm_alloc_supported()` 屏蔽 `armsoc` 伪 GBM 与 `VIRGL_CAP_V2_SCANOUT_USES_GBM`；`use_gles` 下关闭 `VIRGL_CAP_TGSI_FBFETCH` 与 `VIRGL_CAP_V2_BLEND_EQUATION`；
     - `vrend_sync_make_current()`、`vrend_finish_context_switch()`、`vrend_renderer_set_sub_ctx()` 与 `set_yuv_type()` 在 `use_gles` 下补齐 `glFlush()` 与跨上下文 fence 同步；
     - `vrend_guest_mem()` / `vrend_resource_alloc_texture()` 放行无 GBM 时的 `VIRGL_BIND_SAMPLER_VIEW` 平面 YUV 资源，为其分配有效 `gl_id` + `aux_plane_gl_id[0..nplanes-1]`（销毁时同步释放），并在 `vrend_create_sampler_view` 保留原生 `YV12`/`NV12` 物理平面序；
     - `vrend_renderer_transfer_internal()` 补齐无 GBM 路径的 `minigbm` `stride-in-level` 解包（`adj_info.stride = info->level; adj_info.level = 0`）以及 guest-memory 平面 YUV 到 `aux_plane_gl_id` 的完整 `glTexSubImage2D` 上传；
   - 重编并 SHA256 校验部署 `libvirglrenderer.so.1.11.0`（SHA256 `e90e0316f6bc...`）至 `207`。

## 验证

- **单元测试**：`v4l2_device_proxy` Rust 单测 31/31 全绿；`qemu/external/virglrenderer` `git status` 完全干净。
- **Xiaomi 17 Pro Max（`popsicle_17-OS4.0.5.0.XPBCN`，`192.168.31.207` 原生 Mali-G610 + RKMPP）**：
  - 75s 冷启达 `sys.boot_completed=1`，`dlkm_loader_mainline` 11/11 全模块零错误加载（`exited with status 0`）；
  - `vhost-user-gpu.log` 为 `vendor=arm-mali`，**0 行错误/警告**；
  - 22s `scrcpy --no-audio --no-window --video-encoder=c2.v4l2.avc.encoder --max-fps=60`（含 18s+ 完全静止）全程不断流，录得 `12 MB` `1200×2608` H.264 MP4（219 包），抽帧 [xiaomi17_pass.png](xiaomi17_pass.png) 确认全彩壁纸与桌面图标完整清晰。
- **Redmi Note 13 5G（`gold_15-OS3.0.11.0.VNQCNXM`，`192.168.31.207` 原生 Mali-G610 + RKMPP）**：
  - 使用最终版 `libvirglrenderer.so.1.11.0` 回归复测：54s 冷启达 `sys.boot_completed=1`，`ro.zygote=zygote64_32`、`abilist=arm64-v8a,armeabi-v7a,armeabi`，`dlkm_loader` 11/11 全绿，`vhost-user-gpu.log` `vendor=arm-mali` **0 行错误/警告**，桌面截屏 [note13_pass.png](note13_pass.png) 2.7 MB 清晰锐利；
  - 78.47s `scrcpy --video-encoder=c2.v4l2.avc.encoder --max-fps=60`（含 >74s 完全静止）0 次断开、0 行 `CAPTURE stalled`（263 帧 / 4.9 MB）。

## 遗留

1. `192.168.31.207` 宿主机常驻 Android 容器的 `ueventd` 偶发重启并将 `/dev/mali0` 权限重置为 `0600 root:root`，导致后续新启 `vhost-user-gpu` 报 `failed to initialize vrend winsys`；当前启停前执行 `sudo chmod 666 /dev/mali0` 即可规避，后续若长期托管可加 udev 规则或宿主机 cron/保活权限脚本。
2. `192.168.31.207` 整机物理内存 15 GiB（宿主机常驻容器占用约 7~9 GiB），建议单次仅运行 1 台 QEMU 云机实例（尤其 Xiaomi 17 分配 12 GiB）。
