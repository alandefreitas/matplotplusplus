// The code of docs/src/user/data-and-plots/polar-and-3d.md
#include <matplot/matplot.h>
#include <vector>

using namespace matplot;

void plot3_chaining() {
    std::vector<double> x = {1, 2, 3};
    std::vector<double> y = {2, 4, 1};
    std::vector<double> z = {3, 1, 2};
    // --8<-- [start:plot3-chaining]
    plot3(x, y, z)->line_width(2).color("red");
    // --8<-- [end:plot3-chaining]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    plot3_chaining();
}
