/**
 * @file dmx_debug.h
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

#ifndef DMX_DEBUG_H_
#define DMX_DEBUG_H_

namespace dmx {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_DMX
    true;
#else
    false;
#endif
} // namespace dmx

namespace dmxsend {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_DMXSEND
    true;
#else
    false;
#endif
} // namespace dmxsend

namespace dmxconfigudp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_DMXCONFIGUDP
    true;
#else
    false;
#endif
} // namespace dmxconfigudp

#include "firmware/debug/debug_debug.h" // IWYU pragma: keep

#ifdef DEBUG_DMX
inline constexpr bool kDebugDmxEnabled = true;
#define DMX_DEBUG_ENTRY() DEBUG_ENTRY()
#define DMX_DEBUG_EXIT() DEBUG_EXIT()
#define DMX_DEBUG_PRINTF(...) DEBUG_PRINTF(__VA_ARGS__)
#define DMX_DEBUG_PUTS(...) DEBUG_PUTS(__VA_ARGS__)
#else
inline constexpr bool kDebugDmxEnabled = false;
#define DMX_DEBUG_ENTRY() \
    do {                  \
    } while (false)
#define DMX_DEBUG_EXIT() \
    do {                 \
    } while (false)
#define DMX_DEBUG_PRINTF(...) \
    do {                      \
    } while (false)
#define DMX_DEBUG_PUTS(...) \
    do {                    \
    } while (false)
#endif // DEBUG_DMX

#ifdef DEBUG_DMXSEND
inline constexpr bool kDebugDmxSendEnabled = true;
#define DMXSEND_DEBUG_ENTRY() DEBUG_ENTRY()
#define DMXSEND_DEBUG_EXIT() DEBUG_EXIT()
#define DMXSEND_DEBUG_PRINTF(...) DEBUG_PRINTF(__VA_ARGS__)
#define DMXSEND_DEBUG_PUTS(...) DEBUG_PUTS(__VA_ARGS__)
#else
inline constexpr bool kDebugDmxSendEnabled = false;
#define DMXSEND_DEBUG_ENTRY() \
    do {                      \
    } while (false)
#define DMXSEND_DEBUG_EXIT() \
    do {                     \
    } while (false)
#define DMXSEND_DEBUG_PRINTF(...) \
    do {                          \
    } while (false)
#define DMXSEND_DEBUG_PUTS(...) \
    do {                        \
    } while (false)
#endif // DEBUG_DMXSEND

#ifdef DEBUG_DMXCONFIGUDP
inline constexpr bool kDebugDmxConfigUdpEnabled = true;
#define DMXCONFIGUDP_DEBUG_ENTRY() DEBUG_ENTRY()
#define DMXCONFIGUDP_DEBUG_EXIT() DEBUG_EXIT()
#define DMXCONFIGUDP_DEBUG_PRINTF(...) DEBUG_PRINTF(__VA_ARGS__)
#define DMXCONFIGUDP_DEBUG_PUTS(...) DEBUG_PUTS(__VA_ARGS__)
#else
inline constexpr bool kDebugDmxConfigUdpEnabled = false;
#define DMXCONFIGUDP_DEBUG_ENTRY() \
    do {                           \
    } while (false)
#define DMXCONFIGUDP_DEBUG_EXIT() \
    do {                          \
    } while (false)
#define DMXCONFIGUDP_DEBUG_PRINTF(...) \
    do {                               \
    } while (false)
#define DMXCONFIGUDP_DEBUG_PUTS(...) \
    do {                             \
    } while (false)
#endif // DEBUG_DMXCONFIGUDP

#endif // DMX_DEBUG_H_
