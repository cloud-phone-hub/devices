# Motorola Razr 2024（`motorola/aito`）SIM2 配置 eSIM：CDRM v2 双槽 + eUICC ATR/EID 打通

- **设备/机型**：Motorola Razr 2024（`motorola/aito`，MediaTek `mt6878`，GRF `vendor=14` + `system=16`，`16-W1UCS36H.96-35-8-9-20260801`，`lineage-21.0` + `kernel 6.1`）
- **编号**：`#383`
- **验证实例**：`aito_16-W1UCS36H.96-35-8-9-20260801` / index `1`（adb `127.0.0.1:5911`）

## 一、问题

云机默认 `sim-config` 为 `cn-dsds-esim`（slot0 pSIM 中国联通 46001，slot1 eSIM 中国移动
46000，EID `89049032005008882600012345675910`），但实例起来后：

- `getprop gsm.sim.state` = `LOADED,ABSENT`，第二张卡（SIM2/eSIM）完全没起来；
- `dumpsys isub` 只有 1 条订阅（`Logical SIM slot 1: subId=-1`）；
- `pm list features` 无 `android.hardware.telephony.euicc`。

目标是：把 SIM2 按 eSIM 配置打通——第二张卡出现订阅、注册上网，且框架能把该槽识别为
内嵌 eUICC（ATR/EID 上报）。

## 二、根因

1. **Guest Radio HAL 只会 v1 单卡**：`devices/hardware/android.hardware.radio/src/channel.cpp`
   `kVersion = 1` 拒收 v2 帧头；`state.h` 的 `Snapshot` 只有单卡字段；
   `radio_service.h` 对 `slot != 0` 硬编码清空为 ABSENT；`radio_sim.cpp` 的
   `ToCardStatus()` `eid` 恒空、ATR 固定 pSIM 串。
2. **宿主与 agent 缺 eSIM 字段**：`modem-host-controller` 的 v2 快照虽已按 slot 组织，
   但 `model.SIM` / `telephony.SimulatedSIM` 没有「是否内嵌 eUICC + EID」；agent 的
   `simulatedSIM`（gob）同样没有，且实例 `sim-config` 未落盘、默认 `protocolVersion=1`，
   `buildSimulatedTelephony` 的 DSDS 门闸不成立，只下发单卡。
3. **框架判 eUICC 只看 ATR**：`UiccSlot.parseAtr()` → `AnswerToReset.isEuiccSupported()`，
   要求存在 TD 低半字节 `0x0F` 的接口字节、且其后一组 TB 同时置 `0x80|0x02`；
   EID 非空才会建 `EuiccCard`。原 pSIM ATR 解析后 TB=`0x80`，不满足。
4. **ROM 侧 AOSP eSIM 管理被关**（非本次代码问题，见「遗留」）：`EuiccManager.isEnabled()`
   为 false，`SMSVC: updateEmbeddedSubscriptions: eUICC not enabled`，且 ROM 未预置
   `android.service.euicc.EuiccService`（LPA）。

## 三、证据

- 改前/改后完整命令输出：同目录 [log-fail.txt](log-fail.txt) / [log-pass.txt](log-pass.txt)。
- 关键改后结果：
  - `gsm.sim.state` = `LOADED,LOADED`，`gsm.operator.alpha` = `中国联通,中国移动`，
    `gsm.network.type` = `LTE,LTE`；
  - `dumpsys isub` 两条订阅：`slot 0: subId=1`（联通）、`slot 1: subId=2`（移动，
    iccId `898600000…`，`cardId=1`、`cardString=890490320…`＝EID）；
  - `dumpsys telephony.registry`：Phone 0/1 均 `IN_SERVICE`、LTE、`rRplmn=46001/46000`；
    `ip addr` 有 `ccmni1`（默认数据卡已建 PDN）。
- `cardId=1`/`cardString=EID` 来自 `EuiccCard.getCardId()`（`SubscriptionManagerService`
  插入订阅时取 `getUiccCardForPhone(i).getCardId()`），证明框架已把槽 1 判为 eUICC
  并建立了 `EuiccCard`。

## 四、改动

### Guest Radio HAL（`devices/hardware/android.hardware.radio/src`）

- `state.h` / `state.cpp`：`Sim` 增加 `embedded`、`eid`；新增 `SlotSnapshot`、
  `SimTopology`、`SubDefaults`；`Snapshot` 增加 `slots` 与「单槽视图」字段；
  `DecodeSnapshot/DecodeDeltaEvent/DecodeIncomingSmsEvent` 增加 `version` 参数，
  实现 v2 解码（tag 11 拓扑、12 defaults、13 maxData、14 slot；slot 子 tag
  1/2 槽号、3 modem、4 sim、5 sub、6 network、7 dataCall、8 call；SIM 子 tag
  4 embedded、5 EID）；`StateStore::CurrentSlot(logical)` 按槽重建视图，单槽 provider
  的其余逻辑槽仍按「无卡、modem 在线」合成；`ApplyDelta` 支持 v2 按 slot 落 delta。
