#pragma once
#include "Utils.h"

/** @file MultivariateUniform.h
 *  @brief Eigen-backed uniform distributions over Cartesian boxes.
 */

#if RANDUINO_HAS_MULTIVARIATE
#include "detail/Random.h"
#include <eigen.h>
#include <vector>

namespace randuino {
/** @brief Independent uniform samples along the axes of a runtime-sized box.
 *
 *  @tparam Scalar float or double.
 */
template<class Scalar> class MultivariateUniformDistribution {
public:
    /** @brief Eigen column-vector type for bounds, samples and evaluation points. */
    using Vector = Eigen::Matrix<Scalar, Eigen::Dynamic, 1>;

    /** @brief Construct an empty distribution without accessing the board. */
    MultivariateUniformDistribution() = default;

    /** @brief Configure a nonempty box with a finite interval on each axis.
     *
     *  @param minimum Inclusive lower endpoints.
     *  @param maximum Exclusive upper endpoints, each greater than its lower endpoint.
     *  @return True on success. Invalid inputs preserve the previous configuration.
     */
    bool init(const Vector& minimum, const Vector& maximum)
    {
        if (minimum.size() == 0 || minimum.size() != maximum.size())
            return false;
        std::vector<randuino_detail::Interval<Scalar>> axes(static_cast<size_t>(minimum.size()));
        double logVolume = 0;
        for (Eigen::Index i = 0; i < minimum.size(); ++i) {
            auto& axis = axes[static_cast<size_t>(i)];
            if (!axis.init(minimum(i), maximum(i)))
                return false;
            logVolume += axis.logWidth();
        }
        axes_.swap(axes);
        logDensity_ = static_cast<Scalar>(-logVolume);
        density_ = static_cast<Scalar>(::exp(-logVolume));
        return true;
    }

    /** @brief Check whether the box has been initialized.
     *  @return True after a successful init().
     */
    bool ready() const { return !axes_.empty(); }

    /** @brief Read the required size for input and output vectors.
     *  @return Number of axes, or zero before init().
     */
    Eigen::Index dimension() const { return static_cast<Eigen::Index>(axes_.size()); }

    /** @brief Reseed with the board's best-effort seed source. */
    void reseed() { reseed(generateSeed()); }

    /** @brief Restart the pseudo-random sequence.
     *  @param seed Any 32-bit unsigned value, including zero.
     */
    void reseed(uint32_t seed) { engine_.seed(seed); }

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
            output(i) = axes_[static_cast<size_t>(i)].map(randuino_detail::Math<Scalar>::unit(engine_));
        return true;
    }

    /** @brief Draw a sample into a newly allocated vector.
     *
     *  @return A sample vector, or an empty vector before init().
     */
    Vector sample()
    {
        Vector output(dimension());
        sampleInto(output);
        return output;
    }

    /** @brief Evaluate the density within the box.
     *  @param x Evaluation point.
     *  @return Density inside the box, or zero for invalid input or before init().
     */
    Scalar pdf(const Vector& x) const { return contains(x) ? density_ : Scalar(0); }

    /** @brief Evaluate the natural logarithm of the density.
     *  @param x Evaluation point.
     *  @return Log density inside the box. Zero-density cases return negative infinity.
     */
    Scalar logPdf(const Vector& x) const { return contains(x) ? logDensity_ : -INFINITY; }

private:
    bool contains(const Vector& x) const
    {
        if (!ready() || x.size() != dimension())
            return false;
        for (Eigen::Index i = 0; i < x.size(); ++i)
            if (!axes_[static_cast<size_t>(i)].contains(x(i)))
                return false;
        return true;
    }

    std::vector<randuino_detail::Interval<Scalar>> axes_;
    randuino_detail::Engine engine_;
    Scalar density_ = 0;
    Scalar logDensity_ = 0;
};
} // namespace randuino

/** @brief Multivariate uniform distribution using double precision. */
class MultivariateUniform : public randuino::MultivariateUniformDistribution<double> {};

/** @brief Multivariate uniform distribution using float precision. */
class MultivariateUniformf : public randuino::MultivariateUniformDistribution<float> {};
#endif
