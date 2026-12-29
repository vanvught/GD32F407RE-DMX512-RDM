/**
 * @file rdm_sensorhtu21dtemperature.h
 *
 */
/* Copyright (C) 2020-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_RDMSENSOR_INCLUDE_RDM_SENSORHTU21DTEMPERATURE_H_
#define LIB_RDMSENSOR_INCLUDE_RDM_SENSORHTU21DTEMPERATURE_H_

#include <cstdint>

#include "rdm_sensor.h"
#include "htu21d.h"
#include "rdm_e120.h"

namespace rdm {
class SensorHTU21DTemperature final : public rdm::Sensor, ::sensor::HTU21D {
   public:
    explicit SensorHTU21DTemperature(uint8_t sensor, uint8_t address = 0) : rdm::Sensor(sensor), ::sensor::HTU21D(address) {
        SetType(E120_SENS_TEMPERATURE);
        SetUnit(E120_UNITS_CENTIGRADE);
        SetPrefix(E120_PREFIX_NONE);
        SetRangeMin(rdm::sensor::SafeRangeMin(::sensor::htu21d::temperature::kRangeMin));
        SetRangeMax(rdm::sensor::SafeRangeMax(::sensor::htu21d::temperature::kRangeMax));
        SetNormalMin(rdm::sensor::SafeRangeMin(::sensor::htu21d::temperature::kRangeMin));
        SetNormalMax(rdm::sensor::SafeRangeMax(::sensor::htu21d::temperature::kRangeMax));
        SetDescription(::sensor::htu21d::temperature::kDescription);
    }

    bool Initialize() override { return ::sensor::HTU21D::Initialize(); }

    int16_t GetValue() override { return rdm::sensor::Saturate(::sensor::HTU21D::GetTemperature()); }
};
} // namespace rdm

#endif // LIB_RDMSENSOR_INCLUDE_RDM_SENSORHTU21DTEMPERATURE_H_
