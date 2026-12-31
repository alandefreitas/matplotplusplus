// The code of docs/src/user/figures/functions-and-objects.md
#include <matplot/matplot.h>
#include <vector>

#include "pictures.h"

using namespace matplot;

static const std::vector<double> x = {1, 2, 3, 4};
static const std::vector<double> y = {1, 4, 9, 16};

static void my_function(axes_handle) {}

void free_standing_functions() {
    // --8<-- [start:free-standing]
    auto ax = gca();
    plot(ax, x, y)->color("red").line_width(2);
    my_function(ax);
    // --8<-- [end:free-standing]
}

void object_oriented_interface() {
    // --8<-- [start:object-oriented]
    auto ax = gca();
    ax->plot(x, y)->color("red").line_width(2);
    my_function(ax);
    // --8<-- [end:object-oriented]
}

// Not called by main: it needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(560, 420);
    free_standing_functions();
    page_pictures::readable();
    f->save(dir + "/functions-and-objects.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    free_standing_functions();
    object_oriented_interface();
}
