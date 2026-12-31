// The line of docs/src/contributor/how-to/new-property.md and bug-fix.md
#ifndef MATPLOTPP_DOCUMENTATION_COFFEE_LINE_H
#define MATPLOTPP_DOCUMENTATION_COFFEE_LINE_H

#include <cmath>
#include <matplot/matplot.h>
#include <string>
#include <vector>

// --8<-- [start:class]
class coffee_line : public matplot::line {
  public:
    using matplot::line::line;

    int cups_of_coffee() const { return cups_; }

    coffee_line &cups_of_coffee(int cups) {
        cups_ = cups;
        touch();
        return *this;
    }

    std::string data_string() override {
        const std::vector<double> steady = y_data_;
        tremble();
        const std::string data = line::data_string();
        y_data_ = steady;
        return data;
    }

    void run_draw_commands() override {
        const std::vector<double> steady = y_data_;
        tremble();
        line::run_draw_commands();
        y_data_ = steady;
    }
    // --8<-- [end:class]

  private:
    // --8<-- [start:tremble]
    void tremble() {
        const double shake = 0.03 * cups_;
        for (size_t i = 0; i < y_data_.size(); ++i) {
            const double t = static_cast<double>(i);
            // A shaky hand: a different jolt at each point, the same in each
            // run
            y_data_[i] += shake * std::sin(t * t * 1.7 + t);
        }
    }

    int cups_{0};
};
// --8<-- [end:tremble]

#endif // MATPLOTPP_DOCUMENTATION_COFFEE_LINE_H
