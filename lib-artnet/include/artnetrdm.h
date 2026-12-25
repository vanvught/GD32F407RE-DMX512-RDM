/**
 * @file artnetrdm.h
 *
 */
/* Copyright (C) 2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_ARTNET_INCLUDE_ARTNETRDM_H_
#define LIB_ARTNET_INCLUDE_ARTNETRDM_H_

#include <cstddef>
#include <cstdint>
#include <span>

#include "artnet.h"
#include "rdmconst.h"
#include "e120.h"
#include "rdm_e120.h"

namespace artnet::rdm {
inline constexpr auto kHeaderSize = offsetof(artnet::ArtRdm, rdm_packet);
inline constexpr auto kPacketCapacity = sizeof(artnet::ArtRdm::rdm_packet);

static_assert(kHeaderSize == 24);
static_assert(kPacketCapacity == 256);

[[nodiscard]] inline std::span<const uint8_t> Validate(std::span<const uint8_t> packet) {
    constexpr auto kMinimumSize = kHeaderSize + ::rdm::kMessageMinimumSize + ::rdm::kMessageChecksumSize - 1U;

    if (packet.size() < kMinimumSize) [[unlikely]] {
        return {};
    }

    const auto* art_rdm = reinterpret_cast<const artnet::ArtRdm*>(packet.data());

    if (art_rdm->rdm_version != 0x01) [[unlikely]] {
        return {};
    }

    const auto* message = reinterpret_cast<const ::e120::MessageNoSc*>(art_rdm->rdm_packet);

    const auto kMessageLength = message->message_length;

    if ((kMessageLength < ::rdm::kMessageMinimumSize) || (kMessageLength != ::rdm::kMessageMinimumSize + message->param_data_length)) [[unlikely]] {
        return {};
    }

    const auto kRdmLength = kMessageLength + ::rdm::kMessageChecksumSize - 1U;

    if (kRdmLength > packet.size() - kHeaderSize) [[unlikely]] {
        return {};
    }

    return packet.subspan(kHeaderSize, kRdmLength);
}

} // namespace artnet::rdm

#endif // LIB_ARTNET_INCLUDE_ARTNETRDM_H_
