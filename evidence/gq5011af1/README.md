# gq5011af1：Ulefone Armor 28 Ultra（`ulefone/GQ5011AF1` / 天玑 9300+ `MT6989` / GRF vendor=14，system=15/16，lineage-21.0 + kernel 6.1）

1 条机型条目：#369 记录 `ulefone/GQ5011AF1` Android 15（`15-GQ5011AF1_EEA_V17-20260429`）与 Android 16（`16-GQ5011AF1_EEA_V13-20260825`）双版本的 `16GB+1TB` 真机规格、4+3+1 三簇频点、10600 mAh 未插电电池、虚拟 NFC、LE Audio 蓝牙收口、纯蜂窝 `ccmni1` 以及原生相机 `com.mediatek.camera` VendorTag 补齐与跨代 `vendor_mtk_camera_prop` SELinux 闭环。

## 条目

| # | 问题标识 | 说明 | 状态 |
| :--- | :--- | :--- | :--- |
| 369 | [issue-gq5011af1-mt6989-16g1tb-cpufreq-nfc-bt-camera-audit](issue-gq5011af1-mt6989-16g1tb-cpufreq-nfc-bt-camera-audit/solution.md) | 合并闭环 `#39`（A15）与 `#40`（A16）双版本：① 对齐真机 `16GB+1TB`、天玑 9300+ 三簇频点（`2.0/2.85/3.4GHz`）、`Immortalis-G720 MC12` GPU 身份、6 GiB ZRAM 与 `10600000 µAh` 未插电电池，移除 `kernelsu`；② 补齐 `hvc11`/`hvc12` 虚拟 NFC 与蓝牙 LE Audio 收口；③ 在 `camera_vendor_tags.inc` 补齐 `yftHalWatermakr`/`xapiRotation`/`com.pixsmart.*` Vendor Tags、收敛 `ro.yft.*` 私有算法开关，并声明公开属性 `vendor_mtk_camera_prop` 解决 A16 下 `ro.vendor.mtk_camera_app_version=3` 读取被拒导致预览黑屏问题 | **已闭环**（2026-11-28）：A15 与 A16 双版本 `SELinux=Enforcing`、无 `kernelsu`、16GB+1TB 零倒挂、静置 `97.6%~98.4%` 空闲、蓝牙 `ON`、NFC `/api/nfc/tap` `ok:true`、纯蜂窝 `ccmni1` `0%` 丢包、原生相机前后摄真彩色预览/拍照/录像/`c2.v4l2.avc.decoder` 全屏硬解回放与 `CDCM_PAUSE` 全部通过 |
