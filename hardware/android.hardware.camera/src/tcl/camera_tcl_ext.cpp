// android.hardware.camera 的 tcl 变体（TCL UI 8.0 TctCamera 109 项零前缀碰撞 Vendor Tags +
// com.tct.config.caminfo.{cameraType,cameraId,numOfDevices,sensorId,subCameraIds,supportedSizes,previewSizes}）。
// 只在 --variant tcl（-DCDH_CAMERA_HAS_VENDOR_EXT=1 -DCDH_CAMERA_TCL=1）时编入。
#include "camera_vendor_ext.h"

#include <cstdlib>
#include <cstring>

namespace cdh::camera {
namespace {
#include "cdh_tcl_vendor_tags.inc"

// BaseFeatureConfig.getSupportedModeNames() 对主摄/前摄识别的通用镜头类型为 "Default"。
static constexpr uint8_t kTclDefaultCameraType[] = {'D', 'e', 'f', 'a',
                                                    'u', 'l', 't'};
} // namespace

void AppendVendorTagDescs(std::vector<Note13VendorTagDesc> *out) {
  for (const auto &d : kTclVendorTagDescs) {
    out->push_back(d);
  }
}

bool CollectExposedCameraTargets(const CameraTargetDefaults &,
                                 std::vector<const Note13CameraTarget *> *) {
  return false;
}

bool AppendVendorStaticMetadata(camera_metadata_t *metadata,
                                const Note13CameraTarget &target) {
  const int32_t camId =
      (target.id != nullptr) ? static_cast<int32_t>(std::atoi(target.id)) : 0;
  const int32_t numDevices = 2;
  const int32_t subCameraIds[] = {camId};
  const float eisCropRatio = 1.0f;
  const uint8_t zeroByte = 0;

  if (!AddMetaEntry(metadata, kTclCamInfoCameraTypeTag, kTclDefaultCameraType,
                    sizeof(kTclDefaultCameraType)) ||
      !AddMetaSingle(metadata, kTclCamInfoCameraIdTag, camId) ||
      !AddMetaSingle(metadata, kTclCamInfoNumOfDevicesTag, numDevices) ||
      !AddMetaSingle(metadata, kTclCamInfoSensorIdTag, camId) ||
      !AddMetaEntry(metadata, kTclCamInfoSubCameraIdsTag, subCameraIds, 1) ||
      !AddMetaSingle(metadata, kTclVideoEisCropRatioTag, eisCropRatio) ||
      !AddMetaSingle(metadata, kTclCropZoomAvailableTag, zeroByte) ||
      !AddMetaSingle(metadata, kTclApmAvailableTag, zeroByte) ||
      !AddMetaSingle(metadata, kTclFlashTorchCaptureTag, zeroByte)) {
    return false;
  }
  if (target.jpegSizes != nullptr && target.jpegSizeCount > 0) {
    if (!AddMetaEntry(metadata, kTclCamInfoSupportedSizesTag, target.jpegSizes,
                      target.jpegSizeCount * 2)) {
      return false;
    }
  }
  if (target.streamSizes != nullptr && target.streamSizeCount > 0) {
    if (!AddMetaEntry(metadata, kTclCamInfoPreviewSizesTag, target.streamSizes,
                      target.streamSizeCount * 2)) {
      return false;
    }
  }
  return true;
}

void AppendVendorCharacteristicKeys(std::vector<int32_t> *keys,
                                    const Note13CameraTarget &target) {
  keys->push_back(static_cast<int32_t>(kTclCamInfoCameraTypeTag));
  keys->push_back(static_cast<int32_t>(kTclCamInfoCameraIdTag));
  keys->push_back(static_cast<int32_t>(kTclCamInfoNumOfDevicesTag));
  keys->push_back(static_cast<int32_t>(kTclCamInfoSensorIdTag));
  keys->push_back(static_cast<int32_t>(kTclCamInfoSubCameraIdsTag));
  keys->push_back(static_cast<int32_t>(kTclVideoEisCropRatioTag));
  keys->push_back(static_cast<int32_t>(kTclCropZoomAvailableTag));
  keys->push_back(static_cast<int32_t>(kTclApmAvailableTag));
  keys->push_back(static_cast<int32_t>(kTclFlashTorchCaptureTag));
  if (target.jpegSizes != nullptr && target.jpegSizeCount > 0) {
    keys->push_back(static_cast<int32_t>(kTclCamInfoSupportedSizesTag));
  }
  if (target.streamSizes != nullptr && target.streamSizeCount > 0) {
    keys->push_back(static_cast<int32_t>(kTclCamInfoPreviewSizesTag));
  }
}

bool AppendVendorDefaultRequest(camera_metadata_t *,
                                const Note13CameraTarget &) {
  return true;
}

void RegisterVendorExtraServices() {}

} // namespace cdh::camera
