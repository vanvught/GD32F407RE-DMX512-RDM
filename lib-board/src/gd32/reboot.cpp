/**
 * @file reboot.cpp
 *
 */
/* Copyright (C) 2025-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include <cstdio>
#include <utility>

#include "board.h"
#include "board_statusled.h"
#ifndef DISABLE_RTC
#include "hwclock.h"
#endif // DISABLE_RTC
#include "configstore.h"
#include "gd32.h" // IWYU pragma: keep
#include "uart0.h"

#ifndef NO_EMAC
namespace network {
void Shutdown();
} // namespace network
#endif // NO_EMAC

namespace board {
bool Reboot() {
    board::statusled::SetMode(board::statusled::Mode::kOffOn);
    puts("Rebooting ...\n");

    fwdgt_config(0xFFFF, FWDGT_PSC_DIV64);

    ConfigstoreCommit();
#ifndef DISABLE_RTC
    HwClock::Get()->SysToHc();
#endif // DISABLE_RTC
    board::RebootHandler();
#ifndef NO_EMAC
    network::Shutdown();
#endif // NO_EMAC
    board::statusled::SetMode(board::statusled::Mode::kOffOff);

    uart0::Flush();

    NVIC_SystemReset();

    std::unreachable();
    return true;
}
} // namespace board
