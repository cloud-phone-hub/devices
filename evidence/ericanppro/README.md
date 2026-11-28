# ericanppro：TCL 505 Pro / Erica_NP_Pro（`tcl/ericanppro` / MediaTek Helio G92 `MT6768` / Android 15，lineage-22.2 + kernel 6.6）

1 条机型条目：#366 记录 `tcl/ericanppro`（`15-AP3A.240905.015.A2-20250702`）根治 Android 15 `SurfaceFlinger` `GaneshBackendTexture` `RGB_888` 启动 `SIGABRT` 与 MTK `vendor.sf.hwc_repaint_fmt=3` Client Composition 黑屏，通过 `vendor_boot` `bootconfig` 消除全系 `unknown` 身份，移除 `kernelsu.ko`，补齐虚拟 NFC `hvc11` 刷卡、蓝牙 `ON`、纯蜂窝 `ccmni1`、`5000000 µAh` 未插电电池、6 GiB ZRAM，以及 `algo_process_tcl.cpp` `needEncode==0` NV21 + `libtclbokeh.so` 透传桩打通 `TctCamera` 前后摄真彩色拍照、录像与 `V4L2Decoder` 硬解回放。

## 条目

| # | 问题标识 | 说明 | 状态 |
| :--- | :--- | :--- | :--- |
| 366 | [issue-ericanppro-mt6768-bootconfig-rgb888-nfc-tclcamera-audit](issue-ericanppro-mt6768-bootconfig-rgb888-nfc-tclcamera-audit/solution.md) | `TCL 505 Pro #1` 存量镜像 `SurfaceFlinger` 因 `CdhAllocator` 伪造 `RGB_888` CPU 缓冲在 `GaneshBackendTexture` 循环 `SIGABRT` 黑屏且 `vendor.sf.hwc_repaint_fmt=3` 致浮层合成失败、`ro.product.*` 全为 `unknown`、残留 `kernelsu.ko`、缺 `hvc11` NFC 与 6GiB ZRAM、前摄美颜被闭源 `libtclbokeh.so` 清零全黑。**改动**：`CdhAllocator` 新增 `AllowCpuOnlyFallback` 守卫，`09_build_vendor` 自动将 `vendor.sf.hwc_repaint_fmt` 收口为 `1`（`RGBA_8888`）；`algo_process_tcl.cpp` 支持 `needEncode==0` NV21 + 新增 28 符号透传桩 `libtclbokeh.so` 及 `cdh_redirect` 放行；补齐 `bootconfig`、`host-hvc-nfc`、`5000000 µAh` 未插电电池与 6GiB ZRAM 重建发布盘集（`patch.img` `017153a8a0b6`，`vda.img` `49f810daae85`） | **已闭环**（2026-11-28，实例 1，`8GB+256GB`，`SELinux=Enforcing`）：`49.5s` 冷启直达桌面，无 `kernelsu`、`restarting=0`、`ZERO_UNKNOWN_VERIFIED`、零帧缓冲合成错误、6GiB ZRAM、84% 未插电电池、静置 `754%idle`；BT `ON`、NFC `/api/nfc/tap` `ok:true`、Wi-Fi 与纯蜂窝 `ccmni1` `0%` 丢包；`TctCamera` 前后摄真彩色实拍 `.jpg` + `.mp4` 录像 + `V4L2Decoder` 硬解回放 + `CDCM_PAUSE` 冻结全通 |
