// Copyright (c) 2025-2026 fei_cong(https://github.com/feicong/feicong-course)
#include "radio_sim.h"

#include "radio_service.h"
#include "sim_file.h"

#include <aidl/android/hardware/radio/RadioIndicationType.h>
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
#include <aidl/android/hardware/radio/config/MultipleEnabledProfilesMode.h>
#endif
#include <aidl/android/hardware/radio/config/SlotPortMapping.h>
#include <aidl/android/hardware/radio/sim/AppStatus.h>
#include <aidl/android/hardware/radio/sim/BnRadioSim.h>
#include <aidl/android/hardware/radio/sim/CardStatus.h>
#include <aidl/android/hardware/radio/sim/CarrierRestrictions.h>
#include <aidl/android/hardware/radio/sim/IRadioSimIndication.h>
#include <aidl/android/hardware/radio/sim/IRadioSimResponse.h>
#include <aidl/android/hardware/radio/sim/IccIoResult.h>
#include <aidl/android/hardware/radio/sim/PhonebookCapacity.h>
#include <aidl/android/hardware/radio/sim/PinState.h>
#include <aidl/android/hardware/radio/sim/SimLockMultiSimPolicy.h>
#include <aidl/android/hardware/radio/sim/SimRefreshResult.h>

#include <atomic>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace cdh::radio {
namespace {

namespace sim = ::aidl::android::hardware::radio::sim;
namespace config = ::aidl::android::hardware::radio::config;

constexpr char kUsimAid[] = "A0000000871002FF86FFFF89FFFFFFFF";

// ISD-R 逻辑通道固定为 channel 1；select 响应返回 eUICC 版本 2.2.0
// （E0 05 82 03 02 02 00，框架 EuiccSpecVersion.fromOpenChannelResponse 取 E0/82 三字节）。
constexpr std::int32_t kEuiccLogicalChannel = 1;
constexpr std::uint8_t kEuiccSelectResponse[] = {0xE0, 0x05, 0x82, 0x03, 0x02, 0x02, 0x00};

int AppState(SimState state) {
  switch (state) {
  case SimState::kPinRequired:
    return sim::AppStatus::APP_STATE_PIN;
  case SimState::kPukRequired:
    return sim::AppStatus::APP_STATE_PUK;
  case SimState::kReady:
    return sim::AppStatus::APP_STATE_READY;
  case SimState::kAbsent:
  case SimState::kUnknown:
  case SimState::kError:
    return sim::AppStatus::APP_STATE_UNKNOWN;
  }
  return sim::AppStatus::APP_STATE_UNKNOWN;
}

sim::PinState PinState(SimState state) {
  switch (state) {
  case SimState::kPinRequired:
    return sim::PinState::ENABLED_NOT_VERIFIED;
  case SimState::kPukRequired:
    return sim::PinState::ENABLED_BLOCKED;
  case SimState::kReady:
  case SimState::kAbsent:
  case SimState::kUnknown:
  case SimState::kError:
    return sim::PinState::DISABLED;
  }
  return sim::PinState::UNKNOWN;
}

sim::CardStatus ToCardStatus(const Snapshot &snapshot, bool card_power_up,
                             bool applications_enabled,
                             std::int32_t physical_slot_id) {
  const bool present = snapshot.sim.present && card_power_up;
  const bool embedded = present && snapshot.sim.embedded;
  sim::CardStatus card{
      .cardState =
          present ? static_cast<std::int32_t>(sim::CardStatus::STATE_PRESENT)
                  : static_cast<std::int32_t>(sim::CardStatus::STATE_ABSENT),
      .universalPinState = sim::PinState::DISABLED,
      .gsmUmtsSubscriptionAppIndex = present ? 0 : -1,
      .cdmaSubscriptionAppIndex = -1,
      .imsSubscriptionAppIndex = -1,
      .applications = {},
      .atr = present ? (embedded ? kEmbeddedSimAtr : kPhysicalSimAtr) : "",
      .iccid = present ? snapshot.sim.identity.iccid : "",
      .eid = embedded ? snapshot.sim.eid : "",
      // slotMap.physicalSlotId 必须随槽位变化：gold 真机 phone-1（ABSENT）的
      // GET_SIM_STATUS 返回 physicalSlotIndex=1。若全部槽位都返回 0，框架
      // onGetIccCardStatusDone 会用 phone-1 的 ABSENT 状态覆盖 UiccSlot[0]，
      // 销毁刚创建的 UiccCard/UiccPort → SMSVC getIccId 取不到 iccid → 订阅不建。
      .slotMap = config::SlotPortMapping{.physicalSlotId = physical_slot_id,
                                         .portId = 0},
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
      .supportedMepMode = config::MultipleEnabledProfilesMode::NONE,
#endif
  };
  if (present) {
    card.applications.push_back(sim::AppStatus{
        .appType = sim::AppStatus::APP_TYPE_USIM,
        .appState = applications_enabled ? AppState(snapshot.sim.state)
                                         : sim::AppStatus::APP_STATE_DETECTED,
        .persoSubstate = sim::PersoSubstate::READY,
        .aidPtr = kUsimAid,
        .appLabelPtr = "USIM",
        .pin1Replaced = false,
        .pin1 = PinState(snapshot.sim.state),
        .pin2 = sim::PinState::DISABLED,
    });
  }
  return card;
}

// DecodeApduData 还原 APDU 数据：isEs10=true 时 SimApdu.data 是十六进制字符串
// （一字节两个字符），否则按原始字节字符串直通。
std::vector<std::uint8_t> DecodeApduData(const sim::SimApdu &apdu) {
  std::vector<std::uint8_t> data;
  if (!apdu.isEs10) {
    data.assign(apdu.data.begin(), apdu.data.end());
    return data;
  }
  auto nibble = [](char c) -> std::uint8_t {
    if (c >= '0' && c <= '9')
      return static_cast<std::uint8_t>(c - '0');
    if (c >= 'A' && c <= 'F')
      return static_cast<std::uint8_t>(c - 'A' + 10);
    if (c >= 'a' && c <= 'f')
      return static_cast<std::uint8_t>(c - 'a' + 10);
    return 0;
  };
  data.reserve(apdu.data.size() / 2);
  for (std::size_t i = 0; i + 1 < apdu.data.size(); i += 2) {
    data.push_back(static_cast<std::uint8_t>((nibble(apdu.data[i]) << 4) |
                                             nibble(apdu.data[i + 1])));
  }
  return data;
}

// EncodeHex 把字节串编码为大写十六进制：AIDL 的 IccIoResult.simResponse 是
// Java String，框架用 IccUtils.hexStringToBytes 还原，不能塞原始字节。
std::string EncodeHex(const std::vector<std::uint8_t> &data) {
  static constexpr char kHex[] = "0123456789ABCDEF";
  std::string encoded(data.size() * 2, '0');
  for (std::size_t index = 0; index < data.size(); ++index) {
    encoded[index * 2] = kHex[data[index] >> 4];
    encoded[index * 2 + 1] = kHex[data[index] & 0x0F];
  }
  return encoded;
}

class RadioSim final : public sim::BnRadioSim, private RadioServiceState {
public:
  RadioSim(Channel &channel, StateStore &state_store, std::int32_t slot)
      : RadioServiceState(channel, state_store, slot), last_msisdn_([&state_store] {
          const auto snapshot = state_store.Current();
          if (!snapshot.has_value() || !snapshot->sim.present)
            return std::string{};
          return snapshot->sim.identity.e164 + "|" +
                 snapshot->sim.identity.iccid + "|" +
                 snapshot->sim.identity.imsi + "|" +
                 snapshot->sim.identity.operator_numeric;
        }()),
        observer_(state_store, [this](const Snapshot &) {
          const auto snapshot = SnapshotState();
          if (snapshot.has_value())
            NotifyStateChange(*snapshot);
        }) {}

