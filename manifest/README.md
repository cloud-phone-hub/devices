# devices/manifest 设备数据库与规则目录规范

`devices/manifest/` 是所有机型配置与公共兼容规则的唯一真相源，按职责分为三张机型数据表与两层公共规则目录，便于多电脑通过 Git 协作与合并：

- `devices/<brand>/<device>.json`：设备表（`devices`），每台设备 1 个 JSON 文件；真机档案严格按所属 Android 大版本存放在 `devices/<brand>/<device>/android<N>/device-profile.{json,md}`（不再在机型根目录保留共享副本，且每次反补仅对齐其对应版本的 `configs/.../<device>-android<N>/` 与 `vendor`）
- `configs/<brand>/<device>/<name>/config.json`：配置模版表（`configs`），每套代际配置 1 个目录（只存**单机独有**配置；身份 `config.json` + 各步骤子目录，见「按 pipeline 步骤拆分的目录布局」）
- `versions/<brand>/<device>/<buildId>/config.json`：版本表（`versions`），每个 ROM 版本 1 个目录（身份 `config.json` + 被覆盖步骤的子目录，见「版本表的目录布局」）
- `profiles/<id>/`：构建期公共兼容层（`common`、芯片平台 `mtk`/`qti`/`unisoc`、品牌 `oplus`/`honor`/`tcl`/`asus`），由 `09_build_vendor` 在构建期按 `(brand, official, platform, soc)` 动态叠加，**不再由 `02_prepare` 拷贝到单机目录**
- `catalog/`：引擎通用数据目录（动态分区/预装扫描探针 `unpack_probe.json`、AI 规格提示模板 `templates/ai_profile/prompt_schema.md`）
- `prepare_catalog.json`：`02_prepare` 建档期品牌归组、可读型号、刷新率白名单、传感器 payload、品牌默认属性与 ELF32 候选表（与 `stages/02_prepare/prepare_catalog_default.json` 保持同步）

---

## 设备表 (`devices/<brand>/<device>.json`)
* 设备ID `id`
* 官方 `official`
    * 例如，小米，vivo，OPPO，荣耀
* 品牌 `brand`
    * 例如，`xiaomi`，`redmi`，`poco`，`honor`
* 机型 `model`
    * 例如，`Xiaomi 17 Pro Max`，`Honor Magic7 RSR`
* 设备 `device`
    * 例如，`gold`，`popsicle`，`sun`
* 平台 `platform`
    * 例如，`qcom`, `mtk`, `tensor`, `kirin`
* 分辨率 `resolution`
    * 例如，`1920x1080`, `2400x1080`, `1280x2800`
* 屏幕大小 `inch`
    * 例如，`70x155`, `73x159`
* 屏幕密度 `density`
    * 例如，`400`, `560`
* cpu核心 `smp`
    * 默认8核
* 内存 `memory`
    * `[8192]`
* 存储 `storage`
    * `[128000, 256000]`
* 扩展信息 `extra`
    * `board`、`cmdline`、`skuCombinations`（`hostHvc` 由程序默认开启，不再在设备清单声明；随版本变化的 `verified-boot-hash` 与 `baseband-version` 归属 `configs/.../vda/config.json`，版本差异覆写见 `versions/.../vda/config.json`）

---

## 配置模版表 (`configs/<brand>/<device>/<name>/config.json`)
统筹同机型在同代际（`deviceId + androidVersion`）下可跨多个 ROM 版本复用的公共构建配置模版。

* 模版ID `id`
* 设备ID `deviceId`：关联设备表 `devices(id)`
* 模版名称 `name`：如 `popsicle-android16`、`gold-android15`、`sun-android15`
* 安卓版本 `androidVersion`：如 `"16"`
* lineage `lineageVersion`：如 `"lineage-23.2"`
* `unpack` 公共解压分区配方
    * `official` 官方包分区集合，支持 `"cust.img:userdata.img"` 从后者解压出前者
    * `lineage` 底包分区集合，如 `["vendor_a.img", "vendor_dlkm_a.img"]`
