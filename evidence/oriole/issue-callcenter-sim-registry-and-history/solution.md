# 呼叫中心总览：双卡档案 / 实时通话 / 通话与短信记录

## 1. 问题

左侧菜单「呼叫」页（`agent/core/web/src/templates/view-callcenter.html`）此前只是把投屏抽屉里的
单实例注入面板（`panel.ts`）复用到页面上，**只能对单个实例手动注入来电/短信**，看不到：

- 所有运行实例已注册的手机号码（双卡两槽），以及运营商、IMEI、ICCID、IMSI；
- 两个实例之间通话的实时状态（振铃中 / 通话中 / 时长）；
- 通话记录（时间、主被叫、时长、结果）；
- 短信记录（时间、收发方、正文、送达状态）。

## 2. 根因

1. 页面复用 `CallCenterPanel`（单实例 `state.vncTarget` / `pageTarget`），没有全局视图；
2. daemon 的 `/api/relay/status` 只返回 `endpoints[].numbers`、在途 `calls` 与内存 `trace`，
   既没有 SIM 槽位档案（运营商/ICCID/IMSI），也没有 IMEI；
3. 通话/短信只写内存轨迹（`relayTrace`，50 条、只有时分秒），daemon 重启即丢，
   更没有「通话时长」「短信正文」这类记录结构；
4. 中继状态联动只依赖 Guest 的 `GuestEvent`（界面拨号/接听/挂断）。宿主侧注入
   （投屏抽屉或 `/api/modem/call` 的 accept/cancel）不会产生 Guest 事件，
   实测会出现「对端已 active，主页面仍停在 ringing」的僵状态。

## 3. 证据

- 改造前 `/api/relay/status`：

```
endpoints[0] = {"spec":"oriole_14-…","index":"1",
                "numbers":{"0":"+8613215555926","1":"+8613215565926"},
                "voiceSlot":0,"smsSlot":0}          // 无 slots / 无 IMEI
calls = []                                      // 无 state / 无时长
trace = 最近 50 条内存事件（只有 at/event/source/target）
                                                // 无 history / 无 sms
```

- 宿主接听后中继仍报 ringing（2026-12-01 12:41，A14→A15 注入来电后再用
  `/api/daemon/modem/call` 接听）：

```
{"calls":[{"caller":"oriole_14-…/1","callee":"oriole_15-…/1",
           "state":"ringing","durationSeconds":0}]}
# 同一时刻 /api/modem/status 在被叫侧已是 {"state":"active"}
```

原始日志见同目录 `log-fail.txt`。

## 4. 改动

- daemon 新增 `agent/modules/daemon/run/callcenter.go`：
  - `collectSlotInfos`：由 `sim-config.json` 派生每张卡的号码/运营商/ICCID/IMSI/默认语音与短信卡；
  - `queryGuestIMEI`：`adb shell service call iphonesubinfo 1 s16 com.android.shell` 读取 Guest
    默认卡 IMEI（解析 Parcel 十六进制转储），槽 1 按 HAL 规则「序列号 +1 后重算 Luhn」推导
    （见 `devices/hardware/android.hardware.radio/src/radio_modem.cpp`），10 分钟缓存；
  - `relayCallRecord` / `relaySMSRecord` + `configureHistory/persistHistory`：历史落盘到
    `out/core/daemon/callcenter-history.json`（与 runtime 同级，上限各 500 条，先写临时件再 rename）；
  - `reconcileLoop`：每 2 s 用 modem 快照校正在途通话——被叫侧 active 补记接听并建语音桥，
    被叫侧消失/disconnected 补终态（answered/missed）并回收主叫侧遗留通话。
- `agent/modules/daemon/run/relay.go`：
  - `relayEndpoint` 增加 `console/adbPort/slots/imei`，`relayCall` 增加 `answeredAt/recordID/state()`；
  - `handleDial` 建记录（失败/无路由记 failed）、`handleAnswer` 记接听时刻、
    `handleHangup` 落终态（answered/missed/rejected）、`handleSMS` 落收发方与正文；
  - `unregisterDir` 把在途通话收尾为 interrupted；
  - `status()` 返回 `endpoints[].slots`（含 IMEI）、`calls[].state/callerNumber/durationSeconds/
    startedAt`、`history[]`、`sms[]`。
- `agent/modules/daemon/run/http.go`：`NewHandler` 绑定历史文件并首次加载。
- 前端：
  - `core/types.ts` 增加 `RelayEndpoint/RelaySlotInfo/RelayCallStatus/RelayCallRecord/RelaySMSRecord/RelayStatus`；
  - 新增 `modules/callcenter/dashboard.ts`（总览看板：实例号码表、实时通话、通话记录、短信记录，
    3 s 轮询 `/api/daemon/relay/status`）；`index.ts` 改为看板 + 左侧实例摘要；
  - `templates/view-callcenter.html`、`styles/callcenter.css` 同步调整。

## 5. 验证

两台 oriole（A14 `oriole_14-AP2A…` / A15 `oriole_15-BP1A…`）实例顺序重启后：

```
# 槽位档案（含 IMEI）
A14: slot0 +8613215555926 中国联通 46001 iccid=89860100000000059261 imei=354026095935661
     slot1 +8613215565926 中国移动 46000 iccid=89860000000000159260 imei=354026095935679
A15: slot0 +8613215555934 中国联通 46001 imei=354026099455286
     slot1 +8613215565934 中国移动 46000 imei=354026099455294

# A14 → A15 拨号：ringing → 接听 active(4s) → 挂断
history = [{state:"answered", durationSeconds:5,
            callerNumber:"+8613215555926", calleeNumber:"+8613215555934"}]

# A15 → A14 拨号并接听 29 s 后挂断
history = [{state:"answered",durationSeconds:29,callerNumber:"+8613215555934",…},
           {state:"answered",durationSeconds:5, …}]

# 短信（A14 Guest 短信界面发出）
sms = [{at:"2026-12-01T12:56:41+08:00",
        fromNumber:"+8613215555926", toNumber:"+8613215555934",
        text:"呼叫中心测试短信", status:"delivered"}]
# A15 收件箱：address=+8613215555926, body=呼叫中心测试短信
```

浏览器（browser_use）验证：点击左侧「呼叫」后四块内容齐全；实例号码表含运营商/IMEI(15 位)/ICCID；
通话记录 1 条 00:05「已接听」；短信记录正文正确；通话进行中时「实时通话」显示
`+8613215555934 → +8613215555926`、状态「通话中」、顶部指标「1 进行中通话」，时长 00:11→00:20 持续递增。

原始输出见同目录 `log-pass.txt`。

## 6. 遗留

- 实时通话的语音字节计数依赖 #393/#394 的 Guest 通话态下行泵；本轮验证中 `aToB/bToA` 均为 0
  （Guest 未采集到麦克风输入），属已知遗留，不影响信令与记录；
- 宿主注入的接听/挂断依赖 2 s 对账收敛，页面上最长有约 2 s 的状态延迟；
- 历史文件每类最多保留 500 条，未做按天分片；
- 仅在本机内嵌 daemon + 同节点两台实例上验证，远端运行节点（cluster node）未复测。
