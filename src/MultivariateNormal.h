#pragma once
#include <Arduino.h>
#include <eigen.h>
#include <Eigen/Dense>
#include <random>

/**
 * @class MultivariateNormal
 * @brief Multivariate normal (Gaussian) distribution using double precision.
 *
 * This class represents an N-dimensional multivariate normal distribution.
 * The dimensionality is determined at runtime by the size of the provided
 * mean vector and covariance matrix.
 *
 * Features:
 * - Runtime-specified dimensionality
 * - Double-precision computation throughout
 * - Sampling via Cholesky decomposition
 * - PDF evaluation via eigen-decomposition
 * - Explicit RNG reseeding support
 */
class MultivariateNormal
{
public:
    /**
     * @brief Construct an uninitialized multivariate normal distribution.
     *
     * The distribution must be initialized via init() before use.
     * The internal random number generator is automatically seeded.
     */
    MultivariateNormal();

    /**
     * @brief Initialize the distribution with a mean vector and covariance matrix.
     *
     * @param mean Mean vector of size N
     * @param cov Covariance matrix of size NxN
     * @return true if initialization succeeds, false otherwise
     *
     * The covariance matrix must be symmetric and positive definite.
     */
    bool init(const Eigen::VectorXd& mean,
              const Eigen::MatrixXd& cov);
    
    /**
     * @brief Reseed the internal random number generator using system entropy.
     *
     * Uses the best available entropy source on the current hardware.
     */
    void reseed();

    /**
     * @brief Reseed the internal random number generator with a fixed seed.
     *
     * @param seed 32-bit seed value
     *
     * Useful for deterministic and repeatable behavior.
     */
    void reseed(uint32_t seed);

    /**
     * @brief Draw a random sample from the distribution.
     *
     * @return Sample vector of size N. Returns an empty vector if uninitialized.
     */
    Eigen::VectorXd sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a given point.
     *
     * @param x Input vector of size N
     * @return PDF value at x. Returns 0 if uninitialized.
     */
    double pdf(const Eigen::VectorXd& x);

private:
    int dim_;                 /**< Dimensionality of the distribution */
    bool ready_;              /**< True if the distribution has been initialized */

    Eigen::VectorXd mean_;    /**< Mean vector */
    Eigen::MatrixXd chol_;    /**< Cholesky factor of the covariance matrix */
    Eigen::VectorXd eigvals_; /**< Eigenvalues of the covariance matrix */
    Eigen::MatrixXd eigvecs_; /**< Eigenvectors of the covariance matrix */
    double norm_const_;       /**< Normalization constant for PDF */

    std::mt19937 rng_;        /**< Mersenne Twister random number generator */
    std::normal_distribution<double> normal_; /**< Standard normal distribution */
};

/**
 * @class MultivariateNormalf
 * @brief Multivariate normal (Gaussian) distribution using float precision.
 *
 * Float-precision equivalent of MultivariateNormal.
 * Intended for memory- or performance-constrained systems.
 *
 * Features:
 * - Runtime-specified dimensionality
 * - Single-precision computation throughout
 * - Sampling via Cholesky decomposition
 * - PDF evaluation via eigen-decomposition
 * - Explicit RNG reseeding support
 */
class MultivariateNormalf
{
public:
    /**
     * @brief Construct an uninitialized multivariate normal distribution.
     *
     * The distribution must be initialized via init() before use.
     * The internal random number generator is automatically seeded.
     */
    MultivariateNormalf();

    /**
     * @brief Initialize the distribution with a mean vector and covariance matrix.
     *
     * @param mean Mean vector of size N
     * @param cov Covariance matrix of size NxN
     * @return true if initialization succeeds, false otherwise
     *
     * The covariance matrix must be symmetric and positive definite.
     */
    bool init(const Eigen::VectorXf& mean,
              const Eigen::MatrixXf& cov);
    
    /**
     * @brief Reseed the internal random number generator using system entropy.
     *
     * Uses the best available entropy source on the current hardware.
     */
    void reseed();

    /**
     * @brief Reseed the internal random number generator with a fixed seed.
     *
     * @param seed 32-bit seed value
     *
     * Useful for deterministic and repeatable behavior.
     */
    void reseed(uint32_t seed);

    /**
     * @brief Draw a random sample from the distribution.
     *
     * @return Sample vector of size N. Returns an empty vector if uninitialized.
     */
    Eigen::VectorXf sample();

    /**
     * @brief Evaluate the probability density function (PDF) at a given point.
     *
     * @param x Input vector of size N
     * @return PDF value at x. Returns 0 if uninitialized.
     */
    float pdf(const Eigen::VectorXf& x);

private:
    int dim_;                  /**< Dimensionality of the distribution */
    bool ready_;               /**< True if the distribution has been initialized */

    Eigen::VectorXf mean_;     /**< Mean vector */
    Eigen::MatrixXf chol_;     /**< Cholesky factor of the covariance matrix */
    Eigen::VectorXf eigvals_;  /**< Eigenvalues of the covariance matrix */
    Eigen::MatrixXf eigvecs_;  /**< Eigenvectors of the covariance matrix */
    float norm_const_;         /**< Normalization constant for PDF */

    std::mt19937 rng_;         /**< Mersenne Twister random number generator */
    std::normal_distribution<float> normal_; /**< Standard normal distribution */
};
