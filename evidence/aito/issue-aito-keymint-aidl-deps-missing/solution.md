# aito：08 构建因 keymint AIDL 依赖未落盘中断，补齐后续建到盘集发布

- 日期：2026-12-01
- 机型：motorola/aito `16-W1UCS36H.96-35-8-9-20260801`（Motorola Razr 2024 / mt6878）
- 相关条目：本条只涉及构建链（08→13），不涉及运行态；运行态见 #350/#389/#390

## 1. 问题

整机构建在 `[8/13] build_hardware` 停下，13 个阶段里 1/2/7 通过、3 复用缓存、4/5/6 跳过，8 失败后 9~13 全部 `skipped`：

```
构建模块 android.hardware.keymint 失败: 依赖缺失：
  - AIDL 未就绪: /Volumes/work/cloud-phone-hub/out/devices/hal/android14/aosp/aidl/keymint
  先运行：cdh-vendor deps keymint --android 14
```

`build.log` 在 `--> android.hardware.keymint（aidl）` 处截断，同阶段其余 22 个 HAL 均打印
`[skip] …产物与源码指纹一致`。

## 2. 根因

08 对 HAL 是「指纹一致就跳过」，keymint 此前一直命中缓存、从未在本机真正编译过，所以它的 AIDL
依赖（`out/devices/hal/android14/aosp/aidl/keymint`）从来没有被拉取。2026-12-01 05:42 该模块的
源码/配置指纹发生变化（`out/devices/vendor/hal-src/android14/android.hardware.keymint@default.sha256`
被重写），08 判定「指纹不一致」转为强制重编，编译第一步 `AIDL 代码生成` 找不到 keymint 的 4 个
`android.hardware.security.*` 接口定义，于是整阶段失败——不是镜像/清单问题，是「缓存命中掩盖了
未拉的依赖」这一典型空窗。

## 3. 证据

- `log-fail.txt`：失败报告原文（阶段状态表 + 错误原文 + 失败日志末 8 行）；
  完整失败上下文另存 `out/devices/tmp/aito-keymint-aidl-fail-20261201/`（`build.log` +
  Web 运行 `r_20261201_013434123` 的 `build-report.json`）。
- `log-pass.txt`：`vendor-deps --check keymint` 通过（4 包齐全）、续建时
  `[ok] android.hardware.keymint 构建完成`、`HAL 构建完成: 新编 1，复用 22，总计 23 个模块`、
  以及 09/11/12/13 的收尾行与盘集产物清单。

## 4. 改动

只补环境依赖，没有改任何仓库源码或清单：

1. `out/agent/dist/pipeline vendor-deps --android 14 keymint`
   → 落盘 `out/devices/hal/android14/aosp/aidl/keymint/`（560 KB，4 包：
   `android.hardware.security.{keymint,rkp,secureclock,sharedsecret}`）；
2. `pipeline device build "Motorola Razr 2024" --from build_hardware`
   从失败的阶段续建（1/2/3/7 的产物直接复用，不重跑 unpack/prepare/kernel/odm）。

## 5. 验证

2026-12-01 09:52 起跑、09:56:46 结束，退出码 0：

- 08：`keymint` 新编 1 个、复用 22 个，23 个模块齐全；
- 09/10/11：`vendor.img` 182,280,192 B、`vendor_dlkm.img` 14,200,832 B
  （sha256 `7313458b93bc`）、`patch.img` 生成；
- 12：官方 `super.img` 22.00 GiB 原样复制（sha256 `8001799c5bcc`），未改官方镜像；
- 13：发布 `out/devices/dist/motorola/aito/16-W1UCS36H.96-35-8-9-20260801/`
  —— `vda.img` 23.00 GiB、`patch.img` 384.0 MiB（sha256 `57d9a3f35742`）、
  `data.qcow2` 195.4 KiB（虚拟 214.23 GiB）、`device.json`、`vda-info.txt`；
  追加 `vendor_persist/protect_f/protect_s/nvdata/nvcfg` 5 个分区，主/备 GPT 重算并回读一致。

## 6. 遗留

- CLI 续建不落 `build-report.json`（默认报告只在 Web 运行里生成）；要留档报告需显式
  `--report <路径>`。
- 本次未对 23 GiB `vda.img` 做整盘 sha256 复核（只做了分区级回读校验与 `vda-info.txt` 记录）。
- keymint 指纹为何在 12-01 05:42 发生变化（`dist` 二进制重建 / `WorkspaceRoot` 口径）尚未收敛，
  参见 Web 运行 `r_20261201_013434123` 的诊断轨迹；若后续再出现「HAL 突然全量重编」，应先确认
  指纹口径是否被二进制版本带偏。

## 7. 续：运行态暴露的两处阶段顺序问题（同日 10:00–10:30）

续建只跑了 `--from build_hardware`，漏掉了 05/06，运行态因此连撞两个坑，均已在同一轮修掉：

1. **一直重启**：`vda.img` 里 `boot_*/vendor_boot_*` 仍是 lineage 底盘原版（通用 ramdisk），
   first-stage fstab 要求 `odm_a` 逻辑分区，而官方 `super.img` 没有该分区 →
   `init: DM_DEV_STATUS failed for odm_a` → `Failed to mount /odm` →
   `Failed to mount required partitions early` → `InitFatalReboot: signal 6`，15 次重启循环。
   修：补跑 `build_boot`（80 MiB）+ `build_vendor_boot`（21 MiB，注入合并后的
   `first_stage_ramdisk/system/etc/fstab.mt6878`）再重打 `pack_vda`，重启归零、odm 失败归零。
2. **卡开机 logo**：`vold: ReadDefaultFstab(): failed to find device default fstab` →
   `/data` 未挂载（只读）→ `zygote` 反复 `signal 6`。根因是 **09 早于 06 跑完**：
   09 步骤 9.6 需要 `vendor_boot/fstab.<board>` 缓存，缓存缺失时只告警
   `vendor/etc 不放入 fstab`，于是 `vendor.img` 里没有 `fstab.mt6878`。
   修：06 产出缓存后重跑 `--from build_vendor`（09 写入 `vendor/etc/fstab.mt6878`、
   重出 `vendor.img` 182,284,288 B、`patch.img` sha256 变 `3cc41805e1c2`、重打 vda），
   重启后 `vold: __mount(userdata,/data,f2fs)=0: Success`、`sys.boot_completed=1`、zygote 无崩溃。

**遗留（重要）**：`device build` 未强制「06 先于 09」的顺序约束——单独 `--from/--only` 续建时
05/06 被跳过不会报错，09 拿不到 fstab 缓存也只告警，问题要到设备启动才暴露。建议在 09 把
fstab 缓存缺失从 `[warn]` 升级为硬失败（或让 pack_vda 校验 `vendor.img` 内存在
`/etc/fstab.<board>`），避免同类「构建全绿、开机卡 logo」再次发生。
