# vinca：TCL 60 SE / Vinca（`tcl/vinca` / MediaTek Helio G81 `MT6768` / GRF vendor=15，system=16，lineage-22.2 + kernel 6.6）

1 条机型条目：#367 记录 `tcl/vinca`（`16-AP3A.240905.015.A2-20260512`）通过 `vendor_boot` `bootconfig` 根治全系 `unknown` 身份并跳过 `TCL UI 9.0` OOBE 向导，在 `algo_process_tcl.cpp` 补齐 Android 16 `tctApmAddDualCameraImageInfoV2` 导出符号消除 `TctCamera` `previewDetect` 空指针闪退，收口 `vendor.sf.hwc_repaint_fmt=1`，移除 `kernelsu.ko`，打通蓝牙 `ON`、纯蜂窝 `ccmni1`、`5010000 µAh` 未插电电池、6 GiB ZRAM 与前后摄真彩色拍照、录像及 `V4L2Decoder` 硬解回放。

## 条目

| # | 问题标识 | 说明 | 状态 |
| :--- | :--- | :--- | :--- |
| 367 | [issue-vinca-mt6768-a16-bootconfig-cellular-bt-tclcamera-audit](issue-vinca-mt6768-a16-bootconfig-cellular-bt-tclcamera-audit/solution.md) | `TCL 60 SE #1` 存量镜像 `ro.product.*` 全为 `unknown`、卡在 `Welcome TCL UI 9.0` 向导、残留 `kernelsu.ko`、缺 6GiB ZRAM、电池常插满电、蓝牙关闭，且 Android 16 版 `libtctcameraalgo_jni.tct.so` 在 `loadApmFunc` 新增必填 `tctApmAddDualCameraImageInfoV2` 致 `previewDetect` 空指针 `SIGSEGV` 闪退。**改动**：`algo_process_tcl.cpp` 补齐 `tctApmAddDualCameraImageInfoV2` 导出；配置 `bootconfig`、`vendor.sf.hwc_repaint_fmt=1`、`5010000 µAh` 未插电电池、6GiB ZRAM 与 OOBE 跳过重建发布盘集（`patch.img` `67bc01148d6a`，`vda.img` `0d98795b3749`） | **已闭环**（2026-11-28，实例 1，`8GB+256GB`，`SELinux=Enforcing`）：`73.4s` 冷启直达桌面，无 `kernelsu`、`restarting=0`、`ZERO_UNKNOWN_VERIFIED`、零帧缓冲合成错误、6GiB ZRAM、84% 未插电电池、静置 `789%idle`；BT `ON`、Wi-Fi 与纯蜂窝 `ccmni1` `0%` 丢包、无 NFC 零报错；`TctCamera` 前后摄真彩色实拍 `.jpg` + `.mp4` 录像 + `V4L2Decoder` 硬解回放 + `CDCM_PAUSE` `1118->1118` 冻结全通 |
