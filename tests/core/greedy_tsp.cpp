#include <iostream>
#include <matplot/matplot.h>

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

// The route goes from each city to the nearest one that is left
int main() {
    using namespace matplot;
    const std::vector<double> x = {0, 10, 1, 9};
    const std::vector<double> y = {0, 0, 0, 0};

    auto [xs, ys, idx] = greedy_tsp_with_idx(x, y);
    check(idx == std::vector<size_t>{0, 2, 3, 1}, "indices from the first city");
    check(xs == std::vector<double>{0, 1, 9, 10} && ys == y,
          "positions from the first city");
    check(std::get<0>(greedy_tsp(x, y)) == xs, "greedy_tsp from the first city");
    check(std::get<2>(greedy_tsp_with_idx(x, y, 1)) ==
              std::vector<size_t>{1, 3, 2, 0},
          "indices from the second city");

    // The vertical distance counts too
    check(std::get<2>(greedy_tsp_with_idx(y, x)) ==
              std::vector<size_t>{0, 2, 3, 1},
          "cities in a vertical line");

    // There is no route without a first city
    const std::vector<double> none;
    check(std::get<2>(greedy_tsp_with_idx(none, none)).empty(), "no cities");
    check(std::get<0>(greedy_tsp(none, none)).empty(), "no positions");
    check(std::get<2>(greedy_tsp_with_idx(x, y, 4)).empty(),
          "start out of range");

    return failures;
}
