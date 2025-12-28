#ifndef CSV_READER_HPP
#define CSV_READER_HPP
#include <filesystem>
#include <memory>
#include <vector>
#include <string>

#include "dataset.hpp"

/**
 * @file csv_reader.hpp
 * @brief Load a single numeric column from a CSV file.
 */

namespace stats {

/**
 * @brief Error for CSV rows with wrong format.
 */
class DataFormatError : public std::runtime_error {
public:
    explicit DataFormatError(const std::string& arg) : std::runtime_error(arg) {}
};


/**
 * @brief Load a CSV with one numeric column.
 * @param path Path to the CSV file.
 * @param skip_header If true, skip the first line.
 * @return Shared pointer to a new Dataset.
 * @throws std::runtime_error on file open failure.
 * @throws DataFormatError on wrong-format rows.
 */
std::shared_ptr<Dataset> load_csv(const std::filesystem::path& path, bool skip_header = false);

}

#endif