#pragma once
#include "detail/Random.h"

/** @file Normal.h
 *  @brief Scalar normal sampling and density evaluation.
 */

namespace randuino {
/** @brief Scalar Gaussian distribution parameterized by mean and variance.
 *
 *  @tparam Scalar float or double.
 */
template<class Scalar> class NormalDistribution {
public:
    /** @brief Construct an unconfigured distribution without accessing the board. */
    NormalDistribution() = default;

    /** @brief Set the mean and variance and discard any cached Gaussian sample.
     *
     *  @param mean Finite distribution mean.
     *  @param variance Finite, strictly positive variance in squared units.
     *  @return True on success. Invalid inputs preserve the previous configuration and sequence.
     */
    bool init(Scalar mean, Scalar variance)
    {
        if (!isfinite(mean) || !isfinite(variance) || !(variance > 0))
            return false;
        const Scalar stddev = randuino_detail::Math<Scalar>::sqrt(variance);
        if (!(stddev > 0))
            return false;
        mean_ = mean;
        stddev_ = stddev;
        logNorm_ = -Scalar(0.9189385332046727418) - randuino_detail::Math<Scalar>::log(stddev_);
        normal_.reset();
        return true;
    }

    /** @brief Check whether the distribution has usable parameters.
     *  @return True after a successful init().
     */
    bool ready() const { return stddev_ > 0; }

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

    /** @brief Draw a sample, acquiring an automatic seed on the first draw if needed.
     *
     *  @return A Gaussian sample, or zero before init().
     */
    Scalar sample()
    {
        if (!ready())
            return 0;
        engine_.ensureSeeded();
        return mean_ + stddev_ * normal_.draw(engine_);
    }

    /** @brief Evaluate the probability density.
     *  @param x Evaluation point.
     *  @return The density, or zero for non-finite input or before init().
     */
    Scalar pdf(Scalar x) const { return randuino_detail::Math<Scalar>::exp(logPdf(x)); }

    /** @brief Evaluate the natural logarithm of the probability density.
     *  @param x Evaluation point.
     *  @return The log density, or negative infinity for non-finite input or before init().
     */
    Scalar logPdf(Scalar x) const
    {
        if (!ready() || !isfinite(x))
            return -INFINITY;
        const Scalar difference = x - mean_;
        const Scalar z = isfinite(difference) ? difference / stddev_ : x / stddev_ - mean_ / stddev_;
        return logNorm_ - Scalar(0.5) * z * z;
    }

private:
    Scalar mean_ = 0;
    Scalar stddev_ = 0;
    Scalar logNorm_ = 0;
    randuino_detail::Engine engine_;
    randuino_detail::StandardNormal<Scalar> normal_;
};
} // namespace randuino

/** @brief Scalar normal distribution using double precision. */
class Normal : public randuino::NormalDistribution<double> {};

/** @brief Scalar normal distribution using float precision. */
class Normalf : public randuino::NormalDistribution<float> {};
