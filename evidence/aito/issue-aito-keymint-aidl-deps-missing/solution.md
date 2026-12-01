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
