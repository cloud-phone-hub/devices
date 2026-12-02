// Copyright (c) 2025-2026 fei_cong(https://github.com/feicong/feicong-course)
#include "radio_network.h"

#include "radio_service.h"

#include <aidl/android/hardware/radio/RadioAccessFamily.h>
#include <aidl/android/hardware/radio/RadioIndicationType.h>
#include <aidl/android/hardware/radio/RadioTechnology.h>
#include <aidl/android/hardware/radio/RadioTechnologyFamily.h>
#include <aidl/android/hardware/radio/network/AccessTechnologySpecificInfo.h>
#include <aidl/android/hardware/radio/network/BnRadioNetwork.h>
#include <aidl/android/hardware/radio/network/CdmaRoamingType.h>
#include <aidl/android/hardware/radio/network/CellConnectionStatus.h>
#include <aidl/android/hardware/radio/network/CellIdentity.h>
#include <aidl/android/hardware/radio/network/CellIdentityLte.h>
#include <aidl/android/hardware/radio/network/CellIdentityNr.h>
#include <aidl/android/hardware/radio/network/CellInfo.h>
#include <aidl/android/hardware/radio/network/CellInfoLte.h>
#include <aidl/android/hardware/radio/network/CellInfoNr.h>
#include <aidl/android/hardware/radio/network/CellInfoRatSpecificInfo.h>
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
#include <aidl/android/hardware/radio/network/EmergencyRegResult.h>
#endif
#include <aidl/android/hardware/radio/network/EutranBands.h>
#include <aidl/android/hardware/radio/network/EutranRegistrationInfo.h>
#include <aidl/android/hardware/radio/network/IRadioNetworkIndication.h>
#include <aidl/android/hardware/radio/network/IRadioNetworkResponse.h>
#include <aidl/android/hardware/radio/network/LteSignalStrength.h>
#include <aidl/android/hardware/radio/network/LteVopsInfo.h>
#include <aidl/android/hardware/radio/network/NgranBands.h>
#include <aidl/android/hardware/radio/network/NrIndicators.h>
#include <aidl/android/hardware/radio/network/NrSignalStrength.h>
#include <aidl/android/hardware/radio/network/NrVopsInfo.h>
#include <aidl/android/hardware/radio/network/OperatorInfo.h>
#include <aidl/android/hardware/radio/network/PhysicalChannelConfig.h>
#include <aidl/android/hardware/radio/network/PhysicalChannelConfigBand.h>
#include <aidl/android/hardware/radio/network/RadioBandMode.h>
#include <aidl/android/hardware/radio/network/RegState.h>
#include <aidl/android/hardware/radio/network/RegStateResult.h>
#include <aidl/android/hardware/radio/network/SignalStrength.h>
#include <aidl/android/hardware/radio/network/UsageSetting.h>

