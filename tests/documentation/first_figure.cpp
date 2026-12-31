// The code of docs/src/user/figures/first-figure.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// The functions that show a window are not called by main: they need gnuplot

void show_a_plot() {
    // --8<-- [start:hello]
    vector<double> x = {1, 2, 3, 4};
    vector<double> y = {1, 4, 9, 16};
    plot(x, y);
    show();
    // --8<-- [end:hello]
}

void two_figures() {
    // --8<-- [start:two-figures]
    auto f1 = figure(); // Figure 1
    plot(vector<double>{1, 2, 3});

    auto f2 = figure(); // Figure 2, now the current one
    plot(vector<double>{3, 2, 1});

    figure(f1);         // back to Figure 1
    title("Increasing");

    show();
    // --8<-- [end:two-figures]
}

void parts_of_a_figure() {
    // --8<-- [start:handles]
    auto f = gcf();             // the current figure
    auto ax = f->current_axes(); // its current subplot
    auto p = ax->plot(vector<double>{1, 4, 9}); // a plot in the subplot

    p->line_width(3);      // changes the plot
    ax->title("Squares");  // changes the subplot
    f->title("My Figure"); // changes the figure
    // --8<-- [end:handles]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    plot({1, 2, 3, 4}, {1, 4, 9, 16});
    f->save(dir + "/first-figure.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    parts_of_a_figure();
    if (gcf()->children().size() != 1 || gca()->children().size() != 1) {
        std::cerr << "The figure should have one subplot with one plot"
                  << std::endl;
        return 1;
    }
}
