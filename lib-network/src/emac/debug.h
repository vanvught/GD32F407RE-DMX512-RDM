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

#ifndef LIB_NETWORK_SRC_EMAC_DEBUG_H_
#define LIB_NETWORK_SRC_EMAC_DEBUG_H_

#include "firmware/debug/debug_debug.h"

namespace network::emac {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_EMAC
    true;
#else
    false;
#endif // DEBUG_EMAC

namespace phy {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_EMAC_PHY
    true;
#else
    false;
#endif // DEBUG_EMAC_PHY
} // namespace phy

namespace igmp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_EMAC_IGMP
    true;
#else
    false;
#endif // DEBUG_EMAC_IGMP
} // namespace phy
} // namespace network::emac

#define EMAC_DEBUG_ENTRY()                            \
    do {                                              \
        if constexpr (network::emac::kDebugEnabled) { \
            DEBUG_ENTRY();                            \
        }                                             \
    } while (false)

#define EMAC_DEBUG_EXIT()                             \
    do {                                              \
        if constexpr (network::emac::kDebugEnabled) { \
            DEBUG_EXIT();                             \
        }                                             \
    } while (false)

#define EMAC_DEBUG_PRINTF(...)                        \
    do {                                              \
        if constexpr (network::emac::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                \
        }                                             \
    } while (false)

#define EMAC_DEBUG_PUTS(...)                          \
    do {                                              \
        if constexpr (network::emac::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                  \
        }                                             \
    } while (false)

//---

#define EMAC_PHY_DEBUG_ENTRY()                             \
    do {                                                   \
        if constexpr (network::emac::phy::kDebugEnabled) { \
            DEBUG_ENTRY();                                 \
        }                                                  \
    } while (false)

#define EMAC_PHY_DEBUG_EXIT()                              \
    do {                                                   \
        if constexpr (network::emac::phy::kDebugEnabled) { \
            DEBUG_EXIT();                                  \
        }                                                  \
    } while (false)

#define EMAC_PHY_DEBUG_PRINTF(...)                         \
    do {                                                   \
        if constexpr (network::emac::phy::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                     \
        }                                                  \
    } while (false)

#define EMAC_PHY_DEBUG_PUTS(...)                           \
    do {                                                   \
        if constexpr (network::emac::phy::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                       \
        }                                                  \
    } while (false)
    
    //---

    #define EMAC_IGMP_DEBUG_ENTRY()                             \
        do {                                                   \
            if constexpr (network::emac::igmp::kDebugEnabled) { \
                DEBUG_ENTRY();                                 \
            }                                                  \
        } while (false)

    #define EMAC_IGMP_DEBUG_EXIT()                              \
        do {                                                   \
            if constexpr (network::emac::igmp::kDebugEnabled) { \
                DEBUG_EXIT();                                  \
            }                                                  \
        } while (false)

    #define EMAC_IGMP_DEBUG_PRINTF(...)                         \
        do {                                                   \
            if constexpr (network::emac::igmp::kDebugEnabled) { \
                DEBUG_PRINTF(__VA_ARGS__);                     \
            }                                                  \
        } while (false)

    #define EMAC_IGMP_DEBUG_PUTS(...)                           \
        do {                                                   \
            if constexpr (network::emac::igmp::kDebugEnabled) { \
                DEBUG_PUTS(__VA_ARGS__);                       \
            }                                                  \
        } while (false)

#endif // LIB_NETWORK_SRC_EMAC_DEBUG_H_
