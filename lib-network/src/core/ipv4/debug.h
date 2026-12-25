/**
 * @file debug.h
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

#ifndef LIB_NETWORK_SRC_CORE_IPV4_DEBUG_H_
#define LIB_NETWORK_SRC_CORE_IPV4_DEBUG_H_

#include "firmware/debug/debug_debug.h"
namespace network::core::ip4 {
namespace acd {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_IP4_ACD
    true;
#else
    false;
#endif // DEBUG_NETWORK_IP4_ACD
} // namespace acd

namespace arp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_IP4_ARP
    true;
#else
    false;
#endif // DEBUG_NETWORK_IP4_ARP
} // namespace arp

namespace autoip {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_IP4_AUTOIP
    true;
#else
    false;
#endif // DEBUG_NETWORK_IP4_AUTOIP
} // namespace autoip

namespace dhcp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_IP4_DHCP
    true;
#else
    false;
#endif // DEBUG_NETWORK_IP4_DHCP
} // namespace dhcp

namespace icmp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_IP4_ICMP
    true;
#else
    false;
#endif // DEBUG_NETWORK_IP4_ICMP
} // namespace icmp

namespace igmp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_IP4_IGMP
    true;
#else
    false;
#endif // DEBUG_NETWORK_IP4_IGMP
} // namespace igmp
} // namespace network::core::ip4

#define ACD_DEBUG_ENTRY()                                       \
    do {                                                        \
        if constexpr (network::core::ip4::acd::kDebugEnabled) { \
            DEBUG_ENTRY();                                      \
        }                                                       \
    } while (false)

#define ACD_DEBUG_EXIT()                                        \
    do {                                                        \
        if constexpr (network::core::ip4::acd::kDebugEnabled) { \
            DEBUG_EXIT();                                       \
        }                                                       \
    } while (false)

#define ACD_DEBUG_PRINTF(...)                                   \
    do {                                                        \
        if constexpr (network::core::ip4::acd::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                          \
        }                                                       \
    } while (false)

#define ACD_DEBUG_PUTS(...)                                     \
    do {                                                        \
        if constexpr (network::core::ip4::acd::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                            \
        }                                                       \
    } while (false)

// --

#define ARP_DEBUG_ENTRY()                                       \
    do {                                                        \
        if constexpr (network::core::ip4::arp::kDebugEnabled) { \
            DEBUG_ENTRY();                                      \
        }                                                       \
    } while (false)

#define ARP_DEBUG_EXIT()                                        \
    do {                                                        \
        if constexpr (network::core::ip4::arp::kDebugEnabled) { \
            DEBUG_EXIT();                                       \
        }                                                       \
    } while (false)

#define ARP_DEBUG_PRINTF(...)                                   \
    do {                                                        \
        if constexpr (network::core::ip4::arp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                          \
        }                                                       \
    } while (false)

#define ARP_DEBUG_PUTS(...)                                     \
    do {                                                        \
        if constexpr (network::core::ip4::arp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                            \
        }                                                       \
    } while (false)

// --

#define AUTOIP_DEBUG_ENTRY()                                       \
    do {                                                           \
        if constexpr (network::core::ip4::autoip::kDebugEnabled) { \
            DEBUG_ENTRY();                                         \
        }                                                          \
    } while (false)

#define AUTOIP_DEBUG_EXIT()                                        \
    do {                                                           \
        if constexpr (network::core::ip4::autoip::kDebugEnabled) { \
            DEBUG_EXIT();                                          \
        }                                                          \
    } while (false)

#define AUTOIP_DEBUG_PRINTF(...)                                   \
    do {                                                           \
        if constexpr (network::core::ip4::autoip::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                             \
        }                                                          \
    } while (false)

#define AUTOIP_DEBUG_PUTS(...)                                     \
    do {                                                           \
        if constexpr (network::core::ip4::autoip::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                               \
        }                                                          \
    } while (false)

// --

#define DHCP_DEBUG_ENTRY()                                       \
    do {                                                         \
        if constexpr (network::core::ip4::dhcp::kDebugEnabled) { \
            DEBUG_ENTRY();                                       \
        }                                                        \
    } while (false)

#define DHCP_DEBUG_EXIT()                                        \
    do {                                                         \
        if constexpr (network::core::ip4::dhcp::kDebugEnabled) { \
            DEBUG_EXIT();                                        \
        }                                                        \
    } while (false)

#define DHCP_DEBUG_PRINTF(...)                                   \
    do {                                                         \
        if constexpr (network::core::ip4::dhcp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                           \
        }                                                        \
    } while (false)

#define DHCP_DEBUG_PUTS(...)                                     \
    do {                                                         \
        if constexpr (network::core::ip4::dhcp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                             \
        }                                                        \
    } while (false)

// --

#define ICMP_DEBUG_ENTRY()                                       \
    do {                                                         \
        if constexpr (network::core::ip4::icmp::kDebugEnabled) { \
            DEBUG_ENTRY();                                       \
        }                                                        \
    } while (false)

#define ICMP_DEBUG_EXIT()                                        \
    do {                                                         \
        if constexpr (network::core::ip4::icmp::kDebugEnabled) { \
            DEBUG_EXIT();                                        \
        }                                                        \
    } while (false)

#define ICMP_DEBUG_PRINTF(...)                                   \
    do {                                                         \
        if constexpr (network::core::ip4::icmp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                           \
        }                                                        \
    } while (false)

#define ICMP_DEBUG_PUTS(...)                                     \
    do {                                                         \
        if constexpr (network::core::ip4::icmp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                             \
        }                                                        \
    } while (false)

// --

#define IGMP_DEBUG_ENTRY()                                       \
    do {                                                         \
        if constexpr (network::core::ip4::igmp::kDebugEnabled) { \
            DEBUG_ENTRY();                                       \
        }                                                        \
    } while (false)

#define IGMP_DEBUG_EXIT()                                        \
    do {                                                         \
        if constexpr (network::core::ip4::igmp::kDebugEnabled) { \
            DEBUG_EXIT();                                        \
        }                                                        \
    } while (false)

#define IGMP_DEBUG_PRINTF(...)                                   \
    do {                                                         \
        if constexpr (network::core::ip4::igmp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                           \
        }                                                        \
    } while (false)

#define IGMP_DEBUG_PUTS(...)                                     \
    do {                                                         \
        if constexpr (network::core::ip4::igmp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                             \
        }                                                        \
    } while (false)

#endif // LIB_NETWORK_SRC_CORE_IPV4_DEBUG_H_
