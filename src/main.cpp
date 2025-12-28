#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <sstream>

#include "csv_reader.hpp"
#include "statistics.hpp"
#include "freq_table.hpp"
#include "regression.hpp"
#include "hypothesis.hpp"

/**
 * @file main.cpp
 * @brief Interface(Console) for stats_calc.
 *
 * @code
 *   --file <csv>               --describe | --hist <bins> | --ttest <mmean> | --ztest <mmean> <stdev>
 *   --file <a.csv> <b.csv>     --regress | --ttest | --ztest <stdev1> <stdev2>
 * @endcode
 */

using stats::Dataset;
namespace fs = std::filesystem;

static std::vector<double> load_column(const fs::path& p)
{
    auto ds_ptr = stats::load_csv(p, /*skip_header=*/true);
    return ds_ptr->values();
}

static void describe(const Dataset& d)
{
    using stats::alg::mean, stats::alg::median, stats::alg::stdev, stats::alg::variance;

    std::cout << "Count  : " << d.size() << '\n';
    std::cout << "Mean   : " << mean(d.values()) << '\n';
    std::cout << "Median : " << median(d.values()) << '\n';
    std::cout << "Stdev  : " << stdev(d.values()) << '\n';
    std::cout << "Var    : " << variance(d.values()) << '\n';
}

static void print_hist(const Dataset& d, std::size_t bins)
{
    stats::FrequencyTable ft(d, bins);
    std::cout << ft;
}

static void do_regress(const std::vector<double>& x, const std::vector<double>& y)
{
    auto res = stats::linear_regression(x, y);
    std::cout << res << '\n';
}

static void do_ttest(const Dataset& d, double mu0)
{
    auto test = stats::make_t_test(d, mu0);
    std::cout << test->name()     << '\n'
              << "t      = "      << test->statistic() << '\n'
              << "p-value= "      << test->p_value()   << '\n';
}

static void do_ztest(const stats::Dataset& d, double mu0, double sigma)
{
    auto test = stats::make_z_test(d, mu0, sigma);
    std::cout << test->name()     << '\n'
              << "z      = "      << test->statistic() << '\n'
              << "p-value= "      << test->p_value()   << '\n';
}

static void do_ttest2(const stats::Dataset& a, const stats::Dataset& b)
{
    auto test = stats::make_t_test2(a, b);
    std::cout << test->name()     << '\n'
              << "t      = "      << test->statistic() << '\n'
              << "p-value= "      << test->p_value()   << '\n';
}

static void do_ztest2(const stats::Dataset& a, const stats::Dataset& b, double sigma1, double sigma2)
{
    auto test = stats::make_z_test2(a, b, sigma1, sigma2);
    std::cout << test->name()     << '\n'
              << "z      = "      << test->statistic() << '\n'
              << "p-value= "      << test->p_value()   << '\n';
}

static void usage()
{
    std::cout <<
"Usage:\n"
"  --file <csv>               --describe | --hist <bins> | --ztest <mean> <stdev> | --ttest <mean>\n"
"  --file <x.csv> <y.csv>     --regress | --ztest <stdev1> <stdev2> | --ttest\n"
"  --help\n";
}

int main(int argc, char* argv[])
{
    if (argc < 2) { usage(); return 1; }

    std::vector<std::string> args(argv + 1, argv + argc);

    try {
        if (args[0] == "--help"){
            usage(); return 0;
        }
        if (args[0] == "--file" && args.size() >= 3) {
            fs::path p1 = args[1];

            if (args[2] == "--describe") {
                Dataset d( load_column(p1));
                describe(d);
            }
            else if (args[2] == "--hist" &&  args.size() == 4) {
                std::size_t bins =  std::stoul(args[3]);
                Dataset d(load_column(p1));
                print_hist(d, bins);
            }

            else if (args[2] == "--ztest" && args.size() == 5) {
                double mu0   = std::stod(args[3]);
                double sigma = std::stod(args[4]);
                stats::Dataset d(load_column(p1));
                do_ztest(d, mu0, sigma);
            }
            
            else if (args[2] == "--ttest" && args.size() == 4) {
                double mu0 = std::stod(args[3]);
                Dataset d(load_column(p1));
                do_ttest(d, mu0);
            }

            else if (args.size() >= 4 && args[3] == "--regress") {
                fs::path p1 = args[1];
                fs::path p2 = args[2];
                auto x =  load_column(p1);
                auto y = load_column(p2);
                do_regress(x, y);
            }

            else if (args.size() == 6 && args[3] == "--ztest") {
                fs::path p2 = args[2];
                double sigma1 = std::stod(args[4]);
                double sigma2 = std::stod(args[5]);
                Dataset A(load_column(p1));
                Dataset B(load_column(p2));
                do_ztest2(A, B, sigma1, sigma2);
            }

            else if (args.size() == 4 && args[3] == "--ttest") {
                fs::path p2 = args[2];
                Dataset A(load_column(p1));
                Dataset B(load_column(p2));
                do_ttest2(A, B);
            }

            else {
                usage(); return 1;
            }
        }
        else {
            usage(); return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 2;
    }
    return 0;
}