#pragma once
#include <Arduino.h>
#include <random>
#include <cmath>

/**
 * @class Normal
 * @brief Univariate normal (Gaussian) distribution using double precision.
 *
 * Supports sampling, PDF evaluation, and RNG reseeding.
 */
class Normal
{
public:
    /**
     * @brief Construct an uninitialized normal distribution.
     *
     * After construction, call `init(mean, variance)` before using.
     */
    Normal();

    /**
     * @brief Initialize the distribution with mean and variance.
     *
     * @param mean Mean value of the distribution
     * @param variance Variance of the distribution (must be > 0)
     * @return true if initialization succeeds, false if variance <= 0
     */
    bool init(double mean, double variance);

    /**
     * @brief Reseed the internal RNG using system entropy.
     *
     * Uses a platform-appropriate entropy source for unpredictable sequences.
     */
    void reseed();

    /**
     * @brief Reseed the internal RNG with a fixed seed.
     *
     * Allows repeatable sequences for debugging or testing.
     *
     * @param seed 32-bit seed value
     */
    void reseed(uint32_t seed);

    /**
     * @brief Draw a random sample from the normal distribution.
     *
     * @return Random sample with specified mean and variance
     */
    double sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a point.
     *
     * @param x Value at which to evaluate the PDF
     * @return PDF value at x
     */
    double pdf(double x);

private:
    bool ready_;       /**< True if the distribution is initialized */

    double mean_;      /**< Mean of the distribution */
    double stddev_;    /**< Standard deviation (sqrt(variance)) */
    double norm_const_;/**< 1 / (sqrt(2 * pi) * stddev) for PDF computation */

    std::mt19937 rng_;                  /**< Random number generator */
    std::normal_distribution<double> normal_; /**< Internal normal distribution */
};

/**
 * @class Normalf
 * @brief Univariate normal (Gaussian) distribution using float precision.
 *
 * Supports sampling, PDF evaluation, and RNG reseeding in float precision.
 */
class Normalf
{
public:
    /**
     * @brief Construct an uninitialized float-precision normal distribution.
     *
     * After construction, call `init(mean, variance)` before using.
     */
    Normalf();

    /**
     * @brief Initialize the distribution with mean and variance.
     *
     * @param mean Mean value of the distribution
     * @param variance Variance of the distribution (must be > 0)
     * @return true if initialization succeeds, false if variance <= 0
     */
    bool init(float mean, float variance);

    /**
     * @brief Reseed the internal RNG using system entropy.
     */
    void reseed();

    /**
     * @brief Reseed the internal RNG with a fixed seed.
     *
     * @param seed 32-bit seed value
     */
    void reseed(uint32_t seed);

    /**
     * @brief Draw a random sample from the normal distribution.
     *
     * @return Random sample with specified mean and variance
     */
    float sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a point.
     *
     * @param x Value at which to evaluate the PDF
     * @return PDF value at x
     */
    float pdf(float x);

private:
    bool ready_;       /**< True if the distribution is initialized */

    float mean_;       /**< Mean of the distribution */
    float stddev_;     /**< Standard deviation (sqrt(variance)) */
    float norm_const_; /**< 1 / (sqrt(2 * pi) * stddev) for PDF computation */

    std::mt19937 rng_;                 /**< Random number generator */
    std::normal_distribution<float> normal_; /**< Internal normal distribution */
};
