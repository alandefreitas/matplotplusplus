// The code of docs/src/user/subplots/multiple-plots.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 2 * pi);
static const vector<double> sine =
    transform(x, [](double v) { return sin(v); });
static const vector<double> cosine =
    transform(x, [](double v) { return cos(v); });

void replace_the_plot() {
    // --8<-- [start:replace]
    plot(x, sine);
    plot(x, cosine); // replaces the sine
    // --8<-- [end:replace]
}

void keep_the_plot() {
    // --8<-- [start:hold]
    plot(x, sine);
    hold(on);
    plot(x, cosine); // added to the sine
    ::matplot::legend({"sin(x)", "cos(x)"});
    ylim({-1, 1.6}); // room for the legend
    // --8<-- [end:hold]
}

void one_call() {
    // --8<-- [start:one-call]
    plot(x, sine, x, cosine); // two lines, no hold needed
    // --8<-- [end:one-call]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 2, 0);
    replace_the_plot();
    title("Without hold");
    subplot(1, 2, 1);
    keep_the_plot();
    title("With hold(on)");
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/hold.svg");

    // The two lines of the single call
    auto g = figure(true);
    g->size(640, 420);
    one_call();
    page_pictures::readable();
    g->save(dir + "/one-call.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    replace_the_plot();
    if (gca()->children().size() != 1) {
        std::cerr << "The second plot should replace the first" << std::endl;
        return 1;
    }
    keep_the_plot();
    if (gca()->children().size() != 2) {
        std::cerr << "hold(on) should keep both plots" << std::endl;
        return 1;
    }
    hold(off);
    one_call();
    if (gca()->children().size() != 2) {
        std::cerr << "One call should draw two lines" << std::endl;
        return 1;
    }
}
