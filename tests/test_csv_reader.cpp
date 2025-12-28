#include "catch_amalgamated.hpp"
#include <filesystem>
#include "csv_reader.hpp"

namespace fs = std::filesystem;


TEST_CASE("CSV error on malformed file", "[csv]") {
    REQUIRE_THROWS_AS(stats::load_csv("../data/malformed_test.csv", /*skip_header=*/true),
                      stats::DataFormatError);
}

TEST_CASE("CSV loader skips header and reads values", "[csv]") {
    auto ds = stats::load_csv("../data/correct_format_test.csv", /*skip_header=*/true);
    REQUIRE(ds->size() == 2);
    REQUIRE(ds->values().front() == 1.0);
    REQUIRE(ds->values().back()  == 2.0);
}