/**
 * @file rdm_subdevices_device.h
 *
 */
/* Copyright (C) 2023-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_RDMSUBDEVICE_INCLUDE_RDM_SUBDEVICES_DEVICE_H_
#define LIB_RDMSUBDEVICE_INCLUDE_RDM_SUBDEVICES_DEVICE_H_

#include <cstdint>
#include <strings.h>
#include <cassert>

namespace rdm::subdevices::device {
enum class Types : uint8_t {
    kBW7Fets,
    kBwdimmer,
    kBwdio,
    kBwlcd,
    kBwrelay, // BitWizard
    kMcP23S08,
    kMcP23S17, // GPIO
    kMcP4822,
    kMcP4902, // DAC
    kUndefined,
};

inline static constexpr uint32_t kMaxNameLength = 9; // + '\0'

inline constexpr const char kType[static_cast<uint32_t>(rdm::subdevices::device::Types::kUndefined)][kMaxNameLength] = {
    "bw7fets",  //
    "bwdimmer", //
    "bwdio",    //
    "bwlcd",    //
    "bwrelay",  //
    "mcp23s08", //
    "mcp23s17", //
    "mcp4822",  //
    "mcp4902",  //
};

[[nodiscard]] constexpr const char* GetTypeString(rdm::subdevices::device::Types type) {
    return type < Types::kUndefined ? kType[static_cast<uint32_t>(type)] : "UNDEFINED";
}

inline Types GetTypeString(const char* string) {
    assert(string != nullptr);
    uint8_t index = 0;

    for (const char (&type)[kMaxNameLength] : kType) {
        if (strcasecmp(string, type) == 0) {
            return static_cast<Types>(index);
        }
        ++index;
    }

    return Types::kUndefined;
}
} // namespace rdm::subdevices::device

#endif // LIB_RDMSUBDEVICE_INCLUDE_RDM_SUBDEVICES_DEVICE_H_
