# #382 跨平台宿主机直出硬编视频流与零 ADB QMP 触控架构（RK3588 Mali/RKMPP + macOS IOSurface/VideoToolbox + WebCodecs）

## 问题

此前云机投屏与控制深度依赖 Guest 侧 `scrcpy`（`SurfaceFlinger -> MediaCodec(c2.v4l2.avc.encoder) -> virtio-media -> vhost-device-media -> VPU -> 回传 Guest -> ADB TCP -> Client`）以及无硬件编码的 Web VNC（TightJPEG）：

1. **吞吐瓶颈与 Guest CPU 浪费**：每帧须由 Guest CPU 做 RGBA→NV12 软件格式转换（`convertBlock ~8.9 ms`）并跨两次 VM 边界（`virtio-media` 下行 + ADB 回传），导致 RK3588 上 `1080×2400` 实际滚动帧率卡在 ~38 fps、端到端管线延迟 `~78–81 ms`；`1200×2608` 更高分辨率下压力进一步放大。
2. **ADB 与 ROM 安全权限耦合**：`scrcpy` 需向 Guest 推送并常驻 `scrcpy-server`，且触控依赖 `InputManager.injectInputEvent()`；在 Xiaomi HyperOS 3/4（如 Xiaomi 17 Pro Max）等默认关闭 `persist.security.adbinput` 的国行 ROM 上直接抛出 `SecurityException: INJECT_EVENTS` 导致无法操作。
3. **macOS Apple Silicon `cgl-headless` 同步读回慢帧**：无 VNC 客户端或仅需视频流时，原有 `cgl-headless` 路径依赖同步 `glReadPixels` 回读大帧，占用主线程并引发慢帧告警。
4. **Web 控制台缺乏低延迟硬解视频流**：浏览器端此前仅支持 noVNC，无原生 WebCodecs H.264 60fps 播放与零 ADB 触控通道。

## 根因

1. **帧早就在宿主机 GPU 显存中**：Linux 侧 `vhost-user-gpu`（`virglrenderer`）每次 `virgl_cmd_resource_flush` 已持有最新 scanout 纹理（`res_id -> gl_id`）；macOS 侧 `cgl-headless` 已在 GL 渲染目标持有完整帧。在 Guest 内重新 `VirtualDisplay` 采集、CPU 转 NV12 再穿越 `virtio-media` 和 ADB 是完全多余的往返。
2. **GLES 3.0 与 Rockchip MPP 的底层约束**：
   - ARM Mali GLES 3.0 规范仅保证 `glReadPixels(GL_RGBA, GL_UNSIGNED_BYTE)` 可移植，无法直接以单通道 `GL_R8`/`GL_RG8` 跨平台读回 NV12；
   - `librockchip_mpp.so.1` 中 `mpp_buffer_get`/`put`/`get_ptr`/`group_get_internal`/`sync_end` 为头文件宏，实际导出符号为 `mpp_buffer_get_with_tag`、`mpp_buffer_put_with_caller`、`mpp_buffer_get_ptr_with_caller`、`mpp_buffer_group_get`、`mpp_buffer_sync_end_f`，且 `MPP_FRAME_RANGE_MPEG = 1`；
   - 朴素节流（`now - last < 0.9 * interval`）会因 60Hz VSync 轻微抖动误丢正常帧，需采用漏桶截止时间节拍器（leaky-bucket deadline pacer）。
3. **macOS 零拷贝编码链路**：通过 `IOSurfaceRef` + `CGLTexImageIOSurface2D` + `CVPixelBufferCreateWithIOSurface` 可让 Apple GPU 将 scanout 直接 FBO blit 至 3 槽 `IOSurface` 环并零拷贝喂给 `VideoToolbox` (`VTCompressionSession`)；同时检测 `vnc_display_has_clients()` 即可在无 VNC 客户端时彻底跳过同步 `glReadPixels`。
4. **触控不该走 ADB**：QEMU 已挂载直通 Guest 内核的 `virtio-multitouch-pci` / `virtio-keyboard-pci`，经 QMP `input-send-event` 注入由硬件中断直接进入 `InputReader`，天然绕开 Android `INJECT_EVENTS` 权限墙且零 ADB 依赖。

## 证据

