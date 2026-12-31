// The code of docs/src/user/data/data-arguments.md
#include <array>
#include <cmath>
#include <deque>
#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

using namespace matplot;
using std::deque;
using std::vector;

void range() {
    // --8<-- [start:range]
    deque<int> y = {6,3,8,2,5};
    plot(y);
    // --8<-- [end:range]
}

void x_and_y() {
    // --8<-- [start:x-and-y]
    vector<double> x = {0, 10, 20, 40};
    std::array<int, 4> y = {1, 4, 9, 16};
    plot(x, y);
    // --8<-- [end:x-and-y]
}

void range_of_ranges() {
    // --8<-- [start:range-of-ranges]
    vector<deque<int>> Y = { {6, 3, 8, 2, 5}, {6, 3, 5, 8, 2} };
    plot(Y);
    // --8<-- [end:range-of-ranges]
}

void make_data() {
    // --8<-- [start:make-data]
    vector<double> x = linspace(0, 10, 100);
    vector<double> y = transform(x, [](double v) { return sin(v); });
    plot(x, y);
    // --8<-- [end:make-data]
}

void functions() {
    // --8<-- [start:functions]
    subplot(1, 2, 0);
    fplot([](double x) { return sin(x); }, std::array<double, 2>{0, 10});

    subplot(1, 2, 1);
    fsurf([](double x, double y) { return sin(x) * cos(y); });
    // --8<-- [end:functions]
}

void grid_of_values() {
    // --8<-- [start:grid]
    auto [X, Y] = meshgrid(linspace(-3, 3, 30), linspace(-3, 3, 30));
    auto Z = transform(X, Y, [](double x, double y) { return x * y; });
    surf(X, Y, Z);
    // --8<-- [end:grid]
}

void missing_values() {
    // --8<-- [start:missing]
    vector<double> y = {1, 3, NaN, 4, 2, 5};
    plot(y, "-o");
    // --8<-- [end:missing]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(600, 350);
    missing_values();
    f->save(dir + "/missing-values.svg");

    // The two ways to pass the values of a line
    auto values = figure(true);
    values->size(640, 420);
    subplot(1, 2, 0);
    range();
    title("One Range");
    subplot(1, 2, 1);
    x_and_y();
    title("Two Ranges");
    page_pictures::readable();
    page_pictures::axes_top();
    values->save(dir + "/values.svg");

    auto lines = figure(true);
    lines->size(560, 420);
    range_of_ranges();
    page_pictures::readable();
    lines->save(dir + "/several-lines.svg");

    // The SVG of a surface with many faces is too large, so these two go to
    // PNG, as the pictures of surfaces elsewhere in the guide do
    auto formulas = figure(true);
    formulas->size(640, 420);
    functions();
    page_pictures::readable();
    formulas->save(dir + "/functions.png");

    auto grid = figure(true);
    grid->size(450, 400);
    grid_of_values();
    gca()->position({0.13f, 0.11f, 0.74f, 0.78f});
    grid->save(dir + "/grid.png");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    range();
    x_and_y();
    range_of_ranges();
    make_data();
    functions();
    grid_of_values();
    missing_values();
    // The page says that a braced list works with plot
    plot({1, 3, 2});
    // and that the extra values of a longer range are left out
    plot(vector<double>{1, 2, 3, 4}, vector<double>{3, 2});
}
