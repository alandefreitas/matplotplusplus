// The code of docs/src/user/appearance/colors.md
#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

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
    auto [X, Y, Z] = peaks(20);
    surf(X, Y, Z)->face_alpha(0.5f);
    // --8<-- [end:face-alpha]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    // One wave for each way to give a color
    auto ways_figure = figure(true);
    ways_figure->size(760, 420);
    hold(on);
    // A brace in a label opens a gnuplot font group, so it needs a doubled
    // backslash: one for the gnuplot string, one for the label
    const std::vector<std::pair<std::string, color_array>> ways = {
        {"color(\"red\")", to_array("red")},
        {"color(\"r\")", to_array("r")},
        {"color(\"#FF8800\")", to_array("#FF8800")},
        {"color(\\\\{0, 0.7, 0.9\\\\})", {0.f, 0.f, 0.7f, 0.9f}},
        {"color(\\\\{0.5, 1, 0, 0\\\\})", {0.5f, 1.f, 0.f, 0.f}}};
    for (size_t i = 0; i < ways.size(); ++i) {
        const double row = 2. * static_cast<double>(ways.size() - i);
        plot(x, transform(wave(0), [row](double t) { return 0.8 * t + row; }))
            ->line_width(3)
            .color(ways[i].second);
        // Each label says what the color of the line at its right is, so it is
        // black whatever the line is, and of the size of the labels of the
        // other pictures
        text(-0.4, row, ways[i].first)
            ->alignment(labels::alignment::right)
            .font_size(13)
            .color("black");
    }
    // gnuplot drops a text outside the limits, so they leave room for the
    // labels at the left of the lines, and no axis line runs through them
    xlim({-4, 11});
    ylim({0.5, 11.5});
    axis(off);
    gca()->position({0.02f, 0.05f, 0.96f, 0.9f});
    ways_figure->save(dir + "/color-ways.svg");

    // The transparent line is in the picture of the section of transparency
    auto f = figure(true);
    f->size(640, 420);
    subplot(1, 2, 0);
    default_order();
    title("Default color order");
    gca()->font_size(13);
    subplot(1, 2, 1);
    own_order();
    title("Own color order");
    gca()->font_size(13);
    page_pictures::axes_top();
    f->save(dir + "/colors.svg");

    // The half-transparent line over the opaque one of the section of
    // transparency
    auto lines = figure(true);
    lines->size(560, 420);
    transparent_line();
    page_pictures::readable(10.f);
    lines->save(dir + "/transparency.svg");

    // The faces of a surface with and without the alpha of the page, as a PNG
    // as the other surface pictures of the guide are
    auto faces = figure(true);
    faces->size(640, 420);
    const auto [px, py, pz] = peaks(20);
    subplot(1, 2, 0);
    surf(px, py, pz);
    gca()->font_size(13);
    subplot(1, 2, 1);
    transparent_surface();
    gca()->font_size(13);
    // Gnuplot ties the title of a 3D plot to its box, so the title of a surface
    // stays over the peak whatever the axes do: the page says which side is
    // which, and the axes take the room of the title
    page_pictures::axes_top(.94f);
    faces->save(dir + "/face-alpha.png");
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
