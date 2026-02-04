#include "MultivariateNormal.h"
#include <eigen.h>
#include <Eigen/Eigenvalues>
#include "Seed.h"

MultivariateNormal::MultivariateNormal()
    : dim_(0),
      ready_(false),
      rng_(generateSeed()),
      normal_(0.0, 1.0)
{
}

bool MultivariateNormal::init(const Eigen::VectorXd& mean,
                              const Eigen::MatrixXd& cov)
{
    if (mean.size() != cov.rows() || cov.rows() != cov.cols())
        return false;

    dim_ = mean.size();
    mean_ = mean;

    Eigen::LLT<Eigen::MatrixXd> llt(cov);
    if (llt.info() != Eigen::Success)
        return false;

    chol_ = llt.matrixL();

    Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(cov);
    if (es.info() != Eigen::Success)
        return false;

    eigvals_ = es.eigenvalues();
    eigvecs_ = es.eigenvectors();

    double det = eigvals_.prod();
    if (det <= 0.0)
        return false;

    norm_const_ =
        1.0 / std::sqrt(std::pow(2.0 * M_PI, dim_) * det);

    ready_ = true;
    return true;
}

void MultivariateNormal::reseed()
{
    rng_.seed(generateSeed());
}

void MultivariateNormal::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

Eigen::VectorXd MultivariateNormal::sample()
{
    if (!ready_) return Eigen::VectorXd();

    Eigen::VectorXd z(dim_);
    for (int i = 0; i < dim_; ++i)
        z(i) = normal_(rng_);

    return mean_ + chol_ * z;
}

double MultivariateNormal::pdf(const Eigen::VectorXd& x)
{
    if (!ready_) return 0.0;

    Eigen::VectorXd diff = x - mean_;
    Eigen::VectorXd y = eigvecs_.transpose() * diff;

    double exponent = 0.0;
    for (int i = 0; i < dim_; ++i)
        exponent += (y(i) * y(i)) / eigvals_(i);

    return norm_const_ * std::exp(-0.5 * exponent);
}

MultivariateNormalf::MultivariateNormalf()
    : dim_(0),
      ready_(false),
      rng_(generateSeed()),
      normal_(0.0f, 1.0f)
{
}

bool MultivariateNormalf::init(const Eigen::VectorXf& mean,
                               const Eigen::MatrixXf& cov)
{
    if (mean.size() != cov.rows() || cov.rows() != cov.cols())
        return false;

    dim_ = mean.size();
    mean_ = mean;

    Eigen::LLT<Eigen::MatrixXf> llt(cov);
    if (llt.info() != Eigen::Success)
        return false;

    chol_ = llt.matrixL();

    Eigen::SelfAdjointEigenSolver<Eigen::MatrixXf> es(cov);
    if (es.info() != Eigen::Success)
        return false;

    eigvals_ = es.eigenvalues();
    eigvecs_ = es.eigenvectors();

    float det = eigvals_.prod();
    if (det <= 0.0f)
        return false;

    norm_const_ =
        1.0f / std::sqrt(std::pow(2.0f * M_PI, dim_) * det);

    ready_ = true;
    return true;
}

void MultivariateNormalf::reseed()
{
    rng_.seed(generateSeed());
}

void MultivariateNormalf::reseed(uint32_t seed)
{
    rng_.seed(seed);
}

Eigen::VectorXf MultivariateNormalf::sample()
{
    if (!ready_) return Eigen::VectorXf();

    Eigen::VectorXf z(dim_);
    for (int i = 0; i < dim_; ++i)
        z(i) = normal_(rng_);

    return mean_ + chol_ * z;
}

float MultivariateNormalf::pdf(const Eigen::VectorXf& x)
{
    if (!ready_) return 0.0f;

    Eigen::VectorXf diff = x - mean_;
    Eigen::VectorXf y = eigvecs_.transpose() * diff;

    float exponent = 0.0f;
    for (int i = 0; i < dim_; ++i)
        exponent += (y(i) * y(i)) / eigvals_(i);

    return norm_const_ * std::exp(-0.5f * exponent);
}
