/**
 * @file rdm_sensor.h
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

#ifndef LIB_RDM_INCLUDE_RDM_SENSOR_H_
#define LIB_RDM_INCLUDE_RDM_SENSOR_H_

#include <cstdint>
#include <cstdio>
#include <algorithm>
#include <concepts>
#include <limits>
#include <cassert>

#include "rdm_e120.h"
#include "rdm_debug.h"

namespace rdm {
namespace sensor {
struct Defintion {
    uint8_t sensor;
    uint8_t type;
    uint8_t unit;
    uint8_t prefix;
    int16_t range_min;
    int16_t range_max;
    int16_t normal_min;
    int16_t normal_max;
    char description[32];
    uint8_t length;
    uint8_t recorded_supported;
};

struct Values {
    int16_t present;
    int16_t lowest_detected;
    int16_t highest_detected;
    int16_t recorded;
    uint8_t sensor_requested;
};

inline constexpr int16_t kRangeMin = -32768;
inline constexpr int16_t kRangeMax = +32767;
inline constexpr int16_t kNormalMin = -32768;
inline constexpr int16_t kNormalMax = +32767;
inline constexpr int16_t kTemperatureAbsZero = -273;

inline constexpr uint8_t kRecordedSupported = (1U << 0);
inline constexpr uint8_t kLowHighDetect = (1U << 1);

template <std::integral T>
[[nodiscard]] constexpr int16_t Saturate(T value) {
    if constexpr (std::numeric_limits<T>::digits > std::numeric_limits<int16_t>::digits) {
        if (value > static_cast<T>(kRangeMax)) {
            return kRangeMax;
        }

        if constexpr (std::signed_integral<T>) {
            if (value < static_cast<T>(kRangeMin)) {
                return kRangeMin;
            }
        }
    }

    return static_cast<int16_t>(value);
}

template <std::floating_point T>
[[nodiscard]] constexpr int16_t Saturate(T value) {
    if (value != value) {
        return 0;
    }

    if (value > static_cast<T>(kRangeMax)) {
        return kRangeMax;
    }

    if (value < static_cast<T>(kRangeMin)) {
        return kRangeMin;
    }

    return static_cast<int16_t>(value);
}

template <class T>
[[nodiscard]] constexpr int16_t SafeRangeMax(const T& value) {
    return Saturate(value);
}

template <class T>
[[nodiscard]] constexpr int16_t SafeRangeMin(const T& value) {
    return Saturate(value);
}

static_assert(Saturate(uint8_t{255}) == 255);
static_assert(Saturate(uint16_t{32768}) == kRangeMax);
static_assert(Saturate(uint32_t{0}) == 0);
static_assert(Saturate(UINT32_MAX) == kRangeMax);

static_assert(Saturate(int32_t{-32769}) == kRangeMin);
static_assert(Saturate(int32_t{-32768}) == kRangeMin);
static_assert(Saturate(int32_t{32767}) == kRangeMax);
static_assert(Saturate(int32_t{32768}) == kRangeMax);

static_assert(Saturate(INT64_MIN) == kRangeMin);
static_assert(Saturate(UINT64_MAX) == kRangeMax);

static_assert(Saturate(25.9F) == 25);
static_assert(Saturate(-25.9F) == -25);
static_assert(Saturate(40000.0F) == kRangeMax);
static_assert(Saturate(-40000.0F) == kRangeMin);

static_assert(Saturate(std::numeric_limits<float>::quiet_NaN()) == 0);
static_assert(Saturate(std::numeric_limits<float>::infinity()) == kRangeMax);
static_assert(Saturate(-std::numeric_limits<float>::infinity()) == kRangeMin);

static_assert(SafeRangeMin(uint32_t{0}) == 0);
} // namespace sensor

class Sensor {
   public:
    explicit Sensor(uint8_t sensor) : sensor_(sensor) {
        RDM_DEBUG_ENTRY();

        sensor_defintion_.sensor = sensor_;
        sensor_defintion_.type = E120_SENS_OTHER;
        sensor_defintion_.unit = E120_UNITS_NONE;
        sensor_defintion_.prefix = E120_PREFIX_NONE;
        sensor_defintion_.range_min = rdm::sensor::kRangeMin;
        sensor_defintion_.range_max = rdm::sensor::kRangeMax;
        sensor_defintion_.normal_min = rdm::sensor::kRangeMin;
        sensor_defintion_.normal_max = rdm::sensor::kRangeMax;
        sensor_defintion_.description[0] = '\0';
        sensor_defintion_.length = 0;
        sensor_defintion_.recorded_supported = rdm::sensor::kRecordedSupported | rdm::sensor::kLowHighDetect;

        sensor_values_.present = 0;
        sensor_values_.lowest_detected = rdm::sensor::kRangeMax;
        sensor_values_.highest_detected = rdm::sensor::kRangeMin;
        sensor_values_.recorded = 0;
        sensor_values_.sensor_requested = sensor_;

        RDM_DEBUG_EXIT();
    }

    virtual ~Sensor() = default;

    void SetType(uint8_t type) { sensor_defintion_.type = type; }

    void SetUnit(uint8_t unit) { sensor_defintion_.unit = unit; }

    void SetPrefix(uint8_t prefix) { sensor_defintion_.prefix = prefix; }

    void SetRangeMin(int16_t range_min) { sensor_defintion_.range_min = range_min; }

    void SetRangeMax(int16_t range_max) { sensor_defintion_.range_max = range_max; }

    void SetNormalMin(int16_t normal_min) { sensor_defintion_.normal_min = normal_min; }

    void SetNormalMax(int16_t normal_max) { sensor_defintion_.normal_max = normal_max; }

    void SetDescription(const char* description) {
        RDM_DEBUG_ENTRY();

        assert(description != nullptr);
        uint32_t i;

        for (i = 0; i < 32 && description[i] != 0; i++) {
            sensor_defintion_.description[i] = description[i];
        }

        sensor_defintion_.length = static_cast<uint8_t>(i);

        RDM_DEBUG_EXIT();
    }

    void Print() {
        printf("%d [%.*s]\n", sensor_defintion_.sensor, sensor_defintion_.length, sensor_defintion_.description);
        printf(" RangeMin  %d\n", sensor_defintion_.range_min);
        printf(" RangeMax  %d\n", sensor_defintion_.range_max);
        printf(" NormalMin %d\n", sensor_defintion_.normal_min);
        printf(" NormalMax %d\n", sensor_defintion_.normal_max);
    }

    [[nodiscard]] uint8_t GetSensor() const { return sensor_; }

    const struct rdm::sensor::Defintion* GetDefintion() { return &sensor_defintion_; }

    const struct rdm::sensor::Values* GetValues() {
        RDM_DEBUG_ENTRY();
        const auto kValue = this->GetValue();

        sensor_values_.present = kValue;
        sensor_values_.lowest_detected = std::min(sensor_values_.lowest_detected, kValue);
        sensor_values_.highest_detected = std::max(sensor_values_.highest_detected, kValue);

        RDM_DEBUG_EXIT();
        return &sensor_values_;
    }

    void SetValues() {
        RDM_DEBUG_ENTRY();
        const auto kValue = this->GetValue();

        sensor_values_.present = kValue;
        sensor_values_.lowest_detected = kValue;
        sensor_values_.highest_detected = kValue;
        sensor_values_.recorded = kValue;

        RDM_DEBUG_EXIT();
    }

    void Record() {
        RDM_DEBUG_ENTRY();
        const auto kValue = this->GetValue();

        sensor_values_.present = kValue;
        sensor_values_.recorded = kValue;
        sensor_values_.lowest_detected = std::min(sensor_values_.lowest_detected, kValue);
        sensor_values_.highest_detected = std::max(sensor_values_.highest_detected, kValue);

        RDM_DEBUG_EXIT();
    }

    virtual bool Initialize() = 0;
    virtual bool Run() { return true; }
    virtual int16_t GetValue() = 0;

   private:
    uint8_t sensor_;
    rdm::sensor::Defintion sensor_defintion_;
    rdm::sensor::Values sensor_values_;
};
} // namespace rdm

#endif // LIB_RDM_INCLUDE_RDM_SENSOR_H_
