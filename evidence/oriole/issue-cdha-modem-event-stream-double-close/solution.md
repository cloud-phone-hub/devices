# oriole：cdha 反复自行退出（modem-controller Relaunch 重复关闭停止/事件通道）

- 日期：2026-12-02
- 机型/镜像：google/oriole `15-BP1A.250505.005-20250326`（实例 9，A15）
- 相关：#396（同一实例的宿主 → 客机网络开关通道）；本条只做宿主侧平台稳定性

## 1. 问题

控制台（`cdha serve`，9050）在使用中反复「停止」：实例里的 QEMU 一并消失，`lsof 9050`
没有监听，`out/agent/tmp/cdha.log` 里能数到两次 `panic: close of closed channel`。

两条堆栈分别落在：

- `Process.Detach` 里的 `close(process.stopCh)`（`Relaunch → launchModemControllerMode
  → Stop → Detach`）；
- `Process.closeEventStream` 里的 `close(process.events)`（`HostRuntime.Stop → Stop →
  Detach`）。

## 2. 根因

两层叠加：

1. **触发源：宿主机上的 `vhost-modem-controller` 是旧二进制**，不认识
   `--control-sock` / `--event-sock`，每次拉起都报 `flag provided but not defined:
   -control-sock`。`launchModemControllerMode` 的 `waitReady` 因此失败并调用
   `process.Stop()`，`superviseModemController` 又在 500 ms 后重新 `Relaunch`
   ——形成 `Start → Stop → Relaunch` 的高速循环，把 Stop/Detach 的重复关闭路径
   从「偶尔」放大到「每秒数次」。
2. **真因：停止信号与上行事件通道都不是共享状态**。`Relaunch` 会为下一轮拉起一个新的
   `Process` 副本并复用同一条 `chan GuestEvent`，而 `stopCh` 与通道的「已关闭」标志是
   每个副本各持一份：任一副本先关闭通道后，另一个副本的 `close()` 仍会执行，
   Go 对已关闭 channel 二次 close 直接 panic；`panic` 不在 `recover` 范围内，
   整个 `cdha` 进程退出，同进程里的 QEMU 全部被带走。

`eventsOnce` / 每副本 `eventsClosed` 只能保证「同一个副本」内幂等，挡不住跨副本，
所以第一轮修复后堆栈从 `Detach.func2` 换到了 `closeEventStream`，问题仍在。

## 3. 证据

见同目录 [log-fail.txt](log-fail.txt) / [log-pass.txt](log-pass.txt)：

- 失败：`controller.log` 连续 `flag provided but not defined: -control-sock`；
  cdha 日志里同一秒多条「modem-controller 已重启」；
  两条 `close of closed channel` 堆栈（分别指向 `stopCh` 与 `events`）；
  panic 后 9050 无监听。
- 通过：控制器以 `--control-sock` / `--event-sock` 启动；连续 3 次 `kill -9`
  控制器均被原地拉起（pid 19732 → 19881 → 19902 → 19924）；`grep -c "^panic:"` = 0；
  9050 持续监听；客机 `sys.boot_completed=1`；`relay/status` 仍注册双卡。

## 4. 改动

`agent/modules/daemon/backend/modem/process.go`：

- 新增共享状态类型 `eventStream`（`mu` + `ch` + `closed`，方法 `send` / `channel` /
  `close` / `reopen`）与 `stopSignal`（同上语义）；`Process` 的
  `eventsMu/events/eventsClosed/ownsEvents` 与 `stopCh/stopOnce` 字段合并为
  `events *eventStream`、`stop *stopSignal`；
- `launchModemController` / `launchModemControllerMode` 接收这两个共享指针，
  `Start` / `Attach` 各新建一份，`Relaunch` 先 `reopen()` 再原样传给下一轮，
  多个 `Process` 副本从此共享同一份「通道 + 已关闭标志」，close 天然幂等；
- 删除 `eventsForRelaunch` 与 `ownsEvents` 分支；`Detach` 改调 `stop.stop()` 与
  `events.close()`。

`agent/modules/daemon/backend/modem/modem_test.go`：新增
`TestEventStreamCloseIdempotent`、`TestStopSignalCloseIdempotent`（重复 close 不 panic、
关闭后投递丢弃、reopen 后可继续消费）。

宿主产物：`out/qemu/dist/darwin/libexec/vhost-modem-controller` 按
`build/qemu/build-qemu-darwin` 的 `build_go_backend` 同款参数重编（源码已含
可重连 UDS 支持，`46fed78`），并原子发布。

## 5. 验证

| 项 | 结果 |
| :--- | :--- |
| `go build ./...` + `go test ./backend/modem/ ./callcenter/` | 通过 |
| 控制器启动参数 | 带 `--control-sock` / `--event-sock`，不再回退 socketpair |
| 连续 3 次 `kill -9` 控制器 | 每次 4 s 内原地拉起，pid 持续前进 |
| `grep -c "^panic:" out/agent/tmp/cdha.log` | 0 |
| 9050 监听 | 持续存活（pid 19615） |
| 客机 | `sys.boot_completed=1`，`relay/status` 双卡在线 |

## 6. 遗留

- 控制器是「被 kill 后原地重启」，重启瞬间 Guest 侧 rild 需要按原 session 重连；
  本轮只验到中继注册与 `boot_completed`，未复测通话/短信全链路。
- `isUnsupportedUDSFlagError` 的旧二进制回退分支保留（兼容未重编的 dist），
  但正常路径不应再走到；若再看到「回退传统 socketpair 模式」告警，说明 dist 里的
  `vhost-modem-controller` 又落后于源码。
- 同一实例的 `cdha` 重启（非 panic）仍会让已运行实例失去 `onExit` 上下文；
  热重启接管走 `Attach`，本轮未覆盖。