* `buildModules` 模块与路径重定向对象，例如：
    ```json
    "redirect": [
        {"type": "dir", "from": "/vendor/etc", "to": "/mnt/vendorpatch/vendor/etc"},
        {"type": "dir", "from": "/vendor/bin", "to": "/mnt/vendorpatch/vendor/bin"},
        {"type": "dir", "from": "/vendor/lib", "to": "/mnt/vendorpatch/vendor/lib"},
        {"type": "dir", "from": "/vendor/lib64", "to": "/mnt/vendorpatch/vendor/lib64"},
        {"type": "file", "from": "/vendor/build.prop", "to": "/mnt/vendorpatch/vendor/build.prop"},
        {"type": "file", "from": "/vendor/ueventd.rc", "to": "/mnt/vendorpatch/vendor/ueventd.rc"},
        {"type": "dir", "from": "/vendor_dlkm/lib", "to": "/mnt/vendorpatch/vendor_dlkm/lib"},
        {"type": "file", "from": "/odm", "to": "/odm"},
        {"type": "dir", "from": "/odm", "to": "/mnt/vendorpatch/odm"},
        {"type": "file", "from": "/system/bin/update_verifier", "to": "/mnt/vendorpatch/system/bin/update_verifier", "abi": "arm64-only"}
    ],
    "external": ["cdh_redirect", "device_info", "input_identity", "virtio_media"]
    ```
    * `redirect[].abi`（可选）：按构建 ABI 模式条件过滤重定向条目，支持 `"arm64-only"` / `"arm64+arm32"` / `"all"`（缺省始终生效）。
    * `input_identity` 输入设备身份段（`input_identity` 模块**必需、无缺省**）：声明该机型全部内核侧输入设备，08 按 `from-manifest=input-devices` 渲染成 `/lib/modules/cdh_input_identity.devices`，模块加载时读取解析注册。能力码（`keys`/`switches`/`msc`/`abs.axis`）接受名称或整数（名称经构建期 Go 转码）；`bus/vendor/product/version` 用十进制数字（缺省 0）；`devices` 可空数组，`aligns`/`touch_major`/`goodix_fp` 可缺省。与 `modules.input`（QEMU 侧身份）合起来覆盖全部输入设备。例如：
    ```json
    "input_identity": {
      "touch_major": true, "goodix_fp": true,
      "devices": [
        {"name": "uinput-fpc", "bus": 6, "vendor": 1638, "product": 2184, "version": 0,
         "keys": ["KEY_UP","KEY_LEFT","KEY_RIGHT","KEY_DOWN"],
         "abs": [{"axis":"ABS_Z","min":0,"max":255,"fuzz":0,"flat":0}]}
      ],
      "aligns": [{"name": "mtk-kpd", "keys": ["KEY_VOLUMEDOWN"]}]
    }
    ```
* `buildVendorBoot`
    * `fstab` 要将 lineage `vendor_boot` 里的 fstab 的后缀改名到指定的名称（如 `"canoe"`）
* `buildOdm`
    * `img` 镜像名称（如 `"odm_a.img"`）
    * `buildProp` `build.prop` 的路径（如 `"/etc/build.prop"`）
    * `build-prop-sets` 要修改的属性集合 `{}`
    * `build-prop-unsets` 要删除的属性集合 `[]`
    * `files` 声明式文件增删/改写规则（支持 `from`/`mode`/`source`/`target`/`optional`）
    * `fileTrees` odm 下的静态文件 `{}`
* `buildVendor`
    * `hardware` 要集成的硬件 HAL 列表
    * `compat-profiles`（可选）显式增删公共兼容层（如 `["-mtk"]` 禁用自动匹配的 `mtk`，`["oplus"]` 强制启用 `oplus`）
    * `files` 单机独有的增加/替换/清理规则（跨机型公共 `files` 统一放 `profiles/<id>/profile.json`，不得重复写进单机）
    * `build-prop-sets` 要修改的公共属性集合 `{}`（不含随包变化的 `ro.vendor.boot_security_patch`）
    * `build-prop-unsets` 要删除的属性集合 `[]`
    * `selinux-labels` 配置 key 路径的 value 标签 `{}`
    * `fileTrees` vendor 下的静态文件 `{}`
    * `sepolicy` 单机独有的 SELinux 规则文件 `{}`（跨机型公共规则统一放 `profiles/<id>/sepolicy/`，不得复制到单机）
* 内核（`buildKernel`）**不归模版**：内核跟着 ROM 版本走，每个版本的 `kernel/config.json` 自带，见下方「版本表」
* `buildVendorDlkm`：模版基线 `vendor_dlkm` `/etc/build.prop` 校验信息（若某 ROM 版本有差异，在 `versions.overrides.buildVendorDlkm` 中覆盖）
* `buildPatch`
    * 载体打包配置（旧 `vendor-cil-rewrite` 已废弃并在构建期报错拦截，策略修补一律改用 `sepolicy/` 声明式规则）
