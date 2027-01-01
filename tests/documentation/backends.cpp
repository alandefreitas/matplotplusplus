// The code of docs/src/user/backends.md
#include <matplot/matplot.h>
#include <chrono>
#include <cmath>
#include <memory>
#include <thread>
#include <vector>

using namespace matplot;

// Not called by main: these open a window or run Gnuplot

void live_plot() {
    // --8<-- [start:live]
    auto f = figure(true); // quiet mode: draw only when you ask
    std::vector<double> x = linspace(0, 2 * pi);
    std::vector<double> y = x;
    auto line = f->current_axes()->plot(x, y);
    f->current_axes()->ylim({-1, 1});
    for (int step = 0; step < 50; ++step) {
        for (size_t i = 0; i < x.size(); ++i) {
            y[i] = std::sin(x[i] + 0.1 * step);
        }
        line->y_data(y);
        f->draw(); // one update of the window
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    f->show(); // keep the window open until you press enter
    // --8<-- [end:live]
}

void save_for_your_application() {
    // --8<-- [start:file]
    {
        // a figure of its own, in quiet mode: no window
        auto f = std::make_shared<figure_type>();
        f->current_axes()->plot(std::vector<double>{1, 4, 9, 16});
        f->save("chart.svg");
    } // the figure ends here and waits for Gnuplot
    // chart.svg is complete: your application can load it
    // --8<-- [end:file]
}

void choose_gnuplot() {
    // --8<-- [start:executable]
    backend::gnuplot::executable("/opt/gnuplot/bin/gnuplot");
    plot({1, 3, 2});
    show();
    // --8<-- [end:executable]
}

void noop_figure() {
    // --8<-- [start:noop]
    auto f = figure<backend::noop>(true);
    f->current_axes()->plot({1, 3, 2});
    f->save("chart.svg"); // returns true and writes no file
    // --8<-- [end:noop]
}

int main() {}
