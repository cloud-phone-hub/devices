# SIM 通话语音：通话态 HAL 自己泵 hvc13（被叫侧从不打开语音通道）

- 日期：2026-12-01
- 机型/实例：oriole `14-AP2A.240905.003.F1-20240815` 实例 1（A14，adb 5927）↔
  oriole `15-BP1A.250505.005-20250326` 实例 1（A15，adb 5935）
- 相关条目：#390（`../aito/issue-aito-voice-pcm-bridge/`，语音通道与中继交叉对拉的首版；
  本条修掉其「遗留」第一条的一半：SIM 通话下行没有落点、被叫侧通道从不开）

## 1. 问题

`#390` 之后，两实例通话信令正常（`dial / voice-bridge / answer`，双方 `state=ACTIVE`），
但**仍然没有声音**，且中继计数只有一端在动：

- `GET /api/daemon/relay/status` 的 `calls[0].voice = {"aToB":0,"bToA":1070080}`；
- 主叫 A14 的 `<实例>/channels/voice.sock.log` 已写 4.7 MiB 裸 PCM（11:45 仍在增长）；
- 被叫 A15 的同名日志**恒为 0 字节**，HAL 从未打开 `/dev/hvc13`；
- 中继 `io.Copy` 往 A15 的 voice.sock 写到约 1 MiB（socket 缓冲上限）后就卡住，
  因为对端 Guest 没有任何读者在消费。

## 2. 根因

`VoiceBridge` 的 `ensureOpen()/writeUplink()/readDownlink()` 只挂在
`VdacStreamOut::transfer` / `VdacStreamIn::transfer` 上，即「有活跃音频流才开通道」：

- 模拟 modem 的 SIM 通话不经过 AP 的 AudioFlinger（真实手机里通话 PCM 走 modem/DSP），
  framework 在 `MODE_IN_CALL` 下不会为通话声音开 `AudioTrack`/`AudioRecord`；
- 主叫侧因拨号音等偶发存在输出流，才写出 4.7 MiB；
- 被叫侧没有任何流 → `/dev/hvc13` 从未 `open`，读端不存在 → 中继写满缓冲后阻塞，
  两端计数定格。

所以 `setInCall(true)` 只置了一个原子标志，没有任何代码因此去碰设备节点——通话态
「打开语音通道 + 读下行」不能依赖音频流是否活跃。

## 3. 证据

见同目录 `log-fail.txt`（修复前：一端 4.7 MiB / 另一端 0 B、中继 0 / 1070080）与
`log-pass.txt`（修复后：双向 2 MiB 不再卡 1 MiB、Guest 内录到 1 kHz 测试音）。

## 4. 改动

Guest（audio HAL C++，随 `patch.img` 发布，均在
`devices/hardware/android.hardware.audio/src/`）：

- `VdacCommon.h/.cpp`：`VoiceBridge` 增加
  - 下行环形缓冲 `VirtualDac mDownlink`（1 MiB，满则丢最旧）与扬声器落点
    `std::shared_ptr<VirtualDac> mSpeaker`（构造参数传入，与 `ModuleImpl` 的进程内
    `VirtualDac` 单例同源）；
  - 泵线程 `startPump()/stopPump()/pumpLoop()`：`poll(/dev/hvc13, 20ms)` →
    `read()` 一段 PCM → 同时写 `mSpeaker`（REMOTE_SUBMIX/录音/推流捕获出口）与
    `mDownlink`（供输入流读）；设备异常时关 fd 重开，不静默退出；
  - `setInCall()` 由 inline 改成 `.cpp` 实现：`true` → `ensureOpen()` + `startPump()`，
    `false` → `stopPump()` + 清空下行缓冲；析构先 `setInCall(false)` 再关 fd；
  - `readDownlink()` 改为从 `mDownlink` 环形缓冲非阻塞读，不再和泵线程抢同一个 fd。
- `ModuleImpl.cpp`：语音桥单例改为 `VoiceBridge("/dev/hvc13", sDac)`，让下行 PCM 落进
  与播放/捕获共用的 `VirtualDac`。
- `VdacStream.cpp`：输入流通话态读下行的语义不变，只更新注释（数据来自泵线程）。

