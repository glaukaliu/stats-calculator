#define CATCH_AMALGAMATED
#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"

#include <filesystem>
#include "dataset.hpp"
#include "csv_reader.hpp"

using namespace stats;
namespace fs = std::filesystem;

static std::vector<double> load_vals(const fs::path& p) {
    return stats::load_csv(p, /*skip_header=*/true)->values();
}

TEST_CASE("Dataset can be constructed and copied", "[dataset]") {
    auto vals = load_vals("../data/test_dataset_sample.csv");
    Dataset d1(vals);
    REQUIRE(d1.size() == 3);

    Dataset d2 = d1;
    REQUIRE(d2.size() == 3);
    REQUIRE(d2.values()[1] == 2.0);
}

TEST_CASE("Dataset supports move semantics", "[dataset]") {
    auto vals = load_vals("../data/test_dataset_sample.csv");
    Dataset d1(vals);
    Dataset d2 = std::move(d1);
    REQUIRE(d2.size() == 3);
}
