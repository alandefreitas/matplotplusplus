// The code of docs/src/user/data/plot-types.md
#include "pictures.h"

#include <iostream>
#include <matplot/matplot.h>
#include <string>

using namespace matplot;

void function_plot() {
    // --8<-- [start:function-plot]
    subplot(1, 2, 0);
    fplot([](double x) { return sin(x); }); // a lambda function
    title("A Lambda Function");

    subplot(1, 2, 1);
    fplot("cos(x)"); // a string with an expression
    title("A String With An Expression");
    // --8<-- [end:function-plot]
}

// Not called by main: it needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(640, 420);
    function_plot();
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/function-plot.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    function_plot();
    if (gcf()->children().size() != 2) {
        std::cerr << "The figure should have two subplots" << std::endl;
        return 1;
    }
}
