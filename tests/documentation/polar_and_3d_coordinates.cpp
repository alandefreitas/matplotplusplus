// The code of docs/src/user/data/polar-and-3d-coordinates.md
#include "pictures.h"

#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;

void polar() {
    // --8<-- [start:polar]
    std::vector<double> theta = linspace(0, 2 * pi);
    std::vector<double> rho =
        transform(theta, [](double t) { return 1 + cos(t); });
    polarplot(theta, rho);
    // --8<-- [end:polar]
}

void three_dimensions() {
    // --8<-- [start:three-dimensions]
    std::vector<double> t = linspace(0, 10 * pi, 500);
    std::vector<double> x = transform(t, [](double a) { return sin(a); });
    std::vector<double> y = transform(t, [](double a) { return cos(a); });
    plot3(x, y, t);
    // --8<-- [end:three-dimensions]
}

void plot3_chaining() {
    std::vector<double> x = {1, 2, 3};
    std::vector<double> y = {2, 4, 1};
    std::vector<double> z = {3, 1, 2};
    // --8<-- [start:plot3-chaining]
    plot3(x, y, z)->line_width(2).color("red");
    // --8<-- [end:plot3-chaining]
}

// Not called by main: they need gnuplot
void save_pictures(const std::string &dir) {
    auto path = figure(true);
    path->size(480, 420);
    polar();
    page_pictures::readable();
    path->save(dir + "/polar.svg");

    auto helix = figure(true);
    helix->size(480, 420);
    three_dimensions();
    page_pictures::readable();
    // Room for the corners of the box
    gca()->position({0.13f, 0.11f, 0.74f, 0.78f});
    helix->save(dir + "/plot3.svg");

    auto chained = figure(true);
    chained->size(480, 420);
    plot3_chaining();
    page_pictures::readable();
    gca()->position({0.13f, 0.11f, 0.74f, 0.78f});
    chained->save(dir + "/plot3-chaining.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true)->backend(std::make_shared<page_pictures::silent_backend>());
    polar();
    three_dimensions();
    plot3_chaining();
}
