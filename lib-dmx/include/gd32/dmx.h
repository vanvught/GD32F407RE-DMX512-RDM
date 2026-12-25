/**
 * @file dmx.h
 *
 */
/* Copyright (C) 2021-2025 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_DMX_INCLUDE_GD32_DMX_H_
#define LIB_DMX_INCLUDE_GD32_DMX_H_

#include <cstdint>
#include <span>

#include "dmxconst.h"
#include "dmx/dmx_config.h"
#include "dmxstatistics.h"

namespace dmx {
// complete  data      HasError()  Meaning
// --------  --------  ----------  -----------------------------
// false     Empty     false       Result not available
// true      Empty     false       Silence
// true      Empty     true        Error-only reception
// true      Non-empty true        Reception with detected errors
// true      Non-empty false       Candidate discovery response
struct RdmReceiveResult {
    std::span<const uint8_t> data;
    uint32_t errors{0};
    bool complete{false};

    [[nodiscard]] bool HasError() const { return errors != 0; }
};

namespace rdm::rx {
enum class Mode : uint8_t {
    kNormal = 0, // Conventional RDM reception.
    kDiscovery,  // Discovery response collection within an explicit reception window
};

enum class Action : uint8_t {
    kPoll,     // Retrieve a completed conventional RDM reception.
               // non-blocking retrieval of an available result.
               // It does not force an ongoing reception to complete.
    kFinalize, // Close the discovery reception window and retrieve the result.
               // explicitly closes the discovery reception window,
               // preserves the reception result and transfers buffer ownership to the consumer upon successful finalization.
};
} // namespace rdm::rx
} // namespace dmx

struct Statistics {
    uint32_t slots_in_packet;
};

struct Data {
    uint8_t data[dmx::buffer::kSize];
    struct Statistics statistics;
};

class Dmx {
   public:
    Dmx();

    void SetPortDirection(uint32_t port_index, dmx::Direction port_direction, bool enable_data = false);

    template <uint32_t kPortIndex, dmx::Direction kPortDirection, bool kEnableData>
    void SetPortDirection();

    [[nodiscard]] dmx::Direction PortDirection(uint32_t port_index) const { return port_direction_[port_index]; }

    void ClearData(uint32_t port_index);

    volatile dmx::TotalStatistics& GetTotalStatistics(uint32_t port_index);

    // DMX Transmit
    void SetTransmitBreakTime(uint32_t break_time);
    [[nodiscard]] uint32_t TransmitBreakTime() const;

    void SetTransmitMabTime(uint32_t mab_time);
    [[nodiscard]] uint32_t TransmitMabTime() const;

    void SetTransmitPeriodTime(uint32_t period_time);
    [[nodiscard]] uint32_t TransmitPeriodTime() const { return transmit_period_; }

    void SetTransmitSlots(uint16_t slots = dmx::kChannelsMax);
    [[nodiscard]] uint16_t TransmitSlots() const { return transmit_slots_; }

    template <dmx::SendStyle kDmxSendStyle>
    void SetTransmitDataWithSC(uint32_t port_index, const uint8_t* data, uint32_t length);

    template <dmx::SendStyle kDmxSendStyle>
    void SetTransmitDataWithoutSC(uint32_t port_index, const uint8_t* data, uint32_t length);

    void Sync();

    void SetOutputStyle(uint32_t port_index, dmx::OutputStyle output_style);
    [[nodiscard]] dmx::OutputStyle GetOutputStyle(uint32_t port_index) const;

    void Blackout();
    void FullOn();

    // DMX Receive
    const uint8_t* GetDmxAvailable(uint32_t port_index);
    const uint8_t* GetDmxChanged(uint32_t port_index);
    const uint8_t* GetDmxCurrentData(uint32_t port_index);

    uint32_t GetDmxUpdatesPerSecond(uint32_t port_index);

    // RDM Send
    void RdmTransmit(uint32_t port_index, const uint8_t* data, uint32_t length, dmx::rdm::rx::Mode mode = dmx::rdm::rx::Mode::kNormal);
    void RdmTransmitDiscoveryRespondMessage(uint32_t port_index, const uint8_t* data, uint32_t length);

    template <uint32_t kPortIndex>
    bool RdmTransmitDiscoveryRespondMessage(const uint8_t* data, uint32_t length);

    // RDM Receive
    [[nodiscard]] dmx::RdmReceiveResult RdmReceive(uint32_t port_index, dmx::rdm::rx::Action action = dmx::rdm::rx::Action::kPoll);
    [[nodiscard]] dmx::RdmReceiveResult RdmReceiveTimeOut(uint32_t port_index, uint16_t timeout_ms);
    [[nodiscard]] bool RdmReceiveRelease(uint32_t port_index);

    bool IsReceiveOngoing(uint32_t port_index);

    static Dmx* Get() { return s_this; }

   private:
    void DataEnable(uint32_t port_index);
    void DataDisable(uint32_t port_index);

    template <uint32_t kPortIndex, bool kHasStartCode, dmx::SendStyle kDmxSendStyle>
    void SetSendDataInternal(const uint8_t* data, uint32_t length);

    template <uint32_t kPortIndex>
    void RdmSendDataInternal(const uint8_t* data, uint32_t length, dmx::rdm::rx::Mode mode);

    void StartSendStyleDirect(uint32_t port_index);
    void StartDmxOutput(uint32_t port_index);

    void StartRdmOutput(uint32_t port_index);

    uint32_t transmit_period_{dmx::transmit::kPeriodDefault};
    uint32_t transmit_period_requested_{dmx::transmit::kPeriodDefault};
    uint32_t transmit_length_[dmx::config::max::kPorts];
    uint16_t transmit_slots_{dmx::kChannelsMax};
    dmx::Direction port_direction_[dmx::config::max::kPorts];
    bool has_continuous_output_{false};

    inline static Dmx* s_this;
};

#define DMX_HANDLE_SEND_CASE(i, SC, STYLE) \
    case i:                                \
        return SetSendDataInternal<i, SC, STYLE>(pData, length)

template <dmx::SendStyle kDmxSendStyle>
void Dmx::SetTransmitDataWithSC(uint32_t port_index, const uint8_t* pData, uint32_t length) {
    switch (port_index) {
        DMX_HANDLE_SEND_CASE(0, true, kDmxSendStyle);
#if DMX_MAX_PORTS >= 2
        DMX_HANDLE_SEND_CASE(1, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 2
#if DMX_MAX_PORTS >= 3
        DMX_HANDLE_SEND_CASE(2, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 3
#if DMX_MAX_PORTS >= 4
        DMX_HANDLE_SEND_CASE(3, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 4
#if DMX_MAX_PORTS >= 5
        DMX_HANDLE_SEND_CASE(4, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 5
#if DMX_MAX_PORTS >= 6
        DMX_HANDLE_SEND_CASE(5, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 6
#if DMX_MAX_PORTS >= 7
        DMX_HANDLE_SEND_CASE(6, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 7
#if DMX_MAX_PORTS == 8
        DMX_HANDLE_SEND_CASE(7, true, kDmxSendStyle);
#endif // DMX_MAX_PORTS == 8
        default:
            return;
    }
}

template <dmx::SendStyle kDmxSendStyle>
void Dmx::SetTransmitDataWithoutSC(uint32_t port_index, const uint8_t* pData, uint32_t length) {
    switch (port_index) {
        DMX_HANDLE_SEND_CASE(0, false, kDmxSendStyle);
#if DMX_MAX_PORTS >= 2
        DMX_HANDLE_SEND_CASE(1, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 2
#if DMX_MAX_PORTS >= 3
        DMX_HANDLE_SEND_CASE(2, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 3
#if DMX_MAX_PORTS >= 4
        DMX_HANDLE_SEND_CASE(3, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 4
#if DMX_MAX_PORTS >= 5
        DMX_HANDLE_SEND_CASE(4, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 5
#if DMX_MAX_PORTS >= 6
        DMX_HANDLE_SEND_CASE(5, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 6
#if DMX_MAX_PORTS >= 7
        DMX_HANDLE_SEND_CASE(6, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS >= 7
#if DMX_MAX_PORTS == 8
        DMX_HANDLE_SEND_CASE(7, false, kDmxSendStyle);
#endif // DMX_MAX_PORTS == 8
        default:
            return;
    }
}

#undef DMX_HANDLE_SEND_CASE
#endif // LIB_DMX_INCLUDE_GD32_DMX_H_
