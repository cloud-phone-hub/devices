# issue-oriole14-hangup-tone-system-server-npe

oriole A14（`14-AP2A.240905.003.F1-20240815`，实例 1，ADB `5911`）：拨号/挂断（通话结束）即触发
`system_server` 被 SIGKILL 重启，桌面与电话栈随之重来。

## 1. 问题

- 复现动作：`adb shell am start -a android.intent.action.CALL -d tel:10086`，约 2 s 后 modem 模拟把呼叫
  以 `DisconnectCause [ Code: (REMOTE) … Tone: (27) ]` 断掉。
- 现象：`system_server` 每 4~5 s 死一次（pid 26799 → 1504 → 756 → 712），`logcat -b crash` 里
  `*** FATAL EXCEPTION IN SYSTEM PROCESS: Thread-22`，伴随
  `java.lang.NullPointerException: Attempt to get length of null array`。
- 电话本身正常：`dumpsys telephony.registry` 显示中国联通 LTE 已注册、通话状态能正常走到 DISCONNECTED。

## 2. 根因

通话结束时 Telecom 播放"通话结束音"`endcall.ogg`（`Telecom.apk` 里 `raw/endcall` = `0x7f0b0001`，
运行时 `toneResourceId=2131427329`），走 `InCallTonePlayer.playMediaTone()` →
`CallsManager` 的 `MediaPlayer.create(context, resId)`：

1. `setDataSource` 成功（`MediaStore.getOriginalMediaFormatFileDescriptor` 拿到 fd）；
2. `prepare()` 期间 native 上报 `E MediaPlayer: Error (1,-1010)`（`MEDIA_ERROR_UNKNOWN` /
   `MEDIA_ERROR_UNSUPPORTED`，本机型 media 栈是状态机桩，不真正解码）；
3. A14 `MediaPlayer.prepare()` 继续 `scanInternalSubtitleTracks()` → `populateInbandTracks()`，
   其中 `getInbandTrackInfo()` 通过 `invoke(INVOKE_ID_GET_TRACK_INFO=1)` 取 `TrackInfo[]`；
4. 自研 `cdh-mediaserver`（`devices/hardware/android.hardware.media/src/mediaserver_64_service.cpp`）
   的 `IMediaPlayer` 桩没有 `MP_INVOKE` 分支，落 `default` 只写 `int32 -38`，客户端
   `reply.createTypedArray(TrackInfo.CREATOR)` 读到负长度返回 **null**；
5. A14 `MediaPlayer.populateInbandTracks()` 对 null **没有判空**，直接 `tracks.length`
   （`MediaPlayer.java:2982`）→ NPE 逃出 `create()` 的 `catch`（只接 IOException /
   IllegalArgumentException / SecurityException）→ `system_server` FATAL。

换句话说：媒体桩"缺一条 invoke 回复"把一次无关紧要的提示音播放放大成了系统服务重启。

## 3. 证据

- `log-fail.txt`（修复前，`out/devices/tmp/oriole-a14-hangup/log-full.txt` 切片）：
  - `11:10:13.890 … InCallTonePlayer: playMediaTone: toneResourceId=2131427329`
  - `11:10:13.920 … E MediaPlayer: Error (1,-1010)`
  - `11:10:13.924 … FATAL EXCEPTION IN SYSTEM PROCESS: Thread-22` /
    `NullPointerException: Attempt to get length of null array` /
    `at android.media.MediaPlayer.populateInbandTracks(MediaPlayer.java:2982)` /
    `at …InCallTonePlayer.playMediaTone(InCallTonePlayer.java:445)`
- `log-pass.txt`（修复后）：`11:25:01 … playMediaTone: toneResourceId=2131623939` 后
  `11:25:02 … playMediaTone: … completed`，同一文件内 `FATAL EXCEPTION IN SYSTEM PROCESS` 0 次。
- 资源 id 解析：`aapt2 dump resources Telecom.apk` → `raw/endcall → res/raw/endcall.ogg`
  （`2131427329 = 0x7f0b0001`）。
- A14 源码核对：`MediaPlayer.java:2979-2987` 的 `populateInbandTracks()` 直接 `tracks.length`；
  `getInbandTrackInfo()`（`MediaPlayer.java:2734-2747`）走 `invoke(request, reply)` +
  `reply.createTypedArray(TrackInfo.CREATOR)`，`INVOKE_ID_GET_TRACK_INFO = 1`。

## 4. 改动

1. `devices/hardware/android.hardware.media/src/mediaserver_64_service.cpp`：`PlayerOnTransact` 新增
   `case MP_INVOKE`，回复 `int32 0` —— 对 `INVOKE_ID_GET_TRACK_INFO` 即"长度 0 的 TrackInfo[]"，
   对其余 invoke（`INVOKE_ID_SET_PLAYER_IID` 等）即成功码，不再落 `default` 的 `-38`。
2. 重跑 `08_build_hardware → 09_build_vendor → 11_build_patch`：
   `pipeline device build oriole --manifest 14-AP2A.240905.003.F1-20240815 --only <阶段>`；
   新 `patch.img` sha256 `617bab1f7847…`（402653184 B），`cdh-mediaserver` 装配树与镜像内
   sha256 均为 `9c178a5da9c2…`。
3. 替换 `out/devices/dist/google/oriole/14-AP2A.240905.003.F1-20240815/patch.img`（旧 `e7cc4fa08273…`）
   后 `daemon stop/start --spec oriole_14-AP2A.240905.003.F1-20240815 --index 1` 重启实例。

## 5. 验证

- 修复后实例（`pid` 712，ADB `5911`）连续两轮 `am start … CALL` + 远端断开/本端挂断：
  - `log-pass.txt`：`MotoInCallTonePlayer: playMediaTone … completed`，
    `FATAL EXCEPTION IN SYSTEM PROCESS` 计数 **0**，`am_crash` 无 system_server 记录；
  - `pidof system_server` 全程 712 不变，`/proc/uptime` 持续增长；
  - `/mnt/vendorpatch/vendor/bin/hw/cdh-mediaserver` sha256 与构建产物一致，`service check media.player`
    返回 found。
- 结论：挂断电话不再重启系统服务；通话录音提示音路径由"崩"变为"静默播完"。

## 6. 遗留

- tone 只走状态机（`MEDIA_PREPARED` / `PLAYBACK_COMPLETE`），**没有真实音频输出**；
  `MediaPlayer Error (1,-1010)` 仍可能出现在 logcat（桩不支持该格式），已不致命。
- 同一份 `mediaserver_64_service.cpp` 也服务 A15/A16/A17 的 oriole 构建（`android13` 变体单独一份
  JSON），A15~A17 是否同样在挂断时崩未复测，重跑对应版本 `08 → 11` 即可带上本修复。
- 真机上 A14 的 `populateInbandTracks()` 无判空是 AOSP 行为；若后续换用真实 media 栈（非桩），
  这条 `invoke` 回复应改为返回真实 `TrackInfo[]`，而不是恒空。
