#ifndef DATASET_HPP
#define DATASET_HPP

#include <vector>
#include <memory>
#include <string>
#include <cstddef>

/**
 * @file dataset.hpp
 * @brief Simple container for numeric samples.
 */

namespace stats {

/**
 * @brief Holds a vector of doubles with copy/move support.
 */

class Dataset {
public:
    /// Empty dataset
    Dataset();

    // From values
    explicit Dataset(std::vector<double> data);

    /// Copy constructor.
    Dataset(const Dataset& other);

    /// Move constructor.
    Dataset(Dataset&& other) noexcept;

    /// Copy/move assignment.
    Dataset& operator=(Dataset other);

    ~Dataset() = default;

    /// Number of elements.
    std::size_t size() const noexcept;

    /// Access to values.
    const std::vector<double>& values() const noexcept;

    /// Begin iterator (const).
    std::vector<double>::const_iterator begin() const;

    /// End iterator (const).
    std::vector<double>::const_iterator end() const;

    /// Swap contents.
    friend void swap(Dataset& a, Dataset& b) noexcept;

private:
    std::vector<double> data_;
};

}

#endif
