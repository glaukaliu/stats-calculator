#include "catch_amalgamated.hpp"
#include <filesystem>
#include <vector>
#include "csv_reader.hpp"
#include "regression.hpp"

namespace fs = std::filesystem;

static std::vector<double> load_col(const fs::path& p) {
    return stats::load_csv(p, /*skip_header=*/true)->values();
}

TEST_CASE("Linear regression fits y = 2x + 1", "[regression]") {
    auto x = load_col("../data/reg_test_x.csv");
    auto y = load_col("../data/reg_test_y.csv");

    auto res = stats::linear_regression(x, y);
    REQUIRE(res.slope == 2.0);
    REQUIRE(res.intercept == 1.0);
    REQUIRE(res.r2 == 1.0);
}


TEST_CASE("Linear regression fits y = 3x + 2", "[regression]") {
    auto x = load_col("../data/reg_test_2_x.csv");
    auto y = load_col("../data/reg_test_2_y.csv");

    auto res = stats::linear_regression(x, y);
    REQUIRE(res.slope == 3.0);
    REQUIRE(res.intercept == 2.0);
    REQUIRE(res.r2 == 1.0);
}