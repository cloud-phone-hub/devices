# devices/manifest/profiles — 构建期公共兼容层规范

本目录存放跨机型复用的构建期公共兼容规则，由 `09_build_vendor`（及 `07_build_odm`）在构建期按设备身份 `(brand, official, platform, socManufacturer, device)` 自动匹配并动态叠加，**单点维护、全局生效，不再由 `02_prepare` 拷贝到各机型目录**。

## 目录结构

每个子目录 `<id>/` 代表一个公共兼容层，包含 `profile.json` 与可选的 `sepolicy/` 目录：

| 目录 | 匹配范围 | 承载内容 |
| --- | --- | --- |
| `common/` | `always: true`（恒排首位） | 全机型通用规则：`e2fs`/`fsck` SELinux、`cdh-mediaserver` 上下文、条件 `propOverrides`、`prunePermissions`、特征自触发 `compatLibs`、`baseHalConflicts`、`mapperSuffixHints` |
| `mtk/` | 联发科平台（`mtk` / `mediatek`） | `mtkbootanimation`、`audio_vendor_parameter_parser`、`netdiag_socket` 条件 SELinux、`vendor.sf.hwc_repaint_fmt`、清理孤立 `android.hardware.media.c2-mediatek.rc` |
| `qti/` | 高通平台（`qcom` / `qti` / `qualcomm`） | 高通平台公共扩展入口 |
| `unisoc/` | 展锐平台（`unisoc` / `spreadtrum`） | `miscdata@1.0-service` 官方取件与条件 SELinux、`vendor.sprd.hardware.{ifaa,soter,tui}.xml` 裁剪 |
| `oplus/` | 欧加系（`oppo` / `oneplus` / `realme`） | `displaycolorfeature` 条件 SELinux 绑定 |
| `honor/` | 荣耀 MagicOS（`honor` / `荣耀`） | `hwfactoryinterface` 官方取件与条件 SELinux、私有 NFC `service_contexts` |
| `tcl/` | TCL 品牌（`tcl`） | `etc/default_feature_config.json`、`etc/product_dynamic_feature_config.json` 官方取件 |
| `asus/` | 华硕品牌（`asus`） | 相机属性上下文 `vendor_property_contexts.rules` |

## 编写与准入规则

1. **与单机配置严格分工**：
   - `profiles/` 只放跨多台同平台/同品牌机型成立的共性规则；
   - 单机独有规则（特定 NFC/相机/审计降噪/定制取件）留在 `devices/manifest/configs/<brand>/<device>/<cfg>/vendor/` 或 `versions/`，严禁把 `profiles/` 内容复制回单机目录。
2. **安全守卫铁律（防跨机型误伤与回归）**：
   - `sepolicy/vendor_sepolicy_rules.cil` 与 `vendor_*_contexts.rules` **必须**用条件指令（`@when-file`、`@when-declared`、`@when-any-declared`、`@when-not-declared`、`@when-not-contains`）包裹，且 `@when-*` 与 `@end` 严格配对；
   - `files` 官方取件必须带 `"optional": true`，官方固件不存在该文件时静默跳过；
   - `propOverrides` 仅对既有属性收口时必须带 `"whenPresent": true`，避免向无关机型注入多余属性；
   - 仅当某规则确定适用于该平台/品牌主流机型时才允许进入 `profiles/`；只针对单款机型的临时绕过留在单机 `configs/`。
3. **单机显式覆写 / 禁用**：
   - 当个别机型与某平台/品牌公共层冲突时，在该机型的 `vendor/config.json` 添加：
     ```json
     "compat-profiles": ["-mtk"]
     ```
     支持 `"-<id>"` 强制禁用自动匹配的 profile，或 `"<id>"` 强制启用指定 profile。
4. **叠加优先级**：
   - SELinux 四层顺序：`profiles` → `devices/hardware/<mod>/sepolicy` → `variants/<var>/sepolicy` → `configs/.../vendor/sepolicy` → `versions/.../vendor/sepolicy`（后写优先）；
   - `files` 按 `source -> target` 去重，单机 `configs`/`versions` 声明优先于 `profiles`。

## 修改后必做验证

```bash
cd agent/modules/pipeline
GOWORK=off TMPDIR=/Volumes/work/cloud-phone-hub/out/devices/tmp \
  go test ./internal/device/... ./stages/09_build_vendor/...
```

该测试包含 `TestAllRepoConditionalSepolicyRuleFilesBalanced`（全仓校验 `devices/hardware`、`devices/manifest/profiles`、`devices/manifest/configs` 所有条件 SELinux 文件的指令嵌套平衡）。变更平台/品牌 profile 前后，请同时评估对同平台已过测机型的回归影响。
