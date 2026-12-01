# r_submix 输出流误开声卡：`scrcpy --audio-source=output` 把 audioserver 拖死

- 日期：2026-12-01
- 机型/实例：oriole `15-BP1A.250505.005-20250326` 实例 1（A15，adb 5935），
  对照主叫为 oriole `14-AP2A.240905.003.F1-20240815` 实例 1（A14，adb 5927）
- 关联：#393（`../issue-sim-call-voice-pump/`，其「遗留」第二条即本条）；#390 的
  REMOTE_SUBMIX/推流捕获路径

## 1. 问题

按 #393 修完通话下行后，Guest 内 `scrcpy --audio-source=output`（整机播放捕获，
即 REMOTE_SUBMIX）仍然拿不到音频：WAV 只有 110 字节头，scrcpy 报
`Demuxer 'audio': stream disabled due to connection error`，随后 Guest 的 audioserver
整体重启（`pidof audioserver` 变化），音频子系统短时间内全部失效。
用 `--audio-source=mic`（primary IN）则正常，所以问题只在 r_submix 路径。

## 2. 根因

`ModuleImpl::openOutputStream` 不区分 role，都给输出流建 ALSA：

    auto alsa = std::make_unique<cdh::audio::AlsaPcm>();
    alsa->open("/dev/snd/pcmC0D0p", 48000, 2);   // QEMU intel-hda，非 dmix，独占

整机播放捕获时，AudioPolicyService 会为 r_submix 的 OUT_SUBMIX 设备打开一个输出流
（`[r_submix] openOutputStream devices 8000`）。该调用里再次 `open` 同一个 PCM 节点，
而主播放流已经持有它，ALSA 非 dmix 下第二次 `open` 会一直阻塞。这条调用链跑在
AudioPolicyService 全局锁内，5 s 后 `TimeCheck` 看门狗 abort：
`Abort message: 'TimeCheck timeout for IAudioPolicyService::listAudioPatches … pending
DeviceHalAidl::openOutputStream'`，HAL 线程栈为
`ModuleImpl::openOutputStream(...)+600`；之后 AudioRecord 拿到 `DEAD_OBJECT(-32)`。

r_submix 是虚拟环回：它的 out/in 共用进程内同一个 `VirtualDac`，不需要声卡时钟，
开 ALSA 纯属多余。

## 3. 证据

- `log-fail.txt`：看门狗 abort 原文、`[r_submix] openOutputStream` 行、
  HAL tombstone 的 `ModuleImpl::openOutputStream+600`；
- `log-pass.txt`：修复后同一台 A15 上 `--audio-source=output` 录制成功，
  `pidof audioserver` 前后都是 574（未重启），录到对端 1 kHz 测试音。

## 4. 改动

`devices/hardware/android.hardware.audio/src/ModuleImpl.cpp`（`openOutputStream`）：
只给 primary 建 `AlsaPcm`，r_submix / bluetooth 不碰 `/dev/snd/pcmC0D0p`：

    std::unique_ptr<cdh::audio::AlsaPcm> alsa;
    if (mRole == Role::Primary) {
        alsa = std::make_unique<cdh::audio::AlsaPcm>();
        if (!alsa->open("/dev/snd/pcmC0D0p", cdh::audio::kSampleRateHz,
                        cdh::audio::kChannelCount)) {
            alsa.reset();
        }
    }

重新构建两端（`pipeline device build oriole --manifest <版本> --from 08_build_hardware`）：

- A15 patch.img sha256 `db166941bf59`，HAL md5 `8041cc385dd05ccbdc73bd8318c33c0f`；
- A14 patch.img sha256 `4941ebdbb956`，HAL md5 `3731cb785630c73fec6c904d5a80dbf9`。

## 5. 验证

在 A15 上（已加载新 HAL）：

1. 通话中 `scrcpy --audio-source=output --audio-codec=raw --record=… --time-limit=12`，
   同时 A14 写入 4 s 1 kHz 测试音：录制完成 1,532,014 字节；
2. `pidof audioserver` 采集前后均为 574 —— 不再触发看门狗；
3. 录音 0.00 s / 1.00 s 的原始样本就是 12000 峰值的 1 kHz 正弦（L/R 相同），
   空闲无播放时仍只有 WAV 头（HAL 返回 0 帧），说明捕获的是真实入 DAC 的 PCM；
4. `--audio-source=mic` 仍照旧可用（primary IN）。

## 6. 遗留

- 通话持续几秒后，捕获音频里出现高频、大振幅成分（3 s 处样本在 ±30 000 交替），
  1 kHz 分量被淹没；空闲无播放时无此现象。疑似「主播放流 + r_submix 输出流 + 通话泵」
  多路写入同一个 `VirtualDac` 的叠加/回环（也可能与 hvc13 tty 回声有关），需要单独
  条目用「只保留单一路写入」的对照实验定位；
- 该修复已同步到 A14 新盘集并重启冒烟：HAL md5 `3731cb785630c73fec6c904d5a80dbf9`，
  `--audio-source=output` 录制完成后 `pidof audioserver` 前后同为 604（未重启）；
- 通话场景的「真人可听」仍受 #393 遗留第一条约束（Guest 无真实麦克风；宿主侧接入未做）。
