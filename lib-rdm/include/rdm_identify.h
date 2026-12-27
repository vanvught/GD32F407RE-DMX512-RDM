/**
 * @file rdm_identify.h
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

#ifndef LIB_RDM_INCLUDE_RDM_IDENTIFY_H_
#define LIB_RDM_INCLUDE_RDM_IDENTIFY_H_

#include <cstdint>
#include <cassert>

#include "board_statusled.h"

namespace rdm {
namespace identify {
enum class Mode : uint8_t {
    kQuiet = 0x00,
    kLoud = 0xFF,
};

void On(Mode mode);
void Off(Mode mode);
} // namespace identify

class Identify {
   public:
    Identify() {
        assert(s_this == nullptr);
        s_this = this;
    }

    ~Identify() = default;

    void On() {
        s_is_enabled = true;
        board::statusled::SetModeWithLock(board::statusled::Mode::kFast, true);

        if (s_mode != identify::Mode::kQuiet) {
            identify::On(s_mode);
        }
    }

    void Off() {
        s_is_enabled = false;
        board::statusled::SetModeWithLock(board::statusled::Mode::kNormal, false);

        if (s_mode != identify::Mode::kQuiet) {
            identify::Off(s_mode);
        }
    }

    [[nodiscard]] bool IsEnabled() const { return s_is_enabled; }

    void SetMode(identify::Mode mode) {
        if ((mode == identify::Mode::kQuiet) || (mode == identify::Mode::kLoud)) {
            s_mode = mode;

            if (s_is_enabled) {
                if (mode != identify::Mode::kQuiet) {
                    identify::On(mode);
                } else {
                    identify::Off(mode);
                }
            } else {
                identify::Off(mode);
            }
        }
    }

    [[nodiscard]] identify::Mode GetMode() const { return s_mode; }

    static Identify& Instance() {
        assert(s_this != nullptr);
        return *s_this;
    }

   private:
    static bool s_is_enabled;
    static identify::Mode s_mode;
    static Identify* s_this;
};
} // namespace rdm
#endif // LIB_RDM_INCLUDE_RDM_IDENTIFY_H_
