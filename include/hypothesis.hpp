#ifndef STATSCALC_HYPOTHESIS_HPP
#define STATSCALC_HYPOTHESIS_HPP

#include <memory>
#include <string>
#include <vector>
#include "dataset.hpp"

/**
 * @file hypothesis.hpp
 * @brief t/z hypothesis tests (one and two-sample).
 */

namespace stats {

/**
 * @brief Common interface for hypothesis tests (two-tailed p-values).
 */
class HypothesisTest {
public:
    /// Test statistic (t or z).
    virtual double statistic()  const = 0;  
    /// Two-tailed p-value.
    virtual double p_value()  const = 0; 
    /// Short test name.
    virtual std::string name() const = 0;
    virtual ~HypothesisTest() =  default;
};

/**
 * @brief One-sample t-test: H0: mean == mu0 (unknown sigma).
 */
class TTest : public HypothesisTest {
public:
    /// Construct from sample and null mean.
    TTest(const Dataset& sample, double mu0);

    double statistic() const override { 
        return  t_; 
    }
    double p_value()  const override { 
        return p_; 
    }
    std::string name() const override { 
        return "One-sample t-test"; 
    }

private:
    double t_{};
    double p_{};
};

/**
 * @brief One-sample z-test.
 */
class ZTest : public HypothesisTest {
public:
    /// Construct from sample, null mean, and known sigma.
    ZTest(const Dataset& sample, double mu0, double sigma);

    double statistic() const override { 
        return z_; 
    }
    double p_value()  const override { 
        return p_; 
    }
    std::string name() const override { 
        return "One-sample z-test"; 
    }

private:
    double z_{};
    double p_{};
};


/**
 * @brief Two-sample t-test (Welch, unequal variances).
 */
class TTest2 : public HypothesisTest {
public:
    /// Construct from two samples.
    TTest2(const Dataset& a, const Dataset& b);
    double statistic() const override { 
        return t_; 
    }
    double p_value()  const override { 
        return p_; 
    }
    std::string name() const override { 
        return "Two-sample t-test (Welch)"; 
    }
private:
    double t_{}, p_{};
};

/**
 * @brief Two-sample z-test (known sigmas).
 */
class ZTest2 : public HypothesisTest {
public:
    /// Construct from two samples and their known sigmas.
    ZTest2(const Dataset& a, const Dataset& b, double sigma1, double sigma2);
    double statistic() const override { 
        return z_; 
    }
    double p_value()  const override { 
        return p_; 
    }
    std::string name() const override { 
        return "Two-sample z-test"; 
    }
private:
    double z_{}, p_{};
};


/** @brief Make a one-sample t-test. */
std::unique_ptr<HypothesisTest>
make_t_test(const Dataset& sample, double mu0);

/** @brief Make a one-sample z-test (known sigma). */
std::unique_ptr<HypothesisTest>
make_z_test(const Dataset& sample, double mu0, double sigma);

/** @brief Make a two-sample t-test (Welch). */
std::unique_ptr<HypothesisTest> 
make_t_test2(const Dataset& a, const Dataset& b);

/** @brief Make a two-sample z-test (known sigmas). */
std::unique_ptr<HypothesisTest> 
make_z_test2(const Dataset& a, const Dataset& b, double sigma1, double sigma2);


}

#endif
