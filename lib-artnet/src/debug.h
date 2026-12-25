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

#ifndef LIB_ARTNET_SRC_DEBUG_H_
#define LIB_ARTNET_SRC_DEBUG_H_

#include "firmware/debug/debug_debug.h" // IWYU pragma: keep

namespace artnet {
namespace poll {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_ARTNET_POLL
    true;
#else
    false;
#endif // DEBUG_ARTNET_POLL
} // namespace poll

namespace rdm {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_ARTNET_RDM
    true;
#else
    false;
#endif // DEBUG_ARTNET_RDM
} // namespace rdm

namespace ipprog {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_ARTNET_IPPROG
    true;
#else
    false;
#endif // DEBUG_ARTNET_IPPROG
} // namespace ipprog

} // namespace artnet

#define ARTNET_RDM_DEBUG_ENTRY()                    \
    do {                                            \
        if constexpr (artnet::rdm::kDebugEnabled) { \
            DEBUG_ENTRY();                          \
        }                                           \
    } while (false)

#define ARTNET_RDM_DEBUG_EXIT()                     \
    do {                                            \
        if constexpr (artnet::rdm::kDebugEnabled) { \
            DEBUG_EXIT();                           \
        }                                           \
    } while (false)

#define ARTNET_RDM_DEBUG_PRINTF(...)                \
    do {                                            \
        if constexpr (artnet::rdm::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);              \
        }                                           \
    } while (false)

#define ARTNET_RDM_DEBUG_PUTS(...)                  \
    do {                                            \
        if constexpr (artnet::rdm::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                \
        }                                           \
    } while (false)

//---

#define ARTNET_IPPROG_DEBUG_ENTRY()                    \
    do {                                               \
        if constexpr (artnet::ipprog::kDebugEnabled) { \
            DEBUG_ENTRY();                             \
        }                                              \
    } while (false)

#define ARTNET_IPPROG_DEBUG_EXIT()                     \
    do {                                               \
        if constexpr (artnet::ipprog::kDebugEnabled) { \
            DEBUG_EXIT();                              \
        }                                              \
    } while (false)

#define ARTNET_IPPROG_DEBUG_PRINTF(...)                \
    do {                                               \
        if constexpr (artnet::ipprog::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);                 \
        }                                              \
    } while (false)

#define ARTNET_IPPROG_DEBUG_PUTS(...)                  \
    do {                                               \
        if constexpr (artnet::ipprog::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                   \
        }                                              \
    } while (false)

//---

#define ARTNET_POLL_DEBUG_ENTRY()                    \
    do {                                             \
        if constexpr (artnet::poll::kDebugEnabled) { \
            DEBUG_ENTRY();                           \
        }                                            \
    } while (false)

#define ARTNET_POLL_DEBUG_EXIT()                     \
    do {                                             \
        if constexpr (artnet::poll::kDebugEnabled) { \
            DEBUG_EXIT();                            \
        }                                            \
    } while (false)

#define ARTNET_POLL_DEBUG_PRINTF(...)                \
    do {                                             \
        if constexpr (artnet::poll::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);               \
        }                                            \
    } while (false)

#define ARTNET_POLL_DEBUG_PUTS(...)                  \
    do {                                             \
        if constexpr (artnet::poll::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                 \
        }                                            \
    } while (false)

#endif // LIB_ARTNET_SRC_DEBUG_H_
