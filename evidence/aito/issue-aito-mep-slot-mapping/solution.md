# aito：修复设置里切换 eSIM 失败的 MEP/RadioConfig slot mapping 与 delta 编码

机型：Motorola Razr 2024（`aito`，`16-W1UCS36H.96-35-8-9-20260801`），实例 1（DSDS：
slot0 pSIM 中国联通 / slot1 eSIM 中国移动）。
前置：[#385](../issue-aito-es10-apdu/solution.md)（宿主 ES10 仿真 + Guest HAL APDU 摆渡，
`BF2D/BF31/BF32` 全 `9000`）。

## 一、问题

#385 之后设置里能看到并启停 profile，但走 `EuiccManager.switchToSubscription(subId, portIndex)`
（Google LPA 的 `onSwitchToSubscriptionWithPort`）切换 eSIM 开关时：

- 失败：`EuiccController: onSwitchComplete: result=-1` / `result=117440512`
  （`EMBEDDED_SUBSCRIPTION_OPERATION_CODE=7`），设置弹「无法切换 SIM 卡 / 出了点问题」；
- 连累 pSIM：`dumpsys isub` 里 id=2（中国联通）`areUiccApplicationsEnabled=0`，
  「允许使用此 SIM 卡」被关掉，需在 UI 重新打开；
- 停用 profile 后宿主 `vhost-modem-controller` 进程直接退出，之后所有 APDU 回 `6F00`。

## 二、根因

三个独立缺陷叠加，前两个直接造成上面的症状：

1. **宿主 delta 编码与槽模型不一致（致命）**
   eUICC 停用当前 profile 后槽位是「在位 + 状态未知」（`Present=true` / `State=Unknown`，
   #385 确立的模型）。`model.Snapshot.Validate`（`model/validate.go`）已放行该组合，
   但 wire 层 `protocol.validateDelta`（`protocol/messages.go`）仍按旧规则
   `Present && (Absent || Unknown) -> invalid`。停用 profile 的 delta 编码失败 →
   `component/session.go` 返回「编码provider事件失败：delta SIM状态无效」→ 宿主会话终止、
   进程退出 → Guest 通道断开 → 后续 `getProfile/switchToProfile` 全部 `6F00` →
   LPA 回 `-1`/错误码 7，并触发 `RESOLVE_DEACTIVATE_SIM` 路径去关 pSIM 的 UICC 应用。

2. **Guest HAL `setSimSlotsMapping` 是空实现且校验写反**
   `radio_config.cpp` 只接受 `physicalSlotId==0 && portId==0`，而本机物理槽是
   0（pSIM）/1（eSIM），框架真实映射形如 `[{0,0},{1,0}]`，每次都被判 `INVALID_ARGUMENTS`；
   即便通过也只回 `NONE`，既不落地、也不下发宿主、也不补发 `simSlotsStatusChanged`。
   框架/LPA 的端口激活检查（`ensurePortIsEuiccAndActive` 的 `portIsActive`）因此拿不到
   一致映射。

3. **Guest 侧快照校验同样拒绝 `Present+Unknown`**
   `state.cpp` 的 `ValidateSnapshot` 与宿主旧 delta 规则同源（`Present && Unknown -> invalid`），
   宿主放行的 delta 到 Guest 会被 `ApplyDelta` 判 `kInvalid`，槽位视图与框架分叉。

另外，启用 profile 时 `applyEnabledProfile` 会改写 modem 电源（必须 `PowerOn`），但
`executeAPDU` 提交的 delta 没带 `Modem`，Guest 侧合成的快照会出现「已注册网络 + radio 关闭」
的隐式不一致。

## 三、证据

- 改前：[log-fail.txt](log-fail.txt)：`onSwitchComplete: result=117440512`、
  `OPERATION_CODE=7`、pSIM `areUiccApplicationsEnabled=0`；controller.log 末行
  `编码provider事件失败：delta SIM状态无效` 后 `Guest Radio通道已断开`，宿主进程消失，
  后续 `ApduException: apduStatus=6f00`、`onSwitchComplete: result=-1`。
- 改后：[log-pass.txt](log-pass.txt)：关 → 开各一轮均 `onSwitchComplete: result=0`；
  `ensurePortIsEuiccAndActive: ... portIsActive=true`；
  `UNSOL_SIM_SLOT_STATUS_CHANGED` 两条 `logicalSlotIndex=0/1, portActive=true`；
  最终 `Logical SIM slot 0: subId=2` / `slot 1: subId=1`、两个订阅
  `areUiccApplicationsEnabled=1`、宿主进程存活、`esim-state.json` 回写 `enabled`。
- 截图：[settings-esim-disabled.png](settings-esim-disabled.png)（eSIM 关、pSIM 开、4G 数据在线）、
  [settings-esim-enabled.png](settings-esim-enabled.png)（eSIM 开、pSIM 开、无错误弹窗）。

## 四、改动

宿主（`qemu/backend/modem-host-controller`）：
- `protocol/messages.go` `validateDelta`：SIM 校验改为与 `model.Snapshot.Validate` 同口径，
  只拒绝 `Present && Absent` 与 `!Present && 非 Absent/Unknown`，放行
  `Present + Unknown`（eUICC 在位但无启用 profile）。
- `simulated/provider.go` `executeAPDU`：delta 增加 `Modem`（`applyEnabledProfile` 可能把逻辑
  modem 置 `PowerOn`），避免 Guest 出现「已注册网络 + radio 关闭」。
- `protocol/messages_test.go`：新增 `TestDeltaPresentSIMWithoutProfile`。

Guest HAL（`devices/hardware/android.hardware.radio`）：
- `src/channel.h`：`CommandKind::kSetSimSlotMap = 15`（与宿主 `model.CmdSetSIMSlotMap` 对齐，
  1..17 中 15 号空位）、`Command::physical_slots`。
- `src/channel.cpp`：`EncodeCommand` 新增 `kSetSimSlotMap` 分支，把映射编进外层
  `cmdTagRadioCfg(9)` 的对象，子标签 `2`（`radioCfgTagSlot`）按「逻辑槽下标 → 物理卡位」
  依次两项，并校验恰好两项、取值 0/1、互异。
- `src/radio_config.cpp` `setSimSlotsMapping`：按真实拓扑校验（`physicalSlotId ∈ [0,2)`、
  `portId==0`、物理卡位互异、条目数与快照槽数一致）；与当前映射一致直接回 `NONE`，
  否则下发宿主 `kSetSimSlotMap` 并回传宿主状态。宿主提交快照后经 `StateObserver`
  触发 `simSlotsStatusChanged`。
- `src/state.cpp` `ValidateSnapshot`：与宿主同口径放行 `Present + Unknown`。
- `src/channel_test.cpp`：新增 `TestSlotMapWire`（外层 tag 9、子标签 2 依次 0/1、
  重复物理卡位被拒）。

## 五、验证

- 宿主：`cd qemu/backend/modem-host-controller && go test ./...` 全绿。
- Guest 通道/状态机：`c++ -std=c++20 -DCDH_RADIO_CHANNEL_HOST_TEST src/{channel.cpp,state.cpp,channel_test.cpp}`
  → `PASS: channel_test`。
- 设备（实例 1，重建 `patch.img` + 宿主二进制后重启）：
  设置「SIM 卡和移动网络 → 已下载的 SIM → 中国移动 eSIM」关、开各一轮，
  均 `onSwitchComplete: result=0`，无「无法切换 SIM 卡」弹窗；pSIM 开关保持开启、
  `areUiccApplicationsEnabled=1`，数据在线（界面显示 4G 与流量计数）；
  停用后 `UNSOL_SIM_SLOT_STATUS_CHANGED` 中槽 1 为「在位、无 iccid」而不是整槽消失，
  宿主进程全程存活、无 `6F00`。

## 六、遗留

- `gsm.sim.state` 在本实例稳态是 `LOADED,LOADED`（#385 记录过 `READY,READY`），
  但 `GET_SIM_STATUS` 两槽均为 `CARDSTATE_PRESENT + APPSTATE_READY`、订阅 active、
  数据在线；`LOADED` 是框架侧「记录已加载/待刷新」态，切 profile 时 `refresh=true`
  而 HAL 未发 `simRefresh` 指示，框架可能停在 LOADED。不影响启停与数据，后续可补
  `simRefresh` 指示让状态收口到 READY。
- 本机 slot 映射恒为 `[{0,0},{1,0}]`，框架在映射未变化时不会调用
  `setSimSlotsMapping`（实测只有 `GET_PHONE_CAPABILITY`/`SET_PREFERRED_DATA_MODEM`），
  因此 HAL 的宿主下发分支只在真正需要换槽（MEP/多端口）时才会走到；本次已用单测覆盖
  wire 编码，并在设备上确认 `portIsActive=true`、无 `INVALID_ARGUMENTS`。
- MEP 仍按既定决策上报 `SupportedMepMode=NONE`（`sim-config` 里虽声明
  `mepSupported=true`，宿主并不支持同一 eUICC 多端口并发启用）；若将来要开 MEP，
  需要宿主侧同时支持多端口 profile 与端口级映射。
- 下载类 ES10 命令仍按规范回 `6D00`；BCD 修正前留下的 stale `9868…` 订阅仍在
  `dumpsys isub` 中（`simSlotIndex=-1`，不影响切换）。
