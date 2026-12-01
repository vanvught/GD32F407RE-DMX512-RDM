/**
 * @file rdmsubdevicemcp4902.cpp
 *
 */
/* Copyright (C) 2018-2026 by Arjan van Vught mailto:info@orangepi-dmx.nl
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

#include <cstdint>
#include <cassert>

/*
 * MCP4902: Dual 8-Bit Voltage Output DAC
 */

#include "spi/rdmsubdevicemcp4902.h"
#include "mcp49x2.h"

namespace {
constexpr uint32_t kDmxFootprint = 2;
} // namespace

RDMSubDeviceMCP4902::RDMSubDeviceMCP4902(uint16_t dmx_start_address, char chip_select, [[maybe_unused]] uint8_t device_address, uint32_t spi_speed_hz) : rdm::SubDevice("mcp4902", dmx_start_address), mcp4902_(chip_select, spi_speed_hz) {
    SetDmxFootprint(kDmxFootprint);
    
    rdm::Personality personality(rdm::Personality("Analog output 2-lines", kDmxFootprint));
    std::array<rdm::Personality*, 1> personalities{&personality};

    SetPersonalities(personalities.data(), personalities.size());
}

void RDMSubDeviceMCP4902::Data(const uint8_t* data, uint32_t length) {
    assert(length <= 512);

    auto offset = static_cast<uint16_t>(GetDmxStartAddress() - 1);

    if (offset < length) {
        const uint8_t kDataA = data[offset];

        if (kDataA != data_a_) {
            mcp4902_.WriteDacA(kDataA);
            data_a_ = kDataA;
        }

        offset++;

        if (offset < length) {
            const uint8_t kDataB = data[offset];

            if (kDataB != data_b_) {
                mcp4902_.WriteDacB(kDataB);
                data_b_ = kDataB;
            }
        }
    }
}

void RDMSubDeviceMCP4902::UpdateEvent(rdm::SubDeviceUpdateEvent event) {
    if (event == rdm::kRdmSubdeviceUpdateEventDmxStartaddress) {
        Stop();
    }
}