* `buildSuper`
    * `images` 集合：如果不是 `super.img` 需要将里面的集合打包成 `super.img`
* `buildVda`
    * `partitions` 数组：将里面的对象追加到 vda 镜像

### 按 pipeline 步骤拆分的目录布局

配置模版一律按代际目录存放：每份配置占一个目录 `configs/<brand>/<device>/<name>/`，
身份字段（`id`/`deviceId`/`name`/`androidVersion`/`lineageVersion`/`extra`/`updatedAt`）
就在该目录的 `config.json`，其余各步骤写入同目录下的子目录：

```
configs/google/oriole/
├── oriole-android16/
│   ├── config.json          # 身份字段（这条配置的记录本体）
│   ├── module/config.json   # buildModules
│   ├── vendor/config.json   # buildVendor（除 fileTrees / sepolicy）
│   ├── vendor/etc/...       # buildVendor.fileTrees，按目标路径铺成真实文件
│   ├── vendor/sepolicy/...  # buildVendor.sepolicy
│   ├── hardware/config.json # buildVendor.hardware（HAL 清单）
│   └── ...
└── oriole-android17/
```

| 子目录 | 配置键 | file-map 字段（铺成真实文件） |
| --- | --- | --- |
| `unpack/` | `unpack` | — |
| `module/` | `buildModules` | — |
| `vendor_boot/` | `buildVendorBoot` | — |
| `odm/` | `buildOdm` | `fileTrees` → `odm/<目标路径>` |
| `vendor/` | `buildVendor` | `fileTrees` → `vendor/<目标路径>`；`sepolicy` → `vendor/sepolicy/<文件名>` |
| `vendor_dlkm/` | `buildVendorDlkm` | — |
| `patch/` | `buildPatch` | — |
| `super/` | `buildSuper` | — |
| `vda/` | `buildVda` | — |
| `hardware/` | `buildVendor.hardware`（迁出存放） | — |

* 除身份文件外，每个子目录里的 `config.json` 是该步骤除 file-map 字段外剩下的字段，
  **不是**一条配置记录；读取时按表合并回记录，写回时各回各的子目录。
* file-map 字段（`fileTrees`/`sepolicy`）在磁盘上就是真实文件，按声明的目标路径摆放，
  可以直接编辑与 diff；`config.json` 里不再保留这两个字段。
* `hardware/config.json` 装的是 `{"hardware": [...]}`，即原本住在 `buildVendor` 里的 HAL 清单；
  读时并回 `buildVendor.hardware`，`vendor/config.json` 里不再保留这一段。
* 步骤根目录按**配置**（而不是按设备）划分：同一机型多代际各有各的 `<name>/`
  （如 `google/oriole/` 下的 `oriole-android14/`、`oriole-android15/` …），互不干扰；
  删除/改名一份配置只清理它自己的目录。
* 步骤根目录里没出现的步骤目录就表示该步骤为空（等同 `{}`）；`prepare/`、`boot/` 是预留目录。
* 模版**不建** `kernel/`：内核归版本表，若旧清单里还留着该目录，读取时忽略、写回时删除。

---

## 版本表 (`versions/<brand>/<device>/<buildId>/config.json`)
仅存储具体 ROM 刷机包的实测身份元数据、所绑定的配置模版外键 `configId`，以及针对 `configs` 任意步骤的版本差异覆盖 `overrides`。

* `id`：版本ID
* `buildId`：例如 `16-OS3.0.319.0.WPBCNXM`、`16-OS4.0.5.0.XPBCN`
* `deviceId`：关联设备表 `devices(id)`
* `configId`：关联配置模版表 `configs(id)`
* `osVersion`：厂商 OS 版本号，如 `OS4.0.5.0.XPBCN`
* `buildDate`：ROM 的编译日期 `ro.vendor.build.date.utc` (`yyyyMMdd`)
* `securityPatch`：ROM 的安全补丁日期 `ro.vendor.build.security_patch`（如 `2026-10-01`，合成基线时自动注入 `vendor.build-prop-sets["ro.vendor.boot_security_patch"]`）
* `factoryTgz`：官方刷机包文件名
* `factoryDir`：官方刷机包解包目录名（可选）
* `overrides`：该版本相对 `configs` 模版各构建步骤（`unpack` / `buildKernel` / `buildModules` / `buildVendorBoot` / `buildOdm` / `buildVendor` / `buildVendorDlkm` / `buildPatch` / `buildSuper` / `buildVda`）的差异覆盖（默认 `{}`，支持按阶段对 Map 键值覆盖/`null` 剔除、对数组 `{"add":[...],"remove":[...]}` 增删或直接替换）；属于某个步骤的键拆在同名目录的 `<步骤>/config.json`，身份文件里只留不属于任何步骤的键；`buildKernel` 例外——模版不承载内核，版本里的那份就是完整内容（不是差异）
* `extra`：版本级补充信息（如 `comment`、`partitionAndroidVersions`）；`osVersion` / `securityPatch` 只存顶层字段，不再往 `extra` 里拷一份；`baseband-version` / `verified-boot-hash` 归属 `vda/config.json`（读侧仅为旧记录保留回退）

