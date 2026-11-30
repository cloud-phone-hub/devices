# aito：实现 eUICC APDU（ES10 仿真），打通 LPA 的 profile 列表 / 启用 / 停用 / 删除

机型：Motorola Razr 2024（`aito`，`16-W1UCS36H.96-35-8-9-20260801`），实例 1（DSDS：
slot0 pSIM 中国联通 / slot1 eSIM 中国移动）。
前置：[#383](../issue-aito-sim2-esim-cdrm-v2/solution.md)（SIM2 作为 eSIM 起订阅 + LTE 注册）、
[#384](../issue-aito-hw-esim-lpa/solution.md)（`ro.vendor.hw.esim=true`，Google LPA 安装并接管）。
方案文档：`.trae/documents/eSIM-APDU-ES10仿真方案.md`。

## 一、问题

#384 之后 eSIM 管理入口已就绪，但 LPA 读不到卡内容：
`EuiccOtaException: Error reading Euicc version number`，`GetEuiccProfileInfoList` 为空，
设置里没有「已下载的 SIM」。根因是 Guest Radio HAL 的 `iccOpenLogicalChannel` /
`iccTransmitApduLogicalChannel` 未实现，逻辑通道打不开、APDU 无处可走。

## 二、根因

链路是 LPA → `EuiccService` → `EuiccPort`/`EuiccCard` → RIL
`iccOpenLogicalChannel`/`iccTransmitApduLogicalChannel` → Guest Radio HAL → CDRM v2 控制通道 →
宿主 `vhost-modem-controller`。缺的是最后一段：宿主没有任何 APDU 命令/结果类型，HAL 也没有
逻辑通道与 APDU 摆渡，因此框架只能在 `iccOpenLogicalChannel` 处拿到 unsupported。

顺带排掉的一批实现级坑（均在本条目内修正）：

1. **wire tag 撞车**：guest 最初用 tag 10 承载 APDU，而宿主 tag 10 是 `SIMNum`，宿主解码失败后
   HAL 回 `REQUEST_NOT_SUPPORTED`，设备侧表现为 `ApduException: apduStatus=6f00`。
2. **HAL AIDL 数据格式**：`SimApdu.data` 在 AIDL v2 里是**十六进制字符串**（`isEs10=true` 时
   `P3`=字节数=字符串长度/2），响应 `IccIoResult.simResponse` 也必须是**大写十六进制字符串**。
   当成原始字节收发时，宿主收到的是 ASCII `"BF2D…"`，ES10 解析失败 → `apduStatus=6a80`。
3. **ICCID 的 BCD 半字节顺序**：`5A`（ICCID/EID）是**低半字节优先**（框架
   `IccUtils.bchToString`），写反后设备显示 `986800000…` 而非 `898600000…`，并在订阅库里
   留下一条 stale `iccId=986800…` 记录。
4. **简单结果编码**：ES10 `simpleResult` 必须只有子 tag `0x80`（INTEGER）；用 `0x81` 时框架
   `parseSimpleResult` 只读 tag 128 → `TagNotFoundException: tag=128`。错误码 1=ICCID/AID 不存在、
   2=状态不符（删除启用中 profile 返回 2，符合 SGP.22「先停用再删」）。
5. **无启用 profile 时不能把卡拔掉**：最初把「没有 enabled profile」实现成
   `Present=false`，eSIM 槽整体消失、LPA 再也激活不了端口；正确模型是
   `Present=true + State=Unknown + 无身份/无活动订阅`（卡在位，只读 ISD-R 仍可访问）。
6. **启用 profile 后的宿主状态提交**：停用会把该逻辑槽的 modem 关电，再次启用时
   `applyEnabledProfile` 重建了「已注册网络」但 modem 仍是关的，`Snapshot.Validate` 报
   `已注册网络与radio或provider能力不一致`，`commitDelta` 失败；失败结果又带着成功的 APDU
   载荷，`EncodeResult` 再报 `失败result不能携带APDU结果`，设备侧收不到响应。

## 三、证据

- 改前/中间态：[log-fail.txt](log-fail.txt)：`6f00`（tag 错位）、`6a80`（数据当原始字节）、
  `986800…`（BCD 顺序）、`TagNotFoundException: tag=128`（简单结果）、
  `delta校验失败：logical slot 1状态无效：注册运营商字段不完整 / 已注册网络与radio或provider
  能力不一致` + `编码Radio result失败：失败result不能携带APDU结果`。
- 改后：[log-pass.txt](log-pass.txt)：HostAPDU 控制日志中 `BF 2D`（GetProfiles）、`BF 31`
  （EnableProfile）、`BF 32`（DisableProfile）、`BF 28`（ListNotifications）、`BF 22`、
  `BF 33`（DeleteProfile，Motorola 自带测试 ICCID 按错误码 1 正确拒绝）全部 `9000`；
  `dumpsys isub` 两条 active 订阅（eSIM `slot=1`、pSIM `slot=0`）、`Embedded subscriptions: [1]`；
  `gsm.sim.state` 从 `LOADED,NOT_READY`（未启用 profile）→ `READY,READY`；
  设置界面「已下载的 SIM」出现「中国移动 eSIM +86 132 1556 5910」且开关为开
  （[settings-esim-enabled.png](settings-esim-enabled.png)）。

## 四、改动

宿主（`qemu/backend/modem-host-controller`）：
- `model/types.go`：`SIM.Profiles`、`SIMProfile`、`CmdTransmitApdu=17`、
  `APDURequest{Channel,CLA,INS,P1,P2,P3,Data}`、`APDUResult{SW1,SW2,Data}`，`cloneSlot` 深拷贝。
- `model/validate.go`：允许 `Present=true + State=Unknown`；profile 仅 eSIM 可带、状态只允许
  `enabled/disabled`。
- `protocol/messages.go`：command tag 11 / result tag 6 与 APDU 子标签（请求 1..7、响应 1..3）、
  编解码与校验（channel 0..19、头字段 0..255、Data≤261；失败 result 不得带 APDU）。
- `simulated/esim.go`（新增）：BER-TLV 编解码、STORE DATA 分块会话（P1=0x11 中间块 / 0x91 末块，
  P2 必须等于已收块数否则 `6985`）、ES10 派发（`BF2D/31/32/33/34/29/3E/20/22/3C/28`，其余 `6D00`）、
  低半字节优先 BCD、`simpleResult`、`esim-state.json` 持久化。
- `simulated/provider.go`：`CmdTransmitApdu` 分支；profile 变更后重建槽身份并提交 delta、
  写 `esim-state.json`；无 enabled profile 时 `Present=true + Unknown`；
  `applyEnabledProfile` 在启用后把逻辑 modem 置 `PowerOn/GSM`；`setRadioPower` 只在
  `SIMReady` 时登记网络；delta 提交失败按卡片错误码 `6F00` 返回，避免失败结果携带 APDU。

Guest HAL（`devices/hardware/android.hardware.radio`）：
- `src/channel.h` / `src/channel.cpp`：`kTransmitApdu=17`、`ApduRequest/ApduResult`、
  command tag 11 / result tag 6 的编解码（`#ifdef CDH_RADIO_CHANNEL_HOST_TEST` 导出测试包装）。
- `src/radio_sim.cpp`：`iccOpenLogicalChannel` 返回 channel 1 + select 响应
  `E0 05 82 03 02 02 00`；`DecodeApduData`（`isEs10` → hex 解码）与 `EncodeHex`
  （响应大写 hex）；`iccTransmitApduBasicChannel/LogicalChannel` 走
  `TransmitApdu(serial, channel, apdu, method)`；`iccCloseLogicalChannel` 本地成功。

agent：
- `modules/daemon/backend/modem.go`：`simulatedSIM.Profiles`、`profilesForSlot`、`toSimulatedProfile`。
- `modules/daemon/config/sim.go`：`ReadSIMConfig` 在 `esim-state.json` 更新时合并运行态
  （`applyESIMRuntimeState`，含 `BindProfileToSlot` 导出）；`ClearESIMRuntimeState`。
- `modules/daemon/run/sim_config.go`：`applyProfileToSlot` 复用 `config.BindProfileToSlot`；
  写 sim-config 后清运行态文件。

构建/部署：`out/agent/bin/pipeline device build aito --from build_hardware --skip pack_super
--skip pack_vda`，`img/patch.img` 覆盖到 `out/devices/dist/motorola/aito/<build-id>/patch.img`；
宿主 `out/qemu/dist/darwin/libexec/vhost-modem-controller` 重新 `go build ./component`。
未改官方 `/system`、`/product`、`super.img`。

## 五、验证

见 [log-pass.txt](log-pass.txt)：

1. ES10 全通：`BF 2D`→`9000`（GetProfiles 返回 `BF2D{A0{E3{5A,9F70,90,91,92,95}}}`）、
   `BF 31`→`9000`（启用 89860000000000159104）、`BF 32`→`9000`（停用）、
   `BF 28`/`BF 22`→`9000`、`BF 33` 删除未启用 profile 成功、删除启用中/Motorola 测试 ICCID
   按 SGP.22 错误码拒绝。
2. 框架侧：`dumpsys isub` 中 eSIM 订阅 `isEmbedded=1 simSlotIndex=1 cardString=<EID>`，
   `Embedded subscriptions: [1]`，`updateEmbeddedSubscriptions` 返回 profile 列表
   （中国移动 `state=1`、控制台新加的中国电信 `state=0`）。
3. 启停闭环：设置里打开「中国移动 eSIM」→ `BF 31` 成功、`gsm.sim.state` → `READY,READY`、
   两槽均 LTE `IN_SERVICE`（联通 46001 / 移动 46000，语音+数据 HOME）、
   订阅恢复 active（[settings-esim-enabled.png](settings-esim-enabled.png)）。
4. 控制面加卡：`POST /api/daemon/sim/config` `{"action":"esim_add","operatorNumeric":"46011",
   "profileName":"中国电信 eSIM","slotId":1,"activate":false}` → 新 profile
   `esim-1796029576942`（ICCID 89861100000000359107，disabled），`esim-state.json` 被删除；
   重启实例后设置里出现第二行「中国电信 eSIM 未使用」，
   [settings-esim-two-profiles.png](settings-esim-two-profiles.png)。
5. 删除闭环：详情页「清除 eSIM 卡」→ `GetEuiccProfileInfoList` 只剩中国移动，
   `esim-state.json` 随之更新。
6. 单测：宿主 `go test ./...`（model/protocol/simulated/component/provider）全绿；
   agent `go test ./...` 全绿；HAL 宿主 `channel_test` 通过、交叉编译通过。

## 六、遗留

1. **MEP / RadioConfig slot mapping 未支持**：`sim-config` 声明 `mepSupported/MEP_B`，HAL 上报
   `supportedMepMode=NONE`。Settings 的「开关」在部分路径走
   `EuiccManager.switchToSubscription`（`onSwitchToSubscriptionWithPort` →
   `ensurePortIsEuiccAndActive`），因 `slotCheckResult=false` 报
   `EMBEDDED_SUBSCRIPTION_ERROR`（`117440512`），并会把 pSIM 的「允许使用此 SIM 卡」置 0
   （需在 UI 里重新打开）。本轮把 MEP 保持 `NONE`，单卡内的 enable/disable/delete 均已打通；
   switch 语义留待 RadioConfig/MEP 专项。
2. **profile 下载（SM-DP+）不做**：方案范围是「管理 + 模拟下载」，下载类 ES10 命令（`BF2E`
   等）按规范回 `6D00`，配置里的 `smdpAddress` 是 `example.com` 占位。
3. **陈旧订阅**：BCD 顺序修正前写入的 `id=3 iccId=986800…` 仍留在订阅库（`simSlotIndex=-1`），
   不影响功能；确认无用后可在重建实例时清掉。
4. **证据日志中的 APDU 打印已移除**：定位期间的 `cdh-modem-controller:eSIM APDU …` stderr
   诊断行在验证完成后删除，避免每帧刷屏；后续排查可用 `log-pass.txt` 的格式临时打开。
