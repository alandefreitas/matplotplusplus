// The code of docs/src/user/appearance/lines-and-markers.md
#include "pictures.h"

#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 10, 11);
static const vector<double> y =
    transform(x, [](double t) { return sin(t); });

void line_spec_string() {
    // --8<-- [start:spec]
    plot(x, y, "--or");
    // --8<-- [end:spec]
}

void properties() {
    // --8<-- [start:properties]
    auto p = plot(x, y, "-o");
    p->line_width(3);
    p->marker_size(12);
    p->marker_color("black");
    p->marker_face_color("yellow");
    // --8<-- [end:properties]
}

// One row for each style string, with the string at the left
static void style_rows(const vector<std::string> &specs,
                       const std::string &name) {
    hold(on);
    for (size_t i = 0; i < specs.size(); ++i) {
        const double row = static_cast<double>(specs.size() - i);
        plot(vector<double>{1, 2, 3}, vector<double>{row, row, row},
             std::string_view(specs[i]))
            ->line_width(2)
            .marker_size(9);
        // "^" is markup in a text, so it needs backslashes
        const std::string label = specs[i] == "^" ? "\\\\^" : specs[i];
        text(0.8, row, "\"" + label + "\"")
            ->alignment(labels::alignment::right);
    }
    xlim({0, 3.3});
    ylim({0, static_cast<double>(specs.size() + 1)});
    xticks({});
    yticks({});
    title(name);
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    // The dashed red line with circles of the first example of the page
    auto string_line = figure(true);
    string_line->size(560, 420);
    line_spec_string();
    page_pictures::readable();
    string_line->save(dir + "/line-spec-string.svg");

    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 3, 0);
    style_rows({"-", "--", ":", "-."}, "Lines");
    subplot(1, 3, 1);
    style_rows(
        {"+", "o", "*", ".", "x", "s", "d", "^", "v", ">", "<", "p", "h", "of"},
        "Markers");
    subplot(1, 3, 2);
    style_rows({"k", "r", "g", "b", "c", "m", "y"}, "Colors");
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/line-specs.svg");

    auto g = figure(true);
    g->size(900, 420);
    subplot(1, 2, 0);
    plot(x, y, "-o");
    title("Default");
    subplot(1, 2, 1);
    properties();
    title("With properties");
    page_pictures::readable();
    page_pictures::axes_top();
    g->save(dir + "/line-properties.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    line_spec_string();
    properties();
    // The page says that a color name is read letter by letter
    auto p = plot(x, y, "red");
    if (p->line_spec().line_style() != line_spec::line_style::none ||
        p->line_spec().marker_style() != line_spec::marker_style::diamond) {
        std::cerr << "\"red\" should be red diamonds with no line\n";
        return 1;
    }
    // and that a string with only a color keeps the line
    if (plot(x, y, "r")->line_spec().line_style() !=
        line_spec::line_style::solid_line) {
        std::cerr << "\"r\" should be a red line\n";
        return 1;
    }
}
