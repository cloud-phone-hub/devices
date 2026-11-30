// Copyright (c) 2025-2026 fei_cong(https://github.com/feicong/feicong-course)
#include "radio_config.h"

#include "radio_service.h"

#include <aidl/android/hardware/radio/RadioIndicationType.h>
#include <aidl/android/hardware/radio/config/BnRadioConfig.h>
#include <aidl/android/hardware/radio/config/IRadioConfigIndication.h>
#include <aidl/android/hardware/radio/config/IRadioConfigResponse.h>
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
#include <aidl/android/hardware/radio/config/MultipleEnabledProfilesMode.h>
#endif
#include <aidl/android/hardware/radio/config/PhoneCapability.h>
#include <aidl/android/hardware/radio/config/SimPortInfo.h>
#include <aidl/android/hardware/radio/config/SimSlotStatus.h>
#include <aidl/android/hardware/radio/config/SlotPortMapping.h>

#include <algorithm>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace cdh::radio {
namespace {

namespace config = ::aidl::android::hardware::radio::config;

std::vector<config::SimSlotStatus>
ToSimSlotStatus(const std::optional<Snapshot> &snapshot) {
  // 槽位状态按 v2 slots 上报：每槽独立 cardState/atr/eid/iccId。
  // 真机对齐：portActive=true 表示物理卡位在机（与是否插卡无关）；若置 false，
  // 框架 onGetSlotStatusDone 不填 mPhoneIdToSlotId，phone1 无槽映射，
  // MTK SMSVC checkAllIccIdReady 永远等不齐 → 订阅永不创建。
  std::vector<config::SimSlotStatus> slots;
  const std::vector<SlotSnapshot> &entries =
      snapshot.has_value() ? snapshot->slots
                           : std::vector<SlotSnapshot>{};
  if (!entries.empty()) {
    slots.reserve(entries.size());
    for (const SlotSnapshot &entry : entries) {
      const bool present = entry.sim.present;
      const bool embedded = present && entry.sim.embedded;
      slots.push_back(config::SimSlotStatus{
          .cardState = static_cast<int8_t>(present ? 1 : 0),
          .atr = present ? (embedded ? kEmbeddedSimAtr : kPhysicalSimAtr) : "",
          .eid = embedded ? entry.sim.eid : "",
          .portInfo = {config::SimPortInfo{
              .iccId = present ? entry.sim.identity.iccid : "",
              .logicalSlotId = entry.logical_slot_id,
              .portActive = true,
          }},
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
          .supportedMepMode = config::MultipleEnabledProfilesMode::NONE,
#endif
      });
    }
    return slots;
  }
  // v1 兼容：只有 slot 0 有数据，其余逻辑槽按未插卡上报。
  slots.reserve(kLogicalModemCount);
  const bool present = snapshot.has_value() && snapshot->sim.present;
  slots.push_back(config::SimSlotStatus{
      .cardState = static_cast<int8_t>(present ? 1 : 0),
      .atr = present ? kPhysicalSimAtr : "",
      .eid = "",
      .portInfo = {config::SimPortInfo{
          .iccId = snapshot.has_value() ? snapshot->sim.identity.iccid : "",
          .logicalSlotId = 0,
          .portActive = true,
      }},
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
      .supportedMepMode = config::MultipleEnabledProfilesMode::NONE,
#endif
  });
  for (std::int32_t slot = 1; slot < kLogicalModemCount; ++slot) {
    slots.push_back(config::SimSlotStatus{
        .cardState = 0,
        .atr = "",
        .eid = "",
        .portInfo = {config::SimPortInfo{
            .iccId = "",
            .logicalSlotId = slot,
            .portActive = true,
        }},
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
        .supportedMepMode = config::MultipleEnabledProfilesMode::NONE,
#endif
    });
  }
  return slots;
}

class RadioConfig final : public config::BnRadioConfig,
                          private RadioServiceState {
public:
  RadioConfig(Channel &channel, StateStore &state_store)
      : RadioServiceState(channel, state_store),
        observer_(state_store, [this](const Snapshot &snapshot) {
          const auto indication = callbacks_.IndicationCallback();
          if (indication != nullptr) {
            indication->simSlotsStatusChanged(
                aidl_radio::RadioIndicationType::UNSOLICITED,
                ToSimSlotStatus(snapshot));
          }
        }) {}

  ::ndk::ScopedAStatus getHalDeviceCapabilities(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getHalDeviceCapabilitiesResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), false);
  }

  ::ndk::ScopedAStatus getNumOfLiveModems(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getNumOfLiveModemsResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        static_cast<int8_t>(kLogicalModemCount));
  }

  ::ndk::ScopedAStatus getPhoneCapability(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    // dsds：两个逻辑 modem（逻辑槽 0/1），数据/语音各只允许一路活跃。
    // logicalModemIds 是 AIDL byte[]（std::vector<uint8_t>）。
    std::vector<uint8_t> logical_modem_ids;
    for (std::int32_t slot = 0; slot < kLogicalModemCount; ++slot)
      logical_modem_ids.push_back(static_cast<uint8_t>(slot));
    config::PhoneCapability capability{
        .maxActiveData = 1,
        .maxActiveInternetData = 1,
        .isInternetLingeringSupported = false,
        .logicalModemIds = std::move(logical_modem_ids),
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 15
        .maxActiveVoice = 1,
#endif
    };
    return response->getPhoneCapabilityResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), capability);
  }

  ::ndk::ScopedAStatus getSimSlotsStatus(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = FullState();
    return response->getSimSlotsStatusResponse(
        ResponseInfo(serial, snapshot.has_value()
                                 ? aidl_radio::RadioError::NONE
                                 : aidl_radio::RadioError::RADIO_NOT_AVAILABLE),
        ToSimSlotStatus(snapshot));
  }

  ::ndk::ScopedAStatus setNumOfLiveModems(int32_t serial,
                                          int8_t count) override {
    const bool valid = count >= 1 && count <= kLogicalModemCount;
    return RespondSimple(
        callbacks_.ResponseCallback(), serial,
        valid ? aidl_radio::RadioError::NONE
              : aidl_radio::RadioError::INVALID_ARGUMENTS,
        &config::IRadioConfigResponse::setNumOfLiveModemsResponse);
  }

  ::ndk::ScopedAStatus setPreferredDataModem(int32_t serial,
                                             int8_t modem_id) override {
    const bool valid = modem_id >= 0 && modem_id < kLogicalModemCount;
    return RespondSimple(
        callbacks_.ResponseCallback(), serial,
        valid ? aidl_radio::RadioError::NONE
              : aidl_radio::RadioError::INVALID_ARGUMENTS,
        &config::IRadioConfigResponse::setPreferredDataModemResponse);
  }

  ::ndk::ScopedAStatus setResponseFunctions(
      const std::shared_ptr<config::IRadioConfigResponse> &response,
      const std::shared_ptr<config::IRadioConfigIndication> &indication)
      override {
    if (response == nullptr || indication == nullptr) {
      return ::ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    }
    callbacks_.Set(response, indication);
    const auto snapshot = FullState();
    if (snapshot.has_value()) {
      auto status = indication->simSlotsStatusChanged(
          aidl_radio::RadioIndicationType::UNSOLICITED,
          ToSimSlotStatus(snapshot));
      if (!status.isOk())
        return status;
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 15
      return indication->onSimultaneousCallingSupportChanged({0});
#endif
    }
    return ::ndk::ScopedAStatus::ok();
  }

  ::ndk::ScopedAStatus setSimSlotsMapping(
      int32_t serial,
      const std::vector<config::SlotPortMapping> &mapping) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto respond = [&](aidl_radio::RadioError error) {
      return RespondSimple(
          response, serial, error,
          &config::IRadioConfigResponse::setSimSlotsMappingResponse);
    };

    // 本机是「每个物理卡位一个端口」的双卡机型：mapping 的下标即逻辑槽，
    // physicalSlotId ∈ [0, kLogicalModemCount)、portId 恒为 0、物理卡位互异。
    // 早期实现只允许 physicalSlotId==0，而真机映射是 [{0,0},{1,0}]，
    // 框架的每次切换都被误判成 INVALID_ARGUMENTS。
    std::vector<std::int32_t> physical_slots;
    for (std::size_t index = 0; index < mapping.size(); ++index) {
      const std::int32_t physical = mapping[index].physicalSlotId;
      if (physical < 0 || physical >= kLogicalModemCount ||
          mapping[index].portId != 0 ||
          std::find(physical_slots.begin(), physical_slots.end(), physical) !=
              physical_slots.end()) {
        return respond(aidl_radio::RadioError::INVALID_ARGUMENTS);
      }
      physical_slots.push_back(physical);
    }
    // 没有端口可映射时无需改动宿主拓扑。
    if (physical_slots.empty())
      return respond(aidl_radio::RadioError::NONE);

    const auto snapshot = FullState();
    if (!snapshot.has_value() ||
        physical_slots.size() != snapshot->slots.size())
      return respond(aidl_radio::RadioError::INVALID_ARGUMENTS);

    // 已是目标映射就直接成功，避免每次上报槽位状态都打一拍宿主命令。
    bool unchanged = true;
    for (std::size_t index = 0; unchanged && index < physical_slots.size();
         ++index) {
      std::int32_t logical = -1;
      for (const SlotSnapshot &slot : snapshot->slots) {
        if (slot.physical_slot_id == physical_slots[index]) {
          logical = slot.logical_slot_id;
          break;
        }
      }
      unchanged = logical == static_cast<std::int32_t>(index);
    }
    if (unchanged)
      return respond(aidl_radio::RadioError::NONE);

    // 下发宿主重排 logical slot；宿主提交快照后经 StateObserver 触发
    // simSlotsStatusChanged，框架据此更新 mPhoneIdToSlotId 与端口状态。
    Command command;
    command.kind = CommandKind::kSetSimSlotMap;
    command.physical_slots = physical_slots;
    const CommandResult result = Execute(std::move(command));
    return respond(ToRadioError(result.status));
  }

#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 15
  ::ndk::ScopedAStatus getSimultaneousCallingSupport(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getSimultaneousCallingSupportResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), {0});
  }
#endif

private:
  ResponseFunctions<config::IRadioConfigResponse,
                    config::IRadioConfigIndication>
      callbacks_;
  StateObserver observer_;
};

} // namespace

std::shared_ptr<config::IRadioConfig>
CreateRadioConfig(Channel &channel, StateStore &state_store) {
  return ::ndk::SharedRefBase::make<RadioConfig>(channel, state_store);
}

} // namespace cdh::radio