#ifdef __ANDROID__
#include <sys/system_properties.h>
#endif

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace cdh::radio {
namespace {

namespace network = ::aidl::android::hardware::radio::network;

constexpr std::int32_t kDefaultNetworkTypes =
    static_cast<std::int32_t>(aidl_radio::RadioAccessFamily::GSM) |
    static_cast<std::int32_t>(aidl_radio::RadioAccessFamily::UMTS) |
    static_cast<std::int32_t>(aidl_radio::RadioAccessFamily::LTE) |
    static_cast<std::int32_t>(aidl_radio::RadioAccessFamily::NR);

aidl_radio::RadioTechnology ToRadioTechnology(RadioAccessTechnology rat) {
  switch (rat) {
  case RadioAccessTechnology::kGprs:
    return aidl_radio::RadioTechnology::GPRS;
  case RadioAccessTechnology::kEdge:
    return aidl_radio::RadioTechnology::EDGE;
  case RadioAccessTechnology::kUmts:
    return aidl_radio::RadioTechnology::UMTS;
  case RadioAccessTechnology::kLte:
    return aidl_radio::RadioTechnology::LTE;
  case RadioAccessTechnology::kNr:
    return aidl_radio::RadioTechnology::NR;
  case RadioAccessTechnology::kUnknown:
    return aidl_radio::RadioTechnology::UNKNOWN;
  }
  return aidl_radio::RadioTechnology::UNKNOWN;
}

network::RegState ToRegState(const Registration &registration) {
  switch (registration.state) {
  case RegistrationState::kNotRegistered:
    return registration.emergency_only
               ? network::RegState::NOT_REG_MT_NOT_SEARCHING_OP_EM
               : network::RegState::NOT_REG_MT_NOT_SEARCHING_OP;
  case RegistrationState::kSearching:
    return registration.emergency_only
               ? network::RegState::NOT_REG_MT_SEARCHING_OP_EM
               : network::RegState::NOT_REG_MT_SEARCHING_OP;
  case RegistrationState::kDenied:
    return registration.emergency_only ? network::RegState::REG_DENIED_EM
                                       : network::RegState::REG_DENIED;
  case RegistrationState::kHome:
    return network::RegState::REG_HOME;
  case RegistrationState::kRoaming:
    return network::RegState::REG_ROAMING;
  case RegistrationState::kUnavailable:
    return registration.emergency_only ? network::RegState::UNKNOWN_EM
                                       : network::RegState::UNKNOWN;
  }
  return network::RegState::UNKNOWN;
}

network::OperatorInfo ToOperatorInfo(const Operator &source) {
  return network::OperatorInfo{
      .alphaLong = source.alpha_long,
      .alphaShort = source.alpha_short,
      .operatorNumeric = source.numeric,
      .status = network::OperatorInfo::STATUS_CURRENT,
  };
}

constexpr std::int32_t kNrBit =
    static_cast<std::int32_t>(aidl_radio::RadioAccessFamily::NR);

bool DeviceDisables5GByProp() {
#ifdef __ANDROID__
  char value[PROP_VALUE_MAX] = {};
  if (__system_property_get("ro.vendor.radio.5g", value) > 0) {
    return std::string(value) == "0";
  }
#endif
  return false;
}

struct NrBandSpec {
  network::NgranBands band;
  std::int32_t nrarfcn;
  std::int32_t bandwidth_khz;
};

// 按注册运营商 PLMN 选择真实 5G NR 主频段与频点（对齐现网 5G SA 频点）。
NrBandSpec NrBandForOperator(const Operator &source) {
  const std::string &plmn = source.numeric;
  // 中国移动：n41 (2.6 GHz, 100 MHz)
  if (plmn == "46000" || plmn == "46002" || plmn == "46004" ||
      plmn == "46007" || plmn == "46008" || plmn == "46020") {
    return {network::NgranBands::BAND_41, 504990, 100000};
  }
  // 中国广电：n28 (700 MHz, 30 MHz)
  if (plmn == "46015") {
    return {network::NgranBands::BAND_28, 152690, 30000};
  }
  // 美国 T-Mobile：n41 (2.5 GHz, 100 MHz)
  if (plmn == "310260" || plmn == "310160" || plmn == "310200" ||
      plmn == "310210" || plmn == "310220" || plmn == "310230" ||
      plmn == "310240" || plmn == "310250" || plmn == "310270" ||
      plmn == "310310" || plmn == "310490" || plmn == "310660" ||
      plmn == "310800") {
    return {network::NgranBands::BAND_41, 520110, 100000};
  }
  // 中国联通 / 中国电信及其他默认：n78 (3.5 GHz 共建共享, 100 MHz)
  return {network::NgranBands::BAND_78, 633984, 100000};
}

network::CellIdentityLte ToCellIdentityLte(const Operator &source) {
  std::string mcc;
  std::string mnc;
  if (source.numeric.size() >= 5) {
    mcc = source.numeric.substr(0, 3);
    mnc = source.numeric.substr(3);
  }
  return network::CellIdentityLte{
      .mcc = std::move(mcc),
      .mnc = std::move(mnc),
      .ci = 0x01555600,
      .pci = 100,
      .tac = 1000,
      .earfcn = 1650,
      .operatorNames = ToOperatorInfo(source),
      .bandwidth = 20000,
      .additionalPlmns = {},
      .csgInfo = std::nullopt,
      .bands = {network::EutranBands::BAND_3},
  };
}

network::CellIdentityNr ToCellIdentityNr(const Operator &source) {
  std::string mcc;
  std::string mnc;
  if (source.numeric.size() >= 5) {
    mcc = source.numeric.substr(0, 3);
    mnc = source.numeric.substr(3);
  }
  const NrBandSpec spec = NrBandForOperator(source);
  return network::CellIdentityNr{
      .mcc = std::move(mcc),
      .mnc = std::move(mnc),
      .nci = 0x0001555600LL,
      .pci = 128,
      .tac = 1000,
      .nrarfcn = spec.nrarfcn,
      .operatorNames = ToOperatorInfo(source),
      .additionalPlmns = {},
      .bands = {spec.band},
  };
}

network::CellIdentity ToCellIdentity(const Operator &source,
                                     RadioAccessTechnology rat) {
  if (rat == RadioAccessTechnology::kNr) {
    return network::CellIdentity::make<network::CellIdentity::nr>(
        ToCellIdentityNr(source));
  }
  return network::CellIdentity::make<network::CellIdentity::lte>(
      ToCellIdentityLte(source));
}

network::AccessTechnologySpecificInfo
ToAccessTechSpecificInfo(RadioAccessTechnology rat) {
  if (rat == RadioAccessTechnology::kNr) {
    network::NrVopsInfo vops{
        .vopsSupported = network::NrVopsInfo::VOPS_INDICATOR_VOPS_OVER_3GPP,
        .emcSupported =
            network::NrVopsInfo::EMC_INDICATOR_NR_CONNECTED_TO_5GCN,
        .emfSupported =
            network::NrVopsInfo::EMF_INDICATOR_NR_CONNECTED_TO_5GCN,
    };
    return network::AccessTechnologySpecificInfo::make<
        network::AccessTechnologySpecificInfo::ngranNrVopsInfo>(vops);
  }
  if (rat == RadioAccessTechnology::kLte) {
    network::EutranRegistrationInfo eutran{
        .lteVopsInfo =
            network::LteVopsInfo{
                .isVopsSupported = true,
                .isEmcBearerSupported = true,
            },
        .nrIndicators =
            network::NrIndicators{
                .isEndcAvailable = false,
                .isDcNrRestricted = false,
                .isNrAvailable = false,
            },
        .lteAttachResultType =
            network::EutranRegistrationInfo::AttachResultType::COMBINED,
        .extraInfo = 0,
    };
    return network::AccessTechnologySpecificInfo::make<
        network::AccessTechnologySpecificInfo::eutranInfo>(eutran);
  }
  return {};
}

network::RegStateResult ToRegistration(const Network &source,
                                       const Registration &registration,
                                       RadioAccessTechnology effective_rat) {
  return network::RegStateResult{
      .regState = ToRegState(registration),
      .rat = ToRadioTechnology(effective_rat),
      .reasonForDenial = network::RegistrationFailCause::NONE,
      .cellIdentity = ToCellIdentity(source.operator_info, effective_rat),
      .registeredPlmn = source.operator_info.numeric,
      .accessTechnologySpecificInfo = ToAccessTechSpecificInfo(effective_rat),
  };
}

constexpr std::int32_t kUnavailable = std::numeric_limits<std::int32_t>::max();

network::GsmSignalStrength EmptyGsmSignalStrength() {
  return network::GsmSignalStrength{
      .signalStrength = kUnavailable,
      .bitErrorRate = kUnavailable,
      .timingAdvance = kUnavailable,
  };
}

network::CdmaSignalStrength EmptyCdmaSignalStrength() {
  return network::CdmaSignalStrength{
      .dbm = kUnavailable,
      .ecio = kUnavailable,
  };
}

network::EvdoSignalStrength EmptyEvdoSignalStrength() {
  return network::EvdoSignalStrength{
      .dbm = kUnavailable,
      .ecio = kUnavailable,
      .signalNoiseRatio = kUnavailable,
  };
}

network::LteSignalStrength EmptyLteSignalStrength() {
  return network::LteSignalStrength{
      .signalStrength = kUnavailable,
      .rsrp = kUnavailable,
      .rsrq = kUnavailable,
      .rssnr = kUnavailable,
      .cqi = kUnavailable,
      .timingAdvance = kUnavailable,
      .cqiTableIndex = kUnavailable,
  };
}

network::TdscdmaSignalStrength EmptyTdscdmaSignalStrength() {
  return network::TdscdmaSignalStrength{
      .signalStrength = kUnavailable,
      .bitErrorRate = kUnavailable,
      .rscp = kUnavailable,
  };
}

network::WcdmaSignalStrength EmptyWcdmaSignalStrength() {
  return network::WcdmaSignalStrength{
      .signalStrength = kUnavailable,
      .bitErrorRate = kUnavailable,
      .rscp = kUnavailable,
      .ecno = kUnavailable,
  };
}

network::NrSignalStrength EmptyNrSignalStrength() {
  return network::NrSignalStrength{
      .ssRsrp = kUnavailable,
      .ssRsrq = kUnavailable,
      .ssSinr = kUnavailable,
      .csiRsrp = kUnavailable,
      .csiRsrq = kUnavailable,
      .csiSinr = kUnavailable,
      .csiCqiTableIndex = kUnavailable,
      .csiCqiReport = {},
      .timingAdvance = kUnavailable,
  };
}

network::SignalStrength EmptySignalStrength() {
  return network::SignalStrength{
      .gsm = EmptyGsmSignalStrength(),
      .cdma = EmptyCdmaSignalStrength(),
      .evdo = EmptyEvdoSignalStrength(),
      .lte = EmptyLteSignalStrength(),
      .tdscdma = EmptyTdscdmaSignalStrength(),
      .wcdma = EmptyWcdmaSignalStrength(),
      .nr = EmptyNrSignalStrength(),
  };
}

network::LteSignalStrength ToLteSignalStrength(const Signal &source) {
  network::LteSignalStrength output = EmptyLteSignalStrength();
  if (!source.valid)
    return output;
  output.signalStrength = std::clamp((source.rssi_dbm + 113) / 2, 0, 31);
  output.rsrp = -source.rsrp_dbm;
  output.rsrq = -source.rsrq_db;
  output.rssnr = source.rssnr_db * 10;
  output.cqi = 10;
  output.cqiTableIndex = 1;
  return output;
}

network::NrSignalStrength ToNrSignalStrength(const Signal &source) {
  network::NrSignalStrength output = EmptyNrSignalStrength();
  if (!source.valid)
    return output;
  output.ssRsrp = -source.rsrp_dbm;
  output.ssRsrq = -source.rsrq_db;
  output.ssSinr = source.rssnr_db;
  output.csiRsrp = output.ssRsrp;
  output.csiRsrq = output.ssRsrq;
  output.csiSinr = output.ssSinr;
  output.csiCqiTableIndex = 1;
  return output;
}

network::SignalStrength ToSignalStrength(const Signal &source,
                                         RadioAccessTechnology effective_rat) {
  network::SignalStrength output = EmptySignalStrength();
  if (!source.valid)
    return output;
  switch (effective_rat) {
  case RadioAccessTechnology::kNr:
    output.nr = ToNrSignalStrength(source);
    break;
  case RadioAccessTechnology::kLte:
    output.lte = ToLteSignalStrength(source);
    break;
  default:
    output.gsm.signalStrength = std::clamp((source.rssi_dbm + 113) / 2, 0, 31);
    output.gsm.bitErrorRate = 0;
    break;
  }
  return output;
}

bool IsRegistered(const Registration &registration) {
  return registration.state == RegistrationState::kHome ||
         registration.state == RegistrationState::kRoaming;
}

network::CellInfo ToCellInfo(const Snapshot &snapshot,
                             RadioAccessTechnology effective_rat) {
  const bool registered =
      IsRegistered(snapshot.network.voice_registration) ||
      IsRegistered(snapshot.network.data_registration);
  const auto conn_status =
      registered ? network::CellConnectionStatus::PRIMARY_SERVING
                 : network::CellConnectionStatus::NONE;
  if (effective_rat == RadioAccessTechnology::kNr) {
    network::CellInfoNr nr{
        .cellIdentityNr = ToCellIdentityNr(snapshot.network.operator_info),
        .signalStrengthNr = ToNrSignalStrength(snapshot.network.signal),
    };
    return network::CellInfo{
        .registered = registered,
        .connectionStatus = conn_status,
        .ratSpecificInfo = network::CellInfoRatSpecificInfo::make<
            network::CellInfoRatSpecificInfo::nr>(std::move(nr)),
    };
  }
  network::CellInfoLte lte{
      .cellIdentityLte = ToCellIdentityLte(snapshot.network.operator_info),
      .signalStrengthLte = ToLteSignalStrength(snapshot.network.signal),
  };
  return network::CellInfo{
      .registered = registered,
      .connectionStatus = conn_status,
      .ratSpecificInfo = network::CellInfoRatSpecificInfo::make<
          network::CellInfoRatSpecificInfo::lte>(std::move(lte)),
  };
}

std::vector<network::CellInfo>
ToCellInfoList(const Snapshot &snapshot, RadioAccessTechnology effective_rat) {
  return {ToCellInfo(snapshot, effective_rat)};
}

std::vector<network::PhysicalChannelConfig>
ToPhysicalChannelConfigs(const Snapshot &snapshot,
                         RadioAccessTechnology effective_rat) {
  if (!IsRegistered(snapshot.network.data_registration) &&
      !IsRegistered(snapshot.network.voice_registration)) {
    return {};
  }
  std::vector<std::int32_t> context_ids;
  for (const DataCall &call : snapshot.data_calls) {
    if (call.state == DataCallState::kActive) {
      context_ids.push_back(call.id);
    }
  }
  if (effective_rat == RadioAccessTechnology::kNr) {
    const NrBandSpec spec = NrBandForOperator(snapshot.network.operator_info);
    return {network::PhysicalChannelConfig{
        .status = network::CellConnectionStatus::PRIMARY_SERVING,
        .rat = aidl_radio::RadioTechnology::NR,
        .downlinkChannelNumber = spec.nrarfcn,
        .uplinkChannelNumber = spec.nrarfcn,
        .cellBandwidthDownlinkKhz = spec.bandwidth_khz,
        .cellBandwidthUplinkKhz = spec.bandwidth_khz,
        .contextIds = std::move(context_ids),
        .physicalCellId = 128,
        .band = network::PhysicalChannelConfigBand::make<
            network::PhysicalChannelConfigBand::ngranBand>(spec.band),
    }};
  }
  return {network::PhysicalChannelConfig{
      .status = network::CellConnectionStatus::PRIMARY_SERVING,
      .rat = aidl_radio::RadioTechnology::LTE,
      .downlinkChannelNumber = 1650,
      .uplinkChannelNumber = 19650,
      .cellBandwidthDownlinkKhz = 20000,
      .cellBandwidthUplinkKhz = 20000,
      .contextIds = std::move(context_ids),
      .physicalCellId = 100,
      .band = network::PhysicalChannelConfigBand::make<
          network::PhysicalChannelConfigBand::eutranBand>(
          network::EutranBands::BAND_3),
  }};
}

aidl_radio::RadioError SnapshotError(const std::optional<Snapshot> &snapshot) {
  return snapshot.has_value() ? aidl_radio::RadioError::NONE
                              : aidl_radio::RadioError::RADIO_NOT_AVAILABLE;
}

class RadioNetwork final : public network::BnRadioNetwork,
                           private RadioServiceState {
public:
  RadioNetwork(Channel &channel, StateStore &state_store, std::int32_t slot)
      : RadioServiceState(channel, state_store, slot),
        observer_(state_store, [this](const Snapshot &) {
          const auto snapshot = SnapshotState();
          if (!snapshot.has_value())
            return;
          const auto indication = callbacks_.IndicationCallback();
          if (indication == nullptr)
            return;
          PushNetworkIndications(indication, *snapshot);
        }) {}

  ::ndk::ScopedAStatus getAllowedNetworkTypesBitmap(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getAllowedNetworkTypesBitmapResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        allowed_network_types_.load());
  }

  ::ndk::ScopedAStatus getAvailableBandModes(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getAvailableBandModesResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        {network::RadioBandMode::BAND_MODE_UNSPECIFIED});
  }

  ::ndk::ScopedAStatus getAvailableNetworks(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    std::vector<network::OperatorInfo> operators;
    if (snapshot.has_value())
      operators.push_back(ToOperatorInfo(snapshot->network.operator_info));
    return response->getAvailableNetworksResponse(
        ResponseInfo(serial, SnapshotError(snapshot)), operators);
  }

  ::ndk::ScopedAStatus getBarringInfo(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getBarringInfoResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        network::CellIdentity{}, {});
  }

  ::ndk::ScopedAStatus getCdmaRoamingPreference(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getCdmaRoamingPreferenceResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        network::CdmaRoamingType::HOME_NETWORK);
  }

  ::ndk::ScopedAStatus getCellInfoList(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    return response->getCellInfoListResponse(
        ResponseInfo(serial, SnapshotError(snapshot)),
        snapshot.has_value()
            ? ToCellInfoList(*snapshot,
                             EffectiveRAT(snapshot->network.data_registration.rat))
            : std::vector<network::CellInfo>{});
  }

  ::ndk::ScopedAStatus getDataRegistrationState(int32_t serial) override {
    return RespondRegistration(serial, false);
  }

  ::ndk::ScopedAStatus getImsRegistrationState(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getImsRegistrationStateResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        false, aidl_radio::RadioTechnologyFamily::THREE_GPP);
  }

  ::ndk::ScopedAStatus getNetworkSelectionMode(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getNetworkSelectionModeResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        manual_selection_.load());
  }

  ::ndk::ScopedAStatus getOperator(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    if (!snapshot.has_value()) {
      return response->getOperatorResponse(
          ResponseInfo(serial, aidl_radio::RadioError::RADIO_NOT_AVAILABLE), "",
          "", "");
    }
    const Operator &operator_info = snapshot->network.operator_info;
    return response->getOperatorResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        operator_info.alpha_long, operator_info.alpha_short,
        operator_info.numeric);
  }

  ::ndk::ScopedAStatus getSignalStrength(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    return response->getSignalStrengthResponse(
        ResponseInfo(serial, SnapshotError(snapshot)),
        snapshot.has_value()
            ? ToSignalStrength(snapshot->network.signal,
                               EffectiveRAT(snapshot->network.data_registration.rat))
            : EmptySignalStrength());
  }

  ::ndk::ScopedAStatus getSystemSelectionChannels(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    std::vector<network::RadioAccessSpecifier> specifiers;
    {
      std::lock_guard<std::mutex> lock(selection_mutex_);
      specifiers = system_selection_channels_;
    }
    return response->getSystemSelectionChannelsResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE), specifiers);
  }

  ::ndk::ScopedAStatus getVoiceRadioTechnology(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    return response->getVoiceRadioTechnologyResponse(
        ResponseInfo(serial, SnapshotError(snapshot)),
        snapshot.has_value()
            ? ToRadioTechnology(
                  EffectiveRAT(snapshot->network.voice_registration.rat))
            : aidl_radio::RadioTechnology::UNKNOWN);
  }

  ::ndk::ScopedAStatus getVoiceRegistrationState(int32_t serial) override {
    return RespondRegistration(serial, true);
  }

  ::ndk::ScopedAStatus isNrDualConnectivityEnabled(int32_t serial) override {
    return RespondBoolean(
        serial, nr_dual_connectivity_.load(),
        &network::IRadioNetworkResponse::isNrDualConnectivityEnabledResponse);
  }

  ::ndk::ScopedAStatus responseAcknowledgement() override {
    return ::ndk::ScopedAStatus::ok();
  }

  ::ndk::ScopedAStatus
  setAllowedNetworkTypesBitmap(int32_t serial,
                               int32_t network_type_bitmap) override {
    const bool valid = network_type_bitmap != 0;
    std::int32_t prev = allowed_network_types_.load();
    if (valid) {
      prev = allowed_network_types_.exchange(network_type_bitmap);
    }
    auto status = RespondLocal(
        serial, valid,
        &network::IRadioNetworkResponse::setAllowedNetworkTypesBitmapResponse);
    // 用户在系统设置切换「首选网络类型」（开关 5G NR）时，实时通知 Framework 刷新驻网制式与状态栏图标。
    if (valid && ((prev & kNrBit) != (network_type_bitmap & kNrBit))) {
      const auto indication = callbacks_.IndicationCallback();
      const auto snapshot = SnapshotState();
      if (indication != nullptr && snapshot.has_value()) {
        PushNetworkIndications(indication, *snapshot);
      }
    }
    return status;
  }

  ::ndk::ScopedAStatus setBandMode(int32_t serial,
                                   network::RadioBandMode) override {
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::setBandModeResponse);
  }

  ::ndk::ScopedAStatus setBarringPassword(int32_t serial, const std::string &,
                                          const std::string &,
                                          const std::string &) override {
    return RespondUnsupported(
        serial, &network::IRadioNetworkResponse::setBarringPasswordResponse);
  }

  ::ndk::ScopedAStatus
  setCdmaRoamingPreference(int32_t serial, network::CdmaRoamingType) override {
    return RespondUnsupported(
        serial,
        &network::IRadioNetworkResponse::setCdmaRoamingPreferenceResponse);
  }

  ::ndk::ScopedAStatus setCellInfoListRate(int32_t serial, int32_t) override {
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setCellInfoListRateResponse);
  }

  ::ndk::ScopedAStatus setIndicationFilter(int32_t serial, int32_t) override {
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setIndicationFilterResponse);
  }

  ::ndk::ScopedAStatus setLinkCapacityReportingCriteria(
      int32_t serial, int32_t, int32_t, int32_t, const std::vector<int32_t> &,
      const std::vector<int32_t> &, aidl_radio::AccessNetwork) override {
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::
                            setLinkCapacityReportingCriteriaResponse);
  }

  ::ndk::ScopedAStatus setLocationUpdates(int32_t serial,
                                          bool enable) override {
    location_updates_.store(enable);
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setLocationUpdatesResponse);
  }

  ::ndk::ScopedAStatus
  setNetworkSelectionModeAutomatic(int32_t serial) override {
    manual_selection_.store(false);
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::
                            setNetworkSelectionModeAutomaticResponse);
  }

  ::ndk::ScopedAStatus
  setNetworkSelectionModeManual(int32_t serial,
                                const std::string &operator_numeric,
                                aidl_radio::AccessNetwork) override {
    const bool valid = !operator_numeric.empty();
    if (valid)
      manual_selection_.store(true);
    return RespondLocal(
        serial, valid,
        &network::IRadioNetworkResponse::setNetworkSelectionModeManualResponse);
  }

  ::ndk::ScopedAStatus
  setNrDualConnectivityState(int32_t serial,
                             network::NrDualConnectivityState state) override {
    nr_dual_connectivity_.store(state ==
                                network::NrDualConnectivityState::ENABLE);
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setNrDualConnectivityStateResponse);
  }

  ::ndk::ScopedAStatus setResponseFunctions(
      const std::shared_ptr<network::IRadioNetworkResponse> &response,
      const std::shared_ptr<network::IRadioNetworkIndication> &indication)
      override {
    if (response == nullptr || indication == nullptr) {
      return ::ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    }
    callbacks_.Set(response, indication);
    const auto snapshot = SnapshotState();
    if (!snapshot.has_value())
      return ::ndk::ScopedAStatus::ok();
    return PushNetworkIndications(indication, *snapshot);
  }

  ::ndk::ScopedAStatus setSignalStrengthReportingCriteria(
      int32_t serial,
      const std::vector<network::SignalThresholdInfo> &) override {
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::
                            setSignalStrengthReportingCriteriaResponse);
  }

  ::ndk::ScopedAStatus setSuppServiceNotifications(int32_t serial,
                                                   bool) override {
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setSuppServiceNotificationsResponse);
  }

  ::ndk::ScopedAStatus setSystemSelectionChannels(
      int32_t serial, bool specify_channels,
      const std::vector<network::RadioAccessSpecifier> &specifiers) override {
    {
      std::lock_guard<std::mutex> lock(selection_mutex_);
      system_selection_channels_ =
          specify_channels ? specifiers
                           : std::vector<network::RadioAccessSpecifier>{};
    }
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setSystemSelectionChannelsResponse);
  }

  ::ndk::ScopedAStatus
  startNetworkScan(int32_t serial,
                   const network::NetworkScanRequest &) override {
    return RespondUnsupported(
        serial, &network::IRadioNetworkResponse::startNetworkScanResponse);
  }

  ::ndk::ScopedAStatus stopNetworkScan(int32_t serial) override {
    return RespondUnsupported(
        serial, &network::IRadioNetworkResponse::stopNetworkScanResponse);
  }

  ::ndk::ScopedAStatus
  supplyNetworkDepersonalization(int32_t serial, const std::string &) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->supplyNetworkDepersonalizationResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        -1);
  }

  ::ndk::ScopedAStatus
  setUsageSetting(int32_t serial,
                  network::UsageSetting usage_setting) override {
    usage_setting_.store(static_cast<std::int32_t>(usage_setting));
    return RespondLocal(
        serial, true, &network::IRadioNetworkResponse::setUsageSettingResponse);
  }

  ::ndk::ScopedAStatus getUsageSetting(int32_t serial) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->getUsageSettingResponse(
        ResponseInfo(serial, aidl_radio::RadioError::NONE),
        static_cast<network::UsageSetting>(usage_setting_.load()));
  }

