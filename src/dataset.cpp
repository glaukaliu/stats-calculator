#include "dataset.hpp"
#include <algorithm>

/**
 * @file dataset.cpp
 * @brief Dataset implementation.
 */

namespace stats {

Dataset::Dataset() = default;

Dataset::Dataset(std::vector<double> data)
    : data_(std::move(data)) {}

Dataset::Dataset(const Dataset& other)
    : data_(other.data_) {}

Dataset::Dataset(Dataset&& other) noexcept
    : data_(std::move(other.data_)) {}

Dataset& Dataset::operator=(Dataset other) {
    swap(*this, other);
    return *this;
}

std::size_t Dataset::size() const noexcept {
    return data_.size();
}

const std::vector<double>& Dataset::values() const noexcept {
    return data_;
}

std::vector<double>::const_iterator Dataset::begin() const {
    return data_.begin();
}

std::vector<double>::const_iterator Dataset::end() const {
    return data_.end();
}

void swap(Dataset& a, Dataset& b) noexcept {
    using std::swap;
    swap(a.data_, b.data_);
}

}
