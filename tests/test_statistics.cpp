#define CATCH_AMALGAMATED
#include "catch_amalgamated.hpp"

#include "dataset.hpp"
#include "statistics.hpp"
#include "csv_reader.hpp"
#include <filesystem>

using namespace stats;
namespace fs = std::filesystem;

static Dataset load_ds(const fs::path& p) {
    return Dataset(stats::load_csv(p, /*skip_header=*/true)->values());
}

TEST_CASE("Mean & median", "[stats]") {
    Dataset d = load_ds("../data/test_stats_sample.csv");
    REQUIRE(alg::mean(d.values())   == 2.5);
    REQUIRE(alg::median(d.values()) == 2.5);
}

TEST_CASE("Variance & stdev", "[stats]") {
    Dataset d = load_ds("../data/test_stats_sample_2.csv");
    REQUIRE(alg::variance(d.values(), false) == 4.0);
    REQUIRE(alg::stdev(d.values(), false) == 2.0);
}

TEST_CASE("Mode", "[stats]") {
    Dataset d = load_ds("../data/test_stats_sample_3.csv");
    REQUIRE(alg::mode(d.values()) == 2.0);
}
