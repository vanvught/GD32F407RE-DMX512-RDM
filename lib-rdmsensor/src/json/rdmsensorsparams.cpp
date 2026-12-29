/**
 * @file rdmsensorsparams.cpp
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

#include "json/rdmsensorsparams.h"
#include "json/json_parser.h"
#include "configstore.h"
#include "configurationstore.h"
#include "rdm_sensor_debug.h"
#include "rdm_sensors.h"
#include "common/utils/utils_hex.h"
#include "rdm_sensors_sensor.h"
#ifndef CONFIG_RDM_SENSORS_DISABLE_BH1750
#include "rdm_sensorbh1750.h"
#endif // CONFIG_RDM_SENSORS_DISABLE_BH1750
#ifndef CONFIG_RDM_SENSORS_DISABLE_MCP9808
#include "rdm_sensormcp9808.h"
#endif // CONFIG_RDM_SENSORS_DISABLE_MCP9808
#ifndef CONFIG_RDM_SENSORS_DISABLE_HTU21D
#include "rdm_sensorhtu21dhumidity.h"
#include "rdm_sensorhtu21dtemperature.h"
#endif // CONFIG_RDM_SENSORS_DISABLE_HTU21D
#ifndef CONFIG_RDM_SENSORS_DISABLE_INA219
#include "rdm_sensorina219current.h"
#include "rdm_sensorina219power.h"
#include "rdm_sensorina219voltage.h"
#endif // CONFIG_RDM_SENSORS_DISABLE_INA219
#ifndef CONFIG_RDM_SENSORS_DISABLE_SI7021
#include "rdm_sensorsi7021humidity.h"
#include "rdm_sensorsi7021temperature.h"
#endif // CONFIG_RDM_SENSORS_DISABLE_SI7021
#ifndef CONFIG_RDM_SENSORS_DISABLE_THERMISTOR
#include "rdm_sensorthermistor.h"
#endif // CONFIG_RDM_SENSORS_DISABLE_THERMISTOR

namespace json {
namespace {

template <typename F>
bool ParseAddressArray(std::string_view value, F&& callback) {
    const auto skip_whitespace = [&value]() {
        while (!value.empty()) {
            const auto kChar = value.front();

            if (kChar != ' ' && kChar != '\t' && kChar != '\r' && kChar != '\n') {
                break;
            }

            value.remove_prefix(1);
        }
    };

    skip_whitespace();

    if (value.empty() || value.front() != '[') {
        return false;
    }

    value.remove_prefix(1);
    skip_whitespace();

    if (!value.empty() && value.front() == ']') {
        value.remove_prefix(1);
        skip_whitespace();
        return value.empty();
    }

    while (true) {
        if (value.size() < 2) {
            return false;
        }

        const auto kHi = common::hex::FromChar(value[0]);
        const auto kLo = common::hex::FromChar(value[1]);

        if (kHi == UINT8_MAX || kLo == UINT8_MAX) {
            return false;
        }

        const auto kAddress = static_cast<uint8_t>((kHi << 4) | kLo);

        value.remove_prefix(2);
        skip_whitespace();

        if (value.empty()) {
            return false;
        }

        const auto kSeparator = value.front();

        if (kSeparator != ',' && kSeparator != ']') {
            return false;
        }

        if (!callback(kAddress)) {
            return false;
        }

        value.remove_prefix(1);
        skip_whitespace();

        if (kSeparator == ']') {
            return value.empty();
        }
    }
}

using SensorType = rdm::sensors::sensor::Types;

[[nodiscard]] bool SetAddresses(common::store::RdmSensors& store, SensorType type, std::string_view value) {
    auto devices = store.devices;

    const auto kSuccess = ParseAddressArray(value, [&](uint8_t address) {
        if (devices >= common::store::rdm::sensors::kMaxDevices) {
            return false;
        }

        store.entry[devices].type = static_cast<decltype(store.entry[devices].type)>(std::to_underlying(type));
        store.entry[devices].address = address;

        devices++;
        return true;
    });

    if (kSuccess) {
        store.devices = devices;
    }

    return kSuccess;
}
} // namespace

RdmSensorsParams::RdmSensorsParams() {
    ConfigStore::Instance().Copy(&store_rdmsensors, &ConfigurationStore::rdm_sensors);
}

void RdmSensorsParams::SetBH1750(std::string_view value) {
    s_valid = s_valid && SetAddresses(store_rdmsensors, SensorType::kBH1750, value);
}

void RdmSensorsParams::SetHTU21D(std::string_view value) {
    s_valid = s_valid && SetAddresses(store_rdmsensors, SensorType::kHTU21D, value);
}

void RdmSensorsParams::SetINA219(std::string_view value) {
    s_valid = s_valid && SetAddresses(store_rdmsensors, SensorType::kINA219, value);
}

void RdmSensorsParams::SetMCP9808(std::string_view value) {
    s_valid = s_valid && SetAddresses(store_rdmsensors, SensorType::kMCP9808, value);
}

void RdmSensorsParams::SetSI7021(std::string_view value) {
    s_valid = s_valid && SetAddresses(store_rdmsensors, SensorType::kSI7021, value);
}

void RdmSensorsParams::SetMCP3424(std::string_view value) {
    s_valid = s_valid && SetAddresses(store_rdmsensors, SensorType::kMCP3424, value);
}

void RdmSensorsParams::Store(std::string_view buffer) {
    s_valid = true;
    store_rdmsensors.devices = 0;

    ParseJsonWithTable(buffer, kRdmSensorsKeys);

    if (!s_valid) {
        RDM_SENSOR_DEBUG_PUTS("Invalid sensor configuration");

        ConfigStore::Instance().Copy(&store_rdmsensors, &ConfigurationStore::rdm_sensors);

        return;
    }

    ConfigStore::Instance().Store(&store_rdmsensors, &ConfigurationStore::rdm_sensors);

    Dump();
}

[[nodiscard]] bool Add(rdm::Sensor* rdm_sensor) {
    RDM_SENSOR_DEBUG_ENTRY();

    auto* sensors = rdm::Sensors::Get();

    if (rdm_sensor != nullptr && sensors != nullptr && rdm_sensor->Initialize() && sensors->Add(rdm_sensor)) {
        RDM_SENSOR_DEBUG_EXIT();
        return true;
    }

    delete rdm_sensor;

    RDM_SENSOR_DEBUG_EXIT();
    return false;
}

void RdmSensorsParams::Set() {
    constexpr auto kMaxDevices = common::store::rdm::sensors::kMaxDevices;
    const auto kDeviceCount = std::min(static_cast<uint32_t>(store_rdmsensors.devices), static_cast<uint32_t>(kMaxDevices));

    for (uint32_t i = 0; i < kDeviceCount; ++i) {
        auto sensor_number = rdm::Sensors::Get()->GetCount();
        const auto kAddress = store_rdmsensors.entry[i].address;

        switch (static_cast<rdm::sensors::sensor::Types>(store_rdmsensors.entry[i].type)) {
#ifndef CONFIG_RDM_SENSORS_DISABLE_BH1750
            case rdm::sensors::sensor::Types::kBH1750:
                static_cast<void>(Add(new rdm::SensorBH1750(sensor_number, kAddress)));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_BH1750
#ifndef CONFIG_RDM_SENSORS_DISABLE_HTU21D
            case rdm::sensors::sensor::Types::kHTU21D:
                if (!rdm::Sensors::Get()->HasCapacity(2)) {
                    continue;
                }
                if (!Add(new rdm::SensorHTU21DHumidity(sensor_number++, kAddress))) {
                    continue;
                }
                static_cast<void>(Add(new rdm::SensorHTU21DTemperature(sensor_number, kAddress)));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_HTU21D
#ifndef CONFIG_RDM_SENSORS_DISABLE_INA219
            case rdm::sensors::sensor::Types::kINA219:
                if (!rdm::Sensors::Get()->HasCapacity(3)) {
                    continue;
                }
                if (!Add(new rdm::SensorINA219Current(sensor_number++, kAddress))) {
                    continue;
                }
                if (!Add(new rdm::SensorINA219Power(sensor_number++, kAddress))) {
                    continue;
                }
                static_cast<void>(Add(new rdm::SensorINA219Voltage(sensor_number, kAddress)));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_INA219
#ifndef CONFIG_RDM_SENSORS_DISABLE_MCP9808
            case rdm::sensors::sensor::Types::kMCP9808:
                static_cast<void>(Add(new rdm::SensorMCP9808(sensor_number, kAddress)));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_MCP9808
#ifndef CONFIG_RDM_SENSORS_DISABLE_SI7021
            case rdm::sensors::sensor::Types::kSI7021:
                if (!rdm::Sensors::Get()->HasCapacity(2)) {
                    continue;
                }
                if (!Add(new rdm::SensorSI7021Humidity(sensor_number++, kAddress))) {
                    continue;
                }
                static_cast<void>(Add(new rdm::SensorSI7021Temperature(sensor_number, kAddress)));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_SI7021
#ifndef CONFIG_RDM_SENSORS_DISABLE_THERMISTOR
            case rdm::sensors::sensor::Types::kMCP3424:
                if (!rdm::Sensors::Get()->HasCapacity(4)) {
                    continue;
                }
                if (!Add(new rdm::SensorThermistor(sensor_number, kAddress, 0, store_rdmsensors.calibrate[sensor_number]))) {
                    continue;
                }
                sensor_number++;
                if (!Add(new rdm::SensorThermistor(sensor_number, kAddress, 1, store_rdmsensors.calibrate[sensor_number]))) {
                    continue;
                }
                sensor_number++;
                if (!Add(new rdm::SensorThermistor(sensor_number, kAddress, 2, store_rdmsensors.calibrate[sensor_number]))) {
                    continue;
                }
                sensor_number++;
                static_cast<void>(Add(new rdm::SensorThermistor(sensor_number, kAddress, 3, store_rdmsensors.calibrate[sensor_number])));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_THERMISTOR
            default:
                break;
        }
    }

    Dump();
}

void RdmSensorsParams::Dump() {
    if constexpr (rdm::sensor::kDebugEnabled) {
        constexpr auto kMaxDevices = common::store::rdm::sensors::kMaxDevices;
        const auto kDeviceCount = std::min(static_cast<uint32_t>(store_rdmsensors.devices), static_cast<uint32_t>(kMaxDevices));

        printf("%s::%s '%s':\n", __FILE__, __FUNCTION__, json::RdmSensorsParamsConst::kFileName);

        for (uint32_t i = 0; i < kDeviceCount; ++i) {
            const auto kType = rdm::sensors::sensor::ToString(static_cast<rdm::sensors::sensor::Types>(store_rdmsensors.entry[i].type));
            printf(" %.*s 0x%.2x\n", static_cast<int>(kType.size()), kType.data(), static_cast<unsigned>(store_rdmsensors.entry[i].address));
        }

        for (uint32_t i = 0; i < common::store::rdm::sensors::kMaxSensors; ++i) {
            printf("%2u %d\n", static_cast<unsigned>(i), static_cast<int>(store_rdmsensors.calibrate[i]));
        }
    }
}
} // namespace json