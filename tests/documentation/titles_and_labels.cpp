// The code of docs/src/user/appearance/titles-and-labels.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 10);
static const vector<double> y = transform(x, [](double t) { return t * t; });

void add_labels() {
    // --8<-- [start:labels]
    plot(x, y);
    title("Distance Fallen");
    xlabel("Time (s)");
    ylabel("Distance (m)");
    // --8<-- [end:labels]
}

void markup() {
    plot(x, y);
    // --8<-- [start:markup]
    title("x^2 and a_{max}");
    xlabel("First line\\nSecond line");
    ylabel("Δ position");
    // --8<-- [end:markup]
}

void literal() {
    plot(x, y);
    // --8<-- [start:literal]
    title("max\\\\_value");
    // or turn the markup of the title off
    title("max_value");
    gca()->title_enhanced(false);
    // --8<-- [end:literal]
}

void fonts() {
    plot(x, y);
    // --8<-- [start:fonts]
    auto ax = gca();
    ax->font_size(14);
    ax->x_axis().label_font_size(14);
    ax->x_axis().label_color("blue");
    title("Title", "red");
    xlabel("x");
    // --8<-- [end:fonts]
}

void title_of_the_figure() {
    // --8<-- [start:sgtitle]
    subplot(1, 2, 0);
    title("Left");
    subplot(1, 2, 1);
    title("Right");
    sgtitle("Both Plots");
    // --8<-- [end:sgtitle]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 500);
    subplot(1, 2, 0);
    add_labels();
    title("title(\"x^2 and a_{max}\") gives:");
    gca()->title_enhanced(false);
    subplot(1, 2, 1);
    markup();
    f->save(dir + "/label-markup.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    add_labels();
    markup();
    literal();
    fonts();
    title_of_the_figure();
}
