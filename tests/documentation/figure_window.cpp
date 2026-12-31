// The code of docs/src/user/figures/figure-window.md
#include <matplot/matplot.h>
#include <string>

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

void background_color() {
    // --8<-- [start:color]
    auto f = gcf();
    f->color("yellow"); // background of the window
    // --8<-- [end:color]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    window_name();
    title_and_color();
    background_color();
}
