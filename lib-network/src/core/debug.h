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

#ifndef LIB_NETWORK_SRC_CORE_DEBUG_H_
#define LIB_NETWORK_SRC_CORE_DEBUG_H_

#include "firmware/debug/debug_debug.h"

namespace network::core::tcp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_TCP
    true;
#else
    false;
#endif // DEBUG_NETWORK_TCP
} // namespace network::core::tcp

namespace network::core::udp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_NETWORK_UDP
    true;
#else
    false;
#endif // DEBUG_NETWORK_UDP
} // namespace network::core::udp

// --

#define TCP_DEBUG_ENTRY()                                  \
    do {                                                   \
        if constexpr (network::core::tcp::kDebugEnabled) { \
            DEBUG_ENTRY();                                 \
        }                                                  \
    } while (false)

#define TCP_DEBUG_EXIT()                                   \
    do {                                                   \
        if constexpr (network::core::tcp::kDebugEnabled) { \
            DEBUG_EXIT();                                  \
        }                                                  \
    } while (false)

#define TCP_DEBUG_PRINTF(...)                              \
    do {                                                   \
        if constexpr (network::core::tcp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                     \
        }                                                  \
    } while (false)

#define TCP_DEBUG_PUTS(...)                                \
    do {                                                   \
        if constexpr (network::core::tcp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                       \
        }                                                  \
    } while (false)

// --

#define UDP_DEBUG_ENTRY()                                  \
    do {                                                   \
        if constexpr (network::core::udp::kDebugEnabled) { \
            DEBUG_ENTRY();                                 \
        }                                                  \
    } while (false)

#define UDP_DEBUG_EXIT()                                   \
    do {                                                   \
        if constexpr (network::core::udp::kDebugEnabled) { \
            DEBUG_EXIT();                                  \
        }                                                  \
    } while (false)

#define UDP_DEBUG_PRINTF(...)                              \
    do {                                                   \
        if constexpr (network::core::udp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                     \
        }                                                  \
    } while (false)

#define UDP_DEBUG_PUTS(...)                                \
    do {                                                   \
        if constexpr (network::core::udp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                       \
        }                                                  \
    } while (false)

#endif // LIB_NETWORK_SRC_CORE_DEBUG_H_