---

### 版本表的目录布局

版本与配置模版同一套拆分规则：每个 ROM 版本占一个目录
`versions/<brand>/<device>/<buildId>/`，身份字段在 `config.json`，被覆盖的步骤各占一个子目录；
**没覆盖的步骤不建目录**（完全跟随 `configs` 模版）。

```
versions/redmi/gold/
├── 15-OS3.0.10.0.VNQCNXM/
│   ├── config.json            # 身份与实测项，没有其它步骤覆盖
│   └── kernel/config.json     # 这个 ROM 的内核：{"uname": "Linux localhost 6.6.89-…", "version": "6.6"}
└── 15-OS3.0.11.0.VNQCNXM/
    ├── config.json            # 身份与实测项（overrides 为空）
    └── kernel/config.json     # 本版本内核：{"uname": "Linux localhost 6.6.118-…", "version": "6.6"}
```

* 子目录名与 `configs` 表一一对应（`vendor/` = `overrides.buildVendor`、
  `vendor_dlkm/` = `overrides.buildVendorDlkm` …），目录里的 `config.json` 就是该步骤的
  覆盖对象，**不是**一条版本记录；
* `kernel/config.json` 是例外：内核归版本，**每个版本都必须有**，内容为该 ROM 的内核线
  （`version` 如 `"6.6"`）与 `uname`（`Linux version …` 横幅拼出的整行）；02 prepare 从官方
  `boot.img` 实测后直接写入，不需要人工维护；
* file-map 型覆盖（如 `buildVendor.fileTrees` / `sepolicy`）同样铺成真实文件，
  想给某个 ROM 版本单独换一个 vendor 文件，直接放进 `<buildId>/vendor/<目标路径>`；
* 读取时把各步骤子目录并回 `overrides` 再叠加到模版上，写回时各回各的子目录；
  覆盖被撤掉时对应子目录一并删掉。
* **合并口径（pipeline 每阶段都用这一份）**：`configs` 打底，`versions` 覆盖——
  对象按 key 递归合并（同名 key 以版本为准，对象继续往下合，值写 `null` 表示删掉该 key）；
  `fileTrees` / `sepolicy` 这类「目标路径 → 内容」的文件表按路径逐文件合并：**版本里有同名文件就覆盖，
  没有就沿用模版**；数组整体替换，或写 `{"add": [...], "remove": [...]}` 做增删。
  阶段不直接读 `configs` / `versions` 目录，只消费合并后的结果（DB 读回、`manifest.Load`
  内存合成、`device.LoadView` 设备视图、`device.LookupStatic` 定位静态文件都已合并）。

---

## 新版本 ROM 就近匹配与合并规则
1. **就近选择配置模版（`ResolveNearestConfig`）**：
   * 优先匹配同 `deviceId` 下 `androidVersion` 相同的 `configs` 模版；
   * 若同代存在多个候选模版，依次按：① 关联版本的 `osVersion` 语义数字向量距离最近；② `buildDate` 时间差最小进行排序；
   * 若该设备首次跨 Android 大版本升级（尚无对应代际模版），则以最近一代模版为蓝本克隆派生新模版（自动更新 `androidVersion` 与 `lineageVersion`）。
2. **合成有效版本配置（`ResolveEffectiveVersion`）**：
   * 以 `configs` 模版的全部 10 个步骤为基底，注入 `versions` 的 `factoryTgz`、`factoryDir`、`securityPatch`（写入 `vendor.build-prop-sets["ro.vendor.boot_security_patch"]`），最后按步骤叠加 `versions.overrides`。构建期**不再物化工作区**：各阶段用 `db://<brand>/<device>/<buildID>` 选择器从三表内存合成清单（`manifest.Load`）、合成设备视图（`device.LoadView`），静态树（`vendor`/`sepolicy`/`odm`）按「版本覆盖、配置打底」直接读 `versions/<brand>/<device>/<buildID>/` 与 `configs/<brand>/<device>/<配置>/` 下的真实文件（`device.SubRoots` / `device.LookupStatic`），供 `03` ~ `13` 消费。

