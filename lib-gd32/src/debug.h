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

#ifndef LIB_GD32_SRC_DEBUG_H_
#define LIB_GD32_SRC_DEBUG_H_

#include "firmware/debug/debug_debug.h"

namespace gd32::timers {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_GD32_TIMERS
    true;
#else
    false;
#endif // DEBUG_GD32_TIMERS
} // namespace gd32::timers

namespace gd32::pwm {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_GD32_PWM
    true;
#else
    false;
#endif // DEBUG_GD32_PWM
} // namespace gd32::pwm

namespace gd32::usb {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_GD32_USB
    true;
#else
    false;
#endif // DEBUG_GD32_USB
} // namespace gd32::usb

namespace gd32::trng {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_GD32_TRNG
    true;
#else
    false;
#endif // DEBUG_GD32_TRNG
} // namespace gd32::trng

namespace gd32::fmc {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_GD32_FMC
    true;
#else
    false;
#endif // DEBUG_GD32_FMC
} // namespace gd32::fmc

#define GD32_TIMERS_DEBUG_ENTRY()                    \
    do {                                             \
        if constexpr (gd32::timers::kDebugEnabled) { \
            DEBUG_ENTRY();                           \
        }                                            \
    } while (false)

#define GD32_TIMERS_DEBUG_EXIT()                     \
    do {                                             \
        if constexpr (gd32::timers::kDebugEnabled) { \
            DEBUG_EXIT();                            \
        }                                            \
    } while (false)

#define GD32_TIMERS_DEBUG_PRINTF(...)                \
    do {                                             \
        if constexpr (gd32::timers::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);               \
        }                                            \
    } while (false)

#define GD32_TIMERS_DEBUG_PUTS(...)                  \
    do {                                             \
        if constexpr (gd32::timers::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                 \
        }                                            \
    } while (false)

//---

#define GD32_PWM_DEBUG_ENTRY()                    \
    do {                                          \
        if constexpr (gd32::pwm::kDebugEnabled) { \
            DEBUG_ENTRY();                        \
        }                                         \
    } while (false)

#define GD32_PWM_DEBUG_EXIT()                     \
    do {                                          \
        if constexpr (gd32::pwm::kDebugEnabled) { \
            DEBUG_EXIT();                         \
        }                                         \
    } while (false)

#define GD32_PWM_DEBUG_PRINTF(...)                \
    do {                                          \
        if constexpr (gd32::pwm::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);            \
        }                                         \
    } while (false)

#define GD32_PWM_DEBUG_PUTS(...)                  \
    do {                                          \
        if constexpr (gd32::pwm::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);              \
        }                                         \
    } while (false)

//---

#define GD32_USB_DEBUG_ENTRY()                    \
    do {                                          \
        if constexpr (gd32::usb::kDebugEnabled) { \
            DEBUG_ENTRY();                        \
        }                                         \
    } while (false)

#define GD32_USB_DEBUG_EXIT()                     \
    do {                                          \
        if constexpr (gd32::usb::kDebugEnabled) { \
            DEBUG_EXIT();                         \
        }                                         \
    } while (false)

#define GD32_USB_DEBUG_PRINTF(...)                \
    do {                                          \
        if constexpr (gd32::usb::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);            \
        }                                         \
    } while (false)

#define GD32_USB_DEBUG_PUTS(...)                  \
    do {                                          \
        if constexpr (gd32::usb::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);              \
        }                                         \
    } while (false)

//---

#define GD32_TRNG_DEBUG_ENTRY()                    \
    do {                                           \
        if constexpr (gd32::trng::kDebugEnabled) { \
            DEBUG_ENTRY();                         \
        }                                          \
    } while (false)

#define GD32_TRNG_DEBUG_EXIT()                     \
    do {                                           \
        if constexpr (gd32::trng::kDebugEnabled) { \
            DEBUG_EXIT();                          \
        }                                          \
    } while (false)

#define GD32_TRNG_DEBUG_PRINTF(...)                \
    do {                                           \
        if constexpr (gd32::trng::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);             \
        }                                          \
    } while (false)

#define GD32_TRNG_DEBUG_PUTS(...)                  \
    do {                                           \
        if constexpr (gd32::trng::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);               \
        }                                          \
    } while (false)

//---

#define GD32_FMC_DEBUG_ENTRY()                    \
    do {                                          \
        if constexpr (gd32::fmc::kDebugEnabled) { \
            DEBUG_ENTRY();                        \
        }                                         \
    } while (false)

#define GD32_FMC_DEBUG_EXIT()                     \
    do {                                          \
        if constexpr (gd32::fmc::kDebugEnabled) { \
            DEBUG_EXIT();                         \
        }                                         \
    } while (false)

#define GD32_FMC_DEBUG_PRINTF(...)                \
    do {                                          \
        if constexpr (gd32::fmc::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);            \
        }                                         \
    } while (false)

#define GD32_FMC_DEBUG_PUTS(...)                  \
    do {                                          \
        if constexpr (gd32::fmc::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);              \
        }                                         \
    } while (false)

#endif // LIB_GD32_SRC_DEBUG_H_
