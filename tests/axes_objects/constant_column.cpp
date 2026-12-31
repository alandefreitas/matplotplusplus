#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <vector>

#include "recorder.h"

using v1 = std::vector<double>;
using v2 = std::vector<std::vector<double>>;

// A column with a single value has no interval to choose from: it gets one
// tick at that value, instead of looping forever
void check_calcticks_single_value() {
    auto ticks = matplot::calcticks(5., 5., false, 1.25, true, false);
    check(ticks.ticks.size() == 1, "calcticks single value: one tick",
          matplot::num2str(ticks.ticks.size()));
    if (ticks.ticks.size() == 1) {
        check(ticks.ticks[0] == 5., "calcticks single value: tick",
              matplot::num2str(ticks.ticks[0]));
    }
    check(ticks.tickLabels.size() == ticks.ticks.size(),
          "calcticks single value: labels",
          std::to_string(ticks.tickLabels.size()));
    if (!ticks.tickLabels.empty()) {
        check(ticks.tickLabels[0] == "5", "calcticks single value: label",
              ticks.tickLabels[0]);
    }
}

// A column with a single value is drawn in the middle of its axis
void check_parallelplot_constant_column() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    auto ax = f->current_axes();
    v2 data = {{5, 5, 5, 5, 5}, {1, 2, 3, 4, 5}};
    ax->parallelplot(data);
    f->draw();
    const std::string &commands = backend->commands;
    check(!contains(commands, "nan"), "parallelplot constant column: no NaN",
          commands);
    check(contains(commands, "    1  0.5"), "parallelplot constant column: "
                                            "middle of the axis",
          commands);
}

int main() {
    check(matplot::randn(5., 0.) == 5., "randn without deviation",
          matplot::num2str(matplot::randn(5., 0.)));
    check_calcticks_single_value();
    check_parallelplot_constant_column();
    return failures;
}
