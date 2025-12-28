#include "catch_amalgamated.hpp"
#include <filesystem>
#include <sstream>
#include "csv_reader.hpp"
#include "freq_table.hpp"
#include "dataset.hpp"

namespace fs = std::filesystem;

static stats::Dataset load_ds(const fs::path& p) {
    return stats::Dataset(stats::load_csv(p, /*skip_header=*/true)->values());
}

TEST_CASE("Frequency table size", "[freq]") {
    stats::Dataset d = load_ds("../data/hist_test_skewed.csv");
    stats::FrequencyTable ft(d, /*bins=*/4);

    std::size_t total = 0;
    for (const auto& b : ft.buckets()) total += b.count;
    REQUIRE(total == d.size());
}

TEST_CASE("Expected header prints correctly", "[freq]") {
    stats::Dataset d = load_ds("../data/hist_test_skewed.csv");
    stats::FrequencyTable ft(d, /*bins=*/3);

    std::ostringstream oss;
    oss << ft;
    auto out = oss.str();
    REQUIRE(out.find("Interval") != std::string::npos);
    REQUIRE(out.find("N") != std::string::npos);
}
