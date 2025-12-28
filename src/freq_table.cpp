#include "freq_table.hpp"
#include <algorithm>
#include <iomanip>
#include <ranges>

/**
 * @file freq_table.cpp
 * @brief FrequencyTable implementation and printing.
 */

namespace stats {

FrequencyTable::FrequencyTable(const Dataset& data, std::size_t bins)
{
    if (data.size() == 0 || bins == 0) return;

    auto [min_it, max_it] = std::ranges::minmax_element(data.begin(), data.end());
    double lo = *min_it;
    double hi = *max_it;
    double width = (hi - lo) / bins;

    if (width == 0.0) width = 1.0;

    buckets_.resize(bins);
    for (std::size_t i = 0; i < bins; ++i) {
        buckets_[i].lower = lo + i * width;
        buckets_[i].upper = lo + (i + 1) * width;
        buckets_[i].count = 0;
    }

    for (double v : data.values()) {
        std::size_t idx = static_cast<std::size_t>((v - lo) / width);
        if (idx == bins) idx = bins - 1;
        ++buckets_[idx].count;
    }
}

std::ostream& operator<<(std::ostream& os, const FrequencyTable& ft)
{
    constexpr int W_LABEL = 12;
    constexpr int W_COUNT = 6;

    os << std::fixed << std::setprecision(2);
    os << std::right;

    os << std::setw(W_LABEL) << "Interval"
       << std::setw(W_COUNT) << "N\n"
       << std::string(W_LABEL + W_COUNT, '-') << '\n';

    for (const auto& b : ft.buckets_) {
        os << '[' << std::setw(5) << b.lower << ','
           << std::setw(5) << b.upper << ")"
           << std::setw(W_COUNT) << b.count << '\n';
    }
    return os;
}


} // namespace stats
