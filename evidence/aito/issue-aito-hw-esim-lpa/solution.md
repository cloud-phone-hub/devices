# aito：打开 `android.hardware.telephony.euicc`，让 Moto 预置 LPA（EuiccGoogle）安装并接管 eSIM 管理

机型：Motorola Razr 2024（`aito`，`16-W1UCS36H.96-35-8-9-20260801`），实例 1。
前置：本条目接 [#383](../issue-aito-sim2-esim-cdrm-v2/solution.md)（SIM2 = eSIM 的卡/订阅/注册已通）。

## 一、问题

#383 之后 SIM2 已作为 eSIM 起订阅并 LTE 注册，但 AOSP 的 eSIM 管理仍不可用：
`pm has-feature android.hardware.telephony.euicc` 为 `false`、`pm query-services -a
android.service.euicc.EuiccService` 为空、`EuiccManager.isEnabled()` 为 `false`，
设置里没有「添加 eSIM」。当时把原因归为「ROM 没有 LPA」，需要重新核实。

## 二、根因

1. **ROM 自带 LPA，只是没被安装。** `/product/priv-app/EuiccGoogle/EuiccGoogle.apk`
   就是 Google LPA（实际包名 `com.google.android.euicc`，声明
   `android.service.euicc.EuiccService` → `com.android.euicc.service.EuiccServiceImpl`），
   `/product/etc/permissions/privapp-permissions-com.google.android.euicc.xml` 特权白名单齐全。
   （#383 里「没有 LPA」的结论来自用 `grep` 扫 APK 的二进制 `AndroidManifest.xml`：
   Android 二进制 XML 的字符串池是 UTF-16，普通 `grep -a` 匹配不到，属于误判。）
2. **是否安装由 Moto 的模块过滤决定。** `/product/etc/filter-system-apps/filter-EuiccGoogle.xml`：
   `<module name="EuiccGoogle" action="enable" prop="ro.vendor.hw.esim" value="true"/>`。
   本机 `ro.vendor.hw.esim` 为空（只有 #350 补的 `ro.vendor.hw.dualsim=true`），模块被过滤。
3. **过滤结果是缓存的。** `com.motorola.server.pm.FilterSystemApps`（反编译自 `services.jar`）：
   非升级启动且 `/data/system/filter_system_apps` 可读时直接用缓存名单；只有「升级」或该文件
   不可读时才重读 XML 并按属性重算并回写。首启（13:12，属性为空）已把 `EuiccGoogle` 写进名单，
   因此**只改属性不清缓存不会安装 LPA**。
4. **特性随属性开关。** 实测：属性为空 → `has-feature=false`（`EuiccController` 在 `PhoneFactory`
   里按该特性门控，不初始化）；属性为 true → 特性 true、控制器启动。故特性不是被 XML 移除，
   而是随 `ro.vendor.hw.esim` 生效。
5. LPA 必须**系统应用**：`EuiccConnector` 用 `MATCH_SYSTEM_ONLY` 查找服务，
   `pm install` 成 data app 后再注册服务也不会被采用（`No valid EuiccService implementation found`）。

## 三、证据

- 改前：[log-fail.txt](log-fail.txt)：`ro.vendor.hw.esim` 空、特性 false、无服务、
  APK 在 `/product/priv-app/EuiccGoogle/` 但 `pm path` 为空、`/data/system/filter_system_apps`
  为 13:12 的缓存；只改属性后 `EuiccConnector: No valid EuiccService implementation found`。
- 改后：[log-pass.txt](log-pass.txt)：属性 true、LPA 已装、`EuiccServiceImpl` 注册、
  特性 true、`Euicc enabled=true`、LPA 打印 `onGetEid: slotId = 1, isRemovable = false`。

## 四、改动

1. `devices/manifest/configs/motorola/aito/aito-android14/vendor/config.json`
   `build-prop-sets` 增加 `"ro.vendor.hw.esim": "true"`（`vendor/sepolicy/vendor_property_contexts`
   的 `ro.vendor.hw.` 前缀已映射为 `exported_config_prop`，system_server 可读，无需再改 sepolicy）。
2. 重出镜像：`out/agent/bin/pipeline device build aito --from build_vendor --skip pack_super
   --skip pack_vda`，把 `img/patch.img` 覆盖到 `out/devices/dist/motorola/aito/<build-id>/patch.img`
   （sha256 `e50bd71da124…`）。
3. 清过滤缓存：备份实例 `sim-config.json` → 停/删实例 1 → 用同一镜像重建实例（全新 data，
   首启重算过滤名单）→ 还原 `sim-config.json`（`protocolVersion=2`）→ 启动。
   未改官方 `/system`、`/product`、`super.img`，LPA 仍以官方 `/product` 特权应用身份安装。

## 五、验证

见 [log-pass.txt](log-pass.txt)：`ro.vendor.hw.esim=true`、`gsm.sim.state=READY,READY`、
`pm path com.google.android.euicc` 指向 `/product/priv-app/EuiccGoogle/EuiccGoogle.apk`、
`EuiccService` 解析到 `com.android.euicc.service.EuiccServiceImpl`、
`pm has-feature` = true、`dumpsys isub` 打印 `Euicc enabled=true`、
LPA 日志 `onGetEid: slotId = 1, isRemovable = false`、双卡订阅（联通/移动）仍在。

结论：**eSIM 管理链路已从「特性关闭 + 无 LPA」推进到「特性开启 + LPA 安装并绑定、框架按内嵌
eUICC 使用槽 1」**，只剩 eUICC 的 APDU 传输层。

## 六、遗留

1. **eUICC APDU/ISD-R 未实现**：LPA 读卡内 ISD-R 失败——
   `EuiccOtaException: Error reading Euicc version number`，`Embedded subscriptions: []`，
   `SubscriptionInfoInternal.isEmbedded` 仍为 0。Guest HAL 的 `iccOpenLogicalChannel` /
   `iccTransmitApduLogicalChannel` 目前返回 unsupported。要支持 profile 列表/下载/切换，
   需实现逻辑通道 + ES10x 最小命令集，或接一个虚拟 SE HAL。
2. 过滤缓存不可在运行态清除（`/data/system/filter_system_apps` 为 `system:system 0600`，
   生产 ROM 无 root）；后续若再改这类属性，需按本条目的「重建 data」方式生效，或走镜像升级。
3. 真实运营商 SM-DP+ 下载仍不可用（配置里是 `example.com`），APDU 打通后另测。
