#include <cstdlib>
#define EIGEN_RUNTIME_NO_MALLOC
#define eigen_assert(condition) do { if (!(condition)) std::abort(); } while (false)

#include <Randuino.h>
#include <cmath>
#include <cstdio>
#include <limits>

namespace {
int failures = 0;

void check(bool passed, const char* message)
{
    if (!passed) {
        ++failures;
        std::fprintf(stderr, "FAIL: %s\n", message);
    }
}

bool near(double value, double expected, double tolerance)
{
    return std::abs(value - expected) <= tolerance;
}

template<class Scalar> void scalarChecks()
{
    using randuino::NormalDistribution;
    using randuino::UniformDistribution;
    const auto nan = std::numeric_limits<Scalar>::quiet_NaN();
    const auto inf = std::numeric_limits<Scalar>::infinity();
    const auto largest = (std::numeric_limits<Scalar>::max)();

    UniformDistribution<Scalar> uniform;
    check(!uniform.ready() && uniform.sample() == 0 && uniform.pdf(0) == 0, "unconfigured uniform");
    check(uniform.init(0, 1) && !uniform.init(0, nan) && !uniform.init(0, inf) && uniform.pdf(0) == 1 &&
          uniform.pdf(1) == 0 && uniform.pdf(nan) == 0, "uniform bounds and invalid configuration");
    const Scalar belowOne = std::nextafter(Scalar(1), Scalar(0));
    check(uniform.init(belowOne, 1) && uniform.sample() == belowOne &&
          uniform.sample() == belowOne, "adjacent endpoints stay half-open");
    check(uniform.init(-largest, largest) && std::isfinite(uniform.logPdf(0)) && uniform.pdf(0) > 0,
          "uniform arithmetic survives overflowing interval width");
    const auto tiny = (std::numeric_limits<Scalar>::denorm_min)();
    check(uniform.init(0, tiny) && uniform.sample() == 0 && std::isfinite(uniform.logPdf(0)),
          "uniform log density at a subnormal width");

    NormalDistribution<Scalar> normal;
    check(!normal.ready() && normal.pdf(0) == 0 && normal.sample() == 0, "unconfigured normal");
    check(normal.init(2, 4) && !normal.init(nan, 1) && !normal.init(0, inf) &&
          !normal.init(0, 0) && near(normal.pdf(2), 0.19947114020071635, 1e-6) &&
          near(normal.pdf(4), 0.12098536225957168, 1e-6) && normal.pdf(nan) == 0, "normal PDF and validation");
    normal.reseed(0);
    const Scalar first = normal.sample();
    const Scalar second = normal.sample();
    normal.sample();  // Leave a spare Gaussian cached.
    auto retained = normal;
    check(!normal.init(2, nan) && normal.sample() == retained.sample(), "invalid normal init retains cached sample");
    normal.sample();  // Draw a pair and leave a spare before reseeding.
    normal.reseed(0);
    check(normal.sample() == first && normal.sample() == second, "reseed discards Gaussian spare");
    check(normal.init(0, largest) && near(normal.logPdf(std::sqrt(largest)),
          -0.9189385332046727418 - std::log(largest)/2 - .5, 1e-5),
          "normal density survives extreme variance");
    check(normal.init(0, 1) && std::isfinite(normal.logPdf(40)) && normal.pdf(40) == 0,
          "normal log tail survives PDF underflow");
}

template<class Scalar> void vectorChecks()
{
    using U = randuino::MultivariateUniformDistribution<Scalar>;
    using N = randuino::MultivariateNormalDistribution<Scalar>;
    using V = typename N::Vector;
    using M = typename N::Matrix;
    const auto nan = std::numeric_limits<Scalar>::quiet_NaN();
    V zero = V::Zero(2);
    V upper(2);
    upper << 2, 4;
    V output(2), scratch(2), wrong = V::Constant(1, 99);

    U box;
    check(!box.ready() && box.sample().size() == 0 && !box.init(V{}, V{}), "empty uniform box");
    check(box.init(zero, upper) && box.dimension() == 2 && near(box.pdf(zero), .125, 1e-7) &&
          !box.init(upper, zero) && !box.init(zero, wrong) && near(box.pdf(zero), .125, 1e-7) &&
          box.pdf(wrong) == 0 && box.pdf(V::Constant(2, nan)) == 0, "box dimensions and transactional init");
    box.reseed(31);
    auto savedBox = box;
    check(!box.sampleInto(wrong) && wrong(0) == 99, "box rejects wrong output size");
    Eigen::internal::set_is_malloc_allowed(false);
    const bool sampledBox = box.sampleInto(output);
    Eigen::internal::set_is_malloc_allowed(true);
    check(sampledBox && (output - savedBox.sample()).norm() == 0, "box sampleInto without allocations");
    const Scalar large = std::is_same<Scalar, float>::value ? Scalar(1e30) : Scalar(1e250);
    const Scalar small = Scalar(1) / large;
    V alternating(4);
    alternating << large, large, small, small;
    check(box.init(V::Zero(4), alternating) && near(box.logPdf(V::Zero(4)), 0, 1e-5),
          "box density survives intermediate overflow");

    N normal;
    M covariance(2, 2);
    covariance << 4, 1, 1, 2;
    check(!normal.ready() && normal.pdf(zero) == 0 && normal.sample().size() == 0 &&
          !normal.init(V{}, M{}), "unconfigured multivariate normal");
    check(normal.init(zero, covariance) && normal.dimension() == 2 &&
          near(normal.pdf(zero), 0.06015491419254177, 1e-6), "multivariate density at mean");
    V point(2);
    point << 2, -1;
    M asymmetric = covariance, singular = covariance, invalid = covariance;
    asymmetric(0, 1) = 9;
    singular.setOnes();
    invalid(0, 0) = nan;
    check(!normal.init(zero, asymmetric) && !normal.init(zero, singular) &&
          !normal.init(zero, invalid) && !normal.init(wrong, covariance) &&
          !normal.init(V::Constant(2, nan), covariance) &&
          normal.pdf(wrong) == 0 && normal.pdf(V::Constant(2, nan)) == 0,
          "multivariate covariance and shape validation");
    normal.reseed(19);
    auto savedNormal = normal;
    check(!normal.sampleInto(wrong) && wrong(0) == 99, "normal rejects wrong output size");
    Eigen::internal::set_is_malloc_allowed(false);
    const bool sampledNormal = normal.sampleInto(output);
    const auto logDensity = normal.logPdf(point, scratch);
    Eigen::internal::set_is_malloc_allowed(true);
    check(sampledNormal && (output - savedNormal.sample()).norm() == 0, "Gaussian sampleInto without allocations");
    check(near(std::exp(logDensity), 0.06015491419254177 * std::exp(-8.0/7.0), 1e-6),
          "Cholesky log density without allocations");

    N odd;
    M independent = M::Identity(3, 3);
    check(odd.init(V::Zero(3), independent), "odd-dimensional normal");
    odd.reseed(7);
    const auto baseline = odd.sample();
    check(!odd.init(V::Zero(2), M::Constant(2, 2, 1)), "invalid dimension change preserves Gaussian");
    odd.reseed(7);
    check((odd.sample() - baseline).norm() == 0, "odd-dimensional reseed discards spare");
    independent(0, 0) = large;
    independent(1, 1) = large;
    independent(2, 2) = small;
    check(odd.init(V::Zero(3), independent) && std::isfinite(odd.logPdf(V::Zero(3))),
          "log determinant survives extreme covariance scales");
}

void sampling()
{
    Uniformf uniform;
    uniform.init(0, 1);
    uniform.reseed(0);
    const uint32_t expected[] = {16511125, 15052597, 6475018, 8343469, 6419973, 2684310};
    for (const uint32_t word : expected)
        check(uniform.sample() == word / 16777216.0f, "xoshiro uniform golden sequence");

    MultivariateNormalf gaussian;
    Eigen::VectorXf mean(2), sample(2);
    mean << 2, -3;
    Eigen::MatrixXf covariance(2, 2);
    covariance << 4, 1.2f, 1.2f, 2;
    gaussian.init(mean, covariance);
    gaussian.reseed(2025);
    double x = 0, y = 0, xx = 0, xy = 0, yy = 0, u = 0, u2 = 0;
    constexpr int count = 150000;
    for (int i = 0; i < count; ++i) {
        gaussian.sampleInto(sample);
        x += sample(0);
        y += sample(1);
        xx += sample(0)*sample(0);
        xy += sample(0)*sample(1);
        yy += sample(1)*sample(1);
        const double value = uniform.sample();
        u += value;
        u2 += value*value;
    }
    x /= count;
    y /= count;
    check(near(x, 2, .025) && near(y, -3, .025) && near(xx/count-x*x, 4, .06) &&
          near(xy/count-x*y, 1.2, .05) && near(yy/count-y*y, 2, .05), "sample mean and covariance");
    check(near(u/count, .5, .004) && near(u2/count, 1.0/3, .004), "uniform sample moments");
}
} // namespace

int main()
{
    scalarChecks<float>();
    scalarChecks<double>();
    vectorChecks<float>();
    vectorChecks<double>();
    sampling();
    std::printf("Failures: %d\n", failures);
    return failures != 0;
}
