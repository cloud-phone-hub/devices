# Motorola Razr 2024 云机桌面缺出厂预置应用（电话 / Gemini / Google TV）

## 问题

aito 云机首启后桌面与真机不符：

- Dock 只有 信息 / Chrome / 相机 三格，**没有"电话"**；
- 首屏第二行只有 Google One / Meet / Play 商店，**Gemini 缺失**（其余图标整体左移一格）；
- Google 文件夹只有 10 个应用，**缺 Google TV**；
- 上一版 `cph-setup-display` 还把所有 `launcherconfig` / `launcher.overlay` 包禁用并 `pm clear` 桌面库，
  布局与真机进一步偏离（`retail.global` 在出厂判定里本就是 `default_action="enable"`）。

## 根因

1. **Moto `EnableDisableApps`**：首启判定时读到 `ro.vendor.mot.hw.lid` 为空
   （固化日志：`target value = '1', actual value = ''`），`ro.carrier` / `ro.moto.build.channel`
   也为空，拨号按该包 XML 的 `default_action="disable"` 被禁用
   （`com.android.dialer` → `enabled=2`，`lastDisabledCaller: EnableDisableApps_2`）。
   云机没有 bootloader 下发的 `ro.boot.hardware.sku`，也没有运营商渠道，判据整体落空。
2. **Google `partnersetup`**：首启窗口内把 `com.google.android.apps.bard`（Gemini）与
   `com.google.android.videos`（Google TV）置为 `enabled=2`，
   `lastDisabledCaller: com.google.android.partnersetup`。
3. **运行态无法用 shell 补救**：`adb shell pm enable --user 0 <pkg>` 报
   `SecurityException: Shell cannot change component state for null to 1`；
   `pm install-existing` 也不改启用态。只有 init 以 root 起的服务才能 `pm enable`。
4. **桌面默认布局的来源**：`/product/app/LauncherConfig` 的
   `res/xml/partner_default_layout_v2.xml` = `productapps_v2` + `gms_v2` + `hotseat_v2` +
   `coreapps_v2` + `commonapps_v2`；`LauncherConfigOverlayAitoRow.apk` /
   `MotoLauncherOverlayRetailGlobal.apk` 只有 `resources.arsc`，实测开关它们都不改变 workspace
   布局（只影响抽屉文件夹/壁纸）。因此缺图标只能由"应用被禁用"解释。

## 证据

- `log-fail.txt`：`EnableDisableCriteria ... ro.vendor.mot.hw.lid ... actual ''`、
  三个包的 `enabled=2` 与 `lastDisabledCaller`、shell `pm enable` 的 SecurityException。
- `home-fail-legacy.png`：修复前首屏（无电话、无 Gemini）。
- `log-pass.txt`：修复后三个包 `enabled=1/0/0`、布局来源拆解。
- `home-pass.png` / `google-folder-pass.png`：修复后首屏与 Google 文件夹（含 Google TV，共 11 项）。

## 改动

1. `devices/hardware/android.service.daemon/vendor/bin/cph-setup-display`（Moto 分支）
   - 删除"禁用全部 `launcherconfig` / `launcher.overlay` + `pm clear` 桌面库"的误判逻辑
     （`retail.global` 出厂即启用，属 `carrierBased` + `default_action="enable"`），改为幂等
     `pm enable retail.global`；
   - 以 root 幂等恢复 `com.android.dialer` / `com.google.android.apps.bard` /
     `com.google.android.videos` 的启用态（先判 `enabled=2|3` 再 enable，避免无谓改动）。
2. 新增 `devices/hardware/android.service.daemon/vendor/bin/cph-restore-factory-apps`
   - 首启后延迟 90s（等 `EnableDisableApps` / `partnersetup` 的首启窗口过去），
     此后 10 分钟内每 30s 轮询一次，把再次被禁用的三个应用改回启用；
   - 首次真正恢复启用时清一次 `com.motorola.launcher3` 的库并拉起 HOME，让默认布局排入图标；
     用 `settings get global cdh_factory_apps_restored` 标记，避免后续重启反复清库。
3. `devices/hardware/android.service.daemon/vendor/etc/init/cph_disable_provision.rc`
   - 新增 `service vendor.restore_factory_apps`（`user root` + `seclabel u:r:pioneer:s0`），
     在 `on property:sys.boot_completed=1` 时 start。
