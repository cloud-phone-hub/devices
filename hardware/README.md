# devices/hardware — 统一虚拟 HAL 源码与模块配置树

本目录统一承载所有 AIDL 与 HIDL 虚拟 HAL 模块的构建配置、源码、静态树与 SELinux 策略片段，采用与 `devices/modules/<mod>/module.json` 一致的「一模块一目录」组织方式。

## 目录约定

```text
devices/hardware/
├── common/                       # 公共编译期垫片（bionic / libcxx / ndk-binder / platform-shim，不含 module.json）
└── <module>/                     # 每个 HAL 模块独立目录（如 android.hardware.wifi）
    ├── module.json               # 基础构建配置（Android 15 基线）
    ├── android<ver>.json         # 可选：指定 Android 版本覆盖配置（android13 / android14 / android16 / android17）
    ├── src/                      # 主实现源码（通常为 AIDL；纯 HIDL 模块如 graphics.composer 直接放此处）
    ├── vendor/                   # 静态注入树（init .rc / VINTF fragment，发布至产物根）
    ├── sepolicy/                 # 模块级 SELinux 规则片段
    ├── variants/<variant>/       # 可选：厂商变体专属源码、静态树与 sepolicy
    └── hidl/                     # 可选：双栈模块的独立 HIDL 实现（含 src/、vendor/、sepolicy/ 等，由 "sourceSubdir": "hidl" 指定）
```

## 双栈模块（含 `hidl/` 子目录）

以下 10 个模块在 Android 13（或 `media.v412@hidl` 变体）使用独立 HIDL 实现，源码与静态树隔离在各自 `hidl/` 子目录下；`android.hardware.graphics.composer` 为纯 HIDL 模块，直接位于模块根目录：

- `android.hardware.audio`
- `android.hardware.bluetooth`
- `android.hardware.boot`
- `android.hardware.confirmationui`
- `android.hardware.fastboot`
- `android.hardware.media`
- `android.hardware.media.v412`
- `android.hardware.secure_element`
- `android.hardware.thermal`
- `android.hardware.wifi`
