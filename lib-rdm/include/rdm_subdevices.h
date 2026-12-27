/**
 * @file rdm_subdevices.h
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

#ifndef LIB_RDM_INCLUDE_RDM_SUBDEVICES_H_
#define LIB_RDM_INCLUDE_RDM_SUBDEVICES_H_

#include <cstdint>
#include <cassert>
#include <string_view>

#include "rdm_subdevice.h"
#ifdef CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY
#include "subdevice/rdmsubdevicedummy.h"
#endif // CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY
#include "rdm_personality.h"
#include "rdm_debug.h"

#ifdef NODE_RDMNET_LLRP_ONLY
#undef CONFIG_RDM_ENABLE_SUBDEVICES
#endif // NODE_RDMNET_LLRP_ONLY

namespace rdm {
namespace subdevices {
inline constexpr auto kMax = 8;
inline constexpr auto kStore = 96; ///< Configuration store in bytes
} // namespace subdevices

class SubDevices {
   public:
    SubDevices() {
        RDM_DEBUG_ENTRY();
        assert(s_this == nullptr);
        s_this = this;

#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
        rdm_sub_device_ = new rdm::SubDevice*[rdm::subdevices::kMax];
        assert(rdm_sub_device_ != nullptr);

#ifdef CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY
        Add(new RDMSubDeviceDummy);
#endif // CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        RDM_DEBUG_EXIT();
    }

    ~SubDevices() {
        RDM_DEBUG_ENTRY();
        for (unsigned i = 0; i < count_; i++) {
            delete rdm_sub_device_[i];
            rdm_sub_device_[i] = nullptr;
        }

        delete[] rdm_sub_device_;

        count_ = 0;
        RDM_DEBUG_EXIT();
    }

    bool Add([[maybe_unused]] rdm::SubDevice* rdm_sub_device) {
        RDM_DEBUG_ENTRY();
#ifdef CONFIG_RDM_ENABLE_SUBDEVICES
        assert(rdm_sub_device_ != nullptr);

        if (rdm_sub_device_ == nullptr) {
            return false;
        }

        if (count_ == rdm::subdevices::kMax) {
            RDM_DEBUG_EXIT();
            return false;
        }

        assert(rdm_sub_device != nullptr);
        rdm_sub_device_[count_++] = rdm_sub_device;
#endif // CONFIG_RDM_ENABLE_SUBDEVICES
        RDM_DEBUG_EXIT();
        return true;
    }

    [[nodiscard]] uint16_t GetCount() const { return count_; }

    struct rdm::SubDevicesInfo* GetInfo(uint16_t sub_device) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        return rdm_sub_device_[sub_device - 1]->GetInfo();
    }

    uint16_t GetDmxFootPrint(uint16_t sub_device) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        return rdm_sub_device_[sub_device - 1]->GetDmxFootPrint();
    }

    rdm::Personality* GetPersonality(uint16_t sub_device, uint8_t personality) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        return rdm_sub_device_[sub_device - 1]->GetPersonality(personality);
    }

    uint8_t GetPersonalityCount(uint16_t sub_device) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        return rdm_sub_device_[sub_device - 1]->GetPersonalityCount();
    }

    uint8_t GetPersonalityCurrent(uint16_t sub_device) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        return rdm_sub_device_[sub_device - 1]->GetPersonalityCurrent();
    }

    void SetPersonalityCurrent(uint16_t sub_device, uint8_t personality) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        rdm_sub_device_[sub_device - 1]->SetPersonalityCurrent(personality);
    }

    // E120_DEVICE_LABEL			0x0082
    [[nodiscard]] std::string_view GetLabel(uint16_t sub_device) const {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);

        return rdm_sub_device_[sub_device - 1]->GetLabel();
    }

    void SetLabel(uint16_t sub_device, std::string_view label) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);

        rdm_sub_device_[sub_device - 1]->SetLabel(label);
    }

    // E120_FACTORY_DEFAULTS		0x0090
    bool GetFactoryDefaults() {
        for (uint32_t i = 0; i < count_; i++) {
            if (rdm_sub_device_[i] != nullptr) {
                if (!rdm_sub_device_[i]->GetFactoryDefaults()) {
                    return false;
                }
            }
        }

        return true;
    }

    void SetFactoryDefaults() {
        for (uint32_t i = 0; i < count_; i++) {
            if (rdm_sub_device_[i] != nullptr) {
                rdm_sub_device_[i]->SetFactoryDefaults();
            }
        }
    }

    // E120_DMX_START_ADDRESS		0x00F0
    uint16_t GetDmxStartAddress(uint16_t sub_device) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        return rdm_sub_device_[sub_device - 1]->GetDmxStartAddress();
    }

    void SetDmxStartAddress(uint16_t sub_device, uint16_t dmx_start_address) {
        assert((sub_device != 0) && (sub_device <= count_));
        assert(rdm_sub_device_[sub_device - 1] != nullptr);
        rdm_sub_device_[sub_device - 1]->SetDmxStartAddress(dmx_start_address);
    }

    void Start() {
        RDM_DEBUG_ENTRY();
        for (uint32_t i = 0; i < count_; i++) {
            if (rdm_sub_device_[i] != nullptr) {
                rdm_sub_device_[i]->Start();
            }
        }
        RDM_DEBUG_EXIT();
    }

    void Stop() {
        RDM_DEBUG_ENTRY();
        for (uint32_t i = 0; i < count_; i++) {
            if (rdm_sub_device_[i] != nullptr) {
                rdm_sub_device_[i]->Stop();
            }
        }
        RDM_DEBUG_EXIT();
    }

    void SetData(const uint8_t* data, uint32_t length) {
        for (uint32_t i = 0; i < count_; i++) {
            if (rdm_sub_device_[i] != nullptr) {
                if (length >= (static_cast<uint16_t>(rdm_sub_device_[i]->GetDmxStartAddress() + rdm_sub_device_[i]->GetDmxFootPrint()) - 1U)) {
                    rdm_sub_device_[i]->Data(data, length);
                }
            }
        }
    }

    static SubDevices* Get() { return s_this; }

   private:
    rdm::SubDevice** rdm_sub_device_{nullptr};
    uint16_t count_{0};

    static inline SubDevices* s_this;
};
} // namespace rdm
#endif // LIB_RDM_INCLUDE_RDM_SUBDEVICES_H_