- 改造前瓶颈基线日志见 [log-fail.txt](log-fail.txt)。
- 改造后双平台真机压测与全量单测日志见 [log-pass.txt](log-pass.txt)。
- 实机抽帧审图截图（全部正向 `y_0_top`、BT.709 色彩准确、文字图标锐利）：
  - RK3588 Redmi Note 13 5G（`1080×2400`，56.8–58.0 fps）：[note13-settings.png](note13-settings.png)（275 KB）
  - RK3588 Xiaomi 17 Pro Max 桌面（`1200×2608`，HyperOS 4 动态壁纸）：[xiaomi17-home.png](xiaomi17-home.png)（1.0 MB）
  - RK3588 Xiaomi 17 Pro Max 设置页（`1200×2608`，51.1 fps / 缩放 58.2 fps）：[xiaomi17-settings.png](xiaomi17-settings.png)（240 KB）
  - macOS Apple Silicon Pixel 6（`1080×2400`，`IOSurface + VideoToolbox`，54.9 fps）：[macos-vt-settings.png](macos-vt-settings.png)（415 KB）

## 改动

1. **统一宿主机帧流 Unix Socket 协议**：
   - 新增 `qemu/source/include/ui/cdh-stream-proto.h`（`cdh_stream_ctrl` 20B、`cdh_stream_frame_hdr` 28B 紧凑结构及 `_Static_assert` 线宽断言）。
   - 新增 `agent/modules/daemon/backend/stream_proto.go` 与 `stream_proto_test.go`（与 C 头逐字节对齐）。
2. **Linux `vhost-user-gpu` 直出捕获与插件化硬编（零改动 `qemu/external/virglrenderer`）**：
   - 新增 `qemu/source/contrib/vhost-user-gpu/stream_server.{h,c}`：GLib 主循环 Unix Socket 服务端；完整保存/恢复 GL 状态；2-pass 打包 `GL_RGBA8` `(W/4)×(H*3/2)` BT.709 RGBA→NV12 着色器（兼容 GLES 3.0 与 Desktop GL 3.3，支持 GPU 硬件 `max_side` 缩放）；双缓冲 PBO 异步读回 + 16ms 尾帧排空定时器；按需静态 IDR 捕帧；VSync 友好漏桶节拍器；零拷贝指针交换单槽队列交接编码线程。
   - 新增 `qemu/source/contrib/vhost-user-gpu/enc_rkmpp.c`：运行期 `dlopen("librockchip_mpp.so.1")` 动态绑定实际导出符号，配置 BT.709 VUI、`MPP_ENC_HEADER_MODE_EACH_IDR`、VBR 与按需 IDR。
   - 新增 `qemu/source/contrib/vhost-user-gpu/enc_v4l2.c`：通用 Linux V4L2 M2M/MPLANE H.264 硬件编码器（适配 CIX P1 `mvxenc` 等平台）。
   - 修改 `qemu/source/contrib/vhost-user-gpu/{vugpu.h,vhost-user-gpu.c,virgl.c,meson.build}`：新增 `--stream-socket`，在 `virgl_cmd_set_scanout` / `virgl_cmd_set_scanout_blob` / `virgl_cmd_resource_flush` / `vg_virgl_reset` 挂载钩子。
3. **macOS `cgl-headless` 零拷贝 `IOSurface` + `VideoToolbox` 硬编**：
   - 修改 `qemu/source/qapi/ui.json` 为 `DisplayCGLHeadless` 增加 `*stream-socket` 字段；在 `include/ui/console.h`、`ui/vnc.c`、`ui/vnc-stubs.c` 暴露 `vnc_display_has_clients()`。
   - 新增 `qemu/source/ui/cgl-stream-vt.{h,m}`：3 槽 `IOSurfaceRef` + `CGLTexImageIOSurface2D` + `CVPixelBufferCreateWithIOSurface` 零拷贝环、`VTCompressionSession`（BT.709 / RealTime / 无 B 帧重排）、AVCC→Annex-B 转换与 Unix Socket 服务端。
   - 修改 `qemu/source/ui/cgl-headless.c` 与 `ui/meson.build`：接入 `stream-socket` 与 BH 静态按需捕帧；无 VNC 客户端且视频流已启用时自动跳过同步 `glReadPixels`，VNC 连入瞬间自动触发全量回读刷新；链接 `VideoToolbox` / `CoreMedia` / `CoreVideo` / `IOSurface`。
4. **`daemon` StreamHub、`/api/stream-ws` 与零 ADB QMP 多点触控**：
   - 修改 `agent/modules/daemon/backend/gpu.go` 与 `run/qemu.go` 自动传递 `--stream-socket` / `stream-socket=<path>`。
   - 修改 `agent/modules/daemon/run/qmp.go` 并新增 `qmp_test.go`：实现 `SendTouch`、`SendTouchNorm`、`SendMultiTouch`、`SendMultiTouchNorm`、`SendKeyEvent`、异步 `{"event":...}` 跳过与 125Hz Move 节流。
   - 新增 `agent/modules/daemon/run/{stream_hub.go,stream_ws.go,stream_hub_test.go}` 并在 `http.go` / `channel.go` 注册 `GET /api/stream-ws` 与实例停机清理：支持多客户端扇出、SPS/PPS 缓存、中途加入触发 IDR、无订阅 2s 后发送 `CTRL_STOP`（0% 空闲开销）、二进制下行 `[type:1B][pts_us:8B LE][Annex-B H.264]` 与 JSON 上行（`touch`/`multitouch`/`key`/`reconfig`/`idr`）。
