#include "hypothesis.hpp"
#include "statistics.hpp"
#include <cassert>
#include <cmath>

/**
 * @file z_test2.cpp
 * @brief Two-sample z-test (known sigmas).
 */

namespace {
inline double normal_cdf(double z) {
    return 0.5 * std::erfc(-z * M_SQRT1_2);
}
}

namespace stats {

ZTest2::ZTest2(const Dataset& A, const Dataset& B, double sigma1, double sigma2)
{
    assert(A.size() >= 2 && B.size() >= 2);
    assert(sigma1 > 0.0 && sigma2 > 0.0);

    const double n1 = static_cast<double>(A.size());
    const double n2 = static_cast<double>(B.size());

    const double m1 = alg::mean(A.values());
    const double m2 = alg::mean(B.values());

    const double se = std::sqrt((sigma1 * sigma1) / n1 + (sigma2 * sigma2) / n2);
    z_ = (m1 - m2) / se;

    p_ = 2.0 * (1.0 - normal_cdf(std::fabs(z_)));
}

std::unique_ptr<HypothesisTest>
make_z_test2(const Dataset& a, const Dataset& b, double sigma1, double sigma2) {
    return std::make_unique<ZTest2>(a, b, sigma1, sigma2);
}

}
