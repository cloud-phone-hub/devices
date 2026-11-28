# Issue #371: vivo X200 Ultra（`vivo/PD2454`）全硬件对齐、QFIL `userdata` 38 个预装补齐、772 项 OriginOS 5 Camera Vendor Tags 与 `soc1` 处理器文案修复

- 设备：`vivo/PD2454`（vivo X200 Ultra / 骁龙 8 Elite `SM8750` `sun` / OriginOS 5 Android 15 / `lineage-22.2` + `kernel 6.6.127`）
- 版本：`15-AP3A.240905.015.A2-20250416`
- 阶段：`01_unpack`、`02_prepare`、`06_build_vendor_boot`、`08_build_hardware`（`android.hardware.camera@vivo`）、`09_build_vendor`、`11_build_patch`、`12_pack_super`、`13_pack_vda`
- 状态：**已闭环**（2026-11-28，最终交付盘集 `vda.img` `sha256: 9bae4161e07e2ba35986848ce15fb3ac38f399a7e1f5fe4e4af654dfdf254c86`、`patch.img` `sha256: e4f4f012d5e810a47bce4b8afeb3cd51c0c4d21c3ee43a1412ce34e9903671ad`；全量冷启零干预直达 OriginOS 5 桌面、`SELinux=Enforcing`、无 `kernelsu`、`38/38` 出厂预装 APK 全部安装且高德/WPS/抖音/智慧生活正常启动、蓝牙/NFC/双 PDN/Camera2 真彩色拍照录像 V4L2 硬编硬解/静置 `789% idle / 800%` 零崩溃全部验收通过）
- 关联：[#262 issue-pd2454-vbmeta-gpt-and-sensors-data-tag](../issue-pd2454-vbmeta-gpt-and-sensors-data-tag/solution.md)、[#139 issue-cust-from-userdata](../../popsicle/issue-cust-from-userdata/solution.md)、[#313](../../common/README.md)

## 一、问题

存量 `vivo/PD2454` 镜像在全硬件对齐与功能深审中暴露出六类问题：

1. **「关于手机」处理器信息异常**：设置页显示 `nullGHz 骁龙 null %sGHz`，未能展示 `4.32GHz 骁龙®8至尊版移动平台 八核`。
2. **冷启停留在 OOBE 向导、无 6 GiB ZRAM、蓝牙/NFC/数据未默认就绪**：首次冷启停在 `com.vivo.setupwizard` 语言选择页，且蓝牙处于关闭状态、未配置 6 GiB `zram0`。
3. **官方出厂预装应用缺失（桌面出现 5 个布局空位）**：官方 15 GB QFIL 线刷包内的 13 个 `userdata_1..13.img` 分片未被 `01_unpack` 抽取，导致其中 `/tfdata/preload_PD2454_0.69.zip`（2.05 GiB，共 38 个出厂预装 APK + 19 个渠道配置 + `preconfig.xml` 桌面布局）整体缺失。
4. **原厂 `VivoCamera` 启动闪退与 `Vivo3rdAlgoService` 60s 连坐杀进程**：OriginOS 5 `VivoCamera` 在 `VModeInfo.java:39` 查询 `com.vivo.SupportSportStagger` 等 OriginOS 5 私有 Vendor Tag 失败抛 `IllegalArgumentException` 闪退；同时 `cdh_nn_placeholders.txt` 占位了 `IVASAlgoProvider/default`，导致 `Vivo3rdAlgoService` 握手失败触发 60 秒看门狗强杀相机进程。
5. **只读挂载 `/data/preload` 导致带压缩 `.so` 的第三方大包闪退**：38 个预装 APK 中有 23 个含 Deflate 压缩的 `lib/arm64-v8a/*.so`（如高德地图 69 个、WPS 41 个、支付宝 195 个），只读挂载 `/data/preload` 使 `PackageManagerService` 无法向 `<pkg>/lib/arm64` 解压原生库，引发高德弹出 `CpuArchErrorActivity`、WPS 启动退出。
6. **SELinux 审计噪声**：`system_app` 读 `/vendor/etc/soc1`、`cameraserver` 读 `/proc/stat` 及周期探测缺失原厂私域服务持续输出 AVC 日志。

## 二、根因

1. **`soc1` sysfs 节点缺失**：反汇编 `/system/framework/framework-adapter.jar` 确认 `com.vivo.adapter.cpuinfo.CpuInfoImpl.init()` 硬编码读取 `/sys/devices/soc1/{cpu_freq,cpu_type,core_num,user_cpu_freq}`；缺失时返回 `null`/`0`，`mCpuNumber=0` 落入 `R.string.cpu_info_single_core`（vivo 资源串为 `"%sGHz"`），拼出 `nullGHz 骁龙 null %sGHz`。
2. **QFIL 分片 `userdata` 抽取与 `vivo_preload.img` 衍生链路空白**：vivo 线刷包将 16 GiB f2fs `userdata` 按非零区段切分为 `userdata_1.img ~ userdata_13.img`，扇区偏移定义在 `rawprogram_unsparse0.xml`；`01_unpack` 此前仅支持单片 `userdata.img` 与 `super_1..N.img` LP 分片，未支持 QFIL `userdata` 分片还原，且 `02_prepare` 未实现 vivo `/tfdata/preload_*.zip` 衍生打包。
3. **OriginOS 5 `/data/preload` 扫描与 `casefold` 约束**：反汇编 `vivo-services.jar` 确认 `VivoPmsImpl.scanPreloadDir` 以 `parseFlags=0` 原生扫描 `/data/preload`；Android `PackageAbiHelperImpl.shouldExtractLibs` 对 `parseFlags=0` 且 `extractNativeLibs=true` 的 APK 必须可写解压至 `/data/preload/<pkg>/lib/arm64/`。云机 `/data` 启用了 `casefold`，内核 `overlayfs` 拒绝将其作为 `upperdir`（`overlay: case-insensitive capable filesystem on /data/.preload_upper not supported`），故需在首次开机 `post-fs-data` 将只读 `/factory` 分区一次性同步至原生可写 `/data/preload`。
4. **Camera Vendor Tag 缺口与算法占位**：`android.hardware.camera` 的 `vivo` 变体未注册 OriginOS 5 新增的 772 项 Vendor Tag 描述符（Android `VendorTagDescriptor` 要求每个独立 `sectionName` 独占一个高 16 位前缀）；且 `cdh_nn_placeholders.txt` 误占位 `vendor.vivo.hardware.vivoalgoservice.IVASAlgoProvider/default`。

## 三、证据

- 修前基线日志与截图：[log-fail.txt](log-fail.txt)、[home-before.png](home-before.png)、[about-phone-before.png](about-phone-before.png)
- 修后最终全量验收日志：[log-pass.txt](log-pass.txt)
- 桌面与真机规格截图（均经人工逐张审阅）：
  - [home-preload-p1.png](home-preload-p1.png) / [home-preload-p2.png](home-preload-p2.png) / [home-preload-p3.png](home-preload-p3.png)：零干预直达 OriginOS 5 桌面，第 1~3 屏完整呈现全部系统自带应用与 38 个出厂预装应用
  - [about-phone-after.png](about-phone-after.png)：「关于手机」精确显示 `vivo X200 Ultra`、`4.32GHz 骁龙®8至尊版移动平台 八核`、`15 GB 运行内存 | 1 TB 手机存储`、`蓝图自研影像双芯 VS1 & V3+`、`6000mAh 电池容量`
  - [amap-launch.png](amap-launch.png) / [wps-launch.png](wps-launch.png)：高德地图（69 个 `.so` 解压就绪，进入 `NewMapActivity`）与 WPS Office（41 个 `.so` 解压就绪）正常启动无闪退
- NFC 与相机/V4L2 实测截图及真彩色样张：
  - [nfc-tap-dialog.png](nfc-tap-dialog.png) / [nfc-tap-final.png](nfc-tap-final.png)：NFC 贴卡弹出 OriginOS 5 四摄感应提示与状态栏 `[N]` 图标，`apduCount=43~52`
  - [camera-launch-check.png](camera-launch-check.png)：原厂 `VivoCamera` 消除闪退完整渲染取景器 UI
  - [cam-rear.png](cam-rear.png) / [cam-front.png](cam-front.png) / [cam-video-rec.png](cam-video-rec.png)：标准 Camera2 前/后摄真彩色预览、拍照与 H.264 V4L2 硬编录像
  - 真彩色实拍样张：[rear-photo.jpg](rear-photo.jpg)（16.3 KB）、[front-photo.jpg](front-photo.jpg)（13.8 KB）、[video-rec.mp4](video-rec.mp4)（`1080×1906`，`4.853s`，`c2.v4l2.avc.encoder` 硬编 + `c2.v4l2.avc.decoder` 硬解）

## 四、改动

1. **`01_unpack` 新增 QFIL `userdata` 分片拼装**：
   - 新增 `agent/modules/pipeline/stages/01_unpack/qfil_userdata.go` 与单测 `qfil_userdata_test.go`，修改 `official_extract.go` 的 `extractTarStream`：当清单声明依赖 `userdata.img` 时，自动解析 `rawprogram_unsparse*.xml` 并将 `userdata_1..N.img` 稀疏拼装为完整 f2fs `userdata.img`（全量解包与按需补抽 `ExtractMembersOnly` 共用同一通道）。
2. **`02_prepare` 新增 vivo 预装镜像衍生**：
   - 新增 `agent/modules/pipeline/stages/02_prepare/vivo_preload.go` 与单测 `vivo_preload_test.go`，修改 `derive.go`：支持 `"vivo_preload.img:userdata.img"`，从 f2fs `userdata.img:/tfdata/preload_*.zip` 零拷贝提取全部 38 个预装 APK（`<pkg>/<Name>.apk`）、19 个渠道配置（`config/*`）、`preconfig.xml`、`preload_common.prop` 与 `/preload/local.prop`，生成带 `u:object_r:apk_data_file:s0` / `u:object_r:yzfswj_data_file:s0` 标签的 2.39 GiB ext4 镜像 `vivo_preload.img` 并自动释放 16 GiB `userdata.img`。
3. **Camera HAL `vivo` 变体补齐 772 项 OriginOS 5 Vendor Tags**：
   - 新增 `devices/hardware/android.hardware.camera/src/vivo/camera_vivo_extra_tags.inc` 并修改 `camera_vivo_ext.cpp`，在 `AppendVendorTagDescs` 注册 772 项按高 16 位前缀 `0x8045~0x809d` 分段的 Vendor Tag 描述符（含 `com.vivo.SupportSportStagger`），重编 `android.hardware.camera-service`（`vivo` 变体）。
4. **`PD2454` 机型清单与首次开机引导收口**：
   - `unpack/config.json` 追加 `"vivo_preload.img:userdata.img"`；`vda/config.json` 追加 `vivo_preload`（挂 `/factory`，只读 ext4，`wait,first_stage_mount,nofail`）；
   - 新增 `vendor/etc/soc1/{cpu_freq,cpu_type,core_num,user_cpu_freq}`（`4320000` / `8750` / `8` / `4.32`），在 `module/config.json` 追加 `/sys/devices/soc1 -> /mnt/vendorpatch/vendor/etc/soc1` 目录重定向，并确认交付 `external` 模块集不含 `kernelsu`；
   - 更新 `vendor/etc/init/cph_pd2454_setup.rc` 与 `vendor/bin/cph_pd2454_setup.sh`：在 `on post-fs-data` 通过 `exec_start` 同步将 `/factory` 一次性复制至原生可写 `/data/preload`（带 `.cdh_synced` 幂等标记与 `/data/yzfswj/another` 符号链接）并启用 6 GiB `zram0`；开机阶段跳过 OOBE、停用 `com.vivo.vivo3rdalgoservice`、拉起桌面并启用蓝牙/NFC/蜂窝数据；
   - 更新 `vendor/etc/cdh_nn_placeholders.txt` 移除 `IVASAlgoProvider/default`；新增 `vendor/sepolicy/vendor_sepolicy_rules.cil` 放行 `system_app` 读 `vendor_configs_file`、`cameraserver` 读 `proc_stat` 并条件 `dontaudit` 缺失原厂私域探测。

## 五、验证

| 验收项 | 实测结果 |
| :--- | :--- |
| 单元测试 | `go test ./stages/01_unpack ./stages/02_prepare ./internal/device` 全部通过 |
| 交付盘集 SHA-256 | `vda.img`（15.59 GiB，含 2.39 GiB `vivo_preload`）：`9bae4161e07e2ba35986848ce15fb3ac38f399a7e1f5fe4e4af654dfdf254c86`；`patch.img`（384.0 MiB）：`e4f4f012d5e810a47bce4b8afeb3cd51c0c4d21c3ee43a1412ce34e9903671ad` |
| 安全与交付洁净度 | `SELinux=Enforcing`，`lsmod \| grep -c kernelsu = 0`，`crash_lines = 0`，`restarting_services = 0` |
| 预装应用与原生库 | `preload_installed: 38/38`（总包数 `401 -> 439`）；高德 `lib/arm64` 解压 **69** 个 `.so` 进入 `NewMapActivity`、WPS 解压 **41** 个 `.so` 进入主界面、支付宝解压 **195** 个 `.so`，抖音/智慧生活正常启动零闪退 |
| 真机规格与内存/ZRAM | `16GB+1TB` 零倒挂（`MemTotal: 15594244 kB > MemAvailable: 11658596 kB`）、6 GiB `zram0`（`6291452 kB`）、`/data/user/0` `982G`；关于手机显示 `4.32GHz 骁龙®8至尊版移动平台 八核` |
| 电池 / 蓝牙 / NFC | 6000 mAh 未插电 84%（`AC/USB/Wireless=false`, `status=3`, `Charge counter=5048267`）；蓝牙冷启自动 `ON`（`vivo X200 Ultra`）；NFC `/api/nfc/tap` + `remove` `ok: true`（`apduCount=43`） |
| Wi-Fi 与纯蜂窝双 PDN | Wi-Fi `ping 223.5.5.5` `0%` 丢包（`avg 0.801 ms`）；纯蜂窝（`wlan0 DOWN`，`ccmni0` + `ccmni1 100.64.155.15/24`）`ping -c 4 223.5.5.5` `0%` 丢包（`avg 0.737 ms`） |
| 相机与 V4L2 硬编硬解 | 标准 Camera2 前/后摄真彩色预览、拍照、1080×1906 H.264 录像（`c2.v4l2.avc.encoder` / `decoder`）与退桌面 `CDCM_PAUSE` 冻结（`framesSent: 643 -> 643`）全部通过 |
| 静置 CPU | `789% idle / 800%`（空闲率 **98.6%**） |

## 六、遗留

1. **原厂 `VivoCamera` 预览仍受 `#313` 闭源算法能力表约束**：补齐 772 项 Vendor Tags 后已消除闪退并完整渲染取景器 UI 及 `CONNECT device 0`，但仍受闭源 `libvivo.vas.interface.so` 异步能力表回调阻塞（停留在 `UNCONFIGURED`）；标准 Android Camera2 全链路已 100% 验证通过。
2. **首次冷启同步 `/factory -> /data/preload` 耗时约 4~6 秒并占用约 3.4 GiB `/data` 空间**：因云机 `/data` 启用 `casefold` 不支持直接作为 `overlayfs` `upperdir`，采用一次性复制加 `.cdh_synced` 幂等标记确保 23 个带压缩 `.so` 的第三方大包 100% 正常解压运行；二次重启零拷贝开销。
