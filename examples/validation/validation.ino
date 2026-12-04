#include <Randuino.h>

namespace {
int failures = 0;
Uniformf uniform;
Normalf normal;

void check(bool result, const char* label)
{
    if (!result) {
        ++failures;
        Serial.print("FAIL: ");
        Serial.println(label);
    }
}

void scalarChecks()
{
    check(uniform.init(0, 1), "configure uniform");
    uniform.reseed(0);
    const uint32_t golden[] = {16511125, 15052597, 6475018, 8343469};
    for (const auto expected : golden)
        check(uniform.sample() == expected / 16777216.0f, "uniform golden sequence");
    const float lower = 1.0f - 0.5f * FLT_EPSILON;
    check(uniform.init(lower, 1.0f) && uniform.sample() == lower && uniform.pdf(1) == 0,
          "adjacent endpoints");

    check(normal.init(2, 4) && fabsf(normal.pdf(2) - 0.19947114f) < 1e-6f, "normal PDF");
    normal.reseed(17);
    const float first = normal.sample();
    normal.reseed(17);
    check(normal.sample() == first && !normal.init(0, NAN) && normal.ready(), "normal reseed and validation");
    generateSeed();
}

#if RANDUINO_HAS_MULTIVARIATE
void vectorChecks()
{
    MultivariateNormalf gaussian;
    Eigen::VectorXf zero = Eigen::VectorXf::Zero(2);
    Eigen::MatrixXf covariance(2, 2);
    covariance << 4, 1, 1, 2;
    Eigen::VectorXf point(2), scratch(2), draw(2);
    check(gaussian.init(zero, covariance), "configure Gaussian");
    point << 2, -1;
    check(fabsf(gaussian.pdf(zero) - 0.060154914f) < 1e-6f &&
          fabsf(expf(gaussian.logPdf(point, scratch)) - 0.01918380f) < 1e-6f, "Gaussian log density");
    covariance(0, 1) = 9;
    check(!gaussian.init(zero, covariance) && gaussian.dimension() == 2, "reject asymmetric covariance");
    gaussian.reseed(42);
    check(gaussian.sampleInto(draw) && gaussian.pdf(Eigen::VectorXf::Zero(1)) == 0, "Gaussian draw and input shape");
}
#endif

void benchmark()
{
#if defined(__IMXRT1062__)
    constexpr int count = 30000;
    uniform.init(0, 1);
    uniform.reseed(7);
    normal.init(0, 1);
    normal.reseed(8);
    volatile float total = 0;
    ARM_DEMCR |= ARM_DEMCR_TRCENA;
    ARM_DWT_CTRL |= ARM_DWT_CTRL_CYCCNTENA;
    uint32_t start = ARM_DWT_CYCCNT;
    for (int i = 0; i < count; ++i)
        total = total + uniform.sample();
    const uint32_t uniformCycles = ARM_DWT_CYCCNT - start;
    start = ARM_DWT_CYCCNT;
    for (int i = 0; i < count; ++i)
        total = total + normal.sample();
    const uint32_t normalCycles = ARM_DWT_CYCCNT - start;
    Serial.print("Uniform cycles/sample: ");
    Serial.println(static_cast<double>(uniformCycles) / count, 2);
    Serial.print("Normal cycles/sample: ");
    Serial.println(static_cast<double>(normalCycles) / count, 2);
    check(isfinite(total) && uniformCycles != 0 && normalCycles != 0, "cycle counter");
#endif
}
} // namespace

void setup()
{
    Serial.begin(115200);
}

void loop()
{
    if (Serial.read() != 't')
        return;
    failures = 0;
    scalarChecks();
#if RANDUINO_HAS_MULTIVARIATE
    vectorChecks();
#endif
    benchmark();
    Serial.print("Failures: ");
    Serial.println(failures);
}