4. `devices/manifest/configs/motorola/aito/aito-android14/vendor_boot/config.json`
   - `cmdline` 补 `androidboot.hardware.sku=XT2453-3`、`androidboot.carrier=retus`
     （本固件线 `W1UCS36H.96-35-8` 在官方固件库对应 `XT2453-3_retus`）。
     该字段由 cdha daemon 读取并拼进 qemu `-append`（`manifestview/merge.go` 的
     `buildVBoot["cmdline"]`）；06_build_vendor_boot 只改写 lineage 基底 cmdline，
     不读该字段，因此镜像侧无需重打包 bootconfig。
5. `devices/hardware/android.service.daemon/vendor/bin/cph-restore-factory-apps`
   与 `vendor/etc/init/cph_disable_provision.rc` 的 `vendor.restore_factory_apps`（2026-12-01 移除）
   - 前置条件已由 #389 与上述 cmdline 修复满足：`ro.vendor.mot.hw.` 的属性上下文改为
     `exported_config_prop` 后，`EnableDisableApps` 读到的 `ro.vendor.mot.hw.lid` 为 `1`，
     `target '1' / actual '1'` 判据成立；补 `androidboot.carrier=retus` /
     `androidboot.hardware.sku=XT2453-3` 后 `partnersetup` 也不再禁用 Gemini / Google TV。
   - 复测确认该延迟服务长期空转（见下方 2026-12-01 段），故删除脚本与 rc 服务；
     `cph-setup-display` 里那份幂等即时恢复保留作兜底。
   - 重跑 `build_boot → build_odm → build_vendor → build_patch → pack_super → pack_vda`
     （`build_vendor_boot` / `build_hardware` / `build_vendor_dlkm` 与本改动无关，跳过）重出镜像：
     `patch.img` 384 MiB，sha256 `5c62da215e50`；`debugfs` 复核 `/vendor/bin` 已无
     `cph-restore-factory-apps`，rc 内已无 `vendor.restore_factory_apps`。

## 验证

全新数据实例（`POST /api/daemon/create`，12:20 冷启动）与随后 stop/start 复测：

- `com.android.dialer enabled=1`（`lastDisabledCaller: shell:1000`，即 root 服务改写）、
  `com.google.android.apps.bard enabled=0`、`com.google.android.videos enabled=0`；
- 首屏 Dock：电话 / 信息 / Chrome / 相机 四格齐；第二行：Gemini / Google One / Meet / Play 商店；
- Google 文件夹 11 项：Google、Gmail、地图、YouTube、云端硬盘、YT Music、**Google TV**、相册、通讯录、日历、文件极客；
- 重启（stop/start）后状态保持（`home-pass.png` 即重启后截屏）。

补 `androidboot.carrier=retus` + `androidboot.hardware.sku=XT2453-3` 后（全新实例 13:12 冷启动）：

- `ro.boot.carrier=retus`、`ro.carrier=retus`、`ro.boot.hardware.sku=XT2453-3`；
- `ro.product.model` / `ro.product.product.model` / `ro.vendor.product.display` 均为
  `motorola razr 2024`（此前是 `motorola razr 50`），`persist.carrier.media.dir=/product/carrier/retus/media`；
- `/product/etc/filter-system-apps` 的 retus 判据生效：新增安装 `com.dti.motorola`（MotorolaIgnite）
  与 `com.motorola.iqimotmetrics`（IqiMotMetrics），两者均无桌面图标；
- `EnableDisableApps` 的 retus 判据包（`com.oem.euiccpartnerapp.overlay.na`、
  `com.android.phone.overlay.noHAC` 等）按零售态落位；`com.motorola.android.overlay.aito.na`、
  `com.motorola.launcherconfig.overlay.aito.row` 因 `ro.boot.hardware.sku` 就位而启用（真机同态）；
- 稳定性：`FATAL=0`、`crashing=0`、setupwizard 未拉起；首屏仍为
  Google 文件夹 / Gemini / Google One / Meet / Play 商店 + Dock 电话·信息·Chrome·相机（`home-retus.png`）。

