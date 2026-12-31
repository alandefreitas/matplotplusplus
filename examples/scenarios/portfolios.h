// Made-up funds and their portfolios, for the programs of
// docs/src/user/advanced-scenarios/finance.md
#ifndef MATPLOTPP_EXAMPLES_SCENARIOS_PORTFOLIOS_H
#define MATPLOTPP_EXAMPLES_SCENARIOS_PORTFOLIOS_H

#include <array>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <vector>

// --8<-- [start:returns]
constexpr size_t funds = 4;
// The part of the money in each fund. The parts add up to 1
using weights = std::array<double, funds>;
// What each fund returned in one month, 0.01 for 1%
using month_returns = std::array<double, funds>;

// A number between 0 and 1, the same with every compiler
inline double uniform(std::mt19937 &random) {
    return (random() + 1.) / 4294967297.;
}

// Ten years of made-up monthly returns of bonds, property, stocks and tech
inline std::vector<month_returns> made_up_returns(unsigned seed) {
    // Per year: the average return, how much each fund follows the market,
    // and how much it swings on its own
    const weights mean = {0.03, 0.06, 0.08, 0.11};
    const weights market = {0.00, 0.07, 0.15, 0.21};
    const weights own = {0.05, 0.08, 0.06, 0.15};

    std::mt19937 random(seed);
    auto normal = [&] {
        const double radius = std::sqrt(-2 * std::log(uniform(random)));
        return radius * std::cos(2 * matplot::pi * uniform(random));
    };

    std::vector<month_returns> returns(120);
    for (month_returns &month : returns) {
        const double shared = normal();
        for (size_t i = 0; i < funds; ++i) {
            const double swing = market[i] * shared + own[i] * normal();
            month[i] = mean[i] / 12 + swing / std::sqrt(12.);
        }
    }
    return returns;
}
// --8<-- [end:returns]

// --8<-- [start:portfolio]
// The mean return of each fund in a month, and how the funds move together
struct statistics {
    weights mean{};
    std::array<weights, funds> covariance{};
};

// The statistics of the months in [first, last). Too few months are an error
inline statistics measure(const std::vector<month_returns> &returns,
                          size_t first, size_t last) {
    statistics s;
    const auto count = static_cast<double>(last - first);
    for (size_t m = first; m < last; ++m) {
        for (size_t i = 0; i < funds; ++i) {
            s.mean[i] += returns.at(m)[i] / count;
        }
    }
    for (size_t m = first; m < last; ++m) {
        for (size_t i = 0; i < funds; ++i) {
            for (size_t j = 0; j < funds; ++j) {
                s.covariance[i][j] += (returns[m][i] - s.mean[i]) *
                                      (returns[m][j] - s.mean[j]) / (count - 1);
            }
        }
    }
    return s;
}

// A mix of the funds, with its return and volatility per year
struct portfolio {
    weights part{};
    double yearly_return{0};
    double volatility{0};
};

inline portfolio evaluate(const statistics &s, const weights &part) {
    portfolio p{part};
    double variance = 0;
    for (size_t i = 0; i < funds; ++i) {
        p.yearly_return += 12 * part[i] * s.mean[i];
        for (size_t j = 0; j < funds; ++j) {
            variance += part[i] * part[j] * s.covariance[i][j];
        }
    }
    p.volatility = std::sqrt(12 * variance);
    return p;
}
// --8<-- [end:portfolio]

#endif
