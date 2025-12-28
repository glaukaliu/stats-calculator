#include "csv_reader.hpp"

#include <fstream>
#include <sstream>

/**
 * @file csv_reader.cpp
 * @brief CSV loader implementation.
 */

namespace stats {

static std::vector<double> parse_line(const std::string& line, std::size_t line_no)
{
    std::vector<double> row;
    std::stringstream ss(line);
    std::string cell;

    while (std::getline(ss, cell, ',')) {
        if (cell.empty()) continue;
        try {
            row.push_back(std::stod(cell));
        } catch (const std::exception&) {
            throw DataFormatError("Wrong input at line " + std::to_string(line_no) + ": '" + cell + '\'');
        }
    }
    return row;
}


std::shared_ptr<Dataset> load_csv(const std::filesystem::path& path, bool skip_header)
{
    std::ifstream in(path);
    if (!in.is_open() )
        throw std::runtime_error("Cannot open file: " + path.string());

    std::vector<double> data;
    std::string line;
    std::size_t line_no = 0;

    while (std::getline(in, line)) {
        ++line_no;
        if (skip_header && line_no == 1) continue;
        if (line.empty()) continue;

        auto row = parse_line(line,  line_no);

        if (row.size() != 1)
            throw DataFormatError("Expected only 1 value, got " + std::to_string(row.size()) + " at line " + std::to_string(line_no));

        data.push_back(row.front());
    }
    return std::make_shared<Dataset>(std::move(data));
}

}
