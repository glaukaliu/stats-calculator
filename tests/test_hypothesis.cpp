#include "catch_amalgamated.hpp"
#include "hypothesis.hpp"
#include "dataset.hpp"
#include "csv_reader.hpp"
#include <filesystem>
#include <cmath>

namespace fs = std::filesystem;

static stats::Dataset load_ds(const fs::path& p) {
    return stats::Dataset(stats::load_csv(p, /*skip_header=*/true)->values());
}

TEST_CASE("One-sample t-test (non-trivial)", "[ttest]") {
    auto d = load_ds("../data/ttest_one_sample.csv");
    auto test = stats::make_t_test(d,4.5);

    REQUIRE(test->name() == "One-sample t-test");
    REQUIRE(test->statistic() == Catch::Approx(1.581138830));
    REQUIRE(test->p_value()   == Catch::Approx(0.113846298));
}

TEST_CASE("One-sample z-test (non-trivial)", "[ztest]") {
    auto d = load_ds("../data/ztest_one_sample.csv");
    auto test = stats::make_z_test(d,9.0,2.0);

    REQUIRE(test->name() == "One-sample z-test");
    REQUIRE(test->statistic() == Catch::Approx(1.118033988));
    REQUIRE(test->p_value()   == Catch::Approx(0.263552477));
}

TEST_CASE("Two-sample z-test (non-trivial, known sigmas)", "[ztest2]") {
    auto A = load_ds("../data/two_sample_tests.csv");
    auto B = load_ds("../data/two_sample_tests_2.csv");
    auto test = stats::make_z_test2(A, B, 1.5, 1.5);

    REQUIRE(test->name() == "Two-sample z-test");
    REQUIRE(test->statistic() == Catch::Approx(4.216370213));
    REQUIRE(test->p_value()   == Catch::Approx(2.482660633e-05));
}

TEST_CASE("Two-sample t-test (Welch, non-trivial)", "[ttest2]") {
    auto A = load_ds("../data/two_sample_tests.csv");
    auto B = load_ds("../data/two_sample_tests_2.csv");
    auto test = stats::make_t_test2(A, B);

    REQUIRE(test->name() == "Two-sample t-test (Welch)");
    REQUIRE(test->statistic() == 4.0);
    REQUIRE(test->p_value()   == Catch::Approx(6.334248366e-05));
}
