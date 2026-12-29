// The code of docs/src/user/figures/save-a-figure.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// The functions that call save are not called by main: they need gnuplot

void save_to_file(const std::string &filename) {
    // --8<-- [start:save]
    save(filename);
    // --8<-- [end:save]
}

void save_in_format(const std::string &filename,
                    const std::string &fileformat) {
    // --8<-- [start:save-format]
    save(filename, fileformat);
    // --8<-- [end:save-format]
}

void bar_chart() {
    // --8<-- [start:bar-chart]
    vector<double> x = {29, 17, 14, 13, 12, 4, 11};
    bar(x);
    // --8<-- [end:bar-chart]
}

void save_svg() {
    // --8<-- [start:svg]
    save("barchart.svg");
    // --8<-- [end:svg]
}

void save_txt() {
    // --8<-- [start:txt]
    save("barchart.txt");
    // --8<-- [end:txt]
}

void save_tex() {
    // --8<-- [start:tex]
    save("barchart.tex");
    // --8<-- [end:tex]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    bar_chart();
}