镜像：`pipeline device build oriole --manifest <版本> --from 08_build_hardware`
（08 → 09 → 10 → 11 → 12 → 13），两端各出一份新盘集：

- A14 `out/devices/dist/google/oriole/14-AP2A.240905.003.F1-20240815/patch.img`
  sha256 `6c356c9e230d`（384 MiB），HAL md5 `8bdd35323b70fb98b36df1304ae80b23`；
- A15 `.../15-BP1A.250505.005-20250326/patch.img` sha256 `675c5cf68086`，
  HAL md5 `932c00b619ba74c5ab35b9a365b1d4da`；
- 两个 Guest 内 `/vendor/bin/hw/android.hardware.audio.service` 的 md5 与产物逐一相同；
  `nm` 可见 `cdh::audio::VoiceBridge::{setInCall,startPump,pumpLoop,stopPump}`。

## 5. 验证

1. 停掉旧实例、用新盘集重启两端；`relay/status` 端点重新 register，拨号 → `RINGING`
   → `input keyevent 5` 接听，双方 `state=ACTIVE`，trace 有 `voice-bridge`；
2. 通道不再一头堵死：通话中从两端各 `dd if=/dev/zero bs=4096 count=512 of=/dev/hvc13`
   写 2 MiB，中继双向计数都到 `2097152`（修复前被叫方向卡在 `1070080` 就停），
   说明两端 Guest 都在消费下行字节；
3. 端到端声音落到 Guest 捕获：A14 写入 4 s 1 kHz PCM16/48k/stereo 测试音
   （`out/devices/tmp/tone-1k-48k-stereo.raw`，768000 字节），A15 侧用
   `scrcpy --audio-source=mic --audio-codec=raw --record=…` 录到 7.98 s / 2ch / 48 kHz，
   Goertzel 在每 100 ms 窗口 1 kHz 分量都远高于 250/500/2k/4k/8k（比值 0.03~0.25，
   绝对幅值 599~1345），即对端测试音确实进入了 A15 的输入流；
4. 上行仍由播放流投递：同一次通话 A14 的 `voice.sock.log` 从 4,762,624 增到 9,931,776
   （其中 2.86 MiB 为本次手工注入，其余为 HAL 输出流自身写入），
   挂断落 `voice-summary 上行 2097152 字节 / 下行 5169152 字节`；
5. 回归短信：重建后 A14→A15 与 A15→A14 各发一条，中继 `sms` 事件 detail 为空（无错），
   对端 `content://sms/inbox` 收到 `cdh-sms-voicefix-1` / `cdh-sms-a15toa14`。

## 6. 遗留

- **被叫/主叫都没有真实麦克风**：本次闭环里「上行」仍来自 Guest 的播放流（HAL 输出），
  「下行」落到 `VirtualDac`/下行环。真人说话要等后续把宿主麦克风接进来
  （宿主 daemon → `/dev/hvc13` 或 Web 控制台采集），本轮按约定只做 Guest 闭环。
- `scrcpy --audio-source=output`（REMOTE_SUBMIX 整机播放捕获）当时失败：
  `AudioRecord: createRecord_l(15): AudioFlinger could not create record track, status: -32`
  + `Error retrieving list of audio patches`。**已由 #394（`../issue-remote-submix-capture-abort/`）
  修掉**：根因是 r_submix 也去开独占的 `/dev/snd/pcmC0D0p` 把 audioserver 拖进看门狗 abort；
  现在整机播放捕获可用。
- 输入流是 mono（frameSize=2），下行环是 stereo（4）：通话态按字节读给 mono 流会把
  立体声帧拆成两个单声道样本（音高/时长有偏差）。功能验证不受影响，正式做「通话录音」
  前应按通道数做一次转换。
- 短信此前的偶发失败（11:36 一次 `SEND_SMS` 失败、中继无任何 `sms` 轨迹）在重建后
  连续两次双向发送均成功，未能复现；若要定性需要抓住复现时的 `logcat -b all` 与
  modem-controller 侧日志。
- 不同 Android 版本（如 oriole 16/17、aito 16）之间的「完全不互通」本轮未复测，
  需指定具体版本对再定位。
