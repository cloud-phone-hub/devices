# issue-aito-incoming-call-no-fullscreen：解锁态来电只显示状态栏图标，不弹来电界面

- 设备/机型：Motorola Razr 2024（`motorola/aito`，Android 16 / system=16）
- 复现实例：aito index 1（全新 data，`adb 127.0.0.1:5927`/修复后 `5911`），镜像 `patch.img` 5c62da215e50 → 修复后 587f5ed82e81
- 日期：2026-12-01

## 问题

aito 云机在**解锁态**（桌面在前台）来电时：状态栏能看到来电图标，但桌面不弹来电通知卡片、也不进全屏来电界面，
必须手动下拉通知栏才能接听/拒接。锁屏状态下来电则正常全屏弹出。

## 根因

1. **通知链路本身正常**：注入来电后 Telecom 进入 `RINGING`，`com.android.dialer` 发出
   `channel=phone_incoming_call importance=5` 的通知，带 `fullScreenIntent`，
   `android.permission.USE_FULL_SCREEN_INTENT: granted=true`。
2. **Android 16 SystemUI 的新决策器抑制了 FSI**：DeviceConfig `systemui/visual_interruptions_refactor=true`
   时，`VisualInterruptionDecisionProvider` 只在「存在 HUN **或** 设备处于锁屏」时才放行 fullScreenIntent，
   本次日志为 `FSI suppressed: no HUN or keyguard (key=0|com.android.dialer|1|null|10277)`。
3. **云机两个前提都不成立**：
   - `vendor.keep_awake` 每 30s `cmd window dismiss-keyguard`，设备始终处于解锁态，没有 keyguard；
   - 来电渠道 `phone_incoming_call` 是 `mImportance=5` 但 `mSound=null / mVibrationEnabled=false`
     （出厂真机亦如此，铃声由 Telecom 的 Ringer 单独播放），不产生 HUN。
   于是「无 HUN + 无锁屏」→ FSI 被抑制 → 只剩状态栏图标。
4. **对照实验**：锁屏（`mDreamingLockscreen=true`、`mWakefulness=Dozing`）注入同一来电，
   全屏来电界面正常弹出并唤醒屏幕，说明 Telecom / FSI 链路本身没有坏。

## 证据

- `log-fail.txt`：`FSI suppressed: no HUN or keyguard`、通知 `importance=5` 带 fullScreenIntent、
  `visual_interruptions_refactor=true`、渠道 `mSound=null / mVibrationEnabled=false`。
- `home-unlocked-no-ui.png`：解锁态来电后仍停在桌面，仅状态栏图标。
- `call-locked-fullscreen.png`：锁屏态来电全屏正常（对照）。
- `log-pass.txt` + `home-unlocked-hun-pass.png`：修复后解锁态弹出通知卡片（拒接/接听）。

## 改动

`devices/hardware/android.service.daemon/vendor/bin/cph-setup-display`（Moto 分支，恢复出厂应用启用态之后）：

- `ro.build.version.sdk >= 36` 时以 root 执行 `device_config put systemui visual_interruptions_refactor false`，
  随后 `kill -9 com.android.systemui` 让 SystemUI 以新旗标重启（persistent 进程由 init 自动拉回）；
- 幂等：读取已是 `false` 时跳过；`adb shell`(uid 2000) 写该 flag 会被
  `SettingsProvider.enforceDeviceConfigWritePermission` 拒绝（`must add flag to the allowlist`），
  所以只能放在以 root 运行的 `vendor.auto_provision` 里；
- 重出 `patch.img`（sha256 `587f5ed82e81`，`build_vendor → build_patch → pack_super → pack_vda`）。

## 验证

全新 data 实例（aito index 1，`adb 127.0.0.1:5911`）：

- `device_config get systemui visual_interruptions_refactor` = `false`（SystemUI 已重启，pid 变化）；
- 解锁态注入来电：主屏顶部弹出通知卡片「+86 139 0022 2333 · 电话 · 现在」，含【拒接】【接听】，
  状态栏同时显示「电话」；
- logcat 中 `FSI suppressed` 行数为 0（修复前为 1）；
- 见 `home-unlocked-hun-pass.png`。

## 遗留

- 逻辑目前只落在 Moto 分支；其他 Android 16 机型若也要「解锁态来电弹通知」，需评估是否上提到公共分支。
- `visual_interruptions_refactor` 是 SystemUI 的实验旗标，随 Android 版本演进可能被移除或改名，
  系统大版本升级后需复测（届时若 flag 不存在，`device_config get` 返回空，脚本只会多写一次无害值）。
- 本次只验证「通知弹出」，未验证点击卡片进入 InCallActivity、接听后 UI 切换的完整链路。
