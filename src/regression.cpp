#include "regression.hpp"
#include <numeric>
#include <cassert>

/**
 * @file regression.cpp
 * @brief Linear regression implementation.
 */

namespace stats {

static void compute_sums(const std::vector<double>& x, const std::vector<double>& y, double& sum_x, double& sum_y, double& sum_xx, double& sum_xy)
{
    const std::size_t n = x.size();
    sum_x = std::accumulate(x.begin(), x.end(), 0.0);
    sum_y = std::accumulate(y.begin(), y.end(), 0.0);
    sum_xx = std::inner_product(x.begin(), x.end(), x.begin(), 0.0);
    sum_xy = std::inner_product(x.begin(), x.end(), y.begin(), 0.0);
}

RegressionResult linear_regression(const std::vector<double>& x, const std::vector<double>& y)
{
    assert(x.size() == y.size() && x.size() >= 2);

    double s_x, s_y, s_xx, s_xy;
    compute_sums(x, y, s_x, s_y, s_xx, s_xy);

    const double n = static_cast<double>(x.size());
    const double den = n * s_xx - s_x * s_x;

    RegressionResult res;
    res.slope = (n * s_xy - s_x * s_y) / den;
    res.intercept = (s_y * s_xx - s_x * s_xy) / den;


    double y_mean = s_y / n;
    double ss_tot = std::accumulate(y.begin(), y.end(), 0.0, [y_mean](double acc, double v){ return acc + (v - y_mean)*(v - y_mean); });
    double ss_res = 0.0;
    for (std::size_t i = 0; i < y.size(); ++i)
        ss_res += (y[i] - (res.slope * x[i] + res.intercept)) * (y[i] - (res.slope * x[i] + res.intercept));

    res.r2 = 1.0 - ss_res / ss_tot;
    return res;
}

std::ostream& operator<<(std::ostream& os, const RegressionResult& r)
{
    os << "y = " << r.slope << " * x + " << r.intercept
       << "  (R^2 = " << r.r2 << ")";
    return os;
}

} // namespace stats
