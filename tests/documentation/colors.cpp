// The code of docs/src/user/appearance/colors.md
#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 10);

static vector<double> wave(double shift) {
    return transform(x, [shift](double t) { return sin(t - shift); });
}

void ways_to_give_a_color() {
    auto p = plot(x, wave(0));
    // --8<-- [start:ways]
    p->color("red");                  // a name
    p->color("r");                    // a letter
    p->color("#FF8800");              // hexadecimal RGB
    p->color({0.f, 0.7f, 0.9f});      // red, green, blue from 0 to 1
    p->color({0.5f, 1.f, 0.f, 0.f});  // alpha, red, green, blue
    // --8<-- [end:ways]
}

void default_order() {
    hold(on);
    for (int i = 0; i < 4; ++i) {
        plot(x, wave(0.5 * i))->line_width(3);
    }
}

void own_order() {
    // --8<-- [start:order]
    colororder({"black", "#D62728", "#FF8800", "#2CA02C"});
    hold(on);
    for (int i = 0; i < 4; ++i) {
        plot(x, wave(0.5 * i))->line_width(3);
    }
    // --8<-- [end:order]
}

void transparent_line() {
    // --8<-- [start:transparency]
    plot(x, wave(0))->line_width(10);
    hold(on);
    plot(x, wave(1.5))->line_width(10).color({0.6f, 1.f, 0.f, 0.f});
    // --8<-- [end:transparency]
}

void transparent_surface() {
    // --8<-- [start:face-alpha]
    auto [X, Y, Z] = peaks();
    surf(X, Y, Z)->face_alpha(0.5f);
    // --8<-- [end:face-alpha]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 3, 0);
    default_order();
    title("Default color order");
    subplot(1, 3, 1);
    own_order();
    title("Own color order");
    subplot(1, 3, 2);
    transparent_line();
    title("Transparency");
    f->save(dir + "/colors.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    ways_to_give_a_color();
    default_order();
    own_order();
    transparent_line();
    transparent_surface();
    // The page says that the first of eight hexadecimal digits is the alpha
    auto c = to_array(std::string_view("#FF000000"));
    if (c[0] != 1.f || c[1] != 0.f) {
        std::cerr << "The first two digits should be the alpha\n";
        return 1;
    }
}
