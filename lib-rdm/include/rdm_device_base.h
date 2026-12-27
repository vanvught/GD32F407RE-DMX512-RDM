/**
 * @file rdm_device_base.h
 *
 */
/* Copyright (C) 2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_RDM_INCLUDE_RDM_DEVICE_BASE_H_
#define LIB_RDM_INCLUDE_RDM_DEVICE_BASE_H_

#include <cstdint>
#include <cstdio>
#include <string_view>

#include "rdmconst.h"
#include "rdm_e120.h"
#include "serialnumber.h"

namespace rdm::device {
inline constexpr auto kController =
#ifdef RDM_CONTROLLER
    true;
#else
    false;
#endif // RDM_CONTROLLER

inline constexpr auto kResponder =
#ifdef RDM_RESPONDER
    true;
#else
    false;
#endif // RDM_RESPONDER

static_assert(!(kController && kResponder), "kController and kResponder cannot both be true");

inline constexpr uint32_t kSnLength = 4;

class Base {
   public:
    static Base& Instance() {
        static Base instance;
        return instance;
    }

    void Print() {
        puts("RDM Device");
        const auto kManufacturerName = std::string_view{rdm::Manufacturer::kName}.substr(0, rdm::device::kManufacturerLabelMaxLength);
        printf(" Manufacturer Name : %.*s\n", static_cast<int>(kManufacturerName.size()), kManufacturerName.data());        printf(" Manufacturer ID   : %.2X%.2X\n", uid_[0], uid_[1]);
        printf(" Serial Number     : %.2X%.2X%.2X%.2X\n", serial_number_[3], serial_number_[2], serial_number_[1], serial_number_[0]);
    }

    [[nodiscard]] const uint8_t* GetUID() const { return uid_; }
    [[nodiscard]] const uint8_t* GetSN() const { return serial_number_; }

   private:
    Base() {
        SerialNumber(serial_number_);

        uid_[0] = rdm::Manufacturer::kId[0];
        uid_[1] = rdm::Manufacturer::kId[1];
        uid_[2] = serial_number_[3];
        uid_[3] = serial_number_[2];
        uid_[4] = serial_number_[1];
        uid_[5] = serial_number_[0];
    }

    uint8_t uid_[rdm::kUidSize];
    uint8_t serial_number_[kSnLength];
};
} // namespace rdm::device

#endif // LIB_RDM_INCLUDE_RDM_DEVICE_BASE_H_
