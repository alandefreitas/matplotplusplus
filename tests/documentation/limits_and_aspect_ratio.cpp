// The code of docs/src/user/subplots/limits-and-aspect-ratio.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 2 * pi);
static const vector<double> y = transform(x, [](double x) { return sin(x); });
static const vector<double> c = transform(x, [](double x) { return cos(x); });

void set_limits() {
    // --8<-- [start:limits]
    plot(x, y);
    xlim({0, pi});
    ylim({0, 1.2});
    // --8<-- [end:limits]
}

void one_side() {
    // --8<-- [start:inf]
    plot(x, y);
    axis({0, inf, -2, 2}); // inf: the data decides this end
    // --8<-- [end:inf]
}

void back_to_automatic() {
    // --8<-- [start:automatic]
    axis(automatic);
    // --8<-- [end:automatic]
}

// Not called by main: they need gnuplot, or a backend to give their size
void tight_limits() {
    // --8<-- [start:tight]
    plot(x, y);
    axis(tight); // from the first value of the data to the last
    // --8<-- [end:tight]
}

void equal_units() {
    // --8<-- [start:equal]
    plot(c, y);  // a circle
    axis(equal); // one unit is as long in x as in y
    // --8<-- [end:equal]
}

void square_box() {
    // --8<-- [start:square]
    axis(square); // the box is as wide as it is tall
    // --8<-- [end:square]
}

void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 3, 0);
    plot(x, y);
    title("Automatic");
    subplot(1, 3, 1);
    tight_limits();
    title("axis(tight)");
    subplot(1, 3, 2);
    set_limits();
    title("xlim and ylim");
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/limits.svg");

    auto circle = figure(true);
    plot(c, y);
    circle->save(dir + "/axis-auto.svg");

    auto round = figure(true);
    equal_units();
    round->save(dir + "/axis-equal.svg");

    // The limits that were set cut the new data, and axis(automatic) shows it
    auto automatic = figure(true);
    automatic->size(640, 420);
    subplot(1, 2, 0);
    set_limits();
    plot(x, c);
    title("The limits stay");
    subplot(1, 2, 1);
    set_limits();
    plot(x, c);
    back_to_automatic();
    title("axis(automatic)");
    page_pictures::readable();
    page_pictures::axes_top();
    automatic->save(dir + "/automatic-limits.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    set_limits();
    plot(x, y);
    if (!gca()->x_axis().limits_mode_manual()) {
        std::cerr << "A new plot should keep the limits" << std::endl;
        return 1;
    }
    one_side();
    back_to_automatic();
}
