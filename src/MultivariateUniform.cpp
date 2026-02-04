#include "MultivariateUniform.h"
#include "Seed.h"

//////////////////////////////
// MultivariateUniform (double)
//////////////////////////////

MultivariateUniform::MultivariateUniform()
    : ready_(false),
      dim_(0),
      rng_(generateSeed()),
      uniform_(0.0, 1.0)
{
}

bool MultivariateUniform::init(const Eigen::VectorXd& min,
                               const Eigen::VectorXd& max)
{
    if (min.size() != max.size())
        return false;

    dim_ = min.size();
    min_ = min;
    max_ = max;

    double volume = 1.0;
    for (int i = 0; i < dim_; ++i)
    {
        if (max_(i) <= min_(i))
            return false;
        volume *= (max_(i) - min_(i));
    }

    inv_volume_ = 1.0 / volume;
    uniform_ = std::uniform_real_distribution<double>(0.0, 1.0);
    ready_ = true;
    return true;
}

void MultivariateUniform::reseed()
{
    rng_.seed(generateSeed());
}

void MultivariateUniform::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

Eigen::VectorXd MultivariateUniform::sample()
{
    if (!ready_) return Eigen::VectorXd();

    Eigen::VectorXd s(dim_);
    for (int i = 0; i < dim_; ++i)
    {
        s(i) = min_(i) + uniform_(rng_) * (max_(i) - min_(i));
    }
    return s;
}

double MultivariateUniform::pdf(const Eigen::VectorXd& x)
{
    if (!ready_) return 0.0;

    for (int i = 0; i < dim_; ++i)
    {
        if (x(i) < min_(i) || x(i) >= max_(i))
            return 0.0;
    }
    return inv_volume_;
}

//////////////////////////////
// MultivariateUniformf (float)
//////////////////////////////

MultivariateUniformf::MultivariateUniformf()
    : ready_(false),
      dim_(0),
      rng_(generateSeed()),
      uniform_(0.0f, 1.0f)
{
}

bool MultivariateUniformf::init(const Eigen::VectorXf& min,
                                const Eigen::VectorXf& max)
{
    if (min.size() != max.size())
        return false;

    dim_ = min.size();
    min_ = min;
    max_ = max;

    float volume = 1.0f;
    for (int i = 0; i < dim_; ++i)
    {
        if (max_(i) <= min_(i))
            return false;
        volume *= (max_(i) - min_(i));
    }

    inv_volume_ = 1.0f / volume;
    uniform_ = std::uniform_real_distribution<float>(0.0f, 1.0f);
    ready_ = true;
    return true;
}

void MultivariateUniformf::reseed()
{
    rng_.seed(generateSeed());
}

void MultivariateUniformf::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

Eigen::VectorXf MultivariateUniformf::sample()
{
    if (!ready_) return Eigen::VectorXf();

    Eigen::VectorXf s(dim_);
    for (int i = 0; i < dim_; ++i)
    {
        s(i) = min_(i) + uniform_(rng_) * (max_(i) - min_(i));
    }
    return s;
}

float MultivariateUniformf::pdf(const Eigen::VectorXf& x)
{
    if (!ready_) return 0.0f;

    for (int i = 0; i < dim_; ++i)
    {
        if (x(i) < min_(i) || x(i) >= max_(i))
            return 0.0f;
    }
    return inv_volume_;
}
