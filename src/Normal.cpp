#include "Normal.h"
#include "Seed.h"

//////////////////////////////
// Normal (double)
//////////////////////////////

Normal::Normal()
    : ready_(false),
      rng_(generateSeed()),
      normal_(0.0, 1.0)
{
}

bool Normal::init(double mean, double variance)
{
    if (variance <= 0.0)
        return false;

    mean_ = mean;
    stddev_ = std::sqrt(variance);
    norm_const_ = 1.0 / (stddev_ * std::sqrt(2.0 * M_PI));

    normal_ = std::normal_distribution<double>(0.0, 1.0);
    ready_ = true;
    return true;
}

void Normal::reseed()
{
    rng_.seed(generateSeed());
}

void Normal::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

double Normal::sample()
{
    if (!ready_) return 0.0;
    return mean_ + stddev_ * normal_(rng_);
}

double Normal::pdf(double x)
{
    if (!ready_) return 0.0;

    double diff = x - mean_;
    return norm_const_ * std::exp(-0.5 * (diff * diff) / (stddev_ * stddev_));
}

//////////////////////////////
// Normalf (float)
//////////////////////////////

Normalf::Normalf()
    : ready_(false),
      rng_(generateSeed()),
      normal_(0.0f, 1.0f)
{
}

bool Normalf::init(float mean, float variance)
{
    if (variance <= 0.0f)
        return false;

    mean_ = mean;
    stddev_ = std::sqrt(variance);
    norm_const_ = 1.0f / (stddev_ * std::sqrt(2.0f * M_PI));

    normal_ = std::normal_distribution<float>(0.0f, 1.0f);
    ready_ = true;
    return true;
}

void Normalf::reseed()
{
    rng_.seed(generateSeed());
}

void Normalf::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

float Normalf::sample()
{
    if (!ready_) return 0.0f;
    return mean_ + stddev_ * normal_(rng_);
}

float Normalf::pdf(float x)
{
    if (!ready_) return 0.0f;

    float diff = x - mean_;
    return norm_const_ * std::exp(-0.5f * (diff * diff) / (stddev_ * stddev_));
}
