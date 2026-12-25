/**
 * @file rdm_device_store.h
 *
 */
/* Copyright (C) 2019-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_RDM_INCLUDE_RDM_DEVICE_STORE_H_
#define LIB_RDM_INCLUDE_RDM_DEVICE_STORE_H_

#include <cstdint>

#include "configstore.h"
#include "configurationstore.h"
#include "rdm_debug.h"

namespace rdm::device::store {
inline void LoadLabel(uint8_t (&label)[common::store::rdmdevice::kLabelMaxLength], uint8_t& length) {
    auto& config_store = ConfigStore::Instance();

    config_store.RdmDeviceCopyArray(label, &common::store::RdmDevice::device_root_label);
    length = config_store.RdmDeviceGet(&common::store::RdmDevice::device_root_label_length);

    RDM_DEBUG_PRINTF("%.*s", length, label);
}

inline void SaveLabel(const uint8_t* label, uint8_t length) {
    RDM_DEBUG_PRINTF("%.*s", length, label);

    ConfigStore::Instance().RdmDeviceUpdateArray(&common::store::RdmDevice::device_root_label, label, length);
    ConfigStore::Instance().RdmDeviceUpdate(&common::store::RdmDevice::device_root_label_length, length);
}
} // namespace rdm::device::store

#endif // LIB_RDM_INCLUDE_RDM_DEVICE_STORE_H_
