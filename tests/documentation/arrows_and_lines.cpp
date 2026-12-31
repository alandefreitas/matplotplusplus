// The code of docs/src/user/annotations/arrows-and-lines.md
#include <matplot/matplot.h>

#include "pictures.h"
#include <string>

using namespace matplot;

void arrow_and_line() {
    // --8<-- [start:arrow]
    plot(iota(1, 10));
    arrow(2, 7, 5, 5); // from (2, 7) to the tip at (5, 5)
    line(6, 3, 9, 3);  // from (6, 3) to (9, 3)
    // --8<-- [end:arrow]
}

void style() {
    plot(iota(1, 10));
    // --8<-- [start:style]
    arrow(2, 7, 5, 5)->color("red").line_width(3);
    line(6, 3, 9, 3)->color("black").line_style("--");
    // --8<-- [end:style]
}

void text_with_arrow() {
    plot(iota(1, 10));
    // --8<-- [start:textarrow]
    auto [t, a] = textarrow(4, 8, 5, 5, "y = x");
    t->color("red").font_size(14);
    a->color("blue");
    // --8<-- [end:textarrow]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 3, 0);
    arrow_and_line();
    title("arrow and line");
    subplot(1, 3, 1);
    style();
    title("With a style");
    subplot(1, 3, 2);
    text_with_arrow();
    title("textarrow");
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/arrows-and-lines.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    arrow_and_line();
    style();
    text_with_arrow();
}
