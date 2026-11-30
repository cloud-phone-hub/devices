# issue-aito-cli-incoming-call-npe：来电崩溃 + daemon 跨实例电话/短信中继

- 设备/机型：Motorola Razr 2024（`motorola/aito`，Android 16 / system=16，mode `aito_16-W1UCS36H.96-35-8-9-20260801`）
- 复现实例：实例 1（aito）；中继对端 XPLORE_X1 实例 2
- 日期：2026-12-01

## 问题

1. 任意来电（含控制台手工注入）都会让 `com.android.phone` 崩溃，被叫无法振铃/接听，只能靠人工「呼叫中心」一个个注入，端到端延迟 >30s。
2. 即使能振铃，也没有「两台云机直接互拨/互发短信」的通路：Guest 侧外呼 `DIAL` 直接返回 `NETWORK_REJECT`，短信无上行事件。

## 根因

多层叠加，逐条用字节码/运行态证实：

- **来电崩溃根因**：`android.os.Build.IS_CLI_SUPPORTED = (SystemProperties.getInt("ro.vendor.mot.hw.lid",0)==1)`（`fw/c3.txt` Build `<clinit>`）。该属性在 `plat_property_contexts` 里落到 `ro.vendor.` → `vendor_default_prop`，`system_server` 无读权限（logcat 实测 `Access denied finding property "ro.vendor.mot.hw.lid"`，读到空串）。
  → `IS_CLI_SUPPORTED=false` → `SystemServer` 不启动 `CliManagerService` → 系统服务 `climanager` 缺失（`service check climanager` = not found）。
  → 来电时 `CallsManager.processIncomingCallIntent` → `CommonUtils.getDeviceCLIState`（`tc/c1.txt:1161`，门是 `FeatureControl.isDeviceStateChangeEnabled`→`CLIManager.isCLIStatesEnabled`，读 `android:string/config_display_features`，非空即真）→ `CLIManager.getDeviceState()` 里 `Objects.requireNonNull(mService,"Device does not support CLI")`（`mService=context.getSystemService("climanager")` 为 null）抛 NPE。
- **为体验证**：用 `cmd overlay fabricate` 把 `config_display_features` 覆盖为空**无效**——该值来自 Moto 设备配置 overlay 的配置限定变体，运行时仍取到 `fold-[0,1320,1080,1320]`；`cmd overlay lookup` 显示空只是默认 config 的解析结果，故放弃 overlay 路线。
- **外呼 NETWORK_REJECT 根因**：`simulated/voice.go executeVoice` 的 `CommandDial` 要求 `command.Call.ID>0`，但 RIL `DIAL` 规范里主叫不带 call id（由网络分配），于是命中 `ID<=0` 分支被拒，且即便不拒，上行 `GuestEventDial` 的 `CallID` 也会是 0，中继无法配对。
- **短信不上报根因**：`DecodeSubmitText` 只按「带 SMSC 长度前缀」解析真实 RIL SUBMIT PDU，封装不含/形态不同时解析失败 → `emitGuestEvent` 直接 return，短信事件丢失；另外中继 `canonicalNumber` 只做去符号，App 常以本地 11 位拨号/发信，与注册的 `+86` E164 失配。

## 证据

- `log-fail.txt`：来电 NPE 栈 + `Access denied finding property` + `RILJ DIAL error NETWORK_REJECT`。
- `log-pass.txt`：改后 `service check climanager` = found；中继端点注册、`dial/answer/hangup/sms` 轨迹；对端 `state=RINGING→ACTIVE`、短信落对端 `content://sms/inbox`。
- 属性上下文：改前 `getprop -Z ro.vendor.mot.hw.lid`=`vendor_default_prop`，改后=`exported_config_prop`。

## 改动

1. `devices/manifest/configs/motorola/aito/aito-android14/vendor/sepolicy/vendor_property_contexts`
   新增 `ro.vendor.mot.hw.  u:object_r:exported_config_prop:s0`（沿用 #350 的 `ro.vendor.hw.`→`exported_config_prop` 手法，让 `system_server` 能读到真实值）。重建 `vendor.img`→`patch.img` 并发布到 `out/devices/dist/.../patch.img`（super 为官方原样复制，vendor 改动走 patch）。
2. `qemu/backend/modem-host-controller/simulated/voice.go`：`CommandDial` 允许 `Call.ID==0`，按 `nextCallID` 补 id 建 Outgoing/Dialing。
3. `qemu/backend/modem-host-controller/component/session.go`：`emitGuestEvent(config, command, result)`，DIAL 事件从 `result.Calls` 回填本次外呼 ID；SMS 解码失败时打印诊断。
4. `qemu/backend/modem-host-controller/simulated/pdu.go`：`DecodeSubmitText` 双形态解析（带 SMSC 前缀 / 裸 TPDU），失败回退。
5. `agent/modules/daemon/run/relay.go`：新增 `numberKeys`（完整号码 + 中国 11 位尾号）用于 `register`/`lookup`，本地号与 `+86` E164 等价路由。
6. `agent/core/...`：新增 `GET /api/daemon/relay/status` 透传到 daemon `GET /api/relay/status`，便于观测中继。
7. 测试：新增 `TestEmitGuestEventDialAssignsID`、`TestRelayLocalNumberMatchesE164`；`TestDialFlow` 保留。

## 验证（实例 1↔实例 2）

- `service check climanager` → `found`；注入来电 `+8613900222333` 不再崩溃，`com.android.phone` 存活，`dumpsys telecom` 有 `state=RINGING`。
- 实例 1 拨实例 2 号码 `+8613215555918`：中继轨迹 `dial ... caller=1 callee=1`，实例 2 `state=RINGING`；实例 2 接听后实例 1/2 均 `state=ACTIVE`（`answer` 联动）；实例 2 挂断后实例 1 同步结束、中继 `calls` 清空。
- 实例 1 发短信（本地 `13215555918` 与 E164 `+8613215555918` 均测）：中继 `sms` 事件，实例 2 `content://sms/inbox` 收到正文，`address=+8613215565910`。
- 全链路毫秒级（中继轨迹时间戳间隔 <1s），无需任何人工注入。

## 遗留

- **语音音频未桥接**：当前 Guest 音频走 HAL 内 `VirtualDac`（输出写入、输入回声读取），无宿主 PCM 通路。跨实例语音需在 HAL 针对 `VOICE_COMMUNICATION` 流新增宿主 unix-socket PCM 通道，并由 daemon 在通话建立后交叉对拉（含抖动缓冲），本轮未实现。
- `DecodeSubmitText` 的扫描/README 编号：本节编号 #389。短信偶见同一正文落两行（App/`SMSDispatcher` 重发或中继重复），待观测确认是否需按 `messageRef` 去重。
- 未提交 commit（等确认）。
