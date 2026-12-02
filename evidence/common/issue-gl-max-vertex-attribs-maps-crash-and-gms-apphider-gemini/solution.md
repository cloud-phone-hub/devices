# #398 跨机型：Google Maps 闪退（`GL_MAX_VERTEX_ATTRIBS` 越界）与联网后桌面 Gemini 被 `GooglePartnerSetup` 禁用消失

- 编号：`#398`
- 分组：`common`（引擎级 / 跨机型，适用全部 `max_vertex_attribs > 16` 的机型及全部带 GMS 的机型）
- 触发机型与复验样本：`motorola/aito`（Motorola Razr 2024，`16-W1UCS36H.96-35-8-9-20260801`，实例 `#1`）
- 状态：**已闭环**（2026-12-02，C 宿主单测 12/12 + Pipeline Go 单测全绿 + Razr 2024 `#1` 实机验收通过）

## 1. 问题

在 `Motorola Razr 2024 #1`（`motorola/aito`，Android 16）上出现两个问题：

1. **运行 Google Maps 必闪退**：冷启动几百毫秒后 `GL-Map` 线程抛出异常闪退：
   `bkfn: GL context is unusable again after 9ms`
   `Caused by: bkfn: glCreateShader failed with return value 22 and GL error code 1281`
   （而同宿主机上 `google/oriole` 的 Google Maps 正常运行）。
2. **桌面首屏 Gemini 图标消失**：此前 [issue-aito-launcher-missing-factory-apps](../../aito/issue-aito-launcher-missing-factory-apps/solution.md) 冷启动 100s 内验证正常的 Gemini 图标在联网使用后从桌面第二行第一格消失（Google 文件夹里的 Google TV 也同步缺失），查询包态发现 `com.google.android.apps.bard` 与 `com.google.android.videos` 均变为 `enabled=2`，`lastDisabledCaller: com.google.android.partnersetup`。

## 2. 根因

### 2.1 Google Maps 闪退（`GL_INVALID_VALUE` / `1281`）

1. 反编译 `Maps.apk`（`25.38.02.806933749`）证实：
   - `becs.java:2082` 初始化 GL 能力时调用 `GLES20.glGetIntegerv(34921 /* GL_MAX_VERTEX_ATTRIBS */, ...)`，并据此在 `bkde.java:73` 分配 `boolean[] i = new boolean[maxVertexAttribs]`；
   - 每帧开始 `bkde.I()` → `bkde.l()`（`bkde.java:642-651`）遍历 `0 .. maxVertexAttribs-1` 全量调用 `GLES20.glDisableVertexAttribArray(i3)` 重置状态。
2. `aito`（以及全仓多款 Mali-G57/G615/G715、Adreno 750 等机型）为对齐真机指纹，在 `/vendor/lib64/egl/gpu_id.cfg` 配置了 `ro.vendor.cdh.gpu.max_vertex_attribs=32`，由 `libGLESv2_meow.so`（`cdh_gl_strings.c`）在 `glGetIntegerv(GL_MAX_VERTEX_ATTRIBS)` 中返回 `32`；而宿主机 macOS Apple OpenGL 4.1 + Mesa VirGL 真实上限仅 `16`（`oriole` 恰好配 `16`，故不崩溃）。
3. 当 Maps 执行 `glDisableVertexAttribArray(16..31)` 时，底层 Mesa 触发 `GL_INVALID_VALUE (1281)` 并残留在 GL 错误队列；随后 `bkde.b()` 调用 `glCreateShader()` 返回合法 shader ID `22`，紧接着 `glGetError()` 读到遗留错误 `1281`，误判 GL 上下文损坏并重建重试，9ms 后再次触发直接闪退。

### 2.2 桌面 Gemini 消失（`GooglePartnerSetup` AppHider）

1. 云机默认模拟国内运营商 SIM（中国联通 `46001` / ISO `cn`）。实例联网完成 GMS Gservices checkin 后（实测开机约 2 分钟后 `15:32:46.388`），触发 `com.google.android.partnersetup/.GservicesChangedReceiver`，在 180ms 内将 `com.google.android.apps.bard` 与 `com.google.android.videos` 置为 `enabled=2`，Moto Launcher 随即从首屏和文件夹移除图标。
2. 反编译 `GooglePartnerSetup.apk` 证实，所有隐藏动作均位于 `AppHidingJobService.java:95` 与 `InstalledAppJobService.java:220`，两者均先检查官方系统属性开关：
   `SystemProperties.get("ro.com.google.apphider", "on")`
   默认值为 `"on"`，只要未显式设为 `"off"`，就会在每次 Gservices 同步后按 `gms_disable:com.*` 规则禁用区域受限的 Google 预置应用。
3. 此前 [issue-aito-launcher-missing-factory-apps](../../aito/issue-aito-launcher-missing-factory-apps/solution.md) 仅在冷启动 100s 内复测、尚未触发联网 Gservices 下发，因此当时未复现；且 `ro.com.google.apphider` 若仅写入 `/vendor/build.prop` 而未映射 SELinux 属性上下文，会默认落入 `default_prop`，导致 `init` 以 `vendor_init` 校验写权限时失败。

## 3. 证据

- 故障现场日志：[log-fail.txt](log-fail.txt)（包含 Maps `GL-Map` 崩溃栈、`gpu_id.cfg` `max_vertex_attribs=32`、`bard`/`videos` `enabled=2` + `lastDisabledCaller: com.google.android.partnersetup` 及 `15:32:46` `GservicesChangedReceiver` 时间线）。
- 修复前首屏截图：[home-fail.png](home-fail.png)（第二行最左格 Gemini 缺失）。
- 修复后实机通过日志：[log-pass.txt](log-pass.txt)（C 单测 `12/12`、`ro.com.google.apphider=off` 且上下文 `exported_config_prop`、`qemu.log` 零 SELinux 报错、强制广播 `GSERVICES_CHANGED` 后 `bard`/`videos` 保持 `enabled=1`、Maps 稳定存活且 `0 crashes`）。
- 修复后实机截图：[maps-pass.png](maps-pass.png)（Google Maps 矢量地图正常渲染）、[home-pass.png](home-pass.png)（Gemini 图标回归桌面第二行第一格）。

