// The code of docs/src/user/annotations/text.md
#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

void write_text() {
    // --8<-- [start:text]
    plot(iota(1, 10));
    text(2, 8, "A simple plot");
    // --8<-- [end:text]
}

void several_texts() {
    // --8<-- [start:several]
    vector<double> x = {2, 5, 8};
    vector<double> y = {2, 5, 8};
    text(x, y, vector<std::string>{"low", "middle", "high"});
    // --8<-- [end:several]
}

void style() {
    // --8<-- [start:style]
    text(2, 8, "Important")->color("red").font_size(14);
    // --8<-- [end:style]
}

void alignment() {
    // --8<-- [start:alignment]
    text(3, 3, "left (default)");
    text(3, 2, "center")->alignment(labels::alignment::center);
    text(3, 1, "right")->alignment(labels::alignment::right);
    // --8<-- [end:alignment]
}

void text_in_a_box() {
    // --8<-- [start:textbox]
    textbox(2, 8, 4, 1, "A box with text");
    // --8<-- [end:textbox]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(600, 350);
    plot(vector<double>{3, 3, 3}, vector<double>{1, 2, 3}, "or");
    hold(on);
    alignment();
    xlim({1, 5});
    ylim({0, 4});
    f->save(dir + "/text-alignment.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    write_text();
    // The page says that text is added without hold
    if (gca()->children().size() != 2) {
        std::cerr << "text should keep the plot\n";
        return 1;
    }
    several_texts();
    style();
    alignment();
    text_in_a_box();
    // and that the next plot removes it
    plot(iota(1, 10));
    if (gca()->children().size() != 1) {
        std::cerr << "A new plot should replace the text\n";
        return 1;
    }
}
