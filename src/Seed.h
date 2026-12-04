#pragma once
#include <stdint.h>

/** @file Seed.h
 *  @brief Platform seed acquisition for Randuino's pseudo-random generators.
 */

/** @brief Get a best-effort seed for simulation and randomized algorithms.
 *
 *  Teensy 3.5, 3.6, 4.0 and 4.1 use the bundled Entropy peripheral with
 *  bounded polling. ESP32 uses esp_random(). Other targets mix a timer
 *  and call counter, which can repeat across reboots.
 *
 *  @return A 32-bit seed. Zero is a valid seed.
 *  @note On Arduino, call from setup or ordinary task code after setup.
 *        Calls that share the board entropy source require external serialization.
 */
uint32_t generateSeed();
