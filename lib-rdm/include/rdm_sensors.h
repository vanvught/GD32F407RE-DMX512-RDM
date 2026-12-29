/**
 * @file rdm_sensors.h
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

#ifndef LIB_RDM_INCLUDE_RDM_SENSORS_H_
#define LIB_RDM_INCLUDE_RDM_SENSORS_H_

#include <cstdint>
#include <cassert>

#include "configurationstore.h"
#include "rdm_sensor.h"
#include "rdm_debug.h"

#ifndef __APPLE__
#define CONFIG_RDM_ENABLE_CPU_SENSOR
#endif // __APPLE__

#ifdef NODE_RDMNET_LLRP_ONLY
#undef CONFIG_RDM_ENABLE_SENSORS
#undef CONFIG_RDM_ENABLE_CPU_SENSOR
#endif // NODE_RDMNET_LLRP_ONLY

#ifdef CONFIG_RDM_ENABLE_CPU_SENSOR
#include "sensor/cputemperature.h"
#endif // CONFIG_RDM_ENABLE_CPU_SENSOR
#ifdef CONFIG_RDM_ENABLE_SENSORS
#include "json/rdmsensorsparams.h"
#endif // CONFIG_RDM_ENABLE_SENSORS

namespace rdm {
class Sensors {
   public:
    Sensors() {
        RDM_DEBUG_ENTRY();
        assert(s_this == nullptr);
        s_this = this;

#if defined(CONFIG_RDM_ENABLE_SENSORS) || defined(CONFIG_RDM_ENABLE_CPU_SENSOR)
        rdm_sensor_ = new rdm::Sensor*[common::store::rdm::sensors::kMaxSensors];
        assert(rdm_sensor_ != nullptr);

#ifdef CONFIG_RDM_ENABLE_CPU_SENSOR
        auto* cpu_temperature = new CpuTemperature(count_);

        if (!Add(cpu_temperature)) {
            delete cpu_temperature;
        }
#endif // CONFIG_RDM_ENABLE_CPU_SENSOR
#ifdef CONFIG_RDM_ENABLE_SENSORS
        json::RdmSensorsParams params;
        params.Load();
        params.Set();
#endif // CONFIG_RDM_ENABLE_SENSORS
#endif // defined(CONFIG_RDM_ENABLE_SENSORS) || defined(CONFIG_RDM_ENABLE_CPU_SENSOR)
        RDM_DEBUG_EXIT();
    }

    Sensors(const Sensors&) = delete;
    Sensors& operator=(const Sensors&) = delete;

    Sensors(Sensors&&) = delete;
    Sensors& operator=(Sensors&&) = delete;

    ~Sensors() {
        RDM_DEBUG_ENTRY();
        for (uint32_t i = 0; i < count_; i++) {
            if (rdm_sensor_[i] != nullptr) {
                delete rdm_sensor_[i];
                rdm_sensor_[i] = nullptr;
            }
        }

        delete[] rdm_sensor_;
        RDM_DEBUG_EXIT();
    }

    [[nodiscard]] bool Add(rdm::Sensor* rdm_sensor) {
        RDM_DEBUG_ENTRY();

        if (rdm_sensor == nullptr || rdm_sensor_ == nullptr || count_ >= common::store::rdm::sensors::kMaxSensors) {
            RDM_DEBUG_EXIT();
            return false;
        }

        assert(rdm_sensor != nullptr);
        rdm_sensor_[count_++] = rdm_sensor;

        RDM_DEBUG_PRINTF("count_=%u", count_);
        RDM_DEBUG_EXIT();
        return true;
    }

    [[nodiscard]] uint8_t GetCount() const { return count_; }

    void Run() {
        if (count_ == 0) {
            return;
        }

        if (rdm_sensor_[run_index_]->Run()) {
            ++run_index_;

            if (run_index_ >= count_) {
                run_index_ = 0;
            }
        }
    }

    [[nodiscard]] bool HasCapacity(uint32_t required = 1) const {
        constexpr auto kMaxSensors = common::store::rdm::sensors::kMaxSensors;
        return rdm_sensor_ != nullptr && required <= kMaxSensors && count_ <= kMaxSensors - required;
    }

    const struct rdm::sensor::Defintion* GetDefintion(uint8_t sensor) {
        assert(sensor < count_);
        assert(rdm_sensor_[sensor] != nullptr);
        return rdm_sensor_[sensor]->GetDefintion();
    }

    [[nodiscard]] const rdm::sensor::Values* GetValues(uint8_t sensor) {
        auto* entry = GetSensor(sensor);
        return entry != nullptr ? entry->GetValues() : nullptr;
    }

    bool SetValues(uint8_t sensor) {
        if (sensor == UINT8_MAX) {
            for (uint32_t i = 0; i < count_; ++i) {
                rdm_sensor_[i]->SetValues();
            }

            return true;
        }

        auto* entry = GetSensor(sensor);

        if (entry == nullptr) {
            return false;
        }

        entry->SetValues();
        return true;
    }

    void SetRecord(uint8_t sensor) {
        if (sensor == UINT8_MAX) {
            for (uint32_t i = 0; i < count_; i++) {
                rdm_sensor_[i]->Record();
            }

            return;
        }

        auto* entry = GetSensor(sensor);

        if (entry == nullptr) {
            return;
        }

        entry->Record();
    }

    [[nodiscard]] rdm::Sensor* GetSensor(uint8_t sensor) {
        if (sensor >= count_ || rdm_sensor_ == nullptr) {
            return nullptr;
        }

        return rdm_sensor_[sensor];
    }

    static Sensors* Get() { return s_this; }

   private:
    rdm::Sensor** rdm_sensor_{nullptr};
    uint8_t count_{0};
    uint8_t run_index_{0};

    inline static Sensors* s_this;
};
} // namespace rdm

#endif // LIB_RDM_INCLUDE_RDM_SENSORS_H_
