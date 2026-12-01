# aito 云机间通话语音 PCM 桥（hvc13 + HAL VoiceBridge）

- 日期：2026-12-01
- 机型/实例：aito `16-W1UCS36H.96-35-8-9-20260801` 实例 1 ↔ 实例 2（同镜像两实例）
- 相关条目：#389（信令/短信中继，本条的语音部分从其遗留项拆出）

## 1. 问题

#389 打通了两实例之间的呼叫与短信中继（<1s、无需人工），但**通话没有声音**：

- 中继只转发信令（`CmdInjectCall` / `CmdAnswerCall` / `CmdHangupCall` / `InjectSMS`），
  两端 Guest 的语音 PCM 没有任何跨机通道；
- Guest audio HAL 的输出流只写进程内 `VirtualDac` + `/dev/snd/pcmC0D0p`（QEMU `-audiodev none`，
  只作背压，宿主不出声），输入流只读 `VirtualDac` 回声；
- 因此「A 拨 B → 双方 ACTIVE」只是状态机同步，A 说话 B 听不到、B 说话 A 也听不到。

## 2. 根因

宿主与 Guest 之间缺一条**双向裸 PCM 通道**，且 HAL 没有「通话态」接线：

1. `virtconArgs` 没有语音通道槽位，Guest 里除 `hvc0/hvc1` 外的空闲 console 全是 `-chardev null`；
2. `VdacStreamOut::transfer` 只 `mDac->write` + ALSA 写，不向宿主投递；
3. `VdacStreamIn::transfer` 只 `mDac->read`，无法接收对端 PCM；
4. `ModuleImpl::updateAudioMode` 是空实现，HAL 不知道「是否在通话」；
5. daemon 中继在 `answer` 成功后只同步信令，没有把两端音频连起来。

## 3. 证据

见同目录 `log-pass.txt`（关键片段）与 `log-fail.txt`（改造前现象）：

- QEMU 命令行出现 `-chardev socket,id=stage-voice,...,path=/tmp/stage-3115f037/voice.sock,server=on,wait=off`
  与 `virtconsole,chardev=stage-voice,id=stage-hvc13-voice`，Guest 内 `/dev/hvc13` 标签
  `u:object_r:console_device:s0`、权限 `crw-rw-rw-`；
- Guest 内 `/vendor/bin/hw/android.hardware.audio.service` 的 md5 与宿主构建产物一致
  （`e7ca430cae9c38447570e2228743492f`），`nm` 可见 `cdh::audio::VoiceBridge::{ensureOpen,writeUplink,readDownlink}`
  与 `ModuleImpl::voiceBridgeForRole()`；
- 接听后 `/api/daemon/relay/status` 的 trace 出现 `voice-bridge 已建立语音 PCM 交叉对拉`，
  挂断出现 `voice-summary 上行 399360 字节 / 下行 0 字节`；
- 信令无关的裸字节直通实测：实例 1 `/dev/hvc13` 写入 4 KiB 随机数，实例 2 `/dev/hvc13` 读回
  **逐字节一致**（16 进制前两行见图/日志）；
- Guest `dmesg` 无 `hal_audio` 对 `hvc13` 的 avc 拒绝（仅既有的 `pioneer`→`hvc7` permissive 记录）。

## 4. 改动

宿主（Go，agent 模块）：

- `agent/modules/daemon/config/device.go`：新增通道名 `HVCVoice = "voice"`；
- `devices/manifest/devices/motorola/aito.json`、`.../blackview/XPLORE_X1.json`：`"host-hvc-voice": "hvc13"`；
- `agent/modules/daemon/run/qemu.go` `virtconArgs`：`case config.HVCVoice` 生成
  `-chardev socket,...,server=on,wait=off,logfile=<实例>/channels/voice.sock.log` +
  对应 `virtconsole`（序号即 Guest `/dev/hvcN`）；
- `agent/modules/daemon/run/relay.go`：接听成功后 `attachVoice` 连接两端 voice.sock，
  两个 `io.Copy` 交叉对拉（A 输出→B 输入、B 输出→A 输入），`countingWriter` 实时记字节数，
  挂断时 `voice-summary` 落 trace；`/api/daemon/relay/status` 的 calls 增加 `voice{aToB,bToA}`；