2026-12-01 复测（全新数据实例 index 2，adb `127.0.0.1:5919`，镜像 `patch.img` 为当日 10:13 构建，
含 #389 的 sepolicy 修复；日志见 `log-verify-20261201.txt`、首屏 `home-verify-20261201.png`）：

- `EnableDisableCriteria`：`ro.vendor.mot.hw.lid` `target value = '1'`, `actual value = '1'`，
  #389 的属性上下文修复后判据成立，不再按 `default_action` 禁用拨号；
- `ro.carrier` / `ro.boot.carrier` / `ro.boot.hardware.sku` = `retus` / `retus` / `XT2453-3`；
- 三应用 `enabled=1`（拨号）/ `enabled=0`（Gemini、Google TV）：无 `lastDisabledCaller`，
  logcat 全 buffer 无 partnersetup 的 disable 记录；
- `init.svc.vendor.restore_factory_apps=running` 且已跑过 5 轮以上，`log -t cdh_provision`
  无任何恢复记录、`settings get global cdh_factory_apps_restored` = `null`（从未清库重建）——
  即延迟服务全程空转，桌面布局是原生正确的；
- 首屏 Dock 四格（电话/信息/Chrome/相机）、第二行 Gemini/Google One/Meet/Play 商店，
  Google 文件夹在位。

重出 `patch.img`（sha256 `5c62da215e50`）后的验收（aito 实例 1，全新 data，adb `127.0.0.1:5927`，
`boot_completed` 后 100s 采集；日志 `log-verify-20261201-patch.txt`、截图 `home-newpatch-20261201.png` /
`google-folder-newpatch-20261201.png`）：

- `getprop init.svc.vendor.restore_factory_apps` 为空 —— 该 init 服务已随 rc 从镜像移除；
  `vendor.auto_provision=stopped`（oneshot 已跑完）；
- `ro.vendor.mot.hw.lid=1`、`cdh_factory_apps_restored=null`，三应用 `enabled=1/0/0`；
- 首屏 Dock 四格、第二行 Gemini/Google One/Meet/Play 商店；Google 文件夹 11 项含 Google TV。

## 遗留

- ~~即便补了 `ro.carrier=retus`，`EnableDisableApps` 判定时 `ro.vendor.mot.hw.lid` 仍读成空，
  拨号仍由 `vendor.restore_factory_apps` 在 `boot_completed` 后改回启用。~~
  已由 #389 解决：该属性是 `system_server` 无读权限（上下文落 `vendor_default_prop`），
  改到 `exported_config_prop` 后 `EnableDisableApps` 可直接读到 `1`，2026-12-01 复测未再禁用。
  随之移除延迟服务；若将来某条固件线再次出现 partnersetup 晚到禁用或需要重建桌面库，
  需按需恢复该延迟服务（rc + 脚本），不要直接清库。
- 全分区应用盘点（614 个 APK / 550 个包）确认没有可见预置应用被漏装；未安装的 29 个均为
  `filter-system-apps` 的渠道/硬件判据拦截，retus 下只多 `com.dti.motorola` 与
  `com.motorola.iqimotmetrics`（无图标）。
- 设备 `/vendor` 非官方原样：官方 `vendor_a.img` 的 `/etc` 有 156 项（含 `/etc/motorola`），
  设备只有 65 项且缺 `/etc/motorola`，需单独核查 09/11 对 vendor 目录的覆盖策略（与本次应用问题无关）。
- 首屏第 4 行 `(1,4)`/`(2,4)` 两格为空：这是出厂 `gms_v2`（Google 文件夹 `x=0,y=4`）+
  `coreapps_v2`（Moto 文件夹 `x=3,y=4`）的原始定义，不是缺应用；`aito.row` / `aito.na`
  设备 overlay 开关后布局不变。真机这两格由 Moto Launcher 的"建议应用"在使用中补位，
  云机冷启动阶段为空属正常。
- `ro.carrier` / `ro.boot.hardware.sku` 仍为空（云机无 SIM、无 bootloader 下发），
  `EnableDisableApps` 每次首启仍会先按 `default_action` 禁用拨号，由本补丁在 boot_completed
  后改回；若后续要彻底走 Moto 原生判据，需要在 `vendor_boot` cmdline 补
  `androidboot.hardware.sku=XT2453-*`（当前三应用已全覆盖，未改 cmdline）。
