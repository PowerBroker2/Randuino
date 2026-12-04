#include "Seed.h"
#include "detail/Random.h"

#if defined(ARDUINO)
#include <Arduino.h>
#else
#include <chrono>
#endif

#if defined(ARDUINO_TEENSY35) || defined(ARDUINO_TEENSY36) || \
    defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41)
#include <Entropy.h>
#elif defined(ARDUINO_ARCH_ESP32)
#if defined(__has_include)
#if __has_include(<esp_random.h>)
#include <esp_random.h>
#else
#include <esp_system.h>
#endif
#else
#include <esp_system.h>
#endif
#endif

uint32_t generateSeed()
{
#if defined(ARDUINO_TEENSY35) || defined(ARDUINO_TEENSY36) || \
    defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41)
    static bool initialized = false;
    if (!initialized) {
        Entropy.Initialize();
        initialized = true;
    }
    const uint32_t start = micros();
    for (unsigned int poll = 0; poll < 4096 && static_cast<uint32_t>(micros() - start) < 2000; ++poll)
        if (Entropy.available())
            return Entropy.random();
#elif defined(ARDUINO_ARCH_ESP32)
    return esp_random();
#endif

#if !defined(ARDUINO_ARCH_ESP32)
    static uint32_t counter = 0;
#if defined(ARDUINO)
    const auto ticks = micros();
#else
    const auto ticks = std::chrono::steady_clock::now().time_since_epoch().count();
#endif
    return randuino_detail::mixWord(randuino_detail::mixWord(++counter) ^ static_cast<uint32_t>(ticks));
#endif
}
