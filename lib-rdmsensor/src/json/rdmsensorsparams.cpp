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
template <typename F>
inline void ParseAddressArray(std::string_view value, F&& callback) {
    auto p = value.data();
    const auto* const kEnd = p + value.size();

    // Skip to '['
    while (p < kEnd && *p != '[') {
        ++p;
    }

    if (p == kEnd) {
        return;
    }
    ++p;

    while (p < kEnd) {
        // Skip non-hex leading characters
        while (p < kEnd && !common::hex::IsChar(*p)) {
            if (*p == ']') {
                return;
            }
            ++p;
        }

        if (kEnd - p < 2) {
            break;
        }

        const auto kHi = common::hex::FromChar(*p++);
        const auto kLo = common::hex::FromChar(*p++);

        if (kHi != 0xFF && kLo != 0xFF) {
            const auto kByte = static_cast<uint8_t>((kHi << 4) | kLo);
            callback(kByte);
        }

        // Skip to next ',' or ']'
        while (p < kEnd && *p != ',' && *p != ']') {
            ++p;
        }

        if (p == kEnd || *p == ']') {
            break;
        }

        ++p;
    }
}

RdmSensorsParams::RdmSensorsParams() {
    ConfigStore::Instance().Copy(&store_rdmsensors, &ConfigurationStore::rdm_sensors);
}

void RdmSensorsParams::SetBH1750(std::string_view value) {
    auto devices = store_rdmsensors.devices;
    if (devices == common::store::rdm::sensors::kMaxDevices) {
        return;
    }

    ParseAddressArray(value, [&devices](uint8_t address) {
        RDM_SENSOR_DEBUG_PRINTF("%u:%x", static_cast<unsigned>(devices), address);
        store_rdmsensors.entry[devices].type = 0;
        store_rdmsensors.entry[devices].address = address;
        devices++;
    });

    store_rdmsensors.devices = devices;
}

void RdmSensorsParams::SetHTU21D(std::string_view value) {
    auto devices = store_rdmsensors.devices;
    if (devices == common::store::rdm::sensors::kMaxDevices) {
        return;
    }

    ParseAddressArray(value, [&devices](uint8_t address) {
        RDM_SENSOR_DEBUG_PRINTF("%u:%x", static_cast<unsigned>(devices), address);
        store_rdmsensors.entry[devices].type = 1;
        store_rdmsensors.entry[devices].address = address;
        devices++;
    });

    store_rdmsensors.devices = devices;
}

void RdmSensorsParams::SetINA219(std::string_view value) {
    auto devices = store_rdmsensors.devices;
    if (devices == common::store::rdm::sensors::kMaxDevices) {
        return;
    }

    ParseAddressArray(value, [&devices](uint8_t address) {
        RDM_SENSOR_DEBUG_PRINTF("%u:%x", static_cast<unsigned>(devices), address);
        store_rdmsensors.entry[devices].type = 2;
        store_rdmsensors.entry[devices].address = address;
        devices++;
    });

    store_rdmsensors.devices = devices;
}

void RdmSensorsParams::SetMCP9808(std::string_view value) {
    auto devices = store_rdmsensors.devices;
    if (devices == common::store::rdm::sensors::kMaxDevices) {
        return;
    }

    ParseAddressArray(value, [&devices](uint8_t address) {
        RDM_SENSOR_DEBUG_PRINTF("%u:%x", static_cast<unsigned>(devices), address);
        store_rdmsensors.entry[devices].type = 3;
        store_rdmsensors.entry[devices].address = address;
        devices++;
    });

    store_rdmsensors.devices = devices;
}

void RdmSensorsParams::SetSI7021(std::string_view value) {
    auto devices = store_rdmsensors.devices;
    if (devices == common::store::rdm::sensors::kMaxDevices) {
        return;
    }

    ParseAddressArray(value, [&devices](uint8_t address) {
        RDM_SENSOR_DEBUG_PRINTF("%u:%x", static_cast<unsigned>(devices), address);
        store_rdmsensors.entry[devices].type = 4;
        store_rdmsensors.entry[devices].address = address;
        devices++;
    });

    store_rdmsensors.devices = devices;
}

