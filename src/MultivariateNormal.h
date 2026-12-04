#pragma once
#include "Utils.h"

/** @file MultivariateNormal.h
 *  @brief Eigen-backed multivariate Gaussian sampling and density evaluation.
 */

#if RANDUINO_HAS_MULTIVARIATE
#include "detail/Random.h"
#include <eigen.h>
#include <Eigen/Cholesky>
#include <utility>

namespace randuino {
/** @brief Runtime-sized multivariate Gaussian distribution.
 *
 *  A single Cholesky factor is used for both samples and density evaluation.
 *  @tparam Scalar float or double.
 */
template<class Scalar> class MultivariateNormalDistribution {
public:
    /** @brief Eigen column-vector type for mean, samples and evaluation points. */
    using Vector = Eigen::Matrix<Scalar, Eigen::Dynamic, 1>;
    /** @brief Eigen matrix type for the covariance. */
    using Matrix = Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>;

    /** @brief Construct an empty distribution without accessing the board. */
    MultivariateNormalDistribution() = default;

    /** @brief Configure the mean and covariance and discard any cached Gaussian sample.
     *
     *  @param mean Finite, nonempty mean vector.
     *  @param covariance Finite, positive-definite square covariance with matching dimensions.
     *         Symmetry is checked with a tolerance of 32 machine epsilons
     *         times the geometric mean of the two variances. The lower triangle supplies the factorization.
     *  @return True on success. Invalid inputs preserve the previous configuration and sequence.
     */
    bool init(const Vector& mean, const Matrix& covariance)
    {
        if (mean.size() == 0 || covariance.rows() != mean.size() || covariance.cols() != mean.size() ||
            !mean.allFinite() || !covariance.allFinite() || (covariance.diagonal().array() <= 0).any())
            return false;
        const Vector stddev = covariance.diagonal().cwiseSqrt();
        const Scalar relativeTolerance = Scalar(32) * randuino_detail::Math<Scalar>::epsilon;
        for (Eigen::Index row = 1; row < covariance.rows(); ++row)
            for (Eigen::Index col = 0; col < row; ++col)
                if (::fabs(covariance(row, col) - covariance(col, row)) >
                    (relativeTolerance * stddev(row)) * stddev(col))
                    return false;

        const Eigen::LLT<Matrix> factor(covariance);
        if (factor.info() != Eigen::Success || !factor.matrixLLT().allFinite())
            return false;
        Matrix lower = factor.matrixL();
        double logNormalizer = -0.9189385332046727418 * mean.size();
        for (Eigen::Index i = 0; i < lower.rows(); ++i) {
            if (!(lower(i, i) > 0))
                return false;
            logNormalizer -= ::log(lower(i, i));
        }
        Vector center(mean);
        mean_ = std::move(center);
        lower_ = std::move(lower);
        logNormalizer_ = static_cast<Scalar>(logNormalizer);
        normal_.reset();
        return true;
    }

    /** @brief Check whether the distribution has been initialized.
     *  @return True after a successful init().
     */
    bool ready() const { return mean_.size() != 0; }

    /** @brief Read the required size for input, scratch and output vectors.
     *  @return Number of axes, or zero before init().
     */
    Eigen::Index dimension() const { return mean_.size(); }

    /** @brief Reseed from the board and discard any cached Gaussian sample. */
    void reseed() { reseed(generateSeed()); }

    /** @brief Restart the sequence and discard any cached Gaussian sample.
     *  @param seed Any 32-bit unsigned value, including zero.
     */
    void reseed(uint32_t seed)
    {
        engine_.seed(seed);
        normal_.reset();
    }

    /** @brief Draw a sample into an existing vector without allocating.
     *
     *  @param output Writable vector with dimension() elements.
     *  @return True on success. Failure preserves the output and sequence.
     */
    bool sampleInto(Eigen::Ref<Vector> output)
    {
        if (!ready() || output.size() != dimension())
            return false;
        engine_.ensureSeeded();
        for (Eigen::Index i = 0; i < output.size(); ++i)
            output(i) = normal_.draw(engine_);
        // Process rows backwards so lower-triangular products only read untouched draws.
        for (Eigen::Index i = output.size(); i-- > 0;)
            output(i) = mean_(i) + lower_.row(i).head(i+1).dot(output.head(i+1));
        return true;
    }

    /** @brief Draw a sample into a newly allocated vector.
     *  @return A sample vector, or an empty vector before init().
     */
    Vector sample()
    {
        Vector output(dimension());
        sampleInto(output);
        return output;
    }

    /** @brief Evaluate the probability density using a temporary vector.
     *  @param x Evaluation point.
     *  @return Density, or zero for invalid input or before init().
     */
    Scalar pdf(const Vector& x) const { return randuino_detail::Math<Scalar>::exp(logPdf(x)); }

    /** @brief Evaluate the natural log density using a temporary vector.
     *  @param x Evaluation point.
     *  @return Log density, or negative infinity for invalid input or before init().
     */
    Scalar logPdf(const Vector& x) const
    {
        if (!ready() || x.size() != dimension())
            return -INFINITY;
        Vector scratch(dimension());
        return logPdf(x, scratch);
    }

    /** @brief Evaluate the natural log density without allocating.
     *
     *  @param x Evaluation point.
     *  @param scratch Separate writable buffer with dimension() elements.
     *  @return Log density, or negative infinity for invalid input or before init().
     */
    Scalar logPdf(const Eigen::Ref<const Vector>& x, Eigen::Ref<Vector> scratch) const
    {
        if (!ready() || x.size() != dimension() || scratch.size() != dimension() || !x.allFinite())
            return -INFINITY;
        scratch = x - mean_;
        lower_.template triangularView<Eigen::Lower>().solveInPlace(scratch);
        if (!scratch.allFinite())
            return -INFINITY;
        const Scalar squared = scratch.squaredNorm();
        if (isfinite(squared))
            return logNormalizer_ - Scalar(0.5) * squared;
        return static_cast<Scalar>(logNormalizer_ -
            (scratch.template cast<double>() * 0.7071067811865475244).squaredNorm());
    }

private:
    Vector mean_;
    Matrix lower_;
    Scalar logNormalizer_ = 0;
    randuino_detail::Engine engine_;
    randuino_detail::StandardNormal<Scalar> normal_;
};
} // namespace randuino

/** @brief Multivariate Gaussian distribution using double precision. */
class MultivariateNormal : public randuino::MultivariateNormalDistribution<double> {};

/** @brief Multivariate Gaussian distribution using float precision. */
class MultivariateNormalf : public randuino::MultivariateNormalDistribution<float> {};
#endif
