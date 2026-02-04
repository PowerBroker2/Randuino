#pragma once
#include <Arduino.h>

/**
 * @file HardwareRNG.h
 * @brief Detects hardware RNG availability on various Arduino-compatible platforms 
 *        and provides a function to generate a 32-bit random seed.
 *
 * Supports:
 *  - Teensy 3.5/3.6/4.0/4.1 via Entropy library
 *  - ESP32
 *  - SAMD21 / SAMD51
 *  - STM32
 *  - nRF52
 *  - RP2040
 *  - Fallback method using micros() and ADC if no hardware RNG is available
 */

/*
 * Hardware RNG detection
 *
 * We prefer explicit, vendor-supported APIs over raw register access.
 */

// -------------------------------
// Teensy (Entropy library)
// -------------------------------
#if defined(ARDUINO_TEENSY35) || defined(ARDUINO_TEENSY36) || \
    defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41)
    #define HAS_HW_RNG 1
    #define RNG_TEENSY
    #include <Entropy.h>

// -------------------------------
// ESP32
// -------------------------------
#elif defined(ARDUINO_ARCH_ESP32)
    #define HAS_HW_RNG 1
    #define RNG_ESP32
    #include <esp_system.h>

// -------------------------------
// SAMD21 / SAMD51
// -------------------------------
#elif defined(ARDUINO_ARCH_SAMD)
    #define HAS_HW_RNG 1
    #define RNG_SAMD
    #include <sam.h>

// -------------------------------
// STM32
// -------------------------------
#elif defined(ARDUINO_ARCH_STM32)
    #define HAS_HW_RNG 1
    #define RNG_STM32
    #include <stm32_hal.h>

// -------------------------------
// nRF52
// -------------------------------
#elif defined(ARDUINO_ARCH_NRF52)
    #define HAS_HW_RNG 1
    #define RNG_NRF52
    #include <nrf.h>

// -------------------------------
// RP2040
// -------------------------------
#elif defined(ARDUINO_ARCH_RP2040)
    #define HAS_HW_RNG 1
    #define RNG_RP2040
    #include "hardware/rand.h"

// -------------------------------
// Fallback
// -------------------------------
#else
    #define HAS_HW_RNG 0
#endif

/**
 * @brief Generate a 32-bit random seed using the best available entropy source.
 *
 * The function selects the most reliable entropy source available on the current hardware:
 *  - Hardware RNG if available
 *  - Best-effort software entropy otherwise (combination of micros() and analog readings)
 *
 * @return 32-bit random value suitable for seeding PRNGs.
 *
 * @note On hardware with dedicated RNG peripherals (Teensy, ESP32, SAMD, STM32, nRF52, RP2040),
 *       the function will use the vendor-supported API to produce high-quality entropy.
 * @note On unsupported platforms, the fallback combines micros() timing and ADC noise, which
 *       is less robust but sufficient for non-cryptographic PRNG seeding.
 */
inline uint32_t generateSeed()
{
#if defined(RNG_TEENSY)
    static bool initialized = false;
    if (!initialized)
    {
        Entropy.Initialize();
        initialized = true;
    }
    return Entropy.random();

#elif defined(RNG_ESP32)
    return esp_random();

#elif defined(RNG_SAMD)
    // Enable TRNG if not already enabled
    if (!(TRNG->CTRLA.reg & TRNG_CTRLA_ENABLE))
    {
        PM->APBCMASK.reg |= PM_APBCMASK_TRNG;
        GCLK->CLKCTRL.reg = GCLK_CLKCTRL_ID(TRNG_GCLK_ID) |
                            GCLK_CLKCTRL_GEN_GCLK0 |
                            GCLK_CLKCTRL_CLKEN;
        TRNG->CTRLA.reg = TRNG_CTRLA_ENABLE;
    }
    while (!TRNG->INTFLAG.bit.DATARDY);
    return TRNG->DATA.reg;

#elif defined(RNG_STM32)
    if (__HAL_RCC_RNG_IS_CLK_DISABLED())
        __HAL_RCC_RNG_CLK_ENABLE();

    RNG_HandleTypeDef hrng;
    hrng.Instance = RNG;
    HAL_RNG_Init(&hrng);

    uint32_t value;
    HAL_RNG_GenerateRandomNumber(&hrng, &value);
    return value;

#elif defined(RNG_NRF52)
    NRF_RNG->TASKS_START = 1;
    while (!NRF_RNG->EVENTS_VALRDY);
    NRF_RNG->EVENTS_VALRDY = 0;
    return NRF_RNG->VALUE;

#elif defined(RNG_RP2040)
    return get_rand_32();

#else
    // Best-effort entropy on platforms without HW RNG
    uint32_t seed = micros();
    seed ^= analogRead(A0) << 16;
    seed ^= analogRead(A1);
    return seed;
#endif
}
