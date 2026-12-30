#ifndef MATPLOTPP_DOCUMENTATION_RANDOM_NUMBERS_H
#define MATPLOTPP_DOCUMENTATION_RANDOM_NUMBERS_H

// --8<-- [start:generator]
#include <cmath>
#include <cstdint>
#include <matplot/util/common.h>

/** The same numbers with every compiler

    The distributions of `<random>`, such as `std::normal_distribution`, give
    different numbers with different standard libraries. This generator is a
    splitmix64.
 */
class random_numbers {
  public:
    explicit random_numbers(std::uint64_t seed) : state_(seed) {}

    /** A number from a uniform distribution in (0, 1]
     */
    double uniform() {
        std::uint64_t z = (state_ += 0x9e3779b97f4a7c15);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
        z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
        z ^= z >> 31;
        return (static_cast<double>(z >> 11) + 1.) * 0x1.0p-53;
    }

    /** A number from a normal distribution with mean 0 and deviation 1
     */
    double normal() {
        const double radius = std::sqrt(-2. * std::log(uniform()));
        return radius * std::cos(2. * matplot::pi * uniform());
    }

  private:
    std::uint64_t state_;
};
// --8<-- [end:generator]

#endif
