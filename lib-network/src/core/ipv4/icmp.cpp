/**
 * @file icmp.cpp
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

#ifndef CONFIG_ICMP_NO_OPTIMIZE
#pragma GCC push_options
#pragma GCC optimize("O2")
#pragma GCC optimize("no-tree-loop-distribute-patterns")
#endif // CONFIG_ICMP_NO_OPTIMIZE

#include <cstdint>
#include <cstring>
#include <bit>

#include "core/netif.h"
#include "../memcpy.h"
#include "../private.h"
#include "core/protocol/icmp.h"
#include "core/protocol/ethernet.h"

namespace network::icmp {
__attribute__((hot)) void Input(struct Header* p_icmp) {
    if (p_icmp->icmp.type == icmp::Type::kEcho) {
        if (p_icmp->icmp.code == kCodeEcho) {
            // Ethernet
            std::memcpy(p_icmp->ether.dst, p_icmp->ether.src, network::ethernet::kAddressLength);
            std::memcpy(p_icmp->ether.src, netif::global::netif_default.hwaddr, network::ethernet::kAddressLength);
            // IPv4
            p_icmp->ip4.id = static_cast<uint16_t>(~p_icmp->ip4.id);

            const auto kIpDestination = network::MemcpyIp(p_icmp->ip4.dst);

            std::memcpy(p_icmp->ip4.dst, p_icmp->ip4.src, network::ip4::kAddressLength);

            if (kIpDestination == netif::global::netif_default.secondary_ip.addr) {
                network::MemcpyIp(p_icmp->ip4.src, netif::global::netif_default.secondary_ip.addr);
            } else {
                network::MemcpyIp(p_icmp->ip4.src, netif::global::netif_default.ip.addr);
            }

            p_icmp->ip4.chksum = 0;
#ifndef CHECKSUM_BY_HARDWARE
            p_icmp->ip4.chksum = Chksum(reinterpret_cast<void*>(&p_icmp->ip4), 20); // TODO(avv)
#endif // CHECKSUM_BY_HARDWARE
                                                                                    // ICMP
            p_icmp->icmp.type = icmp::Type::kEchoReply;
            p_icmp->icmp.checksum = 0;
#ifndef CHECKSUM_BY_HARDWARE
            p_icmp->icmp.checksum = Chksum(reinterpret_cast<void*>(&p_icmp->ip4), static_cast<uint32_t>(std::byteswap<uint16_t>(p_icmp->ip4.len)));
#endif // CHECKSUM_BY_HARDWARE
            emac::eth::Send(reinterpret_cast<void*>(p_icmp), static_cast<uint32_t>(sizeof(struct network::ethernet::Header) + std::byteswap<uint16_t>(p_icmp->ip4.len)));
        }
    }
}
} // namespace network::icmp

#ifndef CONFIG_ICMP_NO_OPTIMIZE
#pragma GCC pop_options
#endif // CONFIG_ICMP_NO_OPTIMIZE
