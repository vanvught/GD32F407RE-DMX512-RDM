/**
 * @file rdm_deviceresponder.h
 *
 */
/* Copyright (C) 2018-2026 by Arjan van Vught mailto:info@gd32-dmx.org
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef LIB_RDM_INCLUDE_RDM_DEVICERESPONDER_H_
#define LIB_RDM_INCLUDE_RDM_DEVICERESPONDER_H_

#include <cstdint>
#include <cstring>
#include <string_view>
#include <cassert>

#include "rdmconst.h"
#include "rdm_device.h"
#include "rdm_personality.h"
#include "rdm_sensors.h"
#include "rdm_debug.h"
#include "dmxnode_outputtype.h"
#include "rdm_subdevices.h"

#define SUBDEVICES_NOT_ENABLED()                                    \
    do {                                                           \
        assert(false && "Subdevice addressed while not defined."); \
    } while (false)

namespace rdm {
class DeviceResponder {
    static constexpr char kLanguage[2] = {'e', 'n'};

   public:
    static constexpr uint8_t kDefaultCurrentPersonality = 1;

    DeviceResponder(rdm::Personality** personalities, uint32_t personality_count, uint32_t current_personality = kDefaultCurrentPersonality) : personalities_(personalities) {
        RDM_DEBUG_ENTRY();

        assert(s_this == nullptr);
        s_this = this;

        memset(&sub_device_info_, 0, sizeof(struct rdm::device::Info));

        rdm::Device::Instance().SetPersonalityCount(static_cast<uint8_t>(personality_count));
        rdm::Device::Instance().SetCurrentPersonality(static_cast<uint8_t>(current_personality));

        assert(current_personality != 0);

        const auto* dmx_node_output_type = personalities_[current_personality - 1]->GetDmxNodeOutputType();

        if (dmx_node_output_type == nullptr) {
            dmx_start_address_factory_default_ = dmxnode::kAddressInvalid;
        }

        RDM_DEBUG_EXIT();
    }

    virtual ~DeviceResponder() = default;

    void Init() {
        RDM_DEBUG_ENTRY();

        auto& rdm_device = rdm::Device::Instance();
        const auto kSubDevices =
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            sub_devices_.GetCount();
#else
            0;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        const auto kCurrentPersonality = rdm_device.GetCurrentPersonality();

        assert(kCurrentPersonality != 0);
        auto* dmx_node_output_type = personalities_[kCurrentPersonality - 1]->GetDmxNodeOutputType();

        if (dmx_node_output_type == nullptr) {
            rdm_device.SetDmxFootprint(0);
            rdm_device.SetDmxStartAddress(dmx_start_address_factory_default_);
        } else {
            rdm_device.SetDmxFootprint(dmx_node_output_type->GetDmxFootprint());
            rdm_device.SetDmxStartAddress(dmx_node_output_type->GetDmxStartAddress());
        }

        rdm_device.SetSubdeviceCount(kSubDevices);
        rdm_device.SetSensorCount(sensors_.GetCount());

        memcpy(&sub_device_info_, rdm_device.GetDeviceInfo(), sizeof(struct rdm::device::Info));

        checksum_ = CalculateChecksum();

        RDM_DEBUG_EXIT();
    }

    void Print() { rdm::Device::Instance().Print(); }

    // E120_DEVICE_INFO				0x0060
    struct rdm::device::Info* GetDeviceInfo(uint16_t sub_device = rdm::kRootDevice) {
        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            const auto* sub_device_info = sub_devices_.GetInfo(sub_device);

            if (sub_device_info != nullptr) {
                sub_device_info_.dmx_footprint[0] = static_cast<uint8_t>(sub_device_info->dmx_footprint >> 8);
                sub_device_info_.dmx_footprint[1] = static_cast<uint8_t>(sub_device_info->dmx_footprint);
                sub_device_info_.current_personality = sub_device_info->current_personality;
                sub_device_info_.personality_count = sub_device_info->personality_count;
                sub_device_info_.dmx_start_address[0] = static_cast<uint8_t>(sub_device_info->dmx_start_address >> 8);
                sub_device_info_.dmx_start_address[1] = static_cast<uint8_t>(sub_device_info->dmx_start_address);
                sub_device_info_.sensor_count = sub_device_info->sensor_count;
            }
#endif // CONFIG_RDM_ENABLE_SUBDEVICES

            return &sub_device_info_;
        }

        return rdm::Device::Instance().GetDeviceInfo();
    }

    // E120_DEVICE_LABEL			0x0082
    void SetLabel(uint16_t sub_device, std::string_view label) {
        label = label.substr(0, rdm::device::kLabelMaxLength);

        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            sub_devices_.SetLabel(sub_device, label);
#else
            SUBDEVICES_NOT_ENABLED();
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
            RDM_DEBUG_EXIT();
            return;
        }

        rdm::Device::Instance().SetLabel(label);
    }

    [[nodiscard]] std::string_view GetLabel(uint16_t sub_device) const {
        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            return sub_devices_.GetLabel(sub_device);
#else
            SUBDEVICES_NOT_ENABLED();
            return {};
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        return rdm::Device::Instance().GetLabel();
    }

    // E120_FACTORY_DEFAULTS		0x0090
    void SetFactoryDefaults() {
        RDM_DEBUG_ENTRY();
        auto& rdm_device = rdm::Device::Instance();

        rdm_device.SetFactoryDefaults();

        assert(personalities_ != nullptr);

        SetPersonalityCurrent(rdm::kRootDevice, kDefaultCurrentPersonality);
        SetDmxStartAddress(rdm::kRootDevice, dmx_start_address_factory_default_);

        memcpy(&sub_device_info_, rdm_device.GetDeviceInfo(), sizeof(struct rdm::device::Info));

#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
        sub_devices_.SetFactoryDefaults();
#endif // CONFIG_RDM_ENABLE_SUBDEVICES

        checksum_ = CalculateChecksum();
        is_factory_defaults_ = true;

        rdm::device::SetFactoryDefaults();

        RDM_DEBUG_EXIT();
    }

    bool GetFactoryDefaults() {
        RDM_DEBUG_ENTRY();

        if (is_factory_defaults_) {
            if (!rdm::Device::Instance().GetFactoryDefaults()) {
                is_factory_defaults_ = false;

                RDM_DEBUG_EXIT();
                return false;
            }

            if (checksum_ != CalculateChecksum()) {
                is_factory_defaults_ = false;

                RDM_DEBUG_EXIT();
                return false;
            }

#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            if (!sub_devices_.GetFactoryDefaults()) {
                is_factory_defaults_ = false;

                RDM_DEBUG_EXIT();
                return false;
            }
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        RDM_DEBUG_EXIT();
        return is_factory_defaults_;
    }

    // E120_LANGUAGE				0x00B0
    void SetLanguage(const char language[2]) {
        language_[0] = language[0];
        language_[1] = language[1];
    }
    [[nodiscard]] const char* GetLanguage() const { return language_; }

    // E120_DMX_START_ADDRESS		0x00F0
    void SetDmxStartAddress(uint16_t sub_device, uint16_t dmx_start_address) {
        RDM_DEBUG_ENTRY();

        if (dmx_start_address == 0 || dmx_start_address > dmxnode::kUniverseSize) {
            return;
        }

        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            sub_devices_.SetDmxStartAddress(sub_device, dmx_start_address);
#else
            SUBDEVICES_NOT_ENABLED();
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
            return;
        }

        const auto kCurrentPersonality = rdm::Device::Instance().GetCurrentPersonality();
        assert(kCurrentPersonality >= 1);
        const auto* personality = personalities_[kCurrentPersonality - 1];
        assert(personality != nullptr);

        auto* dmx_node_output_type = personality->GetDmxNodeOutputType();

        if (dmx_node_output_type != nullptr) {
            if (dmx_node_output_type->SetDmxStartAddress(dmx_start_address)) {
                rdm::Device::Instance().SetDmxStartAddress(dmx_start_address);
            }

            DmxStartAddressUpdate();
        }

        RDM_DEBUG_EXIT();
    }

    uint16_t GetDmxStartAddress(uint16_t sub_device = rdm::kRootDevice) {
        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            return sub_devices_.GetDmxStartAddress(sub_device);
#else
            SUBDEVICES_NOT_ENABLED();
            return UINT16_MAX;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        return rdm::Device::Instance().GetDmxStartAddress();
    }

    // E120_SLOT_INFO				0x0120
    bool GetSlotInfo(uint16_t sub_device, uint16_t slot_offset, rdm::slotinfo::SlotInfo& slot_info) {
        if (sub_device != rdm::kRootDevice) {
            return false; // TODO(a): GetSlotInfo SubDevice
        }

        const auto kCurrentPersonality = rdm::Device::Instance().GetCurrentPersonality();
        assert(kCurrentPersonality >= 1);
        const auto* personality = personalities_[kCurrentPersonality - 1];
        auto* dmx_node_output_type = personality->GetDmxNodeOutputType();

        return dmx_node_output_type->GetSlotInfo(slot_offset, slot_info);
    }

    uint16_t GetDmxFootPrint(uint16_t sub_device = rdm::kRootDevice) {
        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            return sub_devices_.GetDmxFootPrint(sub_device);
#else
            SUBDEVICES_NOT_ENABLED();
            return 0;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        return rdm::Device::Instance().GetDmxFootprint();
    }

    // Personalities
    rdm::Personality* GetPersonality(uint16_t sub_device, uint8_t personality) {
        assert(personality >= 1);

        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            return sub_devices_.GetPersonality(sub_device, personality);
#else
            SUBDEVICES_NOT_ENABLED();
            return nullptr;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        assert(personality <= rdm::Device::Instance().GetPersonalityCount());

        return personalities_[personality - 1];
    }

    uint8_t GetPersonalityCount(uint16_t sub_device = rdm::kRootDevice) {
        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            return sub_devices_.GetPersonalityCount(sub_device);
#else
            SUBDEVICES_NOT_ENABLED();
            return 0;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        return rdm::Device::Instance().GetPersonalityCount();
    }

    void SetPersonalityCurrent(uint16_t sub_device, uint8_t personality) {
        assert(personality >= 1);

        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            sub_devices_.SetPersonalityCurrent(sub_device, personality);
#else
            SUBDEVICES_NOT_ENABLED();
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
            return;
        }

        auto& rdm_device = rdm::Device::Instance();

        rdm_device.SetCurrentPersonality(personality);

        assert(personality <= rdm_device.GetCurrentPersonality());

        const auto* p_personality = personalities_[personality - 1];
        assert(p_personality != nullptr);

        auto* dmx_node_output_type = p_personality->GetDmxNodeOutputType();

        if (dmx_node_output_type != nullptr) {
            rdm_device.SetDmxFootprint(dmx_node_output_type->GetDmxFootprint());
            rdm_device.SetDmxStartAddress(dmx_node_output_type->GetDmxStartAddress());

            PersonalityUpdate(dmx_node_output_type);
        }
    }

    uint8_t GetPersonalityCurrent(uint16_t sub_device = rdm::kRootDevice) {
        if (sub_device != rdm::kRootDevice) {
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
            return sub_devices_.GetPersonalityCurrent(sub_device);
#else
            SUBDEVICES_NOT_ENABLED();
            return 1;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        }

        return rdm::Device::Instance().GetCurrentPersonality();
    }

    virtual void PersonalityUpdate([[maybe_unused]] DmxNodeOutputType* dmx_node_output_type) {}
    virtual void DmxStartAddressUpdate() {}

    static DeviceResponder* Get() { return s_this; }

   private:
    uint16_t CalculateChecksum() {
        auto& rdm_device = rdm::Device::Instance();

        auto checksum = rdm_device.GetDmxStartAddress();
        checksum = static_cast<uint16_t>(checksum + rdm_device.GetCurrentPersonality());
        return checksum;
    }

    rdm::Sensors sensors_;
    rdm::SubDevices sub_devices_;
    rdm::Personality** personalities_;
    rdm::device::Info sub_device_info_;
    char language_[2]{kLanguage[0], kLanguage[1]};
    bool is_factory_defaults_{true};
    uint16_t checksum_{0};
    uint16_t dmx_start_address_factory_default_{dmxnode::kStartAddressDefault};

    static inline DeviceResponder* s_this;
};
} // namespace rdm
#endif // LIB_RDM_INCLUDE_RDM_DEVICERESPONDER_H_
