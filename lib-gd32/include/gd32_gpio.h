/**
 * @file gd32_gpio.h
 *
 */
/* Copyright (C) 2021-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_GD32_INCLUDE_GD32_GPIO_H_
#define LIB_GD32_INCLUDE_GD32_GPIO_H_

#include <cstdint>
#ifndef __cplusplus
#error
#endif // __cplusplus

#include <stdint.h>
#include <assert.h>

#include "gd32.h"
#include "gd32_gpio_macros.h"

#if defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
#define GPIO_FSEL_OUTPUT GPIO_MODE_OUT_PP
#define GPIO_FSEL_INPUT GPIO_MODE_IPU
#define GPIO_PULL_UP GPIO_MODE_IPU
#define GPIO_PULL_DOWN GPIO_MODE_IPD
#define GPIO_PULL_DISABLE GPIO_MODE_IN_FLOATING
#elif defined(GD32F4XX) || defined(GD32H7XX)
#define GPIO_FSEL_OUTPUT GPIO_MODE_OUTPUT
#define GPIO_FSEL_INPUT GPIO_MODE_INPUT
#define GPIO_PULL_UP GPIO_PUPD_PULLUP
#define GPIO_PULL_DOWN GPIO_PUPD_PULLDOWN
#define GPIO_PULL_DISABLE GPIO_PUPD_NONE
#endif // defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)

#define GPIO_INT_CFG_NEG_EDGE EXTI_TRIG_FALLING
#define GPIO_INT_CFG_BOTH EXTI_TRIG_BOTH

#ifdef GD32F4XX
#define GPIOx_OCTL_OFFSET 0x14U;
#define GPIOx_BOP_OFFSET 0x18U;
#define GPIOx_BC_OFFSET 0x28U;
#else
#define GPIOx_BOP_OFFSET 0x10U;
#define GPIOx_BC_OFFSET 0x14U;
#endif // GD32F4XX

#ifdef __cplusplus
constexpr void Gd32GpioFsel(uint32_t gpio_periph, uint32_t pin, uint32_t fsel) {
    switch (gpio_periph) {
        case GPIOA:
            rcu_periph_clock_enable(RCU_GPIOA);
            break;
        case GPIOB:
            rcu_periph_clock_enable(RCU_GPIOB);
            break;
        case GPIOC:
            rcu_periph_clock_enable(RCU_GPIOC);
            break;
        case GPIOD:
            rcu_periph_clock_enable(RCU_GPIOD);
            break;
        case GPIOE:
            rcu_periph_clock_enable(RCU_GPIOE);
            break;
        case GPIOF:
            rcu_periph_clock_enable(RCU_GPIOF);
            break;
        case GPIOG:
            rcu_periph_clock_enable(RCU_GPIOG);
            break;
#if !(defined(GD32F10X) || defined(GD32F30X))
        case GPIOH:
            rcu_periph_clock_enable(RCU_GPIOH);
            break;
#ifndef GD32H7XX
        case GPIOI:
            rcu_periph_clock_enable(RCU_GPIOI);
            break;
#endif // GD32H7XX
#endif // !(defined(GD32F10X) || defined(GD32F30X))
#ifdef GD32H7XX
        case GPIOJ:
            rcu_periph_clock_enable(RCU_GPIOJ);
            break;
        case GPIOK:
            rcu_periph_clock_enable(RCU_GPIOK);
            break;
#endif // GD32H7XX
        default:
            break;
    }

#if defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
    if (gpio_periph == GPIOA) {
        if ((pin == GPIO_PIN_13) || (pin == GPIO_PIN_14)) {
            rcu_periph_clock_enable(RCU_AF);
            gpio_pin_remap_config(GPIO_SWJ_DISABLE_REMAP, ENABLE);
        }
    }

    gpio_init(gpio_periph, fsel, GPIO_OSPEED_50MHZ, pin);
#elif defined(GD32F4XX) || defined(GD32H7XX)
    if (fsel == GPIO_FSEL_OUTPUT) {
        gpio_mode_set(gpio_periph, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, pin);
        gpio_output_options_set(gpio_periph, GPIO_OTYPE_PP, GPIO_OSPEED, pin);
    } else {
        gpio_mode_set(gpio_periph, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, pin);
    }
#else
#error MCU not defined
#endif // defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
}

#ifdef GD32H7XX
inline void Gd32GpioIntCfg([[maybe_unused]] uint32_t gpio, [[maybe_unused]] uint32_t trig_type) {
    assert(false && "Not implemented");
}
#else
inline void Gd32GpioIntCfg(uint32_t gpio, uint32_t trig_type) {
    const uint32_t kLinex = BIT(GD32_GPIO_TO_NUMBER(gpio));

    switch (trig_type) {
        case EXTI_TRIG_RISING:
            EXTI_RTEN |= kLinex;
            EXTI_FTEN &= ~kLinex;
            break;
        case EXTI_TRIG_FALLING:
            EXTI_RTEN &= ~kLinex;
            EXTI_FTEN |= kLinex;
            break;
        case EXTI_TRIG_BOTH:
            EXTI_RTEN |= kLinex;
            EXTI_FTEN |= kLinex;
            break;
        default:
            break;
    }

    const auto kOutputPort = GD32_GPIO_TO_PORT(gpio);
    const auto kOutputPin = GD32_GPIO_TO_NUMBER(gpio);

#if defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
    gpio_exti_source_select(kOutputPort, kOutputPin);
#elif defined(GD32F4XX)
    syscfg_exti_line_config(kOutputPort, kOutputPin);
#endif // defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
}
#endif // GD32H7XX

constexpr uint32_t Gd32GpioToPeriph(uint32_t gpio) {
    const auto kPortIndex = gd32::GpioToPort(gpio);
    const auto kPort = static_cast<GD32_Port_TypeDef>(kPortIndex);

    switch (kPort) {
        case GD32_GPIO_PORTA:
        case GD32_GPIO_PORTB:
        case GD32_GPIO_PORTC:
        case GD32_GPIO_PORTD:
        case GD32_GPIO_PORTE:
        case GD32_GPIO_PORTF:
        case GD32_GPIO_PORTG:
            return GPIOA + (kPortIndex * 0x400);
#if !(defined(GD32F10X) || defined(GD32F30X))
        case GD32_GPIO_PORTH:
            return GPIOH;
#ifndef GD32H7XX
        case GD32_GPIO_PORTI:
            return GPIOI;
#endif // GD32H7XX
#endif // !(defined(GD32F10X) || defined(GD32F30X))
#ifdef GD32H7XX
        case GD32_GPIO_PORTJ:
            return GPIOJ;
        case GD32_GPIO_PORTK:
            return GPIOK;
#endif // GD32H7XX
        default:
            assert(false && "Invalid gpio");
            return 0;
            break;
    }
}

inline void Gd32GpioFsel(uint32_t gpio, uint32_t fsel) {
    const uint32_t kGpioPeriph = Gd32GpioToPeriph(gpio);
    const uint32_t kPin = BIT(GD32_GPIO_TO_NUMBER(gpio));

    Gd32GpioFsel(kGpioPeriph, kPin, fsel);
}

inline void Gd32GpioClr(uint32_t gpio) {
    const uint32_t kGpioPeriph = Gd32GpioToPeriph(gpio);
    const uint32_t kPin = BIT(GD32_GPIO_TO_NUMBER(gpio));

    GPIO_BC(kGpioPeriph) = kPin;
}

inline void Gd32GpioSet(uint32_t gpio) {
    const uint32_t kGpioPeriph = Gd32GpioToPeriph(gpio);
    const uint32_t kPin = BIT(GD32_GPIO_TO_NUMBER(gpio));

    GPIO_BOP(kGpioPeriph) = kPin;
}

inline void Gd32GpioWrite(uint32_t gpio, uint32_t level) {
    if (level == 0) {
        Gd32GpioClr(gpio);
    } else {
        Gd32GpioSet(gpio);
    }
}

[[nodiscard]] inline uint32_t Gd32GpioLev(uint32_t gpio) {
    const uint32_t kGpioPeriph = Gd32GpioToPeriph(gpio);
    const uint32_t kPin = BIT(GD32_GPIO_TO_NUMBER(gpio));

    return static_cast<uint32_t>(0 != (GPIO_ISTAT(kGpioPeriph) & kPin));
}

inline void Gd32GpioSetPud(uint32_t gpio, uint32_t pud) {
    const uint32_t kGpioPeriph = Gd32GpioToPeriph(gpio);
    const uint32_t kPin = BIT(GD32_GPIO_TO_NUMBER(gpio));

#if defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
    gpio_init(kGpioPeriph, pud, GPIO_OSPEED_50MHZ, kPin);
#elif defined(GD32F4XX) || defined(GD32H7XX)
    if (pud == GPIO_PULL_UP) {
        gpio_mode_set(kGpioPeriph, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, kPin);
    } else if (pud == GPIO_PULL_DOWN) {
        gpio_mode_set(kGpioPeriph, GPIO_MODE_INPUT, GPIO_PUPD_PULLDOWN, kPin);
    } else {
        gpio_mode_set(kGpioPeriph, GPIO_MODE_INPUT, GPIO_PUPD_NONE, kPin);
    }
#endif // defined(GD32F10X) || defined(GD32F20X) || defined(GD32F30X)
}

#if defined(GD32F4XX) || defined(GD32H7XX)
template <uint32_t gpio_periph, uint32_t mode, uint32_t pull_up_down, uint32_t pin>
inline void Gd32GpioModeSet() {
    static_assert(pin != 0, "pin cannot be zero");
    static_assert(pin == (1U << __builtin_ctz(pin)), "Only single pin values are allowed");

    uint32_t ctl = GPIO_CTL(gpio_periph);
    uint32_t pupd = GPIO_PUD(gpio_periph);

    constexpr auto i = 31U - __builtin_clz(pin);

    /* clear the specified pin mode bits */
    ctl &= ~GPIO_MODE_MASK(i);
    /* set the specified pin mode bits */
    ctl |= GPIO_MODE_SET(i, mode);

    /* clear the specified pin pupd bits */
    pupd &= ~GPIO_PUPD_MASK(i);
    /* set the specified pin pupd bits */
    pupd |= GPIO_PUPD_SET(i, pull_up_down);

    GPIO_CTL(gpio_periph) = ctl;
    GPIO_PUD(gpio_periph) = pupd;
}

