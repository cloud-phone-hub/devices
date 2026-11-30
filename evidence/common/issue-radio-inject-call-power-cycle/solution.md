# 注入来电被 framework 的 radio power cycle 抹掉 / modem-controller 退出后不恢复

机型：motorola/aito（`16-W1UCS36H.96-35-8-9-20260801`，LineageOS 21.0 / android14）
日期：2026-11-30 ~ 2026-12-01
涉及组件：`devices/hardware/android.hardware.radio`（自研 HAL）、
`qemu/backend/modem-host-controller`（mc）、`agent/modules/daemon`（后端编排）

## 1. 问题

daemon 注入来电（`POST /api/daemon/modem/call {"action":"call"}`）返回 `status=0`，
但 guest 侧 `dumpsys telephony.registry` 的 `mCallState` 恒为 `0`，framework 完全无反应。
表象容易误判为“patch.img 没带上自研 HAL”。

另有第二个问题：`vhost-modem-controller`（mc）进程一旦退出，daemon 不会重新拉起它，
QEMU 仍在运行但 `hvc4` 再无人写帧，HAL 永远等不到 Hello，此后所有注入静默失效。

## 2. 根因

### 2.1 来电被 radio power cycle 抹掉（主问题）

注入 call 后，HAL 会把 calls 变化作为 `EventDelta` 下发，`StateStore::ApplyDelta` 更新后
`Notify` 监听者。`RadioModem` 的 observer 在**每次 Notify 时都无条件**调用
`indication->radioStateChanged(...)`，并不判断 `modem.power` 是否真的变化。

framework 收到 `UNSOL_RESPONSE_RADIO_STATE_CHANGED` 后触发 Phone 重初始化
（`SST pollState: modemTriggered=true`、`PstnIncomingCallNotifier: Registering`），
其中包含 `enableModem(false)`。该命令到达 mc 后走
`Provider.setRadioPower(RadioPowerOff)`，而该分支原先执行 `slot.Calls = nil`，
于是**刚注入的来电被立即清空**，framework 随后 `GET_CURRENT_CALLS` 拿到空列表，
`mCallState` 保持 0。

关键点：在 `radioStateChanged` 去重之后，framework 侧的重初始化路径**依然存在**
（`enableModem(false)` 由 framework 自身状态机发起，不完全是 HAL 上报驱动的次生结果），
因此单靠 HAL 去重不足以保住通话。

### 2.2 mc 退出后不恢复（P0）

`daemon` 只负责启动 mc，没有任何退出监督；而 radio 桥 `CleanGuestSocketpairGated`
在 backend 端 EOF 时会 `CloseWrite` QEMU 侧，导致 `hvc4` 也断开，即使重启 mc 也无法接回。

## 3. 证据

- 失败现场：同目录 [log-fail.txt](log-fail.txt)
  - 注入后 `status.calls` 为空；`mCallState=0`
  - mc 侧 `seq=8`（138 字节，calls）之后紧跟 `seq=9~12`（330/361 字节，power）覆盖
  - framework `GET_CURRENT_CALLS {}`、`RadioState 0→1` 在注入后 0.3 秒内完成
- 通过现场：同目录 [log-pass.txt](log-pass.txt)
  - `status.calls` 保留 `incoming`；`mCallState=1`
  - kill mc → `modem-controller 已重启：pid=57312` → 重新注入仍 `mCallState=1`
  - guest 与构建产物 `android.hardware.radio-service` md5 一致（`37422b88…`）

## 4. 改动

1. `devices/hardware/android.hardware.radio/src/radio_modem.cpp`
   - `RadioModem` 新增 `std::int32_t last_power_ = -1;`
   - observer 仅在 `snapshot->modem.power` 变化时才发 `radioStateChanged`
   - `setResponseFunctions` 上报初始状态后同步 `last_power_`，避免首次重复上报
2. `qemu/backend/modem-host-controller/simulated/provider.go`
   - `setRadioPower(RadioPowerOff)` 只清 `Network` / `DataCalls`，**不再清 `slot.Calls`**
     （云机语义：射频开关不影响控制面注入的模拟通话）
3. `qemu/backend/modem-host-controller/component/session.go`
   - `handleEvent` 对“序号跳变 / provider 换代缺基线 / 单事件编码失败”改为
     跳过并推进序号，不再终止整个 session（由 HAL 通过 generation/sequence 缺口请求快照恢复）
4. `agent/modules/daemon/backend/ansi_bridge.go`
   - 新增 `ModemGuestBridge`：QEMU 侧 fd 固定、backend 端可替换，
     backend EOF 时**不关闭** QEMU 侧连接；保留原 UEFI 闸门与前导 ANSI CSI 剥离
5. `agent/modules/daemon/backend/modem.go`
   - 抽出 `launchModemController`，首次启动与 `Relaunch` 共用同一座桥
   - 新增 `ModemProcess.Relaunch()` / `Exited()`
6. `agent/modules/daemon/run/qemu.go`
   - 新增 `superviseModemController`：监听 mc 退出，退避 500ms 后原地重启并刷新 `backend-pids`
7. `qemu/backend/modem-host-controller/go.mod`
   - `go 1.26` → `go 1.23`，与 `agent/modules/daemon` 对齐（否则 daemon 侧
     `go build` 报 `updates to go.mod needed`）

## 5. 验证

- `pipeline device build aito --manifest 16-W1UCS36H.96-35-8-9-20260801 --from 08_build_hardware`
  6 阶段全部通过；`dist/patch.img` 重新发布（384.0 MiB，sha256 `e92b6e02b457`）
- guest 内 `android.hardware.radio-service` md5 与 `out/devices/vendor/android14/mtk/bin/hw/` 一致
- 注入 `+8613900444555` → `status.calls` 保留 `incoming`，`mCallState=1`
- kill mc（57213）→ 6 秒后自动重启（57312），daemon 打印重启日志，
  HAL 重新握手，再次注入 `+8613900555666` 仍 `mCallState=1`
- 诊断日志清理并重编 mc 后，再 kill（57312）→ 重启为 57720，`controller.log` 无新增
  `[dbg]/[evt]/[reset]/[guest]/[ctl]` 行；两次 SIM 均 `IN_SERVICE`（LTE），
  再注入 `+8613900777666` 后 `GET_CURRENT_CALLS` 返回 `INCOMING`、`mCallState=1`
  （见 `log-pass.txt` 第 7 节）
- `go build ./...`：`qemu/backend/modem-host-controller` 与 `agent/modules/daemon` 均通过

## 6. 遗留

- framework 侧在“来电建立”时会做一次 Phone 重初始化（`PstnIncomingCallNotifier: Registering`），
  属 AOSP 电话栈在无真实运营商网络下的行为，本轮只在 provider 侧做了通话保护，
  未定位到 `enableModem(false)` 的确切上游触发点；如需彻底消除该抖动，
  需要在 HAL 侧对 `callStateChanged` 之外的 indication 也做变化检测并逐一排查。
- `radio_voice.cpp` 的 observer 仍在每次 Notify 时无条件发 `callStateChanged`
  与 `PushEmergencyNumberList`；当前不影响通话保持，但同样存在无谓上报，
  后续可按 `radio_modem.cpp` 的方式做变化检测。
- daemon 侧监督只处理“mc 进程退出”；若 QEMU 本身退出，仍需整实例重启
  （桥的 QEMU 端随 qemu 进程结束，无法重连）。
- `agent/modules/daemon/run/modem_console_test.go:90` 引用未定义的
  `consoleAuthFileName`，`go vet` 会失败（既存问题，与本次改动无关）。
