#pragma once
#include <float.h>
#include <math.h>
#include <stdint.h>
#if defined(__AVR__)
#include <string.h>
#endif
#include "../Seed.h"

/** @cond INTERNAL */
namespace randuino_detail {
inline uint32_t mixWord(uint32_t x)
{
    // MurmurHash3 fmix32. All shifts are on unsigned words and both multipliers are odd.
    x ^= x >> 16;
    x *= UINT32_C(0x85ebca6b);
    x ^= x >> 13;
    x *= UINT32_C(0xc2b2ae35);
    return x ^ (x >> 16);
}

class Engine {
public:
    void seed(uint32_t value)
    {
        for (auto& word : state_) {
            value += UINT32_C(0x9e3779b9);
            word = mixWord(value);
        }
        seeded_ = true;
    }

    void ensureSeeded()
    {
        if (!seeded_)
            seed(generateSeed());
    }

    uint32_t next()
    {
        // xoshiro128++ by David Blackman and Sebastiano Vigna, public domain.
        const uint32_t result = rotateLeft(state_[0] + state_[3], 7) + state_[0];
        const uint32_t shift = state_[1] << 9;
        state_[2] ^= state_[0];
        state_[3] ^= state_[1];
        state_[1] ^= state_[2];
        state_[0] ^= state_[3];
        state_[2] ^= shift;
        state_[3] = rotateLeft(state_[3], 11);
        return result;
    }

private:
    static uint32_t rotateLeft(uint32_t x, unsigned int bits)
    {
        return (x << bits) | (x >> (32 - bits));
    }

    uint32_t state_[4]{};
    bool seeded_ = false;
};

template<class Scalar> struct Math;

#if defined(__AVR__)
// avr-libc lacks nextafter in the Arduino AVR toolchain. Step the IEEE-754
// encoding down by one representable value, including a step below zero.
template<class Scalar, class Word> Scalar previousIeee(Scalar x)
{
    static_assert(sizeof(Scalar) == sizeof(Word), "Unsupported AVR floating-point representation.");
    Word bits;
    if (x == Scalar(0)) {
        bits = (Word(1) << (sizeof(Word) * 8 - 1)) | Word(1);
    } else {
        memcpy(&bits, &x, sizeof(x));
        if (x > 0)
            --bits;
        else
            ++bits;
    }
    memcpy(&x, &bits, sizeof(x));
    return x;
}
#endif

template<> struct Math<float> {
    static constexpr float epsilon = FLT_EPSILON;
    static float unit(Engine& engine) { return (engine.next() >> 8) * (1.0f / 16777216.0f); }
    static float sqrt(float x) { return sqrtf(x); }
    static float log(float x) { return logf(x); }
    static float exp(float x) { return expf(x); }
    static float previous(float x)
    {
#if defined(__AVR__)
        return previousIeee<float, uint32_t>(x);
#else
        return nextafterf(x, -INFINITY);
#endif
    }
};

template<> struct Math<double> {
    static constexpr double epsilon = DBL_EPSILON;
    static double unit(Engine& engine)
    {
#if DBL_MANT_DIG <= 24
        return Math<float>::unit(engine);
#else
        const uint32_t high = engine.next() >> 5;
        const uint32_t low = engine.next() >> 6;
        return (high * 67108864.0 + low) * (1.0 / 9007199254740992.0);
#endif
    }
    static double sqrt(double x) { return ::sqrt(x); }
    static double log(double x) { return ::log(x); }
    static double exp(double x) { return ::exp(x); }
    static double previous(double x)
    {
#if defined(__AVR__) && DBL_MANT_DIG == 24
        return previousIeee<double, uint32_t>(x);
#elif defined(__AVR__)
        return previousIeee<double, uint64_t>(x);
#else
        return nextafter(x, -INFINITY);
#endif
    }
};

template<class Scalar> struct Interval {
    Scalar lower = 0;
    Scalar upper = 0;
    Scalar width = 0;
    Scalar last = 0;

    bool init(Scalar minimum, Scalar maximum)
    {
        if (!isfinite(minimum) || !isfinite(maximum) || !(minimum < maximum))
            return false;
        lower = minimum;
        upper = maximum;
        width = maximum - minimum;
        last = Math<Scalar>::previous(maximum);
        return true;
    }

    Scalar map(Scalar unit) const
    {
        const Scalar value = isfinite(width) ? lower + unit * width :
                             (Scalar(1) - unit) * lower + unit * upper;
        return value < upper ? value : last;
    }

    bool contains(Scalar x) const { return x >= lower && x < upper; }

    double logWidth() const
    {
        if (isfinite(width))
            return ::log(width);
        return ::log(upper * Scalar(0.5) - lower * Scalar(0.5)) + 0.6931471805599453094;
    }

    Scalar density() const
    {
        return isfinite(width) ? Scalar(1) / width :
                                 Scalar(0.5) / (upper * Scalar(0.5) - lower * Scalar(0.5));
    }
};

template<class Scalar> class StandardNormal {
public:
    void reset() { hasSpare_ = false; }

    Scalar draw(Engine& engine)
    {
        if (hasSpare_) {
            hasSpare_ = false;
            return spare_;
        }
        Scalar x, y, radius2;
        do {
            x = Scalar(2) * Math<Scalar>::unit(engine) - Scalar(1);
            y = Scalar(2) * Math<Scalar>::unit(engine) - Scalar(1);
            radius2 = x*x + y*y;
        } while (radius2 >= Scalar(1) || radius2 == Scalar(0));
        const Scalar scale = Math<Scalar>::sqrt(Scalar(-2) * Math<Scalar>::log(radius2) / radius2);
        spare_ = y * scale;
        hasSpare_ = true;
        return x * scale;
    }

private:
    Scalar spare_ = 0;
    bool hasSpare_ = false;
};
} // namespace randuino_detail
/** @endcond */