5. **消费者全链路接入（`agent/core` 代理、WebCodecs 播放器、`cdh-view` CLI）**：
   - 新增 `agent/core/internal/daemonctl/stream.go` 并修改 `internal/server/{server.go,handlers_daemon.go}`：提供本地与远端 SSH 透明转发的 `GET /api/daemon/stream-ws`。
   - 新增 `agent/core/web/src/modules/display/h264-player.ts` 并集成至 `web/src/modules/daemon/vnc.ts`：基于 WebCodecs `VideoDecoder` + Canvas 的 60fps 硬解播放器，支持屏幕旋转与指针/键盘输入，异常自动平滑回退 noVNC。
   - 新增 `agent/modules/daemon/cmd/cdh-view/main.go`（编译至 `out/agent/dist/cdh-view`），支持 `ffplay` 实时预览、H.264 落盘、滚动压测、静止长稳测试与 QMP 触控/按键注入。

## 验证

1. **RK3588（`192.168.31.207`，Mali-G610 + RKMPP）双机型真机验收**：
   - **Redmi Note 13 5G（`1080×2400`，Android 15 / HyperOS 3）**：Settings 连续滚动 @ 60fps 实测 **56.78–58.03 fps**（`p50=16.3–16.4 ms`，`p90=23.5–23.9 ms`，`5.59–5.61 Mbps`；@120fps 达 54.26–62.30 fps）；Guest `android.hardware.media.c2@1.2-service-v4l2-64` CPU **0.0%**；60.0s 静止长稳 **0 断流**（最长静默 `38.47s`，滑动唤醒 `100.4 ms`），断连 2s 后 `encoder stopped (0% idle)`；抽帧 `note13-settings.png` 色彩与方向完全准确。
   - **Xiaomi 17 Pro Max（`1200×2608`，Android 17 / HyperOS 4）**：`persist.security.adbinput=[]` 下经 WS→QMP 完成点击进设置、进子页、`Back`、`Home` 全流程，logcat `INJECT_EVENTS` 报错 **0**；原生 `1200×2608` Settings 滚动 **51.08 fps**（`p50=17.7 ms`，`p90=30.5 ms`，`6.53 Mbps`），GPU 硬件缩放 `max_side=1600`（`736×1600`）达 **58.18 fps**（`p50=17.0 ms`，`p90=24.4 ms`，`7.40 Mbps`）；Guest `codec2` CPU **0.0%**，`vhost-user-gpu.log` **0 报错**；抽帧 `xiaomi17-home.png` / `xiaomi17-settings.png` 清晰锐利。
2. **macOS Apple Silicon（Pixel 6 `oriole_14`，`1080×2400`，`IOSurface + VideoToolbox`）真机验收**：
   - Settings 10s 连续滚动 @ 60fps 实测 **54.89 fps**（`p50=16.7 ms`，`p90=30.1 ms`，`7.75 Mbps`，首帧 `60.1 ms`）；`ffprobe` 确认为 `h264 1080x2400 yuv420p tv bt709/bt709/bt709`；`qemu.log` 中 **`slow_frames_count=0`**；Guest `codec2` CPU **0.0%**；零 ADB QMP `tap` → `SubSettings` → `Back` → `Home` 全通；10s 静止唤醒 `resume_ms=35.0 ms`；抽帧 `macos-vt-settings.png` 清晰正向。
3. **构建与全量自动化测试**：
   - Linux ARM64（含 `runtime-glibc`）与 macOS ARM64 QEMU 均编译通过，`git -C qemu/external/virglrenderer status --short` 100% 干净。
   - `agent/modules/daemon`（`./backend/... ./run/...`，含 `tee`、`stream_proto`、`qmp`、`stream_hub`）全包 PASS。
   - `agent/core`（`./internal/daemonctl/... ./internal/server/...`）全包 PASS。
   - `agent/core/web` `npm run build`（`tsc --noEmit && vite build`）零报错通过。

## 遗留

1. `enc_v4l2.c` 已随 Linux ARM64 `vhost-user-gpu` 编译通过，但本次仅在 RK3588（`rkmpp` 后端）与 macOS Apple Silicon（`VideoToolbox` 后端）完成实机压测；待接入 CIX P1（`mvxenc`）节点后需补做一次 `enc_v4l2` 实机回测。
2. 当前协议聚焦视频与触控/按键输入，尚未包含音频流与剪贴板同步（可按既有 `stream-ws` 协议帧类型后续增量扩展）。
