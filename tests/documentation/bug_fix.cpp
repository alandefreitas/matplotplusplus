// The code of docs/src/contributor/how-to/bug-fix.md
#include <iostream>
#include <memory>

#include "coffee_line.h"

using namespace matplot;

// Not called by main: it opens a window
void report() {
    // --8<-- [start:report]
    auto ax = gca();
    auto l =
        std::make_shared<coffee_line>(ax.get(), std::vector<double>{1, 2, 3});
    l->cups_of_coffee(0);
    ax->emplace_object(l);
    show();
    // --8<-- [end:report]
}

// --8<-- [start:test]
int main() {
    // A figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    auto ax = f->current_axes();
    const std::vector<double> y = {1, 2, 3};

    auto plain = std::make_shared<class line>(ax.get(), y);
    auto sober = std::make_shared<coffee_line>(ax.get(), y);
    sober->cups_of_coffee(0);

    // With no coffee, both lines send the same numbers to gnuplot
    if (sober->data_string() != plain->data_string()) {
        std::cerr << "A line with 0 cups should not tremble" << std::endl;
        return 1;
    }
    return 0;
}
// --8<-- [end:test]