## 4. 改动

1. **GPU GL 拦截库 `glDisableVertexAttribArray` 越界槽位保护（兼顾真机指纹对齐与宿主兼容）**：
   - `devices/hardware/android.hardware.gpu/module.json`：`gles2` interposer `overrides` 追加 `glDisableVertexAttribArray`；
   - `agent/modules/pipeline/internal/halcore/halbuild/gpu.go`：传递编译宏 `CDH_HAS_GLDISABLEVERTEXATTRIBARRAY=1`；
   - `devices/hardware/android.hardware.gpu/src/cdh_gl_strings.c`：
     - `eglGetProcAddress` 同步分发 `glDisableVertexAttribArray`；
     - `glGetIntegerv(GL_MAX_VERTEX_ATTRIBS)` 保留真机对齐值（如 `32`）的同时缓存底层 Mesa 真实上限 `cdh_real_max_vert_attribs`（如 `16`）；
     - `glDisableVertexAttribArray(index)` 对 `[real_max, reported_max)` 的虚拟对齐槽位直接静默返回（底层本未启用），避免向 Mesa 透传产生 `GL_INVALID_VALUE (1281)`；对 `< real_max` 与 `>= reported_max`（真正越界）仍原样透传；
   - `devices/hardware/android.hardware.gpu/src/cdh_gl_strings_test.c`：新增 `test_disable_vertex_attrib_array_clamps_virtual_slots()` 宿主单测。
2. **GMS 机型跨机型关闭 `GooglePartnerSetup` AppHider**：
   - `agent/modules/pipeline/stages/09_build_vendor/props.go`：当 `plan.ROMMeta.Detected && plan.ROMMeta.GMS` 时通过 `setIfAbsent` 注入 `ro.com.google.apphider=off`（非 GMS 机型不注入，单机配置仍可覆写或 unset）；
   - `devices/manifest/profiles/common/sepolicy/vendor_property_contexts.rules`：新增条件规则（`@when-declared exported_config_prop`）将 `ro.com.google.apphider` 映射为 `u:object_r:exported_config_prop:s0 exact string`（`vendor_init` 可写、全 domain 含 `priv_app` 可读）；
   - `agent/modules/pipeline/stages/09_build_vendor/rommeta_props_test.go`：补齐 GMS 注入与非 GMS 不注入断言。
3. **重编与发布**：
   - 重编 `out/agent/dist/pipeline` 与 `android14/15/16` 的 `android.hardware.gpu` 模块；
   - 重建 `motorola/aito` 的 `vendor.img` 与 `patch.img`（sha256 `cd7025b6881e`）并更新至 `out/devices/dist/motorola/aito/16-W1UCS36H.96-35-8-9-20260801/patch.img`。

## 5. 验证

1. **单元测试**：
   - C 宿主单测：`[pass] cdh_gl_strings_test: 12/12 passed`（`-Wall -Wextra -Werror` 零警告）；
   - Go 单测：`go test ./internal/device/... ./internal/halcore/... ./stages/09_build_vendor/...` 全部通过（含全仓条件 SELinux 规则平衡校验）。
2. **`debugfs` 产物复核**：
   - 新 `patch.img` 内 `/vendor/build.prop` 含 `ro.com.google.apphider=off`，`/vendor/etc/selinux/vendor_property_contexts` 含 `ro.com.google.apphider u:object_r:exported_config_prop:s0 exact string`，`/vendor/lib64/egl/libGLESv2_meow.so` 更新为 `76800 B`（`gles2` 覆写 6 个符号）。
3. **实机验收（`Motorola Razr 2024 #1`，`127.0.0.1:5919`）**：
   - `getprop ro.com.google.apphider` = `off`（上下文 `u:object_r:exported_config_prop:s0`），`qemu.log` 零 `apphider` SELinux 报错；
   - `cph-setup-display` 开机自动恢复 `com.google.android.apps.bard` 与 `com.google.android.videos` 为 `enabled=1`；手动向 `com.google.android.partnersetup/.GservicesChangedReceiver` 发送 `GSERVICES_CHANGED` 广播后两者仍保持 `enabled=1`；
   - 对已丢失图标的既有实例 `#1` 执行 `pm clear com.motorola.launcher3` 重建默认布局后，首屏恢复 `Gemini / Google One / Meet / Play 商店`（见 [home-pass.png](home-pass.png)）；
   - 冷启动及拖动缩放 Google Maps（PID `5048`）稳定渲染出画，`logcat -b crash` 零崩溃（见 [maps-pass.png](maps-pass.png)）。

## 6. 遗留

- 其余存量使用 `max_vertex_attribs=32` 或带 GMS 的机型镜像需在后续重打 `build_vendor → build_patch` 后一并获得该跨机型修复（`android14/15/16` 的 `android.hardware.gpu` 模块产物已同步刷新）。
- 已有历史数据盘若曾被 `GooglePartnerSetup` 禁用过 Gemini，更新 `patch.img` 重启后应用会自动恢复启用（回到应用抽屉），如需恢复桌面首屏原厂快捷方式需在抽屉拖回或清一次桌面布局数据；全新实例自首启起即受 `ro.com.google.apphider=off` 保护，不再丢失图标。
