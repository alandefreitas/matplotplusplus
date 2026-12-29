// The code of docs/src/user/figures/when-a-figure-is-drawn.md
#include <matplot/matplot.h>
#include <vector>

using namespace matplot;

static const std::vector<double> x = {1, 2, 3, 4};
static const std::vector<double> y = {1, 4, 9, 16};

// Not called by main: these open a window and wait for the user

void reactive_mode() {
    // --8<-- [start:reactive]
    // Reactive mode
    auto f = figure(false);
    auto ax = f->current_axes();
    auto p = ax->plot(x, y);       // draws once
    p->color("red").line_width(2); // draws twice more
    show();                        // pause console
    // --8<-- [end:reactive]
}

void quiet_mode() {
    // --8<-- [start:quiet]
    // Quiet mode
    auto f = figure(true);
    auto ax = f->current_axes();
    auto p = ax->plot(x, y);       // does not draw
    p->color("red").line_width(2); // does not draw
    f->show();                     // draw only once and pause console
    // --8<-- [end:quiet]
}

int main() {}