void RdmSensorsParams::SetMCP3424(std::string_view value) {
    auto devices = store_rdmsensors.devices;
    if (devices == common::store::rdm::sensors::kMaxDevices) {
        return;
    }

    ParseAddressArray(value, [&devices](uint8_t address) {
        RDM_SENSOR_DEBUG_PRINTF("%u:%x", static_cast<unsigned>(devices), address);
        store_rdmsensors.entry[devices].type = 5;
        store_rdmsensors.entry[devices].address = address;
        devices++;
    });

    store_rdmsensors.devices = devices;
}

void RdmSensorsParams::Store(std::string_view buffer) {
    store_rdmsensors.devices = 0;
    ParseJsonWithTable(buffer, kRdmSensorsKeys);

    ConfigStore::Instance().Store(&store_rdmsensors, &ConfigurationStore::rdm_sensors);

#ifdef DEBUG_RDM_SENSOR
    Dump();
#endif // DEBUG_RDM_SENSOR
}

static bool Add(rdm::Sensor* rdm_sensor) {
    RDM_SENSOR_DEBUG_ENTRY();

    if (rdm_sensor->Initialize()) {
        rdm::Sensors::Get()->Add(rdm_sensor);
        RDM_SENSOR_DEBUG_EXIT();
        return true;
    }

    delete rdm_sensor;

    RDM_SENSOR_DEBUG_EXIT();
    return false;
}

void RdmSensorsParams::Set() {
    for (uint32_t i = 0; i < store_rdmsensors.devices; i++) {
        auto sensor_number = rdm::Sensors::Get()->GetCount();
        const auto kAddress = store_rdmsensors.entry[i].address;

        switch (static_cast<rdm::sensors::sensor::Types>(store_rdmsensors.entry[i].type)) {
#ifndef CONFIG_RDM_SENSORS_DISABLE_BH1750
            case rdm::sensors::sensor::Types::kBH1750:
                Add(new rdm::SensorBH1750(sensor_number, kAddress));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_BH1750
#ifndef CONFIG_RDM_SENSORS_DISABLE_HTU21D
            case rdm::sensors::sensor::Types::kHTU21D:
                if (!Add(new rdm::SensorHTU21DHumidity(sensor_number++, kAddress))) {
                    continue;
                }
                Add(new rdm::SensorHTU21DTemperature(sensor_number, kAddress));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_HTU21D
#ifndef CONFIG_RDM_SENSORS_DISABLE_INA219
            case rdm::sensors::sensor::Types::kINA219:
                if (!Add(new rdm::SensorINA219Current(sensor_number++, kAddress))) {
                    continue;
                }
                if (!Add(new rdm::SensorINA219Power(sensor_number++, kAddress))) {
                    continue;
                }
                Add(new rdm::SensorINA219Voltage(sensor_number, kAddress));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_INA219
#ifndef CONFIG_RDM_SENSORS_DISABLE_MCP9808
            case rdm::sensors::sensor::Types::kMCP9808:
                Add(new rdm::SensorMCP9808(sensor_number, kAddress));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_MCP9808
#ifndef CONFIG_RDM_SENSORS_DISABLE_SI7021
            case rdm::sensors::sensor::Types::kSI7021:
                if (!Add(new rdm::SensorSI7021Humidity(sensor_number++, kAddress))) {
                    continue;
                }
                Add(new rdm::SensorSI7021Temperature(sensor_number, kAddress));
                break;
#endif // CONFIG_RDM_SENSORS_DISABLE_SI7021
#ifndef CONFIG_RDM_SENSORS_DISABLE_THERMISTOR
            case rdm::sensors::sensor::Types::kMCP3424:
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
                Add(new rdm::SensorThermistor(sensor_number, kAddress, 3, store_rdmsensors.calibrate[sensor_number]));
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
        printf("%s::%s \'%s\':\n", __FILE__, __FUNCTION__, json::RdmSensorsParamsConst::kFileName);

        for (uint32_t i = 0; i < store_rdmsensors.devices; i++) {
            const auto kType = rdm::sensors::sensor::ToString(static_cast<rdm::sensors::sensor::Types>(store_rdmsensors.entry[i].type));
            printf(" %.*s 0x%.2x\n", kType.size(), kType.data(), store_rdmsensors.entry[i].address);
        }

        for (uint32_t i = 0; i < common::store::rdm::sensors::kMaxSensors; i++) {
            printf("%2u %u\n", static_cast<unsigned>(i), static_cast<unsigned>(store_rdmsensors.calibrate[i]));
        }
    }
}
} // namespace json