  ~RadioSim() override = default;

  ::ndk::ScopedAStatus areUiccApplicationsEnabled(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    return response->areUiccApplicationsEnabledResponse(
        ResponseInfo(serial, snapshot.has_value()
                                 ? aidl_radio::RadioError::NONE
                                 : aidl_radio::RadioError::RADIO_NOT_AVAILABLE),
        snapshot.has_value() && snapshot->sim.present &&
            applications_enabled_.load());
  }

  ::ndk::ScopedAStatus changeIccPin2ForApp(int32_t serial, const std::string &,
                                           const std::string &,
                                           const std::string &) override {
    return RespondRetries(serial,
                          &sim::IRadioSimResponse::changeIccPin2ForAppResponse);
  }

  ::ndk::ScopedAStatus changeIccPinForApp(int32_t serial, const std::string &,
                                          const std::string &,
                                          const std::string &) override {
    return RespondRetries(serial,
                          &sim::IRadioSimResponse::changeIccPinForAppResponse);
  }

  ::ndk::ScopedAStatus enableUiccApplications(int32_t serial,
                                              bool enable) override {
    applications_enabled_.store(enable);
    auto status = RespondLocal(
        serial, &sim::IRadioSimResponse::enableUiccApplicationsResponse);
    if (!status.isOk())
      return status;
    return NotifyApplicationsEnabled(enable);
  }

