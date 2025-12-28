#include "hypothesis.hpp"
#include "statistics.hpp"
#include <cmath>
#include <cassert>

/**
 * @file t_test.cpp
 * @brief One-sample t-test.
 */

namespace {

inline double normal_cdf(double z)
{
    return 0.5 * std::erfc(-z * M_SQRT1_2);
}

}

namespace stats {

TTest::TTest(const Dataset& sample, double mu0)
{
    assert(sample.size() >= 2);

    const auto n      = static_cast<double>(sample.size());
    const double xbar = alg::mean(sample.values());
    const double s    = alg::stdev(sample.values());

    t_ = (xbar - mu0) / (s / std::sqrt(n));

    p_ = 2.0 * (1.0 - normal_cdf(std::fabs(t_)));
}

std::unique_ptr<HypothesisTest>
make_t_test(const Dataset& d, double mu0)
{
    return std::make_unique<TTest>(d, mu0);
}

}
