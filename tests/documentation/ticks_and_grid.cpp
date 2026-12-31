// The code of docs/src/user/subplots/ticks-and-grid.md
#include <matplot/matplot.h>

#include "pictures.h"
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 12);
static const vector<double> y =
    transform(x, [](double v) { return 20 + 15 * sin(v / 2); });

void grid_lines() {
    // --8<-- [start:grid]
    plot(x, y);
    grid(on);
    gca()->minor_grid(true); // lines between the ticks too
    // --8<-- [end:grid]
}

void tick_positions() {
    // --8<-- [start:ticks]
    plot(x, y);
    xticks({0, 3, 6, 9, 12});
    // --8<-- [end:ticks]
}

void tick_labels() {
    // --8<-- [start:labels]
    xticks({0, 3, 6, 9, 12}); // first the positions
    xticklabels({"Jan", "Apr", "Jul", "Oct", "Jan"});
    // --8<-- [end:labels]
}

void tick_format() {
    // --8<-- [start:format]
    ytickformat("%.0f °C"); // no decimals
    // --8<-- [end:format]
}

void tick_angle() {
    // --8<-- [start:angle]
    xtickangle(45);
    // --8<-- [end:angle]
}

void automatic_ticks() {
    // --8<-- [start:automatic]
    xticks(automatic);
    // --8<-- [end:automatic]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 2, 0);
    plot(x, y);
    title("Automatic");
    subplot(1, 2, 1);
    tick_positions();
    tick_labels();
    tick_format();
    tick_angle();
    grid(on);
    title("Ticks, labels, format, angle, grid");
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/ticks.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    grid_lines();
    tick_positions();
    tick_labels();
    tick_format();
    tick_angle();
    automatic_ticks();
}
