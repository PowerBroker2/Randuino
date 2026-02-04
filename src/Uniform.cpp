#include "Uniform.h"
#include "Seed.h"

//////////////////////////////
// Uniform (double)
//////////////////////////////

Uniform::Uniform()
    : ready_(false),
      rng_(generateSeed()),
      uniform_(0.0, 1.0)
{
}

bool Uniform::init(double min, double max)
{
    if (max <= min)
        return false;

    min_ = min;
    max_ = max;
    inv_range_ = 1.0 / (max_ - min_);

    uniform_ = std::uniform_real_distribution<double>(min_, max_);
    ready_ = true;
    return true;
}

void Uniform::reseed()
{
    rng_.seed(generateSeed());
}

void Uniform::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

double Uniform::sample()
{
    if (!ready_) return 0.0;
    return uniform_(rng_);
}

double Uniform::pdf(double x)
{
    if (!ready_) return 0.0;

    if (x < min_ || x >= max_)
        return 0.0;

    return inv_range_;
}

//////////////////////////////
// Uniformf (float)
//////////////////////////////

Uniformf::Uniformf()
    : ready_(false),
      rng_(generateSeed()),
      uniform_(0.0f, 1.0f)
{
}

bool Uniformf::init(float min, float max)
{
    if (max <= min)
        return false;

    min_ = min;
    max_ = max;
    inv_range_ = 1.0f / (max_ - min_);

    uniform_ = std::uniform_real_distribution<float>(min_, max_);
    ready_ = true;
    return true;
}

void Uniformf::reseed()
{
    rng_.seed(generateSeed());
}

void Uniformf::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

float Uniformf::sample()
{
    if (!ready_) return 0.0f;
    return uniform_(rng_);
}

float Uniformf::pdf(float x)
{
    if (!ready_) return 0.0f;

    if (x < min_ || x >= max_)
        return 0.0f;

    return inv_range_;
}
