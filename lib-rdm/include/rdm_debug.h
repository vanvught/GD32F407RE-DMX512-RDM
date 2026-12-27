/**
 * @file rdm_debug.h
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

#ifndef LIB_RDM_INCLUDE_RDM_DEBUG_H_
#define LIB_RDM_INCLUDE_RDM_DEBUG_H_

#include "firmware/debug/debug_debug.h"

namespace rdm {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_RDM
    true;
#else
    false;
#endif // DEBUG_RDM

inline constexpr bool kShowMessageEnabled =
#ifdef DEBUG_RDM_SHOW_MESSAGE
    true;
#else
    false;
#endif // DEBUG_RDM_SHOW_MESSAGE
} // namespace rdm

namespace rdm::device {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_RDM_DEVICE
    true;
#else
    false;
#endif // DEBUG_RDM_DEVICE
} // namespace rdm::device

namespace rdm::discovery {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_RDM_DISCOVERY
    true;
#else
    false;
#endif // DEBUG_RDM_DISCOVERY
} // namespace rdm::discovery

namespace rdm::llrp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_RDM_LLRP
    true;
#else
    false;
#endif // DEBUG_RDM_LLRP
} // namespace rdm::llrp

namespace rdmnet {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_RDMNET
    true;
#else
    false;
#endif // DEBUG_RDMNET
} // namespace rdmnet

namespace rdm::device::params {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_RDM_DEVICE_PARAMS
    true;
#else
    false;
#endif // DEBUG_RDM_DEVICE_PARAMS
} // namespace rdm::device::params

#define RDM_DEBUG_ENTRY()                   \
    do {                                    \
        if constexpr (rdm::kDebugEnabled) { \
            DEBUG_ENTRY();                  \
        }                                   \
    } while (false)

#define RDM_DEBUG_EXIT()                    \
    do {                                    \
        if constexpr (rdm::kDebugEnabled) { \
            DEBUG_EXIT();                   \
        }                                   \
    } while (false)

#define RDM_DEBUG_PRINTF(...)               \
    do {                                    \
        if constexpr (rdm::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);      \
        }                                   \
    } while (false)

#define RDM_DEBUG_PUTS(...)                 \
    do {                                    \
        if constexpr (rdm::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);        \
        }                                   \
    } while (false)

//---

#define RDM_DEVICE_PARAMS_DEBUG_ENTRY()                     \
    do {                                                    \
        if constexpr (rdm::device::params::kDebugEnabled) { \
            DEBUG_ENTRY();                                  \
        }                                                   \
    } while (false)

#define RDM_DEVICE_PARAMS_DEBUG_EXIT()                      \
    do {                                                    \
        if constexpr (rdm::device::params::kDebugEnabled) { \
            DEBUG_EXIT();                                   \
        }                                                   \
    } while (false)

#define RDM_DEVICE_PARAMS_DEBUG_PRINTF(...)                 \
    do {                                                    \
        if constexpr (rdm::device::params::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                      \
        }                                                   \
    } while (false)

#define RDM_DEVICE_PARAMS_DEBUG_PUTS(...)                   \
    do {                                                    \
        if constexpr (rdm::device::params::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                        \
        }                                                   \
    } while (false)

//---

#define RDM_DISCOVERY_DEBUG_ENTRY()                    \
    do {                                               \
        if constexpr (rdm::discovery::kDebugEnabled) { \
            DEBUG_ENTRY();                             \
        }                                              \
    } while (false)

#define RDM_DISCOVERY_DEBUG_EXIT()                     \
    do {                                               \
        if constexpr (rdm::discovery::kDebugEnabled) { \
            DEBUG_EXIT();                              \
        }                                              \
    } while (false)

#define RDM_DISCOVERY_DEBUG_PRINTF(...)                \
    do {                                               \
        if constexpr (rdm::discovery::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                 \
        }                                              \
    } while (false)

#define RDM_DISCOVERY_DEBUG_PUTS(...)                  \
    do {                                               \
        if constexpr (rdm::discovery::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                   \
        }                                              \
    } while (false)

//---

#define RDMNET_DEBUG_ENTRY()                   \
    do {                                       \
        if constexpr (rdmnet::kDebugEnabled) { \
            DEBUG_ENTRY();                     \
        }                                      \
    } while (false)

#define RDMNET_DEBUG_EXIT()                    \
    do {                                       \
        if constexpr (rdmnet::kDebugEnabled) { \
            DEBUG_EXIT();                      \
        }                                      \
    } while (false)

#define RDMNET_DEBUG_PRINTF(...)               \
    do {                                       \
        if constexpr (rdmnet::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);         \
        }                                      \
    } while (false)

#define RDMNET_DEBUG_PUTS(...)                 \
    do {                                       \
        if constexpr (rdmnet::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);           \
        }                                      \
    } while (false)

//---

#define RDM_LLRP_DEBUG_ENTRY()                    \
    do {                                          \
        if constexpr (rdm::llrp::kDebugEnabled) { \
            DEBUG_ENTRY();                        \
        }                                         \
    } while (false)

#define RDM_LLRP_DEBUG_EXIT()                     \
    do {                                          \
        if constexpr (rdm::llrp::kDebugEnabled) { \
            DEBUG_EXIT();                         \
        }                                         \
    } while (false)

#define RDM_LLRP_DEBUG_PRINTF(...)                \
    do {                                          \
        if constexpr (rdm::llrp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);            \
        }                                         \
    } while (false)

#define RDM_LLRP_DEBUG_PUTS(...)                  \
    do {                                          \
        if constexpr (rdm::llrp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);              \
        }                                         \
    } while (false)

#endif // LIB_RDM_INCLUDE_RDM_DEBUG_H_
