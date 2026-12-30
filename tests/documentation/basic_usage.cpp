// The code of docs/src/user/getting-started/basic-usage.md. The first program
// of that page is tests/integration/main.cpp, and these are the next steps.
#include <matplot/matplot.h>
#include <iostream>
#include <string>
#include <vector>

static const std::vector<double> x = {1, 2, 3, 4, 5};

matplot::line_handle first_plot() {
    // --8<-- [start:keep-handle]
    auto first = matplot::plot(x); // instead of matplot::plot(x);
    // --8<-- [end:keep-handle]
    return first;
}

void second_line() {
    // --8<-- [start:second-line]
    matplot::hold(matplot::on); // keep the first line
    matplot::plot(std::vector<double>{5, 3, 4, 2, 1});
    // --8<-- [end:second-line]
}

void title_and_labels() {
    // --8<-- [start:labels]
    matplot::title("Two Lines");
    matplot::xlabel("Sample");
    matplot::ylabel("Value");
    // --8<-- [end:labels]
}

// Not called by main: saving needs gnuplot
void save_to_a_file() {
    // --8<-- [start:save]
    matplot::save("my-plot.svg");
    // --8<-- [end:save]
}

void change_the_plot(matplot::line_handle first) {
    // --8<-- [start:change]
    first->line_width(3);
    first->y_data({1, 2, 4, 8, 16});
    // --8<-- [end:change]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = matplot::figure(true);
    auto first = first_plot();
    f->save(dir + "/first-plot.svg");
    second_line();
    f->save(dir + "/second-line.svg");
    title_and_labels();
    f->save(dir + "/title-and-labels.svg");
    change_the_plot(first);
    f->save(dir + "/changed-plot.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    matplot::figure_no_backend(true);
    auto first = first_plot();
    second_line();
    title_and_labels();
    change_the_plot(first);
    if (matplot::gca()->children().size() != 2 || first->y_data().back() != 16) {
        std::cerr << "The axes should have two lines, the first one changed"
                  << std::endl;
        return 1;
    }
}
