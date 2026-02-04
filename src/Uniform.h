#pragma once
#include <Arduino.h>
#include <random>

/**
 * @class Uniform
 * @brief Univariate continuous uniform distribution (double precision).
 *
 * Represents a uniform distribution on the interval [min, max).
 * Allows sampling and PDF evaluation. Supports reseeding of the RNG.
 */
class Uniform
{
public:
    /**
     * @brief Construct an uninitialized uniform distribution.
     *
     * After construction, call `init(min, max)` before using.
     */
    Uniform();

    /**
     * @brief Initialize the uniform distribution.
     * 
     * Sets the lower and upper bounds and prepares internal data structures.
     *
     * @param min Lower bound of the uniform distribution
     * @param max Upper bound (must be greater than min)
     * @return true if initialization succeeds, false if max <= min
     */
    bool init(double min, double max);

    /**
     * @brief Reseed the internal RNG using system entropy.
     *
     * Uses a platform-appropriate entropy source to reseed the random number generator.
     */
    void reseed();

    /**
     * @brief Reseed the internal RNG with a fixed seed.
     *
     * Allows repeatable sequences of samples for debugging or testing.
     *
     * @param seed 32-bit seed value
     */
    void reseed(uint32_t seed);

    /**
     * @brief Draw a random sample from the distribution.
     *
     * @return Random sample uniformly distributed in [min, max)
     */
    double sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a point.
     *
     * For a uniform distribution, the PDF is 1/(max - min) if x is within [min, max),
     * and 0 otherwise.
     *
     * @param x Point at which to evaluate the PDF
     * @return PDF value at x
     */
    double pdf(double x);

private:
    bool ready_;  /**< True if the distribution is initialized */

    double min_;       /**< Lower bound */
    double max_;       /**< Upper bound */
    double inv_range_; /**< Cached 1/(max - min) for fast PDF computation */

    std::mt19937 rng_;                        /**< Random number generator */
    std::uniform_real_distribution<double> uniform_; /**< Internal uniform distribution */
};

/**
 * @class Uniformf
 * @brief Univariate continuous uniform distribution (float precision).
 *
 * Represents a uniform distribution on the interval [min, max).
 * Supports sampling and PDF evaluation in float precision.
 */
class Uniformf
{
public:
    /**
     * @brief Construct an uninitialized uniform distribution (float precision).
     *
     * After construction, call `init(min, max)` before using.
     */
    Uniformf();

    /**
     * @brief Initialize the uniform distribution (float precision).
     * 
     * @param min Lower bound of the uniform distribution
     * @param max Upper bound (must be greater than min)
     * @return true if initialization succeeds, false otherwise
     */
    bool init(float min, float max);

    /**
     * @brief Reseed the internal RNG using system entropy.
     *
     * Uses a platform-appropriate entropy source to reseed the random number generator.
     */
    void reseed();

    /**
     * @brief Reseed the internal RNG with a fixed seed.
     *
     * @param seed 32-bit seed value for repeatable sequences
     */
    void reseed(uint32_t seed);

    /**
     * @brief Draw a random sample from the distribution.
     *
     * @return Random sample uniformly distributed in [min, max)
     */
    float sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a point.
     *
     * For a uniform distribution, the PDF is 1/(max - min) if x is within [min, max),
     * and 0 otherwise.
     *
     * @param x Point at which to evaluate the PDF
     * @return PDF value at x
     */
    float pdf(float x);

private:
    bool ready_;  /**< True if the distribution is initialized */

    float min_;       /**< Lower bound */
    float max_;       /**< Upper bound */
    float inv_range_; /**< Cached 1/(max - min) for fast PDF computation */

    std::mt19937 rng_;                        /**< Random number generator */
    std::uniform_real_distribution<float> uniform_; /**< Internal uniform distribution */
};
