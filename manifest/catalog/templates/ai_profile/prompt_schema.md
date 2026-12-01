# 云机真机画像（DeviceProfile）通用对标规范

请严格基于当前机型的固件实测事实（build.prop / DTB / VINTF / vendor/etc）与官方硬件规格输出完整 JSON：

1. **禁止照抄其他机型标识**：严禁复用参考示例或历史机型（如 `mt6833` / `gold` / `swtp` / `MTK_MNLD`）的芯片、传感器、热区、触控或指纹驱动名。
2. **必须按当前机型平台准确填写**：
   - `display`：分辨率、物理尺寸（mm）、DPI、EDID 厂商 PnP ID、刷新率档位；
   - `gpu`：真实 GPU 型号、GL/Vulkan 驱动版本串与扩展集合（过滤桌面端不安全扩展）；
   - `cpu`：与 DTB/power_profile 实测一致的核簇拓扑与 OPP 频点；
   - `sensors`：与本机硬件对应的加速度计/陀螺仪/磁力计/光感/距感芯片型号与量程；
   - `batteryAndConnectivity`：电池额定容量（mAh）、基带版本、Widevine SystemID、5G/NFC/Wi-Fi 能力；
   - `inputIdentity`：本机实际触控 IC、电源/音量按键、耳机插孔与指纹输入设备。
3. **必备 `vendor/etc` 配置维度**：
   `audio_config.xml`、`primary_audio_policy_configuration.xml`、`audio_effects_descriptors.xml`、`media_config.xml`、`sensors_config.xml`、`battery_config.xml`、`thermal_config.xml`、`gnss_config.xml`、`light_config.xml`、`vibrator_config.xml`、`wifi_config.xml`。
4. **不确定项原则**：固件已实测的客观值（分辨率、SDK、内核、基带、CPU 频点）不可篡改；未实测项填合理真机规格而非 `"unknown"` 占位符。
