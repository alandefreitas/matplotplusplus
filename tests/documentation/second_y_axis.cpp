// The code of docs/src/user/axes-and-subplots/second-y-axis.md
#include <matplot/matplot.h>
#include <vector>

using namespace matplot;
using std::vector;

void second_y_axis() {
    // --8<-- [start:use-y2]
    vector<int> y1 = {1,10,7,6,7,7,4,6,1,6};
    vector<int> y2 = {7,2,9,1,9,7,2,1,10,5};
    plot(y1);
    hold(on);
    plot(y2)->use_y2(true);
    // --8<-- [end:use-y2]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    second_y_axis();
}
