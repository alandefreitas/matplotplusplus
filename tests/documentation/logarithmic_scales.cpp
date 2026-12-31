// The code of docs/src/user/subplots/logarithmic-scales.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

using namespace matplot;
using std::vector;

// --8<-- [start:data]
static const vector<double> x = linspace(1, 100, 200);
// a power of x
static const vector<double> power =
    transform(x, [](double x) { return pow(x, 2); });
// an exponential of x
static const vector<double> exponential =
    transform(x, [](double x) { return exp(x / 10); });
// --8<-- [end:data]

void linear_scales() {
    // --8<-- [start:linear]
    plot(x, power, x, exponential);
    // --8<-- [end:linear]
}

void log_x() {
    // --8<-- [start:semilogx]
    semilogx(x, power, x, exponential);
    // --8<-- [end:semilogx]
}

void log_y() {
    // --8<-- [start:semilogy]
    semilogy(x, power, x, exponential);
    // --8<-- [end:semilogy]
}

void log_both() {
    // --8<-- [start:loglog]
    loglog(x, power, x, exponential);
    // --8<-- [end:loglog]
}

void change_the_scale() {
    // --8<-- [start:change]
    auto ax = gca();
    ax->y_axis().scale(axis_type::axis_scale::log);
    ax->y_axis().scale(axis_type::axis_scale::linear); // and back
    // --8<-- [end:change]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 700);
    subplot(2, 2, 0);
    linear_scales();
    title("plot");
    ::matplot::legend({"x^2", "e^{x/10}"})
        ->location(legend::general_alignment::topleft);
    subplot(2, 2, 1);
    log_x();
    title("semilogx");
    subplot(2, 2, 2);
    log_y();
    title("semilogy");
    subplot(2, 2, 3);
    log_both();
    title("loglog");
    page_pictures::readable();
    f->save(dir + "/log-scales.svg");

    // The same exponential, with a linear and with a logarithmic axis of y,
    // which is what the call of the section of the axis scale changes
    auto g = figure(true);
    g->size(640, 420);
    subplot(1, 2, 0);
    plot(x, exponential);
    title("Linear");
    subplot(1, 2, 1);
    plot(x, exponential);
    gca()->y_axis().scale(axis_type::axis_scale::log);
    title("Logarithmic");
    page_pictures::readable();
    page_pictures::axes_top();
    g->save(dir + "/axis-scale.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    linear_scales();
    log_x();
    log_y();
    log_both();
    change_the_scale();
    // The page says that a new plot goes back to a linear scale, unless you
    // hold the plot
    log_both();
    hold(on);
    plot(x, power);
    if (gca()->x_axis().scale() != axis_type::axis_scale::log) {
        std::cerr << "A held plot should keep the log scale" << std::endl;
        return 1;
    }
    hold(off);
    plot(x, power);
    if (gca()->x_axis().scale() != axis_type::axis_scale::linear) {
        std::cerr << "A new plot should have a linear scale" << std::endl;
        return 1;
    }
}
