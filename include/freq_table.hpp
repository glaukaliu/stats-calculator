#ifndef FREQ_TABLE_HPP
#define FREQ_TABLE_HPP

#include <vector>
#include <ostream>
#include "dataset.hpp"

/**
 * @file freq_table.hpp
 * @brief Equal-width histogram buckets and printing.
 */

namespace stats {

/**
 * @brief Frequency table (histogram) with fixed-width bins.
 */
class FrequencyTable {
public:
    /// Histogram bucket [lower, upper) with a count.
    struct Bucket {
        double lower;
        double upper;
        std::size_t count;
    };

    /**
     * @brief Build a table over @p data with @p bins buckets.
     * @throws std::invalid_argument if bins == 0.
     */
    explicit FrequencyTable(const Dataset& data, std::size_t bins = 10);

    /// Access to buckets.
    const std::vector<Bucket>& buckets() const noexcept { return buckets_; }

    /// Print as a simple table.
    friend std::ostream& operator<<(std::ostream&, const FrequencyTable&);

private:
    std::vector<Bucket> buckets_;
};

}

#endif