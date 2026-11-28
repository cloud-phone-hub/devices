# #374 纯 Android 14 Codec2 软件编码器缺失 / `scrcpy` 投屏三连根因闭环与按运行环境区分 64/32 位 ABI 构建开关

- **编号**：#374
- **日期**：2026-11-29
- **设备/范围**：引擎级 / 跨机型（首发验证机型：Google Pixel 6 `google/oriole`，Android 14 `14-AP2A.240905.003.F1-20240815`，运行于开发板 `192.168.31.205` OrangePi 6 Plus KVM）
- **状态**：已闭环

---

## 一、问题

1. **纯 Android 14（`oriole` A14）执行 `scrcpy -s 192.168.31.205:5919 --no-audio` 无法投屏**：
   - 首轮报错 `Could not create default video encoder for h264`、`Failed to initialize video/avc, error 0xfffffffe (NAME_NOT_FOUND)`，`scrcpy --list-encoders` 的视频与音频编码器列表全空；
   - 恢复 HIDL `media.swcodec` 列出全部 13 个编码器后，启动 H.264 编码推流时 `scrcpy-server`（运行于 `adb shell` 的 `u:r:pioneer:s0` 域）触发 `Codec2Client: Check failed: serviceManager Hardware service manager is not running.` 并 `SIGABRT`。
2. **构建流水线缺少按目标运行环境区分纯 64 位与 64+32 位架构支持的能力**：
   - 流水线默认将所有机型锁死为纯 64 位（`ro.zygote=zygote64`、清空 `abilist32`、重定向 32 位 `mediaserver` 至 `cdh-mediaserver`），适配不支持硬件 AArch32 EL0 的宿主（Apple Silicon Mac、ARMv9 纯 64 位核如 OrangePi 6 Plus CIX P1）；
   - 面对支持硬件 AArch32 EL0 的 ARM64 开发板（如 RK3588 `CPU op-mode(s): 32-bit, 64-bit`）时，缺乏统一开关在不维护两套清单的前提下保留原厂 32 位架构支持。

---

## 二、根因

### 2.1 `scrcpy` 投屏与纯 Android 14 软件编解码器缺失（三层连环根因）

1. **`media.c2.hal.selection=aidl` 误注入纯 Android 14**：
   - `09_build_vendor/props.go` 对所有 `plan.Android >= 14` 无条件补齐 `media.c2.hal.selection=aidl`（原意是修复 GRF `vendor=14 + system=15/16` 退回 HIDL 的问题）；
   - 纯 Android 14（`vendor=14 + system=14`）的 `/apex/com.android.media.swcodec`（`libmedia_codecserviceregistrant.so`）**仅提供 HIDL Codec2 服务**（`android.hardware.media.c2@1.2::IComponentStore/software`），强制 `aidl` 会屏蔽全部 `c2.android.*` 软编解码器。
2. **主 VINTF `manifest.xml` 沿用高 `target-level="202404"` 屏蔽 HIDL `media.swcodec`**：
   - `09_build_vendor/vintf.go` 的 `resolveOfficialVintfTargetAndSepolicy()` 仅在官方 `plat_sepolicy_vers.txt` 低于基底时才降级 `target-level`；
   - Pixel 6 Android 14 QPR3（`AP2A`）的官方 `sepolicy=202404`（与 lineage-21 基底相同），但官方设备 VINTF `target-level="6"`；因 `sepolicy` 相同被跳过，装配树 `/vendor/etc/vintf/manifest.xml` 残留基底的 `target-level="202404"`；
   - 系统侧 `/system/etc/vintf/manifest/manifest_media_c2_software_hidl.xml` 标注 `<hal format="hidl" max-level="8">`，因 `202404 > 8` 被 `libvintf` 直接过滤，导致 `media.swcodec` 向 `hwservicemanager` 注册 `IComponentStore/software` 被拒，全机 0 个软编解码器。
3. **`hwservicemanager` / `mediaswcodec` 缺少对 `pioneer` 域的 SELinux 反向授权**：
   - `adb shell` 及 `scrcpy-server` 运行于 `u:r:pioneer:s0`（permissive），但 `hwservicemanager` 与 `mediaswcodec` 运行于 enforcing 域；
   - `devices/hardware/android.service.daemon/sepolicy/vendor_sepolicy.cil` 此前漏写了 `hwservicemanager_{{vers}}` 与 `mediaswcodec_{{vers}}` 对 `pioneer` 的反向授权，内核抛出 `avc: denied { transfer } scontext=u:r:hwservicemanager:s0 tcontext=u:r:pioneer:s0 tclass=binder permissive=0`，致 `Codec2Client::CacheServiceNames()` 无法获取 `defaultServiceManager()` 触发 `SIGABRT`。