#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
  ::ndk::ScopedAStatus setEmergencyMode(int32_t serial,
                                        network::EmergencyMode) override {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return response->setEmergencyModeResponse(
        ResponseInfo(serial, aidl_radio::RadioError::REQUEST_NOT_SUPPORTED),
        network::EmergencyRegResult{});
  }

  ::ndk::ScopedAStatus triggerEmergencyNetworkScan(
      int32_t serial, const network::EmergencyNetworkScanTrigger &) override {
    return RespondUnsupported(
        serial,
        &network::IRadioNetworkResponse::triggerEmergencyNetworkScanResponse);
  }

  ::ndk::ScopedAStatus cancelEmergencyNetworkScan(int32_t serial,
                                                  bool) override {
    return RespondUnsupported(
        serial,
        &network::IRadioNetworkResponse::cancelEmergencyNetworkScanResponse);
  }

  ::ndk::ScopedAStatus exitEmergencyMode(int32_t serial) override {
    return RespondUnsupported(
        serial, &network::IRadioNetworkResponse::exitEmergencyModeResponse);
  }

  ::ndk::ScopedAStatus setNullCipherAndIntegrityEnabled(int32_t serial,
                                                        bool enabled) override {
    null_cipher_integrity_.store(enabled);
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::
                            setNullCipherAndIntegrityEnabledResponse);
  }

  ::ndk::ScopedAStatus
  isNullCipherAndIntegrityEnabled(int32_t serial) override {
    return RespondBoolean(serial, null_cipher_integrity_.load(),
                          &network::IRadioNetworkResponse::
                              isNullCipherAndIntegrityEnabledResponse);
  }

  ::ndk::ScopedAStatus isN1ModeEnabled(int32_t serial) override {
    return RespondBoolean(
        serial, n1_mode_.load(),
        &network::IRadioNetworkResponse::isN1ModeEnabledResponse);
  }

  ::ndk::ScopedAStatus setN1ModeEnabled(int32_t serial, bool enable) override {
    n1_mode_.store(enable);
    return RespondLocal(
        serial, true,
        &network::IRadioNetworkResponse::setN1ModeEnabledResponse);
  }
