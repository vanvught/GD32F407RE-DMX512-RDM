/**
 * @file rdm_message.h
 *
 */
/* Copyright (C) 2017-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef RDM_MESSAGE_H_
#define RDM_MESSAGE_H_

#include <cassert>
#include <cstdint>
#include <cstring>

#include "rdm.h"
#include "e120.h"
#include "rdm_e120.h"
#include "rdm_debug.h"
#include "rdm_message_print.h"
#include "timing.h"

namespace rdm {
class Message final {
   public:
    Message() {
        message_.start_code = E120_SC_RDM;
        message_.sub_start_code = E120_SC_SUB_MESSAGE;
        message_.message_length = rdm::kMessageMinimumSize;
        memcpy(message_.source_uid, rdm::kUidAll, rdm::kUidSize);
        memcpy(message_.destination_uid, rdm::kUidAll, rdm::kUidSize);
        message_.slot16.port_id = 1;
        message_.message_count = 0;
        message_.sub_device[0] = 0;
        message_.sub_device[1] = 0;
        message_.param_data_length = 0;
    }

    void SetPortID(uint8_t port_id) {
        assert(port_id > 0);
        message_.slot16.port_id = port_id;
    }

    void SetSrcUid(const uint8_t* src_uid) { memcpy(message_.source_uid, src_uid, rdm::kUidSize); }

    void SetDstUid(const uint8_t* dst_uid) { memcpy(message_.destination_uid, dst_uid, rdm::kUidSize); }

    void SetSubDevice(uint16_t sub_device) {
        message_.sub_device[0] = static_cast<uint8_t>(sub_device >> 8);
        message_.sub_device[1] = static_cast<uint8_t>(sub_device);
    }

    void SetCc(uint8_t cc) { message_.command_class = cc; }

    void SetPid(uint16_t pid) {
        message_.param_id[0] = static_cast<uint8_t>(pid >> 8);
        message_.param_id[1] = static_cast<uint8_t>(pid);
    }

    void SetPd(std::span<const uint8_t> param_data = {}) {
        constexpr auto kMaxParamDataLength = UINT8_MAX - rdm::kMessageMinimumSize;

        if (param_data.size() > kMaxParamDataLength) [[unlikely]] {
            assert(false && "Invalid RDM parameter data length");
            return;
        }

        if (!param_data.empty()) {
            memcpy(message_.param_data, param_data.data(), param_data.size());
        }

        message_.param_data_length = static_cast<uint8_t>(param_data.size());
        message_.message_length = static_cast<uint8_t>(rdm::kMessageMinimumSize + param_data.size());
    }

    void Transmit(uint32_t port_index, dmx::rdm::rx::Mode mode = dmx::rdm::rx::Mode::kNormal) {
        Rdm::Transmit(port_index, message_, mode);
        transmit_micros_ = timing::Micros();
    }

    [[nodiscard]] uint32_t TransmitMicros() const { return transmit_micros_; }

   private:
    uint32_t transmit_micros_{0};
    struct e120::Message message_;
};
} // namespace rdm

#endif // RDM_MESSAGE_H_
