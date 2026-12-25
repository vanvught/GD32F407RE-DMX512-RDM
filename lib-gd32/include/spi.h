/**
 * @file spi.h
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

#ifndef LIB_GD32_INCLUDE_SPI_H_
#define LIB_GD32_INCLUDE_SPI_H_

#if defined(CONFIG_SPI_OPTIMIZE_O2) || defined(CONFIG_SPI_OPTIMIZE_O3)
#pragma GCC push_options
#ifdef CONFIG_SPIOPTIMIZE_O2
#pragma GCC optimize("O2")
#else
#pragma GCC optimize("O3")
#endif // CONFIG_SPIOPTIMIZE_O2
#endif // defined(CONFIG_SPI_OPTIMIZE_O2) || defined(CONFIG_SPI_OPTIMIZE_O3)

#include <cstdint>

#include "gd32_spi.h"

namespace spi {
inline constexpr uint8_t kBitOrderLsbfirst = GD32_SPI_BIT_ORDER_LSBFIRST; ///< LSB First
inline constexpr uint8_t kBitOrderMsbfirst = GD32_SPI_BIT_ORDER_MSBFIRST; ///< MSB First

inline constexpr uint8_t kMode0 = GD32_SPI_MODE0; ///< CPOL = 0, CPHA = 0
inline constexpr uint8_t kMode1 = GD32_SPI_MODE1; ///< CPOL = 0, CPHA = 1
inline constexpr uint8_t kMode2 = GD32_SPI_MODE2; ///< CPOL = 1, CPHA = 0
inline constexpr uint8_t kMode3 = GD32_SPI_MODE3; ///< CPOL = 1, CPHA = 1

inline constexpr uint8_t kCs = GD32_SPI_CS0;         ///< Chip Select
inline constexpr uint8_t kCsNone = GD32_SPI_CS_NONE; ///< No CS, control it yourself

inline void Begin() {
    Gd32SpiBegin();
}

inline void End() {
    Gd32SpiEnd();
}

inline void SetSpeedHz(uint32_t speed_hz) {
    Gd32SpiSetSpeedHz(speed_hz);
}

inline void SetDataMode(uint8_t mode) {
    Gd32SpiSetDataMode(mode);
}
inline void ChipSelect(uint8_t chip_select) {
    Gd32SpiChipSelect(chip_select);
}

inline void Transfernb(const char* tx_buffer, char* rx_buffer, uint32_t length) {
    Gd32SpiTransfernb(tx_buffer, rx_buffer, length);
}

inline void Transfern(char* tx_buffer, uint32_t length) {
    Gd32SpiTransfern(tx_buffer, length);
}

inline void Write(uint16_t data) {
    Gd32SpiWrite(data);
}

inline void Writenb(const char* tx_buffer, uint32_t length) {
    Gd32SpiWritenb(tx_buffer, length);
}
} // namespace spi

class Spi {
   public:
    Spi(uint8_t chip_select, uint32_t speed_hz, uint8_t mode = spi::kMode0) : speed_hz_(speed_hz), chip_select_(chip_select), mode_(mode & 0x3) { Gd32SpiBegin(); }

    void Write(const char* data, uint32_t length, bool do_setup) {
        if (do_setup) {
            Setup();
        }
        Gd32SpiWritenb(data, length);
    }

    void Write(uint16_t data, bool do_setup = true) {
        if (do_setup) {
            Setup();
        }
        Gd32SpiWrite(data);
    }

    void WriteRead(char* data, uint32_t length, bool do_setup) {
        if (do_setup) {
            Setup();
        }
        Gd32SpiTransfern(data, length);
    }

   private:
    void Setup() const {
        Gd32SpiChipSelect(chip_select_);
        Gd32SpiSetDataMode(mode_);
        Gd32SpiSetSpeedHz(speed_hz_);
    }

    uint32_t speed_hz_;
    uint8_t chip_select_;
    uint8_t mode_;
};

#if defined(CONFIG_SPI_OPTIMIZE_O2) || defined(CONFIG_SPI_OPTIMIZE_O3)
#pragma GCC pop_options
#endif // defined(CONFIG_SPI_OPTIMIZE_O2) || defined(CONFIG_SPI_OPTIMIZE_O3)

#endif // LIB_GD32_INCLUDE_SPI_H_
