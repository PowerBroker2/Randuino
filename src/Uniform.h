#pragma once
#include "detail/Random.h"

/** @file Uniform.h
 *  @brief Continuous, half-open scalar uniform distributions.
 */

namespace randuino {
/** @brief Scalar uniform distribution on [minimum, maximum).
 *
 *  @tparam Scalar float or double.
 */
template<class Scalar> class UniformDistribution {
public:
    /** @brief Construct an unconfigured distribution without accessing the board. */
    UniformDistribution() = default;

    /** @brief Set the finite endpoints of the distribution.
     *
     *  @param minimum Inclusive lower endpoint.
     *  @param maximum Exclusive upper endpoint, greater than minimum.
     *  @return True on success. An invalid range preserves the previous configuration.
     */
    bool init(Scalar minimum, Scalar maximum)
    {
        if (!interval_.init(minimum, maximum))
            return false;
        density_ = interval_.density();
        logDensity_ = static_cast<Scalar>(-interval_.logWidth());
        ready_ = true;
        return true;
    }

    /** @brief Check whether the bounds have been initialized.
     *  @return True after a successful init().
     */
    bool ready() const { return ready_; }

    /** @brief Reseed with the board's best-effort seed source. */
    void reseed() { reseed(generateSeed()); }

    /** @brief Restart the pseudo-random sequence with a fixed seed.
     *  @param seed Any 32-bit unsigned value, including zero.
     */
    void reseed(uint32_t seed) { engine_.seed(seed); }

    /** @brief Draw a sample, acquiring an automatic seed on the first draw if needed.
     *
     *  @return A value in [minimum, maximum), or zero before init().
     */
    Scalar sample()
    {
        if (!ready_)
            return 0;
        engine_.ensureSeeded();
        return interval_.map(randuino_detail::Math<Scalar>::unit(engine_));
    }

    /** @brief Evaluate the probability density.
     *
     *  @param x Evaluation point.
     *  @return Density in the interval, or zero outside it, for NaN, or before init().
     */
    Scalar pdf(Scalar x) const { return ready_ && interval_.contains(x) ? density_ : Scalar(0); }

    /** @brief Evaluate the natural logarithm of the probability density.
     *
     *  @param x Evaluation point.
     *  @return Log density in the interval. Zero-density cases return negative infinity.
     */
    Scalar logPdf(Scalar x) const { return ready_ && interval_.contains(x) ? logDensity_ : -INFINITY; }

private:
    randuino_detail::Interval<Scalar> interval_;
    randuino_detail::Engine engine_;
    Scalar density_ = 0;
    Scalar logDensity_ = 0;
    bool ready_ = false;
};
} // namespace randuino

/** @brief Scalar uniform distribution using double precision. */
class Uniform : public randuino::UniformDistribution<double> {};

/** @brief Scalar uniform distribution using float precision. */
class Uniformf : public randuino::UniformDistribution<float> {};
