#include <iostream>
#include <matplot/axes_objects/error_bar.h>
#include <matplot/core/figure_type.h>

int main() {
    matplot::figure_type figure{true};
    const auto ax = figure.current_axes();
    using error_bar = matplot::error_bar;
    struct test_case {
        error_bar::type direction;
        bool filled;
    };
    const test_case cases[] = {{error_bar::type::vertical, false},
                               {error_bar::type::horizontal, false},
                               {error_bar::type::both, false},
                               {error_bar::type::vertical, true}};
    int failures = 0;
    for (const auto &c : cases) {
        error_bar bar(ax.get(), {1., 2.}, {5., 6.}, {1., 2.}, c.direction,
                      "r-");
        bar.filled_curve(c.filled);
        for (bool use_y2 : {false, true}) {
            bar.use_y2(use_y2);
            const auto plot = bar.plot_string();
            const auto split = plot.find(", ");
            if (split == std::string::npos) {
                std::cerr << "Missing error or line layer: " << plot << '\n';
                ++failures;
                continue;
            }
            for (const auto &layer :
                 {plot.substr(0, split), plot.substr(split + 2)}) {
                if ((layer.find(" axes x1y2") != std::string::npos) != use_y2) {
                    std::cerr << "Unexpected axis for " << layer << '\n';
                    ++failures;
                }
            }
        }
    }
    return failures ? 1 : 0;
}