#endif

#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 15
  ::ndk::ScopedAStatus
  isCellularIdentifierTransparencyEnabled(int32_t serial) override {
    return RespondBoolean(serial, cellular_identifier_transparency_.load(),
                          &network::IRadioNetworkResponse::
                              isCellularIdentifierTransparencyEnabledResponse);
  }

  ::ndk::ScopedAStatus
  setCellularIdentifierTransparencyEnabled(int32_t serial,
                                           bool enabled) override {
    cellular_identifier_transparency_.store(enabled);
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::
                            setCellularIdentifierTransparencyEnabledResponse);
  }

  ::ndk::ScopedAStatus
  setSecurityAlgorithmsUpdatedEnabled(int32_t serial, bool enable) override {
    security_algorithms_updated_.store(enable);
    return RespondLocal(serial, true,
                        &network::IRadioNetworkResponse::
                            setSecurityAlgorithmsUpdatedEnabledResponse);
  }

  ::ndk::ScopedAStatus
  isSecurityAlgorithmsUpdatedEnabled(int32_t serial) override {
    return RespondBoolean(serial, security_algorithms_updated_.load(),
                          &network::IRadioNetworkResponse::
                              isSecurityAlgorithmsUpdatedEnabledResponse);
  }
#endif

private:
  using SimpleResponse = ::ndk::ScopedAStatus (
      network::IRadioNetworkResponse::*)(const aidl_radio::RadioResponseInfo &);
  using BooleanResponse = ::ndk::ScopedAStatus (
      network::IRadioNetworkResponse::*)(const aidl_radio::RadioResponseInfo &,
                                         bool);

  RadioAccessTechnology EffectiveRAT(RadioAccessTechnology host_rat) const {
    if (host_rat == RadioAccessTechnology::kNr) {
      const bool nr_allowed =
          ((allowed_network_types_.load() & kNrBit) != 0) &&
          !DeviceDisables5GByProp();
      return nr_allowed ? RadioAccessTechnology::kNr
                        : RadioAccessTechnology::kLte;
    }
    return host_rat;
  }

  ::ndk::ScopedAStatus PushNetworkIndications(
      const std::shared_ptr<network::IRadioNetworkIndication> &indication,
      const Snapshot &snapshot) {
    const auto type = aidl_radio::RadioIndicationType::UNSOLICITED;
    const auto voice_rat = EffectiveRAT(snapshot.network.voice_registration.rat);
    const auto data_rat = EffectiveRAT(snapshot.network.data_registration.rat);
    auto status = indication->currentSignalStrength(
        type, ToSignalStrength(snapshot.network.signal, data_rat));
    if (!status.isOk())
      return status;
    status = indication->voiceRadioTechChanged(type, ToRadioTechnology(voice_rat));
    if (!status.isOk())
      return status;
    status = indication->cellInfoList(type, ToCellInfoList(snapshot, data_rat));
    if (!status.isOk())
      return status;
    status = indication->currentPhysicalChannelConfigs(
        type, ToPhysicalChannelConfigs(snapshot, data_rat));
    if (!status.isOk())
      return status;
    return indication->networkStateChanged(type);
  }

  ::ndk::ScopedAStatus RespondRegistration(int32_t serial, bool voice) {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    const auto snapshot = SnapshotState();
    network::RegStateResult registration;
    if (snapshot.has_value()) {
      const auto &raw_reg = voice ? snapshot->network.voice_registration
                                  : snapshot->network.data_registration;
      registration =
          ToRegistration(snapshot->network, raw_reg, EffectiveRAT(raw_reg.rat));
    }
    if (voice) {
      return response->getVoiceRegistrationStateResponse(
          ResponseInfo(serial, SnapshotError(snapshot)), registration);
    }
    return response->getDataRegistrationStateResponse(
        ResponseInfo(serial, SnapshotError(snapshot)), registration);
  }

  ::ndk::ScopedAStatus RespondLocal(int32_t serial, bool valid,
                                    SimpleResponse method) {
    return RespondSimple(callbacks_.ResponseCallback(), serial,
                         valid ? aidl_radio::RadioError::NONE
                               : aidl_radio::RadioError::INVALID_ARGUMENTS,
                         method);
  }

  ::ndk::ScopedAStatus RespondUnsupported(int32_t serial,
                                          SimpleResponse method) {
    return RespondSimple(callbacks_.ResponseCallback(), serial,
                         aidl_radio::RadioError::REQUEST_NOT_SUPPORTED, method);
  }

  ::ndk::ScopedAStatus RespondBoolean(int32_t serial, bool value,
                                      BooleanResponse method) {
    const auto response = callbacks_.ResponseCallback();
    if (response == nullptr)
      return MissingResponseFunctions();
    return ((*response).*
            method)(ResponseInfo(serial, aidl_radio::RadioError::NONE), value);
  }

  ResponseFunctions<network::IRadioNetworkResponse,
                    network::IRadioNetworkIndication>
      callbacks_;
  std::atomic<std::int32_t> allowed_network_types_{kDefaultNetworkTypes};
  std::atomic<std::int32_t> usage_setting_{
      static_cast<std::int32_t>(network::UsageSetting::DATA_CENTRIC)};
  std::atomic_bool manual_selection_{false};
  std::atomic_bool nr_dual_connectivity_{true};
  std::atomic_bool location_updates_{true};
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14
  std::atomic_bool null_cipher_integrity_{false};
  std::atomic_bool n1_mode_{true};
#endif
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 15
  std::atomic_bool cellular_identifier_transparency_{true};
  std::atomic_bool security_algorithms_updated_{true};
#endif
  std::mutex selection_mutex_;
  std::vector<network::RadioAccessSpecifier> system_selection_channels_;
  StateObserver observer_;
};

} // namespace

std::shared_ptr<network::IRadioNetwork>
CreateRadioNetwork(Channel &channel, StateStore &state_store,
                   std::int32_t slot) {
  return ::ndk::SharedRefBase::make<RadioNetwork>(channel, state_store, slot);
}

} // namespace cdh::radio
