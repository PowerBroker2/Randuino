#pragma once
#include <Arduino.h>
#include <Eigen/Dense>
#include <random>

/**
 * @class MultivariateUniform
 * @brief Multivariate continuous uniform distribution (double precision)
 *
 * Represents a uniform distribution over an N-dimensional hyper-rectangle
 * defined by vectors `min` and `max`. Supports sampling, PDF evaluation,
 * and RNG reseeding.
 */
class MultivariateUniform
{
public:
    /**
     * @brief Construct an uninitialized multivariate uniform distribution.
     *
     * After construction, call `init(min, max)` before using.
     */
    MultivariateUniform();

    /**
     * @brief Initialize the distribution.
     *
     * @param min Vector of lower bounds
     * @param max Vector of upper bounds (must satisfy max[i] > min[i])
     * @return true if initialization succeeds, false otherwise
     */
    bool init(const Eigen::VectorXd& min, const Eigen::VectorXd& max);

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
     * @brief Draw a random sample vector from the uniform distribution.
     *
     * @return Sample vector of size N
     */
    Eigen::VectorXd sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a point.
     *
     * @param x Vector of size N
     * @return PDF value at x (0 if x is outside the hyper-rectangle)
     */
    double pdf(const Eigen::VectorXd& x);

private:
    bool ready_;          /**< True if the distribution is initialized */
    int dim_;             /**< Dimensionality of the distribution */
    Eigen::VectorXd min_; /**< Lower bounds of the hyper-rectangle */
    Eigen::VectorXd max_; /**< Upper bounds of the hyper-rectangle */
    double inv_volume_;   /**< 1 / hyper-rectangle volume for PDF computation */

    std::mt19937 rng_;                        /**< Random number generator */
    std::uniform_real_distribution<double> uniform_; /**< Internal uniform distribution */
};

/**
 * @class MultivariateUniformf
 * @brief Multivariate continuous uniform distribution (float precision)
 *
 * Supports sampling, PDF evaluation, and RNG reseeding in float precision.
 */
class MultivariateUniformf
{
public:
    /**
     * @brief Construct an uninitialized float-precision multivariate uniform distribution.
     *
     * After construction, call `init(min, max)` before using.
     */
    MultivariateUniformf();

    /**
     * @brief Initialize the distribution.
     *
     * @param min Vector of lower bounds
     * @param max Vector of upper bounds (must satisfy max[i] > min[i])
     * @return true if initialization succeeds, false otherwise
     */
    bool init(const Eigen::VectorXf& min, const Eigen::VectorXf& max);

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
     * @brief Draw a random sample vector from the uniform distribution.
     *
     * @return Sample vector of size N
     */
    Eigen::VectorXf sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a point.
     *
     * @param x Vector of size N
     * @return PDF value at x (0 if x is outside the hyper-rectangle)
     */
    float pdf(const Eigen::VectorXf& x);

private:
    bool ready_;           /**< True if the distribution is initialized */
    int dim_;              /**< Dimensionality of the distribution */
    Eigen::VectorXf min_;  /**< Lower bounds of the hyper-rectangle */
    Eigen::VectorXf max_;  /**< Upper bounds of the hyper-rectangle */
    float inv_volume_;     /**< 1 / hyper-rectangle volume for PDF computation */

    std::mt19937 rng_;                       /**< Random number generator */
    std::uniform_real_distribution<float> uniform_; /**< Internal uniform distribution */
};
