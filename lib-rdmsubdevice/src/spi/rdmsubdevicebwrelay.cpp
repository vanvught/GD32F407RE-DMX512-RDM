/**
 * @file rdmsubdevicebwrelay.cpp
 *
 */
/* Copyright (C) 2018-2020 by Arjan van Vught mailto:info@orangepi-dmx.nl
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

#include "spi/rdmsubdevicebwrelay.h"
#include "bwspirelay.h"
#include "rdm_subdevice.h"
#include "rdm_personality.h"

namespace {
constexpr uint32_t kDmxFootprint = 2;

rdm::Personality personality("Relays", kDmxFootprint);
std::array<rdm::Personality*, 1> personalities{&personality};
} // namespace

RDMSubDeviceBwRelay::RDMSubDeviceBwRelay(uint16_t dmx_start_address, char chip_select, uint8_t device_address, [[maybe_unused]] uint32_t spi_speed_hz)
    : rdm::SubDevice("bw_spi_relay", dmx_start_address), bw_spi_relay_(chip_select, device_address) {
    SetDmxFootprint(kDmxFootprint);
    SetPersonalities(personalities.data(), personalities.size());
}

void RDMSubDeviceBwRelay::Data(const uint8_t* pData, uint32_t length) {
    uint8_t nData = 0;
    const uint32_t kDmxStartAddress = GetDmxStartAddress();

    for (uint32_t i = (kDmxStartAddress - 1), j = 0; (i < length) && (j < kDmxFootprint); i++, j++) {
        if ((pData[i] & 0x80) != 0) { // 0-127 is off, 128-255 is on
            nData = static_cast<uint8_t>(nData | (1U << j));
        }
    }

    if (data_ != nData) {
        bw_spi_relay_.Output(nData);
        data_ = nData;
    }
}

void RDMSubDeviceBwRelay::UpdateEvent(rdm::SubDeviceUpdateEvent update_event) {
    if (update_event == rdm::kRdmSubdeviceUpdateEventDmxStartaddress) {
        Stop();
    }
}
