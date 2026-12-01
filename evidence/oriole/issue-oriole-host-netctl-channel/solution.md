# oriole：移动数据 / SIM 开关改由客机 ImsNetAgent 通道执行（去掉 adb 推送 dex）

- 日期：2026-12-01
- 机型/镜像：google/oriole `15-BP1A.250505.005-20250326`（实例 8，全新数据盘）
- 相关：aito #389/#390（信令与语音中继）的配套能力；本条只做宿主 → 客机的设备开关通道

## 1. 问题

控制台的「移动数据 / SIM 开停」原先由宿主 `adb push netctl.dex` 到 `/data/local/tmp`
再 `app_process cdh.NetCtl` 执行：

- 依赖 adb 端口与每次推送（`netctl.dex` 在仓库里是占位件，重建后才可用）；
- 通道（hvc7）已能下发 root 命令，却又多维护一条 adb 通路；
- `android.service.daemon` 里已有同类的 `wifi_connect` 先例（HAL 无权限 → 客机 root 代跑）。

目标：宿主把开关指令经现有 hvc7 通道下发，由客机内常驻的 `ImsNetAgent`（uid=system，
持 `MODIFY_PHONE_STATE`）执行，结果回读确认，不再依赖 adb。

## 2. 根因

- 这些开关是客机 Android 框架状态（`TelephonyManager` 数据偏好、`ISub` 的
  `UiccApplicationsEnabled`），宿主无法直接改；必须由客机内持权进程调用隐藏 Binder 接口。
- 客机内现成可用的持权进程就是 `com.cdh.ims.ImsNetAgent`（`init.svc.vendor.cph_ims_netmgr`），
  但它只有 reconcile 循环、没有命令入口。
- 落地时踩到三处环境差异：
  1. `/data/local/tmp` 是 `shell:shell 0771`，uid=system 的 `ImsNetAgent` 无法在其下建 FIFO（EACCES）；
  2. `printf "%s\n" data off` 会把 `data off` 当两个参数重复格式串，写出两行；
  3. 以 system 身份执行 `/system/bin/svc data disable` 退出码 255（空输出），
     `TelephonyManager` 的隐藏 `setDataEnabledForReason` 投影“成功返回但不生效”
     （`mobile_data` 仍为 1、`mDataConnectionState=2`）；
  4. SIM 停用后该卡从活动订阅列表消失（`simSlotIndex=-1`），再次启用时
     `ISub.getSubId(slot)` 为空 → 报「slot 0 没有订阅」。

## 3. 证据

见同目录 [log-fail.txt](log-fail.txt) / [log-pass.txt](log-pass.txt)：

- 失败：`/data/local/tmp` 权限、`{"ok":false,"cmd":"off","msg":"未知命令: off"}`、
  `svc data 退出码 255`、`slot 0 没有订阅`；
- 成功：`/data/system/cdh-netctl.fifo` 为 `prw-rw-rw- system system`；
  `data off` → `mobile_data=0`、`data on` → `1`；`sim 0 off` → `gsm.sim.state=NOT_READY`；
  `sim 0 on` → `LOADED`；日志 `ITelephony.setDataEnabledForReason subId=1 enabled=false`。

## 4. 改动

客机（`devices/hardware/android.service.daemon`）：

- `src/ims_netmgr/ImsNetAgent.java`：
  - 新增 FIFO 命令线程 `/data/system/cdh-netctl.fifo`（`Os.mkfifo` + `0666`），
    单行命令 `ping` / `data on|off` / `sim <slot> on|off`，结果写
    `/data/system/cdh-netctl.result`（JSON，chmod 0666 供宿主回读）；
  - `setMobileData`：直连 `ITelephony.Stub.asInterface(ServiceManager.getService("phone"))`
    的 `setDataEnabledForReason(subId, 0, enabled, pkg)`，两参投影作兜底；
  - `setSimEnabled`：`ISub.setUiccApplicationsEnabled(enabled, subId)`，
    slot→subId 在停用时缓存到 `/data/system/cdh-netctl.subid.<slot>`，供再次启用使用；
  - 命令执行成功后 `reconcile` 延迟 500 ms 重跑，APN/IMS 承载网立即跟上。
- `vendor/etc/cph-ims-netmgr.jar`：由上述源码 `javac --release 8` + `d8 --min-api 30` 重新生成
  （仍是手工产物，未纳入流水线）。

宿主（`agent/modules/daemon/run/device_toggle.go`）：

- `data` / `sim` 改为 `sendNetCtlViaChannel`：经 `channelFor(inst.Dir).sendCmd`
  下发 `{"type":"js","script":"cmd.exec(\"rm -f …; timeout 3 sh -c 'echo \\\"data off\\\" > fifo'\")"}`，
  通道未连上时重试 6 × 300 ms，仍失败返回 503（不再走 adb 推 dex）；
- `confirmNetCtl`：adb 可用时回读 `/data/system/cdh-netctl.result`，`cmd` 与本次一致才采信，
  `ok=false` 直接 502；adb 不可用时只保证投递；
- `sim` 成功后照旧同步 `sim-config.json`；`airplane`/`wifi` 仍走 adb。

## 5. 验证

全新镜像（`09 → 11 → 13`，`patch.img` 内 jar 已更新）起实例，全程无 adb 写入：

| 操作 | API 返回 | 客机核验 |
| :--- | :--- | :--- |
| `data off` | `移动数据已关闭（经 hvc7 通道）：data off` | `settings get global mobile_data` = 0 |
| `data on` | `移动数据已开启（经 hvc7 通道）：data on` | = 1 |
| `sim 0 off` | `SIM 1 已停用（经 hvc7 通道）：sim 0 off` | `gsm.sim.state` = NOT_READY，`subid.0` = 1 |
| `sim 0 on` | `SIM 1 已启用（经 hvc7 通道）：sim 0 on` | `gsm.sim.state` = LOADED |

`logcat -s CphImsNetAgent` 可见 `ITelephony.setDataEnabledForReason subId=1 enabled=false`。

## 6. 遗留

- `cph-ims-netmgr.jar` 仍是手工 `javac+d8` 产物，改 Java 后必须重新生成并重打
  `09/11/13`；应像 `netctl.dex` 一样收进 08 构建（当前两份都是手工）。
- 旧的 adb helper 路径已删除：`agent/modules/daemon/run/guestctl/`（`NetCtl.java` /
  `netctl.dex` / README）与 `device_toggle.go` 里的 `//go:embed`、`netctlPushed`、
  `ensureHelper` 一并清理，`data/sim` 只剩 hvc7 通道一条路。
- `sim <slot> on` 依赖停用时写入的 subId 缓存；进程重启后缓存仍在 `/data/system`，
  但若镜像首次启动即要求「启用」一张从未停用过的卡，走的是活动订阅查询，不受影响。
- 未提交 commit。