  ::ndk::ScopedAStatus getAllowedCarriers(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getAllowedCarriersResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        sim::CarrierRestrictions{},
        sim::SimLockMultiSimPolicy::NO_MULTISIM_POLICY);
  }

  ::ndk::ScopedAStatus getCdmaSubscription(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getCdmaSubscriptionResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED), "",
        "", "", "", "");
  }

  ::ndk::ScopedAStatus getCdmaSubscriptionSource(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getCdmaSubscriptionSourceResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        sim::CdmaSubscriptionSource::RUIM_SIM);
  }

  ::ndk::ScopedAStatus getFacilityLockForApp(int32_t serial,
                                             const std::string &facility,
                                             const std::string &, int32_t,
                                             const std::string &) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    bool locked = false;
    {
      std::lock_guard<std::mutex> lock(facility_mutex_);
      const auto iterator = facility_locks_.find(facility);
      locked = iterator != facility_locks_.end() && iterator->second;
    }
    return response->getFacilityLockForAppResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), locked ? 1 : 0);
  }

  ::ndk::ScopedAStatus getIccCardStatus(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    return response->getIccCardStatusResponse(
        ResponseInfo(serial, snapshot.has_value()
                                 ? aidl_radio::RadioError::NONE
                                 : aidl_radio::RadioError::RADIO_NOT_AVAILABLE),
        snapshot.has_value() ? ToCardStatus(*snapshot, card_power_up_.load(),
                                            applications_enabled_.load(),
                                            snapshot->physical_slot_id)
                             : sim::CardStatus{});
  }

  ::ndk::ScopedAStatus getImsiForApp(int32_t serial,
                                     const std::string &) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    return response->getImsiForAppResponse(
        ResponseInfo(serial, snapshot.has_value()
                                 ? aidl_radio::RadioError::NONE
                                 : aidl_radio::RadioError::RADIO_NOT_AVAILABLE),
        snapshot.has_value() ? snapshot->sim.identity.imsi : "");
  }

  ::ndk::ScopedAStatus getSimPhonebookCapacity(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getSimPhonebookCapacityResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        sim::PhonebookCapacity{});
  }

  ::ndk::ScopedAStatus getSimPhonebookRecords(int32_t serial) override {
    return RespondUnsupported(
        serial, &sim::IRadioSimResponse::getSimPhonebookRecordsResponse);
  }

  ::ndk::ScopedAStatus iccCloseLogicalChannel(int32_t serial,
                                              int32_t channel) override {
    {
      std::lock_guard<std::mutex> lock(channel_mutex_);
      open_channels_.erase(channel);
    }
    return RespondLocal(
        serial, &sim::IRadioSimResponse::iccCloseLogicalChannelResponse);
  }

  ::ndk::ScopedAStatus iccIoForApp(int32_t serial,
                                   const sim::IccIo &request) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    if (!snapshot.has_value()) {
      return response->iccIoForAppResponse(
          ResponseInfo(serial, aidl_radio::RadioError::RADIO_NOT_AVAILABLE),
          sim::IccIoResult{});
    }
    const auto result =
        ReadSimFile(request.command, request.fileId, request.p1, request.p2,
                    request.p3, snapshot->sim.identity.e164,
                    snapshot->sim.identity.iccid);
    if (!result.has_value()) {
      return response->iccIoForAppResponse(
          ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
          sim::IccIoResult{});
    }
    return response->iccIoForAppResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        sim::IccIoResult{.sw1 = result->sw1,
                         .sw2 = result->sw2,
                         .simResponse = result->payload});
  }

  ::ndk::ScopedAStatus
  iccOpenLogicalChannel(int32_t serial, const std::string &, int32_t) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    {
      std::lock_guard<std::mutex> lock(channel_mutex_);
      open_channels_.insert(kEuiccLogicalChannel);
    }
    return response->iccOpenLogicalChannelResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), kEuiccLogicalChannel,
        std::vector<std::uint8_t>(
            kEuiccSelectResponse,
            kEuiccSelectResponse + sizeof(kEuiccSelectResponse)));
  }

  ::ndk::ScopedAStatus
  iccTransmitApduBasicChannel(int32_t serial, const sim::SimApdu &apdu) override {
    return TransmitApdu(
        serial, 0, apdu,
        &sim::IRadioSimResponse::iccTransmitApduBasicChannelResponse);
  }

  ::ndk::ScopedAStatus
  iccTransmitApduLogicalChannel(int32_t serial,
                                const sim::SimApdu &apdu) override {
    return TransmitApdu(
        serial, apdu.sessionId, apdu,
        &sim::IRadioSimResponse::iccTransmitApduLogicalChannelResponse);
  }

  ::ndk::ScopedAStatus reportStkServiceIsRunning(int32_t serial) override {
    return RespondLocal(
        serial, &sim::IRadioSimResponse::reportStkServiceIsRunningResponse);
  }

  ::ndk::ScopedAStatus
  requestIccSimAuthentication(int32_t serial, int32_t, const std::string &,
                              const std::string &) override {
    return RespondIccIo(
        serial, &sim::IRadioSimResponse::requestIccSimAuthenticationResponse);
  }

  ::ndk::ScopedAStatus responseAcknowledgement() override {
    return ::ndk::ScopedAStatus::ok();
  }

  ::ndk::ScopedAStatus sendEnvelope(int32_t serial,
                                    const std::string &) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->sendEnvelopeResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        "");
  }

  ::ndk::ScopedAStatus sendEnvelopeWithStatus(int32_t serial,
                                              const std::string &) override {
    return RespondIccIo(
        serial, &sim::IRadioSimResponse::sendEnvelopeWithStatusResponse);
  }

  ::ndk::ScopedAStatus sendTerminalResponseToSim(int32_t serial,
                                                 const std::string &) override {
    return RespondUnsupported(
        serial, &sim::IRadioSimResponse::sendTerminalResponseToSimResponse);
  }

  ::ndk::ScopedAStatus setAllowedCarriers(int32_t serial,
                                          const sim::CarrierRestrictions &,
                                          sim::SimLockMultiSimPolicy) override {
    return RespondLocal(serial,
                        &sim::IRadioSimResponse::setAllowedCarriersResponse);
  }

  ::ndk::ScopedAStatus
  setCarrierInfoForImsiEncryption(int32_t serial,
                                  const sim::ImsiEncryptionInfo &) override {
    return RespondUnsupported(
        serial,
        &sim::IRadioSimResponse::setCarrierInfoForImsiEncryptionResponse);
  }

  ::ndk::ScopedAStatus
  setCdmaSubscriptionSource(int32_t serial,
                            sim::CdmaSubscriptionSource) override {
    return RespondUnsupported(
        serial, &sim::IRadioSimResponse::setCdmaSubscriptionSourceResponse);
  }

  ::ndk::ScopedAStatus setFacilityLockForApp(int32_t serial,
                                             const std::string &facility,
                                             bool lock_state,
                                             const std::string &, int32_t,
                                             const std::string &) override {
    {
      std::lock_guard<std::mutex> lock(facility_mutex_);
      facility_locks_[facility] = lock_state;
    }
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->setFacilityLockForAppResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), 3);
  }

  ::ndk::ScopedAStatus setResponseFunctions(
      const std::shared_ptr<sim::IRadioSimResponse> &response,
      const std::shared_ptr<sim::IRadioSimIndication> &indication) override {
    if (response == nullptr || indication == nullptr) {
      return ::ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    }
    callbacks_.Set(response, indication);
    const auto snapshot = SnapshotState();
    if (!snapshot.has_value())
      return ::ndk::ScopedAStatus::ok();
    const auto type = aidl_radio::RadioIndicationType::UNSOLICITED;
    auto status = indication->simStatusChanged(type);
    if (!status.isOk())
      return status;
    status = indication->subscriptionStatusChanged(
        type, snapshot->subscription.active);
    if (!status.isOk())
      return status;
    return indication->uiccApplicationsEnablementChanged(
        type, applications_enabled_.load());
  }

  ::ndk::ScopedAStatus setSimCardPower(int32_t serial,
                                       sim::CardPowerState power_up) override {
    card_power_up_.store(power_up != sim::CardPowerState::POWER_DOWN);
    return RespondLocal(serial,
                        &sim::IRadioSimResponse::setSimCardPowerResponse);
  }

  ::ndk::ScopedAStatus
  setUiccSubscription(int32_t serial, const sim::SelectUiccSub &) override {
    return RespondLocal(serial,
                        &sim::IRadioSimResponse::setUiccSubscriptionResponse);
  }

  ::ndk::ScopedAStatus supplyIccPin2ForApp(int32_t serial, const std::string &,
                                           const std::string &) override {
    return RespondRetries(serial,
                          &sim::IRadioSimResponse::supplyIccPin2ForAppResponse);
  }

  ::ndk::ScopedAStatus supplyIccPinForApp(int32_t serial, const std::string &,
                                          const std::string &) override {
    return RespondRetries(serial,
                          &sim::IRadioSimResponse::supplyIccPinForAppResponse);
  }

  ::ndk::ScopedAStatus supplyIccPuk2ForApp(int32_t serial, const std::string &,
                                           const std::string &,
                                           const std::string &) override {
    return RespondRetries(serial,
                          &sim::IRadioSimResponse::supplyIccPuk2ForAppResponse);
  }

  ::ndk::ScopedAStatus supplyIccPukForApp(int32_t serial, const std::string &,
                                          const std::string &,
                                          const std::string &) override {
    return RespondRetries(serial,
                          &sim::IRadioSimResponse::supplyIccPukForAppResponse);
  }

  ::ndk::ScopedAStatus
  supplySimDepersonalization(int32_t serial, sim::PersoSubstate perso_type,
                             const std::string &) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->supplySimDepersonalizationResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        perso_type, -1);
  }

  ::ndk::ScopedAStatus
  updateSimPhonebookRecords(int32_t serial,
                            const sim::PhonebookRecordInfo &) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->updateSimPhonebookRecordsResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        -1);
  }

