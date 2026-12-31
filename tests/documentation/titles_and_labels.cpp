// The code of docs/src/user/appearance/titles-and-labels.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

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
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/label-markup.svg");

    // The title and the labels of the default size, and of the sizes and
    // colors that the page sets
    auto fonts_figure = figure(true);
    fonts_figure->size(640, 460);
    subplot(1, 2, 0);
    plot(x, y);
    title("Title");
    xlabel("x");
    subplot(1, 2, 1);
    fonts();
    // A title of this picture is 14 points tall, so it needs more room than the
    // title of the other pictures
    page_pictures::axes_top(.84f);
    fonts_figure->save(dir + "/title-fonts.svg");

    // The title over the two subplots of the figure
    auto both = figure(true);
    both->size(600, 420);
    subplot(1, 2, 0);
    plot(iota(1, 10))->line_width(2);
    subplot(1, 2, 1);
    plot(transform(iota(1, 10), [](double v) { return v * v; }))
        ->line_width(2);
    title_of_the_figure();
    page_pictures::readable();
    both->save(dir + "/sgtitle.svg");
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
