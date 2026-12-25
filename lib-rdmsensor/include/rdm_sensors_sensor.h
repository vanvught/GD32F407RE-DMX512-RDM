/**
 * @file rdm_sensors_sensor.h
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

#ifndef LIB_RDMSENSOR_INCLUDE_RDM_SENSORS_SENSOR_H_
#define LIB_RDMSENSOR_INCLUDE_RDM_SENSORS_SENSOR_H_

#include <cstdint>
#include <cstring>
#include <strings.h>
#include <utility>
#include <concepts>
#include <limits>

#include "common/utils/utils_string.h"
#include "json/rdmsensorsparams.h"

namespace rdm::sensors::sensor {
enum class Types : uint32_t {
    kBH1750,
    kHTU21D,
    kINA219,
    kMCP9808,
    kSI7021,
    kMCP3424,
    kUndefined,
};

static_assert(json::RdmSensorsParams::KeysSize() == static_cast<size_t>(Types::kUndefined));

[[nodiscard]] constexpr std::string_view ToString(Types type) {
    if (type < Types::kUndefined) {
        return json::RdmSensorsParams::Keys()[std::to_underlying(type)].GetName();
    }

    return common::kUnknown;
}

[[nodiscard]] constexpr Types FromString(std::string_view name) {
    const auto& keys = json::RdmSensorsParams::Keys();

    for (size_t i = 0; i < json::RdmSensorsParams::KeysSize(); i++) {
        if (name == keys[i].GetName()) {
            return static_cast<Types>(i);
        }
    }

    return Types::kUndefined;
}

static_assert(ToString(Types::kBH1750) == "bh1750");
static_assert(ToString(Types::kHTU21D) == "htu21d");
static_assert(ToString(Types::kINA219) == "ina219");
static_assert(ToString(Types::kMCP9808) == "mcp9808");
static_assert(ToString(Types::kSI7021) == "si7021");
static_assert(ToString(Types::kMCP3424) == "mcp3424");

template <std::floating_point T>
[[nodiscard]] constexpr int16_t Saturate(T value) {
    constexpr auto kMin = std::numeric_limits<int16_t>::min();
    constexpr auto kMax = std::numeric_limits<int16_t>::max();

    if (value != value) {
        return 0; // Explicit NaN policy
    }

    if (value <= static_cast<T>(kMin)) {
        return kMin;
    }

    if (value >= static_cast<T>(kMax)) {
        return kMax;
    }

    return static_cast<int16_t>(value);
}

static_assert(Saturate(25.9f) == 25);
static_assert(Saturate(-25.9f) == -25);
static_assert(Saturate(40000.0f) == 32767);
static_assert(Saturate(-40000.0f) == -32768);
} // namespace rdm::sensors::sensor

#endif // LIB_RDMSENSOR_INCLUDE_RDM_SENSORS_SENSOR_H_
