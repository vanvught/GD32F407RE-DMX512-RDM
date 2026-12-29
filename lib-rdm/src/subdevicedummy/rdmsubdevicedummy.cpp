/**
 * @file rdmsubdevicedummy.cpp
 *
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

#include <cstdint>
#include <cstdio>
#include <cassert>

#include "subdevice/rdmsubdevicedummy.h"
#include "rdm_personality.h"
#include "rdm_subdevice.h"

#ifndef CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY
#error "CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY must be defined"
#endif // CONFIG_RDM_ENABLE_SUBDEVICE_DUMMY

namespace {
constexpr uint32_t kDmxFootprint = 4;
} // namespace

RDMSubDeviceDummy::RDMSubDeviceDummy([[maybe_unused]] uint16_t dmx_start_address, [[maybe_unused]] char chip_select, [[maybe_unused]] uint8_t device_address, [[maybe_unused]] uint32_t spi_speed_hz)
    : rdm::SubDevice("SubDevice Dummy", dmx_start_address) {
    SetDmxFootprint(kDmxFootprint);

    rdm::Personality personality_h(rdm::Personality("Dummy H", kDmxFootprint));
    rdm::Personality personality_d(rdm::Personality("Dummy D", kDmxFootprint));

    std::array<rdm::Personality*, 2> personalities{&personality_h, &personality_d};

    SetPersonalities(personalities.data(), personalities.size());
}

bool RDMSubDeviceDummy::Initialize() {
    return true;
}

void RDMSubDeviceDummy::Start() {
    printf("RDMSubDeviceDummy::Start()\n");
}

void RDMSubDeviceDummy::Stop() {
    printf("RDMSubDeviceDummy::Stop()\n");
}

void RDMSubDeviceDummy::Data(const uint8_t* data, uint32_t length) {
    assert(data != nullptr);
    assert(length <= 512);

    const auto kDmxStartAddress = GetDmxStartAddress();

    printf("RDMSubDeviceDummy::Data(*pData:%p, nLength:%u)\n", static_cast<const void*>(data), static_cast<unsigned int>(length));
    printf("%u:%u:%u: ", static_cast<unsigned int>(length), static_cast<unsigned int>(kDmxFootprint), static_cast<unsigned int>(kDmxStartAddress));

    for (uint32_t i = static_cast<uint32_t>(kDmxStartAddress - 1), j = 0; (i < length) && (j < kDmxFootprint); i++, j++) {
        switch (GetPersonalityCurrent()) {
            case 1:
                printf("%.2x ", data[i]);
                break;
            case 2:
                printf("%.3d ", static_cast<int>(data[i]));
                break;
            default:
                break;
        }
    }

    puts("");
}

void RDMSubDeviceDummy::UpdateEvent(rdm::SubDeviceUpdateEvent update_event) {
    printf("RDMSubDeviceDummy::UpdateEvent(rdm::SubDeviceUpdateEvent)\n");

    switch (update_event) {
        case rdm::kRdmSubdeviceUpdateEventDmxStartaddress:
            printf("\tRDM_SUBDEVICE_UPDATE_EVENT_DMX_STARTADDRESS\n");
            break;
        case rdm::kRdmSubdeviceUpdateEventPersonality:
            printf("\tRDM_SUBDEVICE_UPDATE_EVENT_PERSONALITY\n");
            break;
        default:
            break;
    }
}