- `agent/modules/daemon/hvc.md`：通道占用表/产物/guest 引用补 hvc13。

Guest（audio HAL C++，随 `patch.img` 发布）：

- `VdacCommon.h/.cpp`：新增 `VoiceBridge`——惰性 `open("/dev/hvc13", O_RDWR|O_NONBLOCK|O_CLOEXEC)`，
  `cfmakeraw` + 关 `IXON/IXOFF/IXANY/CRTSCTS`（N_TTY 行规程会把 0x0a 扩成 0x0d0a、把 0x11/0x13 当流控），
  `writeUplink` 非阻塞写（环满丢弃，绝不阻塞音频线程）、`readDownlink` 非阻塞读；
- `VdacStream.h/.cpp`：`VdacStreamOut/In` 增加 `bridge` 参数与成员；
  输出流 `transfer` 末尾 `if (mBridge && mBridge->inCall()) writeUplink(...)`；
  输入流 `transfer` 在通话态改为 `readDownlink`（替代 VirtualDac 回声，避免自环）；
- `ModuleImpl.h/.cpp`：进程内单例 `mBridge`；`updateAudioMode` 置 `setInCall(mode == IN_CALL || IN_COMMUNICATION)`；
  `voiceBridgeForRole()` 只让 primary 角色接入（r_submix 保持原回声，防重复投递）；
- `devices/hardware/android.hardware.audio/sepolicy/vendor_sepolicy.cil`：`allow hal_audio_default console_device_{{vers}} (chr_file (...))`。

镜像：`08_build_hardware → 09_build_vendor → 11_build_patch`，`patch.img` 发布到
`out/devices/dist/motorola/aito/16-W1UCS36H.96-35-8-9-20260801/`（sha256 `515e492ecb86…`），
`device.json` 补 `host-hvc-voice`（下次 `pack_vda` 会按清单重新生成）。

## 5. 验证

1. 两实例均为新 `patch.img`（Guest HAL md5 与构建产物一致）；
2. 实例 1 拨实例 2 → 2 `RINGING` → 接听双方 `ACTIVE`，中继 trace 有 `voice-bridge`；
3. 通话期间中继侧 `voice.aToB = 399360` 字节（≈2.08 s 的 PCM16/48k/stereo，来自 Guest 内
   上行播放流），说明 HAL 通话态写通道生效；挂断落 `voice-summary 上行 399360 字节 / 下行 0 字节`；
4. 通道直通：实例 1 写 `/dev/hvc13` 4 KiB 随机数，实例 2 读回完全一致（跨 QEMU chardev + daemon 交叉对拉）；
5. 无 `hal_audio`→`hvc13` 的 SELinux 拒绝；非通话态 HAL 不打开、不投递（`/proc/<pid>/fd` 无 hvc13）。

## 6. 遗留

- **模拟 modem 的 SIM 通话本身没有音频源**：`dumpsys media.audio_flinger` 在通话中通常没有活跃流
  （真实手机的通话语音走 modem/audio DSP，不经 AP 的 AudioFlinger）。因此本桥对
  「App 内语音（微信/QQ 等 `MODE_IN_COMMUNICATION` + AudioRecord/AudioTrack）」是完整可用的，
  对「纯 SIM 通话」只有在 Guest 内确有播放/录音流时才有声音。若要求 SIM 通话可听，
  需要在 Guest 内补一条系统级「通话音频代理」（把 voice.sock 的 PCM 交给 AudioTrack/USAGE_VOICE_COMMUNICATION，
  并把 AudioRecord 的上行写回 voice.sock），或改为在宿主侧承载 VoIP 语音；本轮未做。
- 下行路径（`readDownlink`）已在代码中接通并在通道层验证，但**尚未**在本环境用真实录音流验证
  （需要 Guest 内有 AudioRecord 源）。
- XPLORE_X1 的 `patch.img` 未重建：`09_build_vendor` 报
  `文件操作 vendor/lib64/egl/libGLES_mali.so 失败: 来源缺少该路径 … 也没有可直读的分区镜像`，
  其官方固件解包树已不存在，需先重跑 `01_unpack` 才能带上本 HAL；因此当前 X1 实例没有 voice 通道。
- 未提交 commit。