---

## 构建期公共兼容层 (`profiles/<id>/`)

`profiles/` 承载跨机型复用的构建期兼容规则，避免在 40+ 份 `configs/*/*/*/vendor/` 中反复拷贝副本，也避免把品牌/平台规则硬编码回 Go 代码：

```
devices/manifest/profiles/
├── common/   # 全机型通用（e2fs/fsck SELinux、cdh-mediaserver、compatLibs、baseHalConflicts、mapperSuffixHints 等）
├── mtk/      # 联发科平台（bootanim / audio_vendor_parameter_parser / netdiag_socket / hwc_repaint_fmt / dropFiles）
├── qti/      # 高通平台扩展入口
├── unisoc/   # 展锐平台（miscdata HAL 取件与条件 SELinux、TEE 权限裁剪）
├── oplus/    # 欧加系 OPPO/OnePlus/realme（displaycolorfeature 条件 SELinux）
├── honor/    # 荣耀 MagicOS（hwfactoryinterface 取件与条件 SELinux、私有 NFC service_contexts）
├── tcl/      # TCL（default_feature_config / product_dynamic_feature_config 官方取件）
└── asus/     # 华硕（相机 property_contexts 条件映射）
```

### 匹配、叠加与覆写规则

1. **自动匹配与优先级**：`09_build_vendor` 启动时调用 `device.LoadCompatProfiles` + `device.MatchCompatProfiles`，按 `always`（`common` 恒排第一）及 `brands` / `officials` / `platforms` / `socManufacturers` / `devices` 自动匹配，并打印 `公共兼容层: common, ...`。
2. **四层 SELinux 叠加顺序**：
   1. 公共兼容层 `devices/manifest/profiles/<matched>/sepolicy/`；
   2. HAL 模块基础层 `devices/hardware/<module>/sepolicy/`；
   3. HAL 模块变体层 `devices/hardware/<module>/variants/<variant>/sepolicy/`；
   4. 机型/版本静态层 `configs/.../vendor/sepolicy/` → `versions/.../vendor/sepolicy/`（最后写入，拥有最高优先级）。
3. **`files` 合并去重**：`profiles/<id>/profile.json` 中的 `files` 由 `09_build_vendor` 按 `source -> target` 去重并入 `plan.FileOps`，单机 `configs` / `versions` 显式声明的条目优先。
4. **单机显式开关**：若某台机型与平台/品牌公共层冲突，可在其 `vendor/config.json` 配置 `"compat-profiles": ["-mtk"]` 禁用指定 profile，或写 `"compat-profiles": ["oplus"]` 强制启用。

### 编写与维护守则（防回归红线）

- **单机与公共层严格分离**：`profiles/` 只放跨机型共性规则；`configs/*/*/*/vendor/` 只留单机独有规则，严禁把 `profiles/` 内容复制回单机目录。
- **所有公共规则必须带安全守卫**：
  - `sepolicy/*.{cil,rules}` 必须使用条件指令（`@when-file` / `@when-declared` / `@when-any-declared` / `@when-not-declared` / `@when-not-contains`），并保证 `@when-*` 与 `@end` 严格配对（由 `TestAllRepoConditionalSepolicyRuleFilesBalanced` 全仓扫描守护）；
  - `propOverrides` 仅对已有属性改写时必须设 `"whenPresent": true`；
  - `files` 官方取件必须设 `"optional": true`，官方固件无此文件时静默跳过；
  - 修改平台/品牌 `profiles/` 属于全平台级变更，提交前需评估对同平台已过测机型的影响，并运行 `go test ./internal/device/... ./stages/09_build_vendor/...`。

---

## 数据目录 (`catalog/`)

- `catalog/unpack_probe.json`：共享的动态分区名表（`01_unpack` 识别扁平动态分区、`12_pack_super` 识别 super 动态分区，`flatExclude` 区分小米物理 `cust.img`）与三星预装分区白名单；
- `catalog/templates/ai_profile/prompt_schema.md`：`02_prepare` 生成 AI 规格采集提示词的共享模板。


