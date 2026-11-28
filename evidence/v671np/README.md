# v671np：VILLAON V671NP / X50（`villaon/VILLAON-V671NP` / Unisoc T760 `UMS9621` / GRF vendor=13，system=16）

- **取样环境**：本地守护进程 `http://127.0.0.1:19090`，盘集 `out/devices/dist/villaon/VILLAON-V671NP/16-TP1A.220624.014-20260713`（`lineage-20.0` + `kernel 5.15`，rEFInd EFI 引导）。
- **机型要点**：传音代工 VILLAON X50（型号 `VILLAON V671NP`），`1080×2400 @ 480dpi`，5000 mAh 电池，无物理 NFC；`system=Android 16` 内仅含 32 位 `/system/bin/mediaserver`，依赖 64 位 `cdh-mediaserver` 同时提供 `media.player` 与跨进程子进程托管的 `media.resource_manager` / `media.resource_observer`。

## 条目

| # | 问题标识 | 说明 | 状态 |
| :--- | :--- | :--- | :--- |
| 370 | [issue-v671np-ums9621-a16-mem8g-bt-cellular-camera-audit](issue-v671np-ums9621-a16-mem8g-bt-cellular-camera-audit/solution.md) | 补齐 `hvc12` 相机通道与 `ddrsize=8192M`、移除 `kernelsu`、精准收敛 `/product/bin/{srmi_proxyd,ylog,tool_service}` 消除 `restarting`、禁用 10 项 A16 LE Audio 冲突并清空音频假占位使蓝牙稳态 `ON`、升级 `cdh-mediaserver` 派生独立子进程托管跨代 `media.resource_manager` 根治 Android 16 `MediaCodec` `err=-32` 与同进程 `AIBinder_Class*` 冲突，完成 `8GB+256GB`、6 GiB ZRAM、5000 mAh 未插电电池、纯蜂窝外网与 `DreamCamera2` 真彩色拍照/录像/`V4L2Decoder` 硬解回放/`CDCM_PAUSE` 全量验收 | **已闭环** |
