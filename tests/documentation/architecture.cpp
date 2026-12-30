// The code of docs/src/contributor/concepts/architecture.md
#include <matplot/matplot.h>
#include <memory>
#include <vector>

using namespace matplot;
using std::make_shared;
using std::vector;

void plot_function() {
    // --8<-- [start:plot]
    vector<double> y = {2, 4, 7, 7, 6, 3, 9, 7, 3, 5};
    plot(y);
    // --8<-- [end:plot]
}

void emplace_object() {
    // --8<-- [start:emplace]
    vector<double> y = {2, 4, 7, 7, 6, 3, 9, 7, 3, 5};
    line_handle l = make_shared<class line>(gca(), y);
    gca()->emplace_object(l);
    // --8<-- [end:emplace]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    plot_function();
    emplace_object();
}