- `channel.h/.cpp`：帧头同时接受 v1/v2，Hello 版本决定会话版本；响应帧沿用会话版本；
  v2 命令带 `slot`（tag 8）；v2 入站短信按 slot 过滤（tag 3）。
- `radio_service.h`：`SnapshotState()` 改为 `CurrentSlot(slot_)`；新增 eUICC ATR 常量
  `kEmbeddedSimAtr = 3B802F8216`（TD=`0x2F`、随组 TB=`0x82`，TCK=`0x16`，
  满足 `AnswerToReset` 判定）；`Execute()` 自动带 `slot_id`。
- `radio_sim.cpp`：`ToCardStatus()` 按 `sim.embedded` 选 ATR、上报 `eid`，槽号用
  `snapshot.physical_slot_id`；观察者改用 `SnapshotState()`。
- `radio_config.cpp`：`getSimSlotsStatus` 按 v2 `slots` 逐槽上报
  `cardState/atr/eid/portInfo{iccId,logicalSlotId,portActive}`。
- `radio_modem/network/data/messaging.cpp`：观察者改为读本槽视图；短信按槽过滤。
- 新增 `vendor/etc/permissions/android.hardware.telephony.euicc.xml`（声明 euicc 特性）。

### 宿主（Go）

- `qemu/backend/modem-host-controller/model/types.go`：`SIM` 增加 `Embedded`、`EID`；
  `model/validate.go` 校验 eSIM 必须有 32 位数字 EID、pSIM 不得带 EID。
- `qemu/backend/modem-host-controller/protocol/tlv.go`：SIM 新增 tag 4（embedded bool）、
  tag 5（EID string，仅 embedded 时编码），解码按可选项兼容 v1；`tlv_test.go` 增 v2 往返用例。
- `qemu/backend/modem-host-controller/telephony/telephony.go`：`SimulatedSIM` 增加
  `FormFactor`（psim/esim）、`EID`，并按值校验。
- `qemu/backend/modem-host-controller/simulated/provider.go`：`initialSnapshot` 把
  `FormFactor=="esim"` 映射为 `Embedded=true` 并透传 EID。
- `agent/modules/daemon/backend/modem.go`：gob `simulatedSIM` 增加同名字段并映射。

### 运行配置

- 实例 `out/core/daemon/runtime/aito_16-W1UCS36H.96-35-8-9-20260801/1/sim-config.json`
  落盘 `protocolVersion=2`（其余为默认 `cn-dsds-esim`）。
- 重编 HAL（`hal build android.hardware.radio --android 14 --variant mtk`），
  跑 `pipeline device build aito --from build_vendor --skip pack_super --skip pack_vda`
  生成新 `patch.img`，复制到 `out/devices/dist/.../patch.img`；重编
  `vhost-modem-controller`、`agent/core`（`cdha`），重启实例。

## 五、验证

见 [log-pass.txt](log-pass.txt)：`LOADED,LOADED`、两槽 LTE `IN_SERVICE`、两条订阅
（联通/移动）、槽 1 `cardId=1`+`cardString=EID`、数据卡 `ccmni1` 在线；新 HAL 二进制
字符串校验通过（`eUICC SIM is missing its EID` 命中 1 次）。

结论：**SIM2 作为 eSIM 的「卡 + 订阅 + 注册」链路已打通，框架已把该槽识别为内嵌 eUICC
（ATR/EID 生效）**。

## 六、遗留

1. **AOSP eSIM 管理（EuiccManager / 设置里的 eSIM / profile 下载）仍不可用**，属 ROM
   侧限制，不是本次 HAL 的问题：
   - `EuiccManager.isEnabled()` 为 false（`dumpsys isub` 末尾），`SMSVC` 打印
     `updateEmbeddedSubscriptions: eUICC not enabled`，因此 `isEmbedded=0`、
     `Embedded subscriptions: []`；
   - 本 ROM 未预置 `android.service.euicc.EuiccService`（`pm query-services` 为空），
     `com.oem.euiccpartnerapp` 只是运营商定制/overlay，不是 LPA；
   - `/product/etc/permissions/android.hardware.telephony.euicc.xml` 虽声明了特性，但
     `pm has-feature` 仍为 false（ROM 过滤）；patch 里补的 `/vendor/etc/permissions`
     同名声明同样被过滤。
   若要真跑 profile 下载，需要额外提供 LPA（EuiccService）并解除 Moto vendor 侧的
   eSIM 门控，属于独立课题。
2. 未做实网 eSIM profile 下载/切换（无真实 SM-DP+，配置里是 example 域）。
3. 其它机型仍走 v1 单卡路径（本次改动保持兼容，未逐台复测）；如需双卡，需在各自
   `sim-config` 置 `protocolVersion=2` 并确认槽位前缀不重复。
