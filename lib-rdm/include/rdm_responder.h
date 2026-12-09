/**
 * @file rdm_responder.h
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

#ifndef RDM_RESPONDER_H_
#define RDM_RESPONDER_H_

#include <cstdint>
#include <cassert>

#include "rdm.h"
#include "rdmhandler.h"
#include "rdm_deviceresponder.h"
#include "rdm_personality.h"
#include "dmxreceiver.h"
#include "dmxnode_outputtype.h"
#include "rdm_message_print.h"
#include "rdm_debug.h"
#include "e120.h"
#include "firmware/debug/debug_debug.h"

#ifdef NODE_RDMNET_LLRP_ONLY
#error "Cannot be both RDMNet Device and RDM Responder"
#endif // NODE_RDMNET_LLRP_ONLY

namespace configstore {
void Delay();
} // namespace configstore

namespace rdm {
namespace responder {
inline constexpr int kNoData = 0;
inline constexpr int kDiscoveryResponse = -1;
inline constexpr int kInvalidDataReceived = -2;
inline constexpr int kInvalidResponse = -3;
} // namespace responder

class Responder final : DMXReceiver, public rdm::DeviceResponder {
   public:
    Responder(rdm::Personality** personalities, uint32_t personality_count, uint32_t current_personality = rdm::DeviceResponder::kDefaultCurrentPersonality)
        : DMXReceiver(personalities[current_personality - 1]->GetDmxNodeOutputType()), rdm::DeviceResponder(personalities, personality_count, current_personality) {
        assert(s_this == nullptr);
        s_this = this;
    }

    ~Responder() override = default;

    void Init() {
        rdm::DeviceResponder::Init();
        // There is no DMXReceiver::Init()
    }

    int Run() {
        int16_t length;

#ifndef CONFIG_RDM_ENABLE_SUBDEVICES
        DMXReceiver::Run(length);
#else
        const auto* dmx_data_in = DMXReceiver::Run(length);

        if (rdm::SubDevices::Get()->GetCount() != 0) {
            if (length == -1) {
                if (is_sub_device_active) {
                    rdm::SubDevices::Get()->Stop();
                    is_sub_device_active = false;
                }
            } else if (dmx_data_in != nullptr) {
                rdm::SubDevices::Get()->SetData(dmx_data_in, static_cast<uint16_t>(length));
                if (!is_sub_device_active) {
                    rdm::SubDevices::Get()->Start();
                    is_sub_device_active = true;
                }
            }
        }
#endif // CONFIG_RDM_ENABLE_SUBDEVICES

        const auto kRdmDataIn = Rdm::Receive(0);
        const auto kDataReceived = kRdmDataIn.data;

        if (kRdmDataIn.data.empty()) [[likely]] {
            return rdm::responder::kNoData;
        }

        if constexpr (kDebugRdmEnabled) {
            rdm::message::Print(kRdmDataIn.data);
        }

        if (kDataReceived[0] == E120_SC_RDM) {
            assert(kRdmDataIn.data.size() >= rdm::kMessageMinimumSize + rdm::kMessageChecksumSize);

            const auto* rdm_in = reinterpret_cast<const struct e120::Message*>(kRdmDataIn.data.data());

            switch (rdm_in->command_class) {
                case E120_DISCOVERY_COMMAND:
                case E120_GET_COMMAND:
                case E120_SET_COMMAND:
                    RDMHandler::Instance().HandleData(&kDataReceived[1], reinterpret_cast<uint8_t*>(&rdm_command), RDMHandler::Type::kTypeRdm);
                    return HandleResponse({reinterpret_cast<const uint8_t*>(&rdm_command), sizeof(rdm_command)});
                    break;
                default:
                    DEBUG_PUTS("RDM_RESPONDER_INVALID_DATA_RECEIVED");
                    return rdm::responder::kInvalidDataReceived;
                    break;
            }
        }

        DEBUG_PUTS("RDM_RESPONDER_DISCOVERY_RESPONSE");
        return rdm::responder::kDiscoveryResponse;
    }

    void Print() {
        rdm::DeviceResponder::Print();
        DMXReceiver::Print();
    }

    void Start() {
        // There is no rdm::DeviceResponder::Start()
        DMXReceiver::Start();
    }

    void DmxDisableOutput(bool disable) { DMXReceiver::SetDisableOutput(disable); }

    static Responder* Get() { return s_this; }

    void PersonalityUpdate(uint32_t personality) __attribute__((weak));
    void DmxStartAddressUpdate(uint16_t dmx_start_address) __attribute__((weak));

   private:
    int HandleResponse(std::span<const uint8_t> response) {
        std::span<const uint8_t> response_data;

        if (!response.empty()) {
            if (response[0] == E120_SC_RDM) {
                if (response.size() >= rdm::kMessageMinimumSize) {
                    const auto* rdm = reinterpret_cast<const struct e120::Message*>(response.data());

                    const auto kLength = rdm->message_length + rdm::kMessageChecksumSize;

                    if ((rdm->message_length >= rdm::kMessageMinimumSize) && (kLength <= response.size())) {
                        response_data = response.first(kLength);

                        Rdm::TransmitRawRespondMessage(0, response_data);
                    }
                }
            } else if (response[0] == 0xFE) {
                constexpr auto kLength = sizeof(struct e120::discovery::Message);

                if (response.size() >= kLength) {
                    response_data = response.first(kLength);

                    Rdm::TransmitDiscoveryRespondMessage(0, response_data);
                }
            }
        }

        if constexpr (kDebugRdmEnabled) {
            if (!response_data.empty()) {
                rdm::message::Print(response_data);
            }
        }

        configstore::Delay();

        return response_data.empty() ? rdm::responder::kInvalidResponse : static_cast<int>(response_data.size());
    }

    void PersonalityUpdate(DmxNodeOutputType* dmx_node_output_type) override {
        DMXReceiver::SetDmxNodeOutputType(dmx_node_output_type);
        PersonalityUpdate(static_cast<uint32_t>(rdm::DeviceResponder::GetPersonalityCurrent(rdm::kRootDevice)));
    }

    void DmxStartAddressUpdate() override { DmxStartAddressUpdate(rdm::DeviceResponder::GetDmxStartAddress(rdm::kRootDevice)); }

    static inline e120::Message rdm_command;
    static inline bool is_sub_device_active;

    static inline Responder* s_this;
};
} // namespace rdm
#endif // RDM_RESPONDER_H_
