/**
 * @file multicast.cpp
 *
 */
/* Copyright (C) 2025-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include <cstdint>
#include <cstddef>

#include "gd32_enet.h"
#include "ip4/address.h"
#include "../debug.h"
#include "gd32.h" // IWYU pragma: keep

namespace network {
uint32_t Crc(const uint8_t* data, size_t length);
}

namespace emac::multicast {

void EnableHashFilter() {
    EMAC_IGMP_DEBUG_ENTRY();

    gd32::enet::ResetHash();
    gd32::enet::FilterFeatureDisable<ENET_MULTICAST_FILTER_PASS>();
    gd32::enet::FilterFeatureEnable<ENET_MULTICAST_FILTER_HASH_MODE>();

    EMAC_IGMP_DEBUG_EXIT();
}
void DisableHashFilter() {
    EMAC_IGMP_DEBUG_ENTRY();

    gd32::enet::FilterFeatureDisable<ENET_MULTICAST_FILTER_HASH_MODE>();
    gd32::enet::FilterFeatureEnable<ENET_MULTICAST_FILTER_PASS>();

    EMAC_IGMP_DEBUG_EXIT();
}

void SetHash(const uint8_t* mac_addr) {
    EMAC_IGMP_DEBUG_ENTRY();

    const auto kCrc = network::Crc(mac_addr, 6);
    const auto kHash = (kCrc >> 26) & 0x3F;

    gd32::enet::FilterSetHash(kHash);

    EMAC_IGMP_DEBUG_PRINTF("MAC: " MACSTR " -> CRC32: 0x%08X -> Hash Index: %u", MAC2STR(mac_addr), static_cast<unsigned>(kCrc), static_cast<unsigned>(kHash));
    EMAC_IGMP_DEBUG_EXIT();
}

void ResetHash() {
    EMAC_IGMP_DEBUG_ENTRY();

    gd32::enet::ResetHash();

    EMAC_IGMP_DEBUG_EXIT();
}
} // namespace emac::multicast