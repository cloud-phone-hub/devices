# oriole 首启停在 Pixel 设置向导（cph-setup-display 缺 Pixel 分支）

- 日期：2026-12-01
- 机型/版本：oriole `14-AP2A.240905.003.F1-20240815`（A15/A16/A17 同源同脚本，一并生效）

## 1. 问题

云机 `sys.boot_completed=1` 后不停在桌面，而是停在 Pixel 设置向导
`com.google.android.pixel.setupwizard/.user.WelcomeActivity`；此时
`settings get global device_provisioned` 与 `settings get secure user_setup_complete`
都已是 1，向导仍不退。

## 2. 根因

`devices/hardware/android.service.daemon/vendor/bin/cph-setup-display`
（由 `vendor.auto_provision` 在 boot 后执行，负责首启对齐）对各家的 OOBE 都写了分支：
HMD（`com.hmdglobal.app.setupwizardext`）、荣耀/华为（`com.hihonor.hnstartupguide` /
`com.huawei.hwstartupguide`）、Motorola（`com.motorola.setup*`）、AOSP
（`com.android.provision`），但**没有 Pixel 分支**。

Pixel 的向导包名是 `com.google.android.pixel.setupwizard`，`com.google.android.setupwizard`
在 Pixel 上只是主题/壳。向导在 `device_provisioned=0` 阶段被 PackageManager 解析成 HOME
任务，脚本只写了 provision 标志、没有 force-stop + disable 这个包，而该向导写入标志后
**不会自行退出**，于是首启一直停在 Welcome 页。

## 3. 证据

- `log-fail.txt`：新数据盘首启后
  `topResumedActivity=... com.google.android.pixel.setupwizard/.user.WelcomeActivity`，
  `dumpsys package com.google.android.pixel.setupwizard` 的
  `User 0: ... enabled=0`（默认态，未被禁用），同时两个 provision 标志已是 1。
- `log-pass.txt`：手工 `pm disable-user --user 0 com.google.android.pixel.setupwizard`
  + 拉起 HOME 后，`topResumedActivity=...nexuslauncher/.NexusLauncherActivity`；
  换新 `patch.img` 后全新数据盘首启，无需人工干预即落在 NexusLauncher，两个向导包
  出现在 `pm list packages -d` 里。

## 4. 改动

`devices/hardware/android.service.daemon/vendor/bin/cph-setup-display`：

1. 新增「Google Pixel」分支（放在 Moto 分支之前）：检测到
   `com.google.android.pixel.setupwizard` 存在时，对
   `com.google.android.pixel.setupwizard` 与 `com.google.android.setupwizard`
   依次 `am force-stop` → `pm disable-user --user 0`（回退 `pm disable`）→ `am force-stop`，
   并再幂等写一次 `user_setup_complete=1` / `device_provisioned=1`；
2. 脚本收尾（最终 `dismiss-keyguard` 之后）新增 `pixel_need_launcher_refresh` 分支：
   首启或向导仍在运行时 `sleep 2` 后显式拉起 `CATEGORY_HOME`，让 NexusLauncher 接管，
   避免早于锁屏/向导过渡态拉起又被顶回去。

重跑 `09 build_vendor → 11 build_patch → 13 pack_vda`，`patch.img`
（sha256 `e7cc4fa082731c98…`，384 MiB）发布到 `out/devices/dist/google/oriole/14-…/`。
脚本位于共享 HAL 模块 `android.service.daemon`，A15/A16/A17 及全部 Pixel 机型同步生效。

## 5. 验证

1. `debugfs -R "dump /vendor/bin/cph-setup-display"` 从新 `patch.img` 取回脚本，
   能命中新增的 Pixel 分支注释（`Google Pixel（oriole 四版本等）`）；
2. 全新数据盘实例（新 `patch.img`）首启：`sys.boot_completed=1`，
   `topResumedActivity=com.google.android.apps.nexuslauncher/.NexusLauncherActivity`，
   `pm list packages -d` 同时列出 `com.google.android.pixel.setupwizard` 与
   `com.google.android.setupwizard`；
3. 原有实例手工执行同样两步后，桌面同样接管，未影响 Telecom/音频等既有链路。

## 6. 遗留

- 该分支按包名探测，只对 Pixel 系固件生效；若后续机型用其它 OEM 向导包，需另加分支。
- 禁用向导会写进各实例 `/data`，新数据盘首启由脚本自动完成；已在跑且未重置数据的旧实例
  需手工执行一次（本次已对实例 1/2 执行）。
- 与本次「四版本 + voice + 短信/通话」主线合并验证，未单独提交 commit。
