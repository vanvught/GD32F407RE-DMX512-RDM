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

#ifndef LIB_DISPLAYUDF_SRC_DEBUG_H_
#define LIB_DISPLAYUDF_SRC_DEBUG_H_

#include "firmware/debug/debug_debug.h"

namespace displayudf {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_DISPLAYUDF
    true;
#else
    false;
#endif // DEBUG_DISPLAYUDF
} // namespace displayudf

#define DISPLAYUDF_DEBUG_ENTRY()                   \
    do {                                           \
        if constexpr (displayudf::kDebugEnabled) { \
            DEBUG_ENTRY();                         \
        }                                          \
    } while (false)

#define DISPLAYUDF_DEBUG_EXIT()                    \
    do {                                           \
        if constexpr (displayudf::kDebugEnabled) { \
            DEBUG_EXIT();                          \
        }                                          \
    } while (false)

#define DISPLAYUDF_DEBUG_PRINTF(...)               \
    do {                                           \
        if constexpr (displayudf::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);             \
        }                                          \
    } while (false)

#define DISPLAYUDF_DEBUG_PUTS(...)                 \
    do {                                           \
        if constexpr (displayudf::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);               \
        }                                          \
    } while (false)

#endif // LIB_DISPLAYUDF_SRC_DEBUG_H_
