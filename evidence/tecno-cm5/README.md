# tecno-cm5：TECNO Camon 40 4G / TECNO-CM5（`tecno/TECNO-CM5` / MediaTek Helio G100 Ultimate `MT6789` / HiOS 16 Android 16，lineage-23.2 + kernel 6.12）

1 条机型条目：#368 记录 `tecno/TECNO-CM5`（`16-BP2A.250605.031.A3-20260324`）修正上市型号名 `TECNO Camon 40 4G`、根治 12 GiB 物理内存倒挂、移除 `kernelsu.ko`、打通独立 `odm:/etc/vconfig/NFC` 虚拟 NFC 刷卡、收口 10 项 LE Audio profile 稳定启用蓝牙 `ON`、打通纯蜂窝 `ccmni1`、`5200000 µAh` 未插电电池、6 GiB ZRAM，以及传音原生相机 `com.transsion.camera` 前后摄真彩色拍照、录像与 `V4L2Decoder` 硬解回放。

## 条目

| # | 问题标识 | 说明 | 状态 |
| :--- | :--- | :--- | :--- |
| 368 | [issue-tecnocm5-mt6789-a16-mem12g-nfc-bt-cellular-camera-audit](issue-tecnocm5-mt6789-a16-mem12g-nfc-bt-cellular-camera-audit/solution.md) | `TECNO Camon 40 4G #1` 存量镜像型号误写为 `Camon 30`、12GiB SKU 出现 `MemTotal < MemAvailable` 倒挂、残留 `kernelsu.ko`、缺 `nfc` 服务与 6GiB ZRAM、蓝牙回落 `OFF`、电池常插满电且 `c2.mtk.*` `rank="1"` 抢占 V4L2 硬解。**改动**：修正 `TECNO-CM5.json` 型号并挂载 `hvc11`/`hvc12`，更新最新 `6.12` 内核模块（含动态内存与 `/proc/ged`），注入 10 项 LE Audio 禁用属性、`5200000 µAh` 未插电电池、`media_config.xml` `rank="512"`、传音 `ITZService`/`tranfs_file` SELinux 规则与 `cph_tecnocm5_setup.{rc,sh}` 重建发布盘集（`patch.img` `5db662d1da73`，`vda.img` `35c72672d513`） | **已闭环**（2026-11-28，实例 1，`12GB+256GB`，`SELinux=Enforcing`）：无 `kernelsu`、`restarting=0`、`MemTotal=11649276 kB` 零倒挂、6GiB ZRAM、84% 未插电电池、静置 `755%idle`；BT `ON` 0 崩溃、NFC `/api/nfc/tap` `ok:true`、Wi-Fi 与纯蜂窝 `ccmni1` `0%` 丢包；`com.transsion.camera` 前后摄真彩色实拍 + `481 KB` `.mp4` 录像 + `V4L2Decoder` 硬解回放 + `CDCM_PAUSE` `599->599` 冻结全通 |
