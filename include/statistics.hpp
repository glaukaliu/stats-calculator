#ifndef STATISTICS_HPP
#define STATISTICS_HPP

#include <numeric>
#include <algorithm>
#include <ranges>
#include <cmath>
#include <unordered_map>

/**
 * @file statistics.hpp
 * @brief Small header-only helpers for descriptive statistics.
 */


namespace stats::alg {

/** @brief Arithmetic mean of a floating-point range. */
template<std::ranges::input_range R>
requires std::floating_point<std::ranges::range_value_t<R>>
auto mean(const R& r)
{
    using T = std::ranges::range_value_t<R>;
    return std::accumulate(std::ranges::begin(r), std::ranges::end(r), T{0}) /
           static_cast<T>(std::ranges::distance(r));
}

/** @brief Median of a floating-point range. */
template<std::ranges::random_access_range R>
requires std::floating_point<std::ranges::range_value_t<R>>
auto median(R r)
{
    using T = std::ranges::range_value_t<R>;
    std::ranges::sort(r);
    auto n = r.size();
    if (n % 2 == 0)
        return (r[n/2 - 1] + r[n/2]) / T{2};
    return r[n/2];
}

/** @brief Variance. */
template<std::ranges::input_range R>
requires std::floating_point<std::ranges::range_value_t<R>>
auto variance(const R& r, bool sample = true)
{
    using T = std::ranges::range_value_t<R>;
    const auto m = mean(r);
    const auto n = static_cast<T>(std::ranges::distance(r));

    T accum = std::transform_reduce(
        std::ranges::begin(r), std::ranges::end(r),
        T{0},
        std::plus<>{},
        [m](T x){ return (x - m) * (x - m); });

    return accum / (sample ? (n - 1) : n);
}

/** @brief Standard deviation. */
template<std::ranges::input_range R>
requires std::floating_point<std::ranges::range_value_t<R>>
auto stdev(const R& r, bool sample = true)
{
    return std::sqrt(variance(r, sample));
}

/** @brief Mode of a floating-point range. */
template<std::ranges::input_range R>
requires std::floating_point<std::ranges::range_value_t<R>>
auto mode(const R& r)
{
    using T = std::ranges::range_value_t<R>;
    std::unordered_map<T,std::size_t> freq;
    for (T v : r) ++freq[v];

    return std::max_element(freq.begin(), freq.end(),
        [](auto a, auto b){ return a.second < b.second; })->first;
}

} // namespace stats::alg

#endif