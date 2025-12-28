#ifndef STATSCALC_REGRESSION_HPP
#define STATSCALC_REGRESSION_HPP

#include <vector>
#include <ostream>

/**
 * @file regression.hpp
 * @brief Linear regression (OLS) and result formatting.
 */

namespace stats {

/** @brief Result of y ≈ slope * x + intercept, with R^2. */
struct RegressionResult {
    double slope = 0.0;
    double intercept = 0.0; 
    double r2 = 0.0;
};

/** @brief Fit a line to (x,y) by ordinary least squares. */
RegressionResult linear_regression(const std::vector<double>& x, const std::vector<double>& y);

/** @brief Print as: y = a * x + b  (R^2 = r2) */
std::ostream& operator<<(std::ostream& os, const RegressionResult&);

} // namespace stats

#endif