template <uint32_t gpio_periph, uint32_t alt_func_num, uint32_t pin>
inline void Gd32GpioAfSet() {
    static_assert(pin != 0, "pin cannot be zero");
    static_assert(pin == (1U << __builtin_ctz(pin)), "Only single pin values are allowed");

    constexpr uint32_t kPin = 31U - __builtin_clz(pin);

    auto afrl = GPIO_AFSEL0(gpio_periph);
    auto afrh = GPIO_AFSEL1(gpio_periph);

    if constexpr (kPin < 8U) {
        /* clear the specified pin alternate function bits */
        afrl &= ~GPIO_AFR_MASK(kPin);
        afrl |= GPIO_AFR_SET(kPin, alt_func_num);
    } else if constexpr (kPin < 16U) {
        /* clear the specified pin alternate function bits */
        afrh &= ~GPIO_AFR_MASK(kPin - 8U);
        afrh |= GPIO_AFR_SET(kPin - 8U, alt_func_num);
    }

    GPIO_AFSEL0(gpio_periph) = afrl;
    GPIO_AFSEL1(gpio_periph) = afrh;
}
#else
template <uint32_t kGpioPeriph, uint32_t kMode, uint32_t kPin, uint32_t kSpeed = GPIO_OSPEED_50MHZ>
inline void gd32_gpio_init() {
    // GPIO mode configuration
    auto temp_mode = (kMode & 0x0F);

    // GPIO speed configuration
    if constexpr ((0x00U) != (kMode & (0x10U))) {
        // output mode max speed: 10MHz, 2MHz, 50MHz
        temp_mode |= kSpeed;
    }

    constexpr uint32_t kPinPos = 31U - __builtin_clz(kPin);

    if constexpr (kPinPos < 8U) {
        uint32_t reg = GPIO_CTL0(kGpioPeriph);
        // Clear the specified pin mode bits
        reg &= ~GPIO_MODE_MASK(kPinPos);
        // Set the specified pin mode bits
        reg |= GPIO_MODE_SET(kPinPos, temp_mode);

        // Set IPD or IPU
        if constexpr (GPIO_MODE_IPD == kMode) {
            // Reset the corresponding OCTL bit
            GPIO_BC(kGpioPeriph) = (1U << kPinPos);
        } else {
            // Set the corresponding OCTL bit
            if constexpr (GPIO_MODE_IPU == kMode) {
                GPIO_BOP(kGpioPeriph) = (1U << kPinPos);
            }
        }
        // Set GPIO_CTL0 register */
        GPIO_CTL0(kGpioPeriph) = reg;
    } else {
        // Configure the eight high port pins with GPIO_CTL1
        constexpr uint32_t kHighPinPos = kPinPos - 8U;
        uint32_t reg = GPIO_CTL1(kGpioPeriph);
        // Clear the specified pin mode bits */
        reg &= ~GPIO_MODE_MASK(kHighPinPos);
        // Set the specified pin mode bits */
        reg |= GPIO_MODE_SET(kHighPinPos, temp_mode);

        // Set IPD or IPU
        if constexpr (GPIO_MODE_IPD == kMode) {
            // Reset the corresponding OCTL bit
            GPIO_BC(kGpioPeriph) = (1U << kPinPos);
        } else {
            // Set the corresponding OCTL bit
            if (GPIO_MODE_IPU == kMode) {
                GPIO_BOP(kGpioPeriph) = (1U << kPinPos);
            }
        }
        // set GPIO_CTL1 register
        GPIO_CTL1(kGpioPeriph) = reg;
    }
}
#endif // defined(GD32F4XX) || defined(GD32H7XX)
#endif // __cplusplus

#endif // LIB_GD32_INCLUDE_GD32_GPIO_H_
