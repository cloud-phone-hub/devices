# Issue: aito 关/开 pSIM 空操作（enableUiccApplications 无 indication）

- 设备: Motorola Razr 2024（`motorola/aito`），实例 1，spec `aito_16-W1UCS36H.96-35-8-9-20260801`
- 状态: **已闭环**（2026-11-30）

---

## 一、问题

用户在设置「SIM 卡和移动网络」里关闭 pSIM（中国联通）后：

- `dumpsys isub` 里 pSIM 订阅 `areUiccApplicationsEnabled` 已 1→0，但
  `gsm.sim.state` 的 slot0 仍是 `LOADED`、界面开关仍显示开、数据仍通；
- 反过来再打开 pSIM 同样无实际效果（#386 之后遗留的「关/开 pSIM 无效」）。

伴随现象：上次失败流程可能把 pSIM 的 DB 标志留成 0，重启后卡停在 `NOT_READY` 且无
`Logical SIM slot 0` 映射（见 [log-fail.txt](log-fail.txt)）。

## 二、根因

1. **HAL 不发 indication**：`RadioSim::enableUiccApplications` 只
   `applications_enabled_.store(enable)` 后回响应，不发任何 indication；
   `NotifyStateChange` 只在 `StateStore` 观察者触发时发
   `simStatusChanged / subscriptionStatusChanged / uiccApplicationsEnablementChanged`，
   与本次调用无关。
2. **框架只认响应**：`GsmCdmaPhone` 的 `Phone.mUiccApplicationsEnabled` 只在
   `areUiccApplicationsEnabled` 响应（case 53/55）里更新；
   `enableUiccApplications` 成功回调（case 56）只处理异常，不刷新该标志。
   因此下一次 `reapplyUiccAppsEnablementIfNeeded` 比较「DB flag vs Phone 标志」时
   认为已是目标值而跳过，表现为空操作。
3. **没有 cardStatusChanged 可用**：android14/16 的 `IRadioSimIndication`（v3）只有
   `simStatusChanged / simRefresh / subscriptionStatusChanged / uiccApplicationsEnablementChanged`，
   没有 `cardStatusChanged`，所以不能靠「卡状态变化」被动刷新。

## 三、证据

- 旧 HAL 实测（[log-fail.txt](log-fail.txt)）：`gsm.sim.state=NOT_READY,LOADED`，
  `areUiccApplicationsEnabled=1` 但只有 `Logical SIM slot 1: subId=1`，slot0 无映射；
- 源码：`devices/hardware/android.hardware.radio/src/radio_sim.cpp`
  旧 `enableUiccApplications`（只 store + RespondLocal）；
- AIDL：`out/devices/hal/android{14,16}/aosp/aidl/radio/android.hardware.radio.sim/3/.../IRadioSimIndication.aidl`
  无 `cardStatusChanged`；
- 修复后往返实测见 [log-pass.txt](log-pass.txt) 与截图
  [psim-off.png](psim-off.png)、[psim-on.png](psim-on.png)、[esim-off-prompt.png](esim-off-prompt.png)。

## 四、改动

`devices/hardware/android.hardware.radio/src/radio_sim.cpp`：

- `enableUiccApplications` 成功后调用新增的 `NotifyApplicationsEnabled(enable)`；
- `NotifyApplicationsEnabled` 以 `UNSOLICITED` 依次发
  `uiccApplicationsEnablementChanged(enabled)`、`simStatusChanged()`，
  让框架重新走 `getIccCardStatus` / `areUiccApplicationsEnabled` 对齐
  `UiccSlot` 与 `Phone.mUiccApplicationsEnabled`；
- 响应状态用非 const `auto status` 承接（`ndk::ScopedAStatus` 不可拷贝）。

产物：`pipeline device build aito --from build_hardware --skip pack_super --skip pack_vda`
重出 `patch.img`（sha256 `28f56c34…`），同步到
`out/devices/dist/motorola/aito/16-W1UCS36H.96-35-8-9-20260801/patch.img` 后重启实例。

## 五、验证

实例 1，重启加载新 patch 后按设置页真实点击：

| 操作 | `gsm.sim.state` | 槽映射 | DB 标志 |
| :--- | :--- | :--- | :--- |
| 基线 | `LOADED,LOADED` | slot0=2 / slot1=1 | pSIM=1 / eSIM=1 |
| 关 pSIM | `NOT_READY,LOADED` | 仅 slot1=1 | pSIM=0 |
| 开 pSIM | `LOADED,LOADED` | slot0=2 / slot1=1 | pSIM=1 |
| 关 eSIM | `LOADED,NOT_READY` | 仅 slot0=2 | pSIM=1（未被连累） |
| 开 eSIM | `LOADED,LOADED` | slot0=2 / slot1=1 | 均为 1 |

界面同步：pSIM 关闭后开关变灰、「上网 SIM 卡」落到 eSIM；重新打开后开关与
「首选通话 SIM 卡」分区恢复。关 eSIM 后系统提示「中国联通是唯一激活的 SIM 卡」。

## 六、遗留

- **Bug1（关 eSIM 同时关 pSIM）在干净态未复现**：本轮关 eSIM 后 pSIM
  `areUiccApplicationsEnabled=1`、槽映射保留；此前复现疑为 #386 前失败流程留下的
  DB=0 残留。若用户再审出，按 TODO 第三节第 3 步带 `EuiccGoogle/SMSVC/RILJ=VERBOSE`
  抓 `setUiccApplicationsEnabled(false)` 的调用方。
- **MEP 上报不一致**：HAL 上报 `MultipleEnabledProfilesMode.NONE`，实例 sim-config 却声明
  `mepSupported=true / mepMode=MEP_B`，LPA `forceDeactivateSim` 分支仍可能误关 pSIM，待后续统一。
- HAL 逻辑无主机侧单测（依赖 AIDL 生成头），本轮靠设备往返验证；`channel_test` 只覆盖 wire 编解码。
- 本轮改动未 commit / push；未触碰 `system.img` / `product.img` / `super.img`。
