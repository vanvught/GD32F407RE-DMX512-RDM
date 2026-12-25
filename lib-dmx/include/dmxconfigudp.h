/**
 * @file dmxconfigudp.h
 *
 */
/* Copyright (C) 2021-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_DMX_INCLUDE_DMXCONFIGUDP_H_
#define LIB_DMX_INCLUDE_DMXCONFIGUDP_H_

#include <cstdint>
#include <string_view>
#include <cassert>

#include "common/utils/utils_string.h"
#include "dmxconst.h"
#include "network_udp.h"
#include "dmx.h" // IWYU pragma: keep
#include "firmware/debug/debug_debug.h"

namespace dmxconfigudp {
inline constexpr bool kDebugEnabled =
#ifdef DEBUG_DMXCONFIGUDP
    true;
#else
    false;
#endif // DEBUG_DMXCONFIGUDP
} // namespace dmxconfigudp

#define DMXCONFIGUDP_DEBUG_ENTRY()                   \
    do {                                             \
        if constexpr (dmxconfigudp::kDebugEnabled) { \
            DEBUG_ENTRY();                           \
        }                                            \
    } while (false)

#define DMXCONFIGUDP_DEBUG_EXIT()                    \
    do {                                             \
        if constexpr (dmxconfigudp::kDebugEnabled) { \
            DEBUG_EXIT();                            \
        }                                            \
    } while (false)

#define DMXCONFIGUDP_DEBUG_PRINTF(...)               \
    do {                                             \
        if constexpr (dmxconfigudp::kDebugEnabled) { \
            DEBUG_PRINTF(__VA_ARGS__);               \
        }                                            \
    } while (false)

#define DMXCONFIGUDP_DEBUG_PUTS(...)                 \
    do {                                             \
        if constexpr (dmxconfigudp::kDebugEnabled) { \
            DEBUG_PUTS(__VA_ARGS__);                 \
        }                                            \
    } while (false)

class DmxConfigUdp {
    static constexpr uint32_t kMinSize = 10;   ///< Minimum valid size for a UDP packet.
    static constexpr uint32_t kMaxSize = 16;   ///< Maximum valid size for a UDP packet.
    static constexpr uint16_t kUdpPort = 5120; ///< UDP port used for receiving DMX configuration messages.

    static constexpr std::string_view kPrefix = "dmx!";
    static constexpr std::string_view kCmdBreak = "break#";
    static constexpr std::string_view kCmdMab = "mab#";
    static constexpr std::string_view kCmdRefresh = "refresh#";
    static constexpr std::string_view kCmdSlots = "slots#";

    template <class T>
    static constexpr bool Validate(const T& n, const T& min, const T& max) {
        return (n >= min) && (n <= max);
    }

   public:
    DmxConfigUdp() {
        DMXCONFIGUDP_DEBUG_ENTRY();

        assert(s_this == nullptr);
        s_this = this;

        assert(handle_ == -1);
        handle_ = network::udp::Begin(kUdpPort, DmxConfigUdp::StaticCallbackFunction);

        DMXCONFIGUDP_DEBUG_EXIT();
    }

    ~DmxConfigUdp() {
        DMXCONFIGUDP_DEBUG_ENTRY();

        assert(handle_ != -1);
        network::udp::End(kUdpPort);
        handle_ = -1;

        s_this = nullptr;

        DMXCONFIGUDP_DEBUG_EXIT();
    }

    void Input(const uint8_t* buffer, uint32_t size, [[maybe_unused]] uint32_t from_ip, [[maybe_unused]] uint16_t from_port) {
        DMXCONFIGUDP_DEBUG_ENTRY();

        if (!Validate(size, kMinSize, kMaxSize)) {
            DMXCONFIGUDP_DEBUG_EXIT();
            return;
        }

        std::string_view message{reinterpret_cast<const char*>(buffer), size};

        if (!message.starts_with(kPrefix)) {
            DMXCONFIGUDP_DEBUG_EXIT();
            return;
        }

        if (message.ends_with('\n')) {
            message.remove_suffix(1);
        }

        DMXCONFIGUDP_DEBUG_PRINTF("size=%u", static_cast<uint32_t>(message.size()));

        message.remove_prefix(kPrefix.size());

        struct CommandHandler {
            std::string_view command;
            void (DmxConfigUdp::*handler)(std::string_view);
        };

        static constexpr CommandHandler kCommandHandlers[] = {{.command = kCmdBreak, .handler = &DmxConfigUdp::HandleBreak},
                                                              {.command = kCmdMab, .handler = &DmxConfigUdp::HandleMab},
                                                              {.command = kCmdRefresh, .handler = &DmxConfigUdp::HandleRefresh},
                                                              {.command = kCmdSlots, .handler = &DmxConfigUdp::HandleSlots}};

        for (const auto& handler : kCommandHandlers) {
            if (message.starts_with(handler.command)) {
                const auto kValue = message.substr(handler.command.size());
                if (!kValue.empty()) {
                    (this->*handler.handler)(kValue);
                }

                DMXCONFIGUDP_DEBUG_EXIT();
                return;
            }
        }

        DMXCONFIGUDP_DEBUG_EXIT();
    }

   private:
    void HandleBreak(std::string_view value) {
        const auto kBreakTime = common::Atoi(value);
        if (kBreakTime >= dmx::transmit::kBreakTimeMin) {
            Dmx::Get()->SetTransmitBreakTime(kBreakTime);
            DMXCONFIGUDP_DEBUG_PRINTF("kBreakTime=%u", kBreakTime);
        }
    }

    void HandleMab(std::string_view value) {
        const uint32_t kMabTime = common::Atoi(value);
        if (Validate(kMabTime, dmx::transmit::kMabTimeMin, dmx::transmit::kMabTimeMax)) {
            Dmx::Get()->SetTransmitMabTime(kMabTime);
            DMXCONFIGUDP_DEBUG_PRINTF("kMabTime=%u", kMabTime);
        }
    }

    void HandleRefresh(std::string_view value) {
        const auto kRefreshRate = common::Atoi(value);
        const auto kPeriodTime = (kRefreshRate != 0) ? 1000000U / kRefreshRate : 0;
        Dmx::Get()->SetTransmitPeriodTime(kPeriodTime);
        DMXCONFIGUDP_DEBUG_PRINTF("kPeriodTime=%u", kPeriodTime);
    }

    void HandleSlots(std::string_view value) {
        const uint32_t kSlots = common::Atoi(value);
        if (Validate(kSlots, dmx::kChannelsMin, dmx::kChannelsMax)) {
            Dmx::Get()->SetTransmitSlots(static_cast<uint16_t>(kSlots));
            DMXCONFIGUDP_DEBUG_PRINTF("kSlots=%u", kSlots);
        }
    }

    void static StaticCallbackFunction(const uint8_t* buffer, uint32_t size, uint32_t from_ip, uint16_t from_port) { s_this->Input(buffer, size, from_ip, from_port); }

    int32_t handle_{-1};
    static inline DmxConfigUdp* s_this;
};

#endif // LIB_DMX_INCLUDE_DMXCONFIGUDP_H_
