#include "hypothesis.hpp"
#include "statistics.hpp"
#include <cmath>
#include <cassert>

/**
 * @file z_test.cpp
 * @brief One-sample z-test (known sigma).
 */

namespace {
inline double normal_cdf(double z) {
    return 0.5 * std::erfc(-z * M_SQRT1_2);
}
}

namespace stats {

ZTest::ZTest(const Dataset& sample, double mu0, double sigma)
{
    assert(sample.size() >= 2);
    assert(sigma > 0.0);

    const double n    = static_cast<double>(sample.size());
    const double xbar = alg::mean(sample.values());

    z_ = (xbar - mu0) / (sigma / std::sqrt(n));
    p_ = 2.0 * (1.0 - normal_cdf(std::fabs(z_)));
}

std::unique_ptr<HypothesisTest>
make_z_test(const Dataset& d, double mu0, double sigma)
{
    return std::make_unique<ZTest>(d, mu0, sigma);
}

}
