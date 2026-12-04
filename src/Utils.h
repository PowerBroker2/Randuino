#pragma once

/** @brief Whether Eigen-backed distributions are available for this target. */
#if defined(__AVR__)
#define RANDUINO_HAS_MULTIVARIATE 0
#else
#define RANDUINO_HAS_MULTIVARIATE 1
#endif

/**
 * @brief Precision labels for applications that choose a sampler at runtime.
 */
enum class Precision
{
    Float,  ///< Single precision floating point.
    Double  ///< Double precision floating point.
};
