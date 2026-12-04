# Randuino

Uniform and Gaussian sampling for Arduino, Teensy, and C++11. Use it to inject simulated sensor noise, sample a search space, or evaluate a likelihood. Each distribution instance owns a generator. Scalar sampling and the buffered multivariate APIs allocate no heap memory while drawing samples.

## Quick start

```cpp
#include <Randuino.h>

Normalf sensorNoise;

void setup()
{
    Serial.begin(115200);
    // A variance of 0.04 gives a standard deviation of 0.2.
    if (sensorNoise.init(0.0f, 0.04f))
        sensorNoise.reseed(1234);
}

void loop()
{
    if (Serial.read() == 's' && sensorNoise.ready())
        Serial.println(sensorNoise.sample(), 6);
}
```

| Distribution | Double | Float |
| --- | --- | --- |
| Scalar uniform | `Uniform` | `Uniformf` |
| Scalar Gaussian | `Normal` | `Normalf` |
| Multivariate uniform box | `MultivariateUniform` | `MultivariateUniformf` |
| Multivariate Gaussian | `MultivariateNormal` | `MultivariateNormalf` |

Include `Uniform.h` or `Normal.h` for scalar-only code. The multivariate headers use Bolder Flight Systems Eigen. On classic AVR targets such as Arduino Uno, `RANDUINO_HAS_MULTIVARIATE` is zero and only the scalar API is available. On targets where `double` has the same representation as `float`, both scalar variants use the board's native precision.

## Sampling and likelihoods

- A uniform interval includes its lower endpoint and excludes its upper endpoint. This also applies to each axis of a uniform box. A range containing a single representable value always returns that value.
- A scalar Gaussian takes **variance** in squared units as its second argument. A multivariate Gaussian takes a finite, symmetric, positive-definite covariance matrix.
- `init()` returns `false` for invalid parameters and preserves the previous configuration and sequence. Use `ready()` to check whether the instance has a valid configuration.
- `pdf(x)` returns a probability **density**, which can exceed one. `logPdf(x)` returns the natural log density and retains useful information when the density underflows. Out-of-support points, non-finite inputs, wrong-sized vectors, and uninitialized distributions yield zero density and negative infinity for log density.
- Before initialization, scalar `sample()` returns zero and multivariate `sample()` returns an empty vector. The checked multivariate `sampleInto()` rejects a wrong-sized output and preserves both the output and the sequence.

### Reuse buffers in a real-time loop

Configure distributions and allocate buffers in setup. Multivariate `sample()` returns a newly allocated vector. Use `sampleInto()` with a vector sized once. For multivariate Gaussian density, pass a separate scratch vector to `logPdf()` to avoid a temporary allocation.

```cpp
MultivariateNormalf noise;
Eigen::VectorXf mean = Eigen::VectorXf::Zero(2);
Eigen::MatrixXf covariance(2, 2);
covariance << 1.0f, 0.4f,
              0.4f, 2.0f;
Eigen::VectorXf sample(2), scratch(2);
if (noise.init(mean, covariance) && noise.sampleInto(sample)) {
    const float logLikelihood = noise.logPdf(sample, scratch);
}
```

The multivariate Gaussian reuses one Cholesky factor for sampling and likelihoods. Its normalization uses the log determinant to handle covariances over a wide range of scales. Gaussian draws use the Marsaglia polar method with a cached second sample. Rejection sampling makes the time for a Gaussian draw variable.

## Seeds and repeatability

Constructors can run before Arduino setup because they leave board access until the first draw. Call `reseed()` in setup to acquire the seed before a time-sensitive loop, or `reseed(value)` for deterministic runs. A seed of zero is valid. Reseeding a Gaussian clears its cached sample. Successful reinitialization also clears the Gaussian cache and retains the current generator state.

Randuino uses the 128-bit-state xoshiro128++ generator. This changes sequences from older Randuino versions that used Mersenne Twister. Identically configured instances with the same seed on the same target reproduce the same sequence. Use distinct seeds for separate simulated sensors to avoid identical streams. Numerical library and floating-point differences can affect Gaussian results across targets. [xoshiro128++ reference](https://prng.di.unimi.it/xoshiro128plusplus.c).

Teensy 3.5, 3.6, 4.0 and 4.1 use the bundled Entropy library with bounded polling. ESP32 uses its core random API. Other targets and Teensy when a hardware word is unavailable use a timer and call-counter mix that can repeat across reboots. Seed and sample from ordinary task code. Shared objects and board seed calls require external serialization. [ESP32 random API](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/random.html).

## Build and verify

Install Randuino in the Arduino sketchbook's libraries directory. Open the [example sketch](examples/example/example.ino), set the serial monitor to 115200 baud, and send `s`. The [validation sketch](examples/validation/validation.ino) accepts `t` to run regression checks and report DWT cycles per sample on Teensy 4.1.

On Teensy 4.1, the validation sketch measured approximately 43 cycles per `Uniformf` draw and 129 cycles per `Normalf` draw, including loop and accumulation overhead. The Gaussian number is an average over 30,000 draws.

For a desktop build, use a sibling Bolder Flight Systems Eigen checkout or set `RANDUINO_EIGEN_INCLUDE_DIR` to the directory containing its `eigen.h`.

```sh
cmake -S . -B build
cmake --build build
cd build
ctest --output-on-failure
```

The tests cover deterministic sequences, distribution moments and covariance, checked failures, extreme parameter scales, and allocation-free buffered sampling and density evaluation. The public headers include Doxygen and VS Code hover documentation.
