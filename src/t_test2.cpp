#include "hypothesis.hpp"
#include "statistics.hpp"
#include <cassert>
#include <cmath>

/**
 * @file t_test2.cpp
 * @brief Welch two-sample t-test.
 */

namespace {
inline double normal_cdf(double z) {
    return 0.5 * std::erfc(-z * M_SQRT1_2);
}
}

namespace stats {

TTest2::TTest2(const Dataset& A, const Dataset& B)
{
    assert(A.size() >= 2 && B.size() >= 2);

    const double n1 = static_cast<double>(A.size());
    const double n2 = static_cast<double>(B.size());

    const double m1 = alg::mean(A.values());
    const double m2 = alg::mean(B.values());

    const double s1 = alg::stdev(A.values());
    const double s2 = alg::stdev(B.values());
    const double v1 = s1 * s1;
    const double v2 = s2 * s2;

    const double se = std::sqrt(v1 / n1 + v2 / n2);
    t_ = (m1 - m2) / se;


    p_ = 2.0 * (1.0 - normal_cdf(std::fabs(t_)));
}

std::unique_ptr<HypothesisTest> make_t_test2(const Dataset& a, const Dataset& b) {
    return std::make_unique<TTest2>(a, b);
}

} 
