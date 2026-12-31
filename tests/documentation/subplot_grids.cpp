// The code of docs/src/user/subplots/subplot-grids.md
#include <matplot/matplot.h>
#include <string>

#include "pictures.h"

using namespace matplot;

void cells_of_a_grid() {
    // --8<-- [start:subplot]
    subplot(1, 2, 0); // 1 row, 2 columns, first cell
    fplot("sin(x)");
    title("Sine");

    subplot(1, 2, 1); // second cell
    fplot("cos(x)");
    title("Cosine");

    sgtitle("Two Waves"); // title of the whole figure
    // --8<-- [end:subplot]
}

void same_limits() {
    // --8<-- [start:same-limits]
    auto ax1 = subplot(2, 1, 0);
    fplot("sin(x)");
    auto ax2 = subplot(2, 1, 1);
    fplot("3*sin(x)");
    axis({ax1, ax2}, {-5, 5, -3, 3}); // compare them on the same scale
    // --8<-- [end:same-limits]
}

void tiles_that_grow() {
    // --8<-- [start:flow]
    tiledlayout(); // no size: the grid grows with each new tile
    nexttile();
    fplot("sin(x)");
    nexttile();
    fplot("cos(x)");
    nexttile();
    fplot("x");
    // --8<-- [end:flow]
}

// Not called by main: they need gnuplot
void save_pictures(const std::string &dir) {
    auto grid = figure(true);
    grid->size(640, 420);
    cells_of_a_grid();
    page_pictures::readable();
    grid->save(dir + "/subplot-grid.svg");

    auto limits = figure(true);
    limits->size(640, 440);
    same_limits();
    page_pictures::readable();
    limits->save(dir + "/same-limits.svg");

    auto flow = figure(true);
    flow->size(640, 480);
    tiles_that_grow();
    page_pictures::readable();
    flow->save(dir + "/tiledlayout-flow.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    cells_of_a_grid();
    same_limits();
    tiles_that_grow();
    if (gcf()->children().size() != 3) {
        std::cerr << "The layout should have three tiles" << std::endl;
        return 1;
    }
    // The page says that an index past the last cell wraps
    if (subplot(2, 2, 0) != subplot(2, 2, 4)) {
        std::cerr << "Cell 4 of 2 by 2 should be cell 0" << std::endl;
        return 1;
    }
}
