/**
 * @file rdmdeviceparams.cpp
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

 #include <cstdint>
 #include <algorithm>
 #include <cstring>
 #include <string_view>

#include "rdm_device.h"
#include "json/rdmdeviceparams.h"
#include "json/rdmdeviceparamsconst.h"
#include "json/json_parser.h"
#include "configstore.h"
#include "configurationstore.h"
#include "rdm_debug.h"

namespace json {
RdmDeviceParams::RdmDeviceParams() {
    ConfigStore::Instance().Copy(&store_rdmdevice, &ConfigurationStore::rdm_device);
}

void RdmDeviceParams::SetLabel(std::string_view value) {
    const auto kLength = std::min(value.size(), sizeof(store_rdmdevice.device_root_label));

    if (kLength != 0) {
        memcpy(store_rdmdevice.device_root_label, value.data(), kLength);
    }

    store_rdmdevice.device_root_label_length = static_cast<uint8_t>(kLength);
}

void RdmDeviceParams::Store(std::string_view buffer) {
    ParseJsonWithTable(buffer, kRdmDeviceKeys);
    ConfigStore::Instance().Store(&store_rdmdevice, &ConfigurationStore::rdm_device);

    Dump();
}

void RdmDeviceParams::Set() {
    RDM_DEVICE_PARAMS_DEBUG_ENTRY();

    const auto kLength = std::min(static_cast<size_t>(store_rdmdevice.device_root_label_length), sizeof(store_rdmdevice.device_root_label));

    rdm::Device::Instance().SetLabel({reinterpret_cast<const char*>(store_rdmdevice.device_root_label), kLength});

    Dump();

    RDM_DEVICE_PARAMS_DEBUG_EXIT();
}

void RdmDeviceParams::Dump() {
    if constexpr (rdm::device::params::kDebugEnabled) {
        printf("%s::%s \'%s\':\n", __FILE__, __FUNCTION__, RdmDeviceParamsConst::kFileName);
        printf(" %s=%.*s\n", RdmDeviceParamsConst::kLabel.name, store_rdmdevice.device_root_label_length, store_rdmdevice.device_root_label);
    }
}
} // namespace json