### 2.2 64/32 位 ABI 耦合在流水线四阶段

- `05_build_boot`（`ro.zygote=zygote64` 注入）、`06_build_vendor_boot`（`/system/bin/mediaserver -> cdh-mediaserver` 纯 64 替代规则）、`07_build_odm`（`ro.odm.product.cpu.abilist*` 纯 64 覆盖与 `checkOdmAbi` 硬拒绝 32 位）、`09_build_vendor`（`ro.zygote` / `ro.bionic.2nd_*` / `ro.vendor.product.cpu.abilist*` 六键纯 64 锁，且 `files_compat.go:2887` 使用 `strings.Contains(propText, "ro.zygote=zygote64")` 存在误命中 `ro.zygote=zygote64_32` 的前缀缺陷）此前未受统一运行环境 ABI 模式开关控制。

---

## 三、证据

- 失败现场完整记录见同目录 [log-fail.txt](log-fail.txt)：
  - `scrcpy --list-encoders` 为空，`Failed to initialize video/avc, error 0xfffffffe (NAME_NOT_FOUND)`；
  - `/vendor/etc/vintf/manifest.xml` 含 `target-level="202404"`，而 `/system/etc/vintf/manifest/manifest_media_c2_software_hidl.xml` 声明 `max-level="8"`，官方 `vendor_a.img:/etc/vintf/manifest.xml` 为 `target-level="6"`；
  - `dmesg` 实证 `avc: denied { transfer } for comm="hwservicemanage" scontext=u:r:hwservicemanager:s0 tcontext=u:r:pioneer:s0 tclass=binder permissive=0` 与 `Codec2Client: client.cpp:1556] Check failed: serviceManager Hardware service manager is not running.`。
- 通过现场完整记录见同目录 [log-pass.txt](log-pass.txt)：
  - `lshal` 注册 `android.hardware.media.c2@1.0/1.1/1.2::IComponentStore/software`；
  - `scrcpy -s 192.168.31.205:5919 --list-encoders` 列出 8 个视频编码器 + 5 个音频编码器；
  - `scrcpy -s 192.168.31.205:5919 --no-audio --no-window --record=...mp4 --time-limit=5` 成功产出 `548K` 有效 `ISO Media, MP4 Base Media v1` 视频文件；
  - `pipeline device build oriole --abi-mode arm64+arm32 --only build_boot/build_vendor_boot --dry-run` 准确跳过 `zygote64` 注入、释放 `/system/bin/mediaserver` 替代规则并产生隔离配方哈希；
  - `agent/modules/pipeline` 全量 32 个包 `go test ./...` 100% 通过。

---

## 四、改动

### 4.1 纯 Android 14 Codec2 / VINTF / `scrcpy` SELinux 闭环
1. **`agent/modules/pipeline/stages/09_build_vendor/props.go` & `props_test.go`**：
   - 新增 `shouldBackfillMediaC2HalSelectionAidl(plan)`：仅对 Android 15+ 或 GRF 跨代（`vendor=14` 且 `system >= 15` / 未声明 `system` 版本）补齐 `media.c2.hal.selection=aidl`，纯 Android 14（`vendor=14 + system=14`）不再注入；
   - 同步在 `devices/manifest/configs/google/oriole/oriole-android14/vendor/config.json` 的 `build-prop-unsets` 中登记 `"media.c2.hal.selection"`。
2. **`agent/modules/pipeline/stages/09_build_vendor/vintf.go` & `vintf_test.go`**：
   - 解耦 `resolveOfficialVintfTargetAndSepolicy()` 中 `target-level` 与 `sepolicy` 版本判断：独立读取官方 `vendor/etc/vintf/manifest.xml` 的 `target-level`，只要数值严格低于基底即自动降回官方值（如 `202404 -> 6`），不抬高且保持幂等；补齐同目录单测。
3. **`devices/hardware/android.service.daemon/sepolicy/vendor_sepolicy.cil`**：
   - 补齐 `hwservicemanager_{{vers}}`（`binder call/transfer`、`dir search`、`file read/open`、`process getattr`）与 `mediaswcodec_{{vers}}`（`fd use`、`fifo_file`、`binder call/transfer`、`unix_stream_socket`）对 `pioneer` 的反向授权（经核实 `lineage-20.0`～`24.0` 五代策略均含该两类型）。

### 4.2 按运行环境区分 64/32 位 ABI 构建开关
1. **`agent/modules/pipeline/internal/buildctx/{abi_mode.go,abi_mode_test.go,buildctx.go}`**：
   - 定义 `ABIModeArm64Only`（`"arm64-only"`，默认）、`ABIModeArm64With32`（`"arm64+arm32"`）、`ABIModeAuto`（`"auto"`，按宿主 `runtime.GOOS/GOARCH` + Linux `lscpu` `CPU op-mode(s)` 探测 `32-bit`）；
   - `BuildContext` 增加 `ABIMode` 字段、`EffectiveABIMode()` / `SupportsArm32()` 方法，`BuildReport` 增加 `abiMode` 字段。
2. **`agent/modules/pipeline/cli/cli_device.go`**：
   - `device build` 新增 `--abi-mode` 参数（回退 `CDH_ABI_MODE`，缺省 `arm64-only`），加入 `reorderArgs` 列表并在构建首行打印 ABI 模式说明。
3. **四阶段贯通与配方隔离（含同目录 `abi_mode_test.go` 单元测试）**：
   - `05_build_boot/plan.go`：`arm64+arm32` 下自动置 `zygote64 = false`（不向 boot ramdisk 写入 `ro.zygote=zygote64`，配方自动隔离）；
   - `06_build_vendor_boot/{plan.go,modules.go}`：`arm64+arm32` 下自动释放 `/system/bin/mediaserver -> .../cdh-mediaserver` 等纯 64 位替代规则，保留原厂 32 位程序（`redirect.recipeSource()` 自动变化）；
   - `07_build_odm/{plan.go,plan_props.go}`：`arm64+arm32` 下释放 `ro.odm.product.cpu.abilist=arm64-v8a` / `abilist32=""` 锁键，并允许 `checkOdmAbiWithMode` 放行非空 `abilist32`；
   - `09_build_vendor/{plan.go,plan_resolve.go,props.go,files_compat.go}`：`arm64+arm32` 下释放 `ro.zygote=zygote64` / `ro.bionic.2nd_arch=""` / `ro.bionic.2nd_cpu_variant=""` / `ro.vendor.product.cpu.abilist=arm64-v8a` / `abilist32=""` 锁键，修正 `files_compat.go` 对 `ro.zygote=zygote64` 的精确行匹配避免误删 `boringssl_self_test32`，并将非默认 `abiMode` 计入 vendor 配方哈希（默认 `arm64-only` 保持既有缓存哈希不变）。

---

## 五、验证

1. **全量单测与构建**：
   - `cd agent/modules/pipeline && go test ./...`：全部 32 个包 PASS；
   - 重编 `out/agent/bin/pipeline`，并通过 `POST /api/nodes/rom-main/sync-sources` 同步最新源码与清单至 `rom-main`。
2. **`oriole` Android 14 开发板真机实测（`192.168.31.205:5919`，实例 `#6`）**：
   - 重打 `patch.img`（sha256 `6ebb148911c5e42eea57e4ba8666bb46c10e5905396a41e0d41a7a855fd1293d`）并 `rsync --inplace` 增量推送至开发板重启；
   - 冷启 45s 达成 `sys.boot_completed=1`，`/vendor/etc/vintf/manifest.xml` 确认为 `target-level="6"`；
   - `scrcpy -s 192.168.31.205:5919 --list-encoders` 完整列出 8 个视频编码器（含 `c2.android.avc.encoder`）与 5 个音频编码器；
   - `scrcpy -s 192.168.31.205:5919 --no-audio --no-window --record=...mp4 --time-limit=5` 完整录得 548 KB H.264 MP4，零崩溃。
3. **`--abi-mode=arm64+arm32` 流水线验证**：
   - `build_boot --dry-run`：`zygote64: 不注入`，配方 `boot-6cbc4937e50a -> boot-4cdf95c4b5ac`；
   - `build_vendor_boot --dry-run`：自动释放 `/system/bin/mediaserver -> /mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver`，配方 `vboot-a6ba5694e3c0 -> vboot-a7c9fe62cf9d`。

---

## 六、遗留

- 当前开发板 `192.168.31.205`（OrangePi 6 Plus / CIX P1 Cortex-A720+A520）宿主机 `lscpu` 为 `CPU op-mode(s): 64-bit`（无硬件 AArch32 EL0），因此该板实际起机仍需使用 `arm64-only`（默认模式）；待接入具备硬件 AArch32 EL0 能力的开发板（如 RK3588 `32-bit, 64-bit`）后，直接传 `--abi-mode=arm64+arm32`（或在目标板上设 `--abi-mode=auto`）即可构建并实测 32 位进程与 APK 运行。
