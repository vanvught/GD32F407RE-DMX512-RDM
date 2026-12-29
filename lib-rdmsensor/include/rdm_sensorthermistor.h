/**
 * @file rdm_sensorthermistor.h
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

#ifndef LIB_RDMSENSOR_INCLUDE_RDM_SENSORTHERMISTOR_H_
#define LIB_RDMSENSOR_INCLUDE_RDM_SENSORTHERMISTOR_H_

#include <cstdint>

#include "rdm_sensor.h"
#include "rdm_sensorsstore.h"
#include "rdm_e120.h"
#include "mcp3424.h"
#include "thermistor.h"
#include "rdm_sensor_debug.h"
#include "timing.h"

namespace rdm {
class SensorThermistor final : public rdm::Sensor, MCP3424 {
   public:
    explicit SensorThermistor(uint8_t sensor, uint8_t address = 0, uint8_t channel = 0, int32_t calibration = 0) : rdm::Sensor(sensor), MCP3424(address), calibration_(calibration), channel_(channel) {
        RDM_SENSOR_DEBUG_ENTRY();
        RDM_SENSOR_DEBUG_PRINTF("nSensor=%u, address=0x%.2x, channel=%u, calibration=%d", static_cast<unsigned>(sensor), static_cast<unsigned>(address), static_cast<unsigned>(channel), static_cast<int>(calibration));

        SetType(E120_SENS_TEMPERATURE);
        SetUnit(E120_UNITS_CENTIGRADE);
        SetPrefix(E120_PREFIX_NONE);
        SetRangeMin(rdm::sensor::SafeRangeMin(::sensor::thermistor::kRangeMin));
        SetRangeMax(rdm::sensor::SafeRangeMax(::sensor::thermistor::kRangeMax));
        SetNormalMin(rdm::sensor::SafeRangeMin(::sensor::thermistor::kRangeMin));
        SetNormalMax(rdm::sensor::SafeRangeMax(::sensor::thermistor::kRangeMax));
        SetDescription(::sensor::thermistor::kDescription);

        RDM_SENSOR_DEBUG_EXIT();
    }

    bool Initialize() override { return MCP3424::IsConnected(); }

    bool Calibrate(float f) {
        const auto kCalibrate = static_cast<int32_t>(f * 10);
        uint32_t resistor;
        const auto kMeasure = static_cast<int32_t>(GetValue(resistor) * 10);

        RDM_SENSOR_DEBUG_PRINTF("kCalibrate=%d, kMeasure=%d", static_cast<int>(kCalibrate), static_cast<int>(kMeasure));

        if (kCalibrate == kMeasure) {
            return true;
        }

        int32_t offset = 10;

        if (kCalibrate > kMeasure) {
            offset = -10;
        }

        for (int32_t i = 1; i < 128; i++) {
            calibration_ = i * offset;
            const auto kMeasures = static_cast<int32_t>(GetValue(resistor) * 10);
            RDM_SENSOR_DEBUG_PRINTF("kCalibrate=%d, kMeasures=%d, calibration_=%d, resistor=%u", static_cast<int>(kCalibrate), static_cast<int>(kMeasures), static_cast<int>(calibration_), static_cast<unsigned>(resistor));
            if (kCalibrate == kMeasures) {
                rdm::sensors::store::SaveCalibration(rdm::Sensor::GetSensor(), calibration_);
                return true;
            }
        }

        return false;
    }

    void ResetCalibration() {
        calibration_ = 0;
        rdm::sensors::store::SaveCalibration(rdm::Sensor::GetSensor(), calibration_);
    }

    [[nodiscard]] int32_t GetCalibration() const { return calibration_; }

    float GetValue(uint32_t& resistor) {
        const auto kVoltage = MCP3424::GetVoltage(channel_);
        const auto kResistor = Resistor(kVoltage);
        const auto kTemperature = ::sensor::thermistor::Temperature(kResistor);

        resistor = kResistor;
        return kTemperature;
    }

    int16_t GetValue() override { return rdm::sensor::Saturate(raw_); }

    bool Run() override {
        using Status = adc::mcp3424::ConversionStatus;

        if (!conversion_pending_) {
            MCP3424::SetConversion(adc::mcp3424::Conversion::kOneShot);

            if (!MCP3424::StartConversion(channel_)) {
                return true;
            }

            conversion_started_ = timing::Micros();
            conversion_pending_ = true;

            return false;
        }

        if ((timing::Micros() - conversion_started_) < 5000U) {
            return false;
        }

        const auto kStatus = MCP3424::ReadConversion(raw_);

        if (kStatus == Status::kBusy) {
            if ((timing::Micros() - conversion_started_) < 20000U) {
                return false;
            }
        }

        conversion_pending_ = false;

        return true;
    }

   private:
    int32_t calibration_;
    uint8_t channel_;
    bool conversion_pending_{false};
    uint32_t conversion_started_{0};
    uint32_t raw_{0};

    /*
     * The R values are based on:
     * https://www.abelectronics.co.uk/p/69/adc-pi-raspberry-pi-analogue-to-digital-converter
     */
    static constexpr int32_t kRGnd = 6800;   // 6K8
    static constexpr int32_t kRHigh = 10000; // 10K

    [[nodiscard]] uint32_t Resistor(double vin) const {
        const double kD = (5 * kRGnd) / vin;
        const auto kR = static_cast<int32_t>(kD) - kRGnd - kRHigh + calibration_;
        return static_cast<uint32_t>(kR);
    }
};
} // namespace rdm

#endif // LIB_RDMSENSOR_INCLUDE_RDM_SENSORTHERMISTOR_H_