#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
  ::ndk::ScopedAStatus
  iccCloseLogicalChannelWithSessionInfo(int32_t serial,
                                        const sim::SessionInfo &) override {
    return RespondUnsupported(
        serial,
        &sim::IRadioSimResponse::iccCloseLogicalChannelWithSessionInfoResponse);
  }
#endif

private:
  using SimpleResponse = ::ndk::ScopedAStatus (sim::IRadioSimResponse::*)(
      const aidl_radio::RadioResponseInfo &);
  using RetriesResponse = ::ndk::ScopedAStatus (sim::IRadioSimResponse::*)(
      const aidl_radio::RadioResponseInfo &, std::int32_t);
  using IccIoResponse = ::ndk::ScopedAStatus (sim::IRadioSimResponse::*)(
      const aidl_radio::RadioResponseInfo &, const sim::IccIoResult &);

  void NotifyStateChange(const Snapshot &snapshot) {
    bool identity_changed = false;
    const std::string key = snapshot.sim.identity.e164 + "|" +
                            snapshot.sim.identity.iccid + "|" +
                            snapshot.sim.identity.imsi + "|" +
                            snapshot.sim.identity.operator_numeric;
    {
      std::lock_guard<std::mutex> lock(sim_identity_mutex_);
      identity_changed =
          snapshot.sim.present && !last_msisdn_.empty() && last_msisdn_ != key;
      if (snapshot.sim.present) {
        last_msisdn_ = key;
      }
    }

    const auto indication = callbacks_.IndicationCallback();
    if (indication == nullptr)
      return;
    const auto type = aidl_radio::RadioIndicationType::UNSOLICITED;
    if (identity_changed) {
      indication->simRefresh(type,
                             sim::SimRefreshResult{
                                 .type = sim::SimRefreshResult::TYPE_SIM_RESET,
                                 .efId = 0,
                                 .aid = kUsimAid,
                             });
    }
    indication->simStatusChanged(type);
    indication->subscriptionStatusChanged(type, snapshot.subscription.active);
    indication->uiccApplicationsEnablementChanged(type,
                                                  applications_enabled_.load());
  }

  // NotifyApplicationsEnabled 在 enableUiccApplications 成功后补发状态类 indication。
  // 框架侧 Phone.mUiccApplicationsEnabled 只在 areUiccApplicationsEnabled 的响应里更新，
  // enableUiccApplications 的成功回调不刷新它，导致下一次 reapply 认为「已是目标值」而跳过，
  // 表现为关/开 pSIM 空操作。android14/16 的 IRadioSimIndication 没有 cardStatusChanged，
  // 因此改发 uiccApplicationsEnablementChanged + simStatusChanged，让 UiccSlot/Phone
  // 重新 getIccCardStatus 与 areUiccApplicationsEnabled 对齐。
  ::ndk::ScopedAStatus NotifyApplicationsEnabled(bool enable) {
    const auto indication = callbacks_.IndicationCallback();
    if (indication == nullptr)
      return ::ndk::ScopedAStatus::ok();
    const auto type = aidl_radio::RadioIndicationType::UNSOLICITED;
    auto status = indication->uiccApplicationsEnablementChanged(type, enable);
    if (!status.isOk())
      return status;
    return indication->simStatusChanged(type);
  }

  ::ndk::ScopedAStatus RespondLocal(int32_t serial, SimpleResponse method) {
    return RespondSimple(callbacks_.ResponseCallback(), serial,
                         aidl_radio::RadioError::NONE, method);
  }

  ::ndk::ScopedAStatus RespondUnsupported(int32_t serial,
                                          SimpleResponse method) {
    return RespondSimple(callbacks_.ResponseCallback(), serial,
                         aidl_radio::RadioError::REQUEST_NOT_SUPPORTED, method);
  }

  ::ndk::ScopedAStatus RespondRetries(int32_t serial, RetriesResponse method) {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return ((*response).*method)(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        -1);
  }

  ::ndk::ScopedAStatus RespondIccIo(int32_t serial, IccIoResponse method) {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return ((*response).*method)(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        sim::IccIoResult{});
  }

  // TransmitApdu 把一次 APDU 摆渡给宿主 ISD-R 仿真；宿主只回状态字与数据，
  // 卡内状态全部在宿主侧维护。
  ::ndk::ScopedAStatus TransmitApdu(int32_t serial, std::int32_t channel,
                                    const sim::SimApdu &apdu,
                                    IccIoResponse method) {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    Command command;
    command.kind = CommandKind::kTransmitApdu;
    command.apdu.channel = channel;
    command.apdu.cla = apdu.cla;
    command.apdu.ins = apdu.instruction;
    command.apdu.p1 = apdu.p1;
    command.apdu.p2 = apdu.p2;
    command.apdu.p3 = apdu.p3;
    command.apdu.data = DecodeApduData(apdu);
    const CommandResult result = Execute(command);
    if (result.status != Status::kOk || !result.apdu.has_value()) {
      return ((*response).*method)(
          ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
          sim::IccIoResult{});
    }
    return ((*response).*method)(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        sim::IccIoResult{.sw1 = result.apdu->sw1,
                         .sw2 = result.apdu->sw2,
                         .simResponse = EncodeHex(result.apdu->data)});
  }

  ResponseFunctions<sim::IRadioSimResponse, sim::IRadioSimIndication>
      callbacks_;
  std::atomic_bool applications_enabled_{true};
  std::atomic_bool card_power_up_{true};
  std::mutex facility_mutex_;
  std::map<std::string, bool> facility_locks_;
  std::mutex sim_identity_mutex_;
  std::string last_msisdn_;
  std::mutex channel_mutex_;
  std::set<std::int32_t> open_channels_;
  StateObserver observer_;
};

} // namespace

std::shared_ptr<sim::IRadioSim> CreateRadioSim(Channel &channel,
                                               StateStore &state_store,
                                               std::int32_t slot) {
  return ::ndk::SharedRefBase::make<RadioSim>(channel, state_store, slot);
}

} // namespace cdh::radio
