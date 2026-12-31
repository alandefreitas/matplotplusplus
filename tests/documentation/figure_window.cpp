// The code of docs/src/user/figures/figure-window.md
#include <matplot/matplot.h>
#include <string>

#include "pictures.h"

using namespace matplot;

// main does not call size_and_position(): a size and a position are kept in
// the backend, which is gnuplot

void window_name() {
    // --8<-- [start:name]
    auto f = gcf();
    f->name("Measured Data");
    f->number_title(false); // "Measured Data", not "Figure 1: Measured Data"
    // --8<-- [end:name]
}

void size_and_position() {
    // --8<-- [start:size]
    auto f = gcf();
    f->size(800, 300);    // width and height in pixels
    f->position(100, 100); // where the window opens
    // --8<-- [end:size]
}

void title_and_color() {
    // --8<-- [start:title]
    auto f = gcf();
    f->font("Arial");           // before you plot
    f->font_size(14);           // size of the figure title
    f->title("My Experiment");  // drawn above all subplots, like sgtitle()

    plot({1, 4, 9});
    gca()->font_size(14);       // size of the text of the subplot
    // --8<-- [end:title]
}

void closed_figures() {
    // --8<-- [start:close]
    for (int i = 1; i <= 1000; ++i) {
        auto f = figure(true);
        f->current_axes()->plot(iota(1., i));
        f->save("plot" + std::to_string(i) + ".svg");
        close(f);
    }
    // --8<-- [end:close]
}

void background_color() {
    // --8<-- [start:color]
    auto f = gcf();
    // A light blue: alpha first, then red, green and blue
    f->color({0.f, 0.86f, 0.91f, 0.95f}); // background of the figure
    // --8<-- [end:color]
}

// Not called by main: they need gnuplot. The window name and the position are
// only visible in a real window, so the page draws them instead.
void save_pictures(const std::string &dir) {
    // A pair at the same scale, smaller than the windows they show: both fit
    // the width of a phone, so the wider window is also the wider picture
    auto small = figure(true);
    small->size(238, 179);
    plot({1, 4, 9, 16})->line_width(2);
    page_pictures::readable(2.f, 14.f);
    // The default margins of the axes cut numbers of this size in a picture
    // this small
    gca()->position({0.13f, 0.15f, 0.82f, 0.77f});
    ylim({0, 16});
    yticks({0, 4, 8, 12, 16});
    small->save(dir + "/window-size-default.svg");

    // The shape of the 800 by 300 window of the snippet, at the scale of the
    // picture before it
    auto wide = figure(true);
    wide->size(340, 128);
    plot({1, 4, 9, 16})->line_width(2);
    page_pictures::readable(2.f, 14.f);
    gca()->position({0.09f, 0.2f, 0.87f, 0.7f});
    ylim({0, 16});
    yticks({0, 4, 8, 12, 16});
    wide->save(dir + "/window-size-wide.svg");

    // The snippets of the page, which draw the same plot in the two windows
    auto titled = figure(true);
    titled->size(560, 420);
    title_and_color();
    page_pictures::readable(2.f, 14.f);
    titled->save(dir + "/window-title.svg");

    auto colored = figure(true);
    colored->size(560, 420);
    title_and_color();
    background_color();
    page_pictures::readable(2.f, 14.f);
    colored->save(dir + "/window-color.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    window_name();
    title_and_color();
    background_color();
}
