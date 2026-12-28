/**
 * @file config_rdmsensors.cpp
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

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <string_view>

#include "json/rdmsensorsparams.h"
#include "json/json_helpers.h"
#include "configurationstore.h"
#include "configstore.h"
#include "common/utils/utils_hex.h"

namespace json::config {

uint32_t GetRdmSensors(char* buffer, uint32_t length) {
    return json::helpers::Serialize(buffer, length, [&](JsonDoc& doc) {
        constexpr auto kMaxDevices = common::store::rdm::sensors::kMaxDevices;
        constexpr auto kAddressArrayLength = (3U * kMaxDevices) + 3U;

        common::store::RdmSensors store{};
        ConfigStore::Instance().Copy(&store, &ConfigurationStore::rdm_sensors);

        const auto kDeviceCount = std::min(static_cast<size_t>(store.devices), static_cast<size_t>(kMaxDevices));

        const auto& keys = json::RdmSensorsParams::Keys();

        char addresses[kAddressArrayLength];

        for (size_t type = 0; type < json::RdmSensorsParams::KeysSize(); ++type) {
            size_t index = 0;
            addresses[index++] = '[';

            for (size_t device = 0; device < kDeviceCount; ++device) {
                if (store.entry[device].type != type) {
                    continue;
                }

                const auto kAddress = store.entry[device].address;

                if (kAddress == 0) {
                    continue;
                }

                if (index != 1) {
                    addresses[index++] = ',';
                }

                addresses[index++] = common::hex::ToCharLowercase(static_cast<uint8_t>(kAddress >> 4U));
                addresses[index++] = common::hex::ToCharLowercase(static_cast<uint8_t>(kAddress & 0x0FU));
            }

            addresses[index++] = ']';
            addresses[index] = '\0';

            doc[keys[type].GetName()] = addresses;
        }
    });
}

void SetRdmSensors(const char* buffer, uint32_t size) {
    RdmSensorsParams params;
    params.Store(std::string_view{buffer, size});
}

} // namespace json::config