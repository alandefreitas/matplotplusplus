// The code of docs/src/user/data-and-plots/pass-data.md
#include <matplot/matplot.h>
#include <set>
#include <vector>

using namespace matplot;
using std::set;
using std::vector;

void range() {
    // --8<-- [start:range]
    set<int> y = {6,3,8,2,5};
    plot(y);
    // --8<-- [end:range]
}

void range_of_ranges() {
    // --8<-- [start:range-of-ranges]
    vector<set<int>> Y = { {6, 3, 8, 2, 5}, {6, 3, 5, 8, 2} };
    plot(Y);
    // --8<-- [end:range-of-ranges]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    range();
    range_of_ranges();
}
