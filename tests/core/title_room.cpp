#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include <matplot/matplot.h>

#include "recorder.h"

namespace {
    // Bottom and top of the axes, in fractions of the height of the figure
    struct vertical_range {
        double bottom;
        double top;
        double height() const { return top - bottom; }
    };

    bool close(double a, double b) { return std::abs(a - b) < 1e-3; }

    std::vector<vertical_range> vertical_ranges(const std::string &commands) {
        auto values = [&](const std::string &key) {
            std::vector<double> result;
            for (size_t i = commands.find(key); i != std::string::npos;
                 i = commands.find(key, i + 1)) {
                result.emplace_back(std::stod(commands.substr(i + key.size())));
            }
            return result;
        };
        const auto bottoms = values("set bmargin at screen ");
        const auto tops = values("set tmargin at screen ");
        std::vector<vertical_range> result;
        for (size_t i = 0; i < std::min(bottoms.size(), tops.size()); ++i) {
            result.push_back({bottoms[i], tops[i]});
        }
        return result;
    }
} // namespace

int main() {
    using namespace matplot;

    const std::vector<double> v = {1, 5, 2, 4};
    auto f = figure(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);
    auto draw = [&] {
        r->commands.clear();
        f->draw();
        return vertical_ranges(r->commands);
    };
    auto grid = [&](size_t rows, size_t cols) {
        f->tiledlayout(1, 1);
        std::vector<axes_handle> axes;
        for (size_t i = 0; i < rows * cols; ++i) {
            axes.emplace_back(f->add_subplot(rows, cols, i));
            axes.back()->plot(v);
        }
        return axes;
    };
    // text below and above the axes, in pixels
    const double pixels = 420.;
    constexpr double ticks = 15.;
    constexpr double label = 15.;
    constexpr double title = 20.;

    // subplots with no title keep their place
    auto axes = grid(3, 2);
    const auto plain = draw();
    check(plain.size() == 6, "six subplots", r->commands);
    axes[0]->title("First row");
    axes[1]->title("First row");
    const auto first_row = draw();
    for (size_t i = 0; i < 6; ++i) {
        check(close(first_row[i].bottom, plain[i].bottom) &&
                  close(first_row[i].top, plain[i].top),
              "titles with room above them", r->commands);
    }

    // one title in the second row makes all the rows shorter
    axes[2]->title("Second row");
    const auto one_title = draw();
    for (size_t i = 0; i < 6; ++i) {
        const vertical_range &b = one_title[i];
        check(close(b.height(), one_title[0].height()), "rows of the same size",
              r->commands);
        check(b.height() < plain[i].height() &&
                  b.height() > .6 * plain[i].height(),
              "height of a row", r->commands);
        check(close(b.bottom, one_title[i - i % 2].bottom), "aligned subplots",
              r->commands);
    }
    check(close(one_title[0].top, plain[0].top), "top of the first row");
    check(close(one_title[4].bottom, plain[4].bottom),
          "bottom of the last row");
    for (size_t i = 2; i < 6; ++i) {
        const double gap =
            (one_title[i - 2].bottom - one_title[i].top) * pixels;
        check(gap > ticks + title, "room for a title", std::to_string(gap));
    }

    // the labels of the row above need more room
    axes[0]->xlabel("Time");
    const auto with_label = draw();
    const double gap = (with_label[0].bottom - with_label[2].top) * pixels;
    check(gap > ticks + label + title, "room for a title below a label",
          std::to_string(gap));

    // a second line also does
    axes[2]->title("Second row\nSecond line");
    const auto two_lines = draw();
    check((two_lines[0].bottom - two_lines[2].top) * pixels >
              ticks + label + 2 * title,
          "room for a title with two lines", r->commands);

    // rows that are very short do not disappear
    for (const auto &ax : grid(12, 1)) {
        ax->title("Title");
        ax->xlabel("Time");
    }
    for (const vertical_range &b : draw()) {
        check(b.height() > 0., "height of a short row", r->commands);
    }

    // a subplot can take more than one row
    f->tiledlayout(1, 1);
    f->add_subplot(2, 2, 0)->plot(v);
    auto below = f->add_subplot(2, 2, 2);
    below->plot(v);
    auto tall = f->add_subplot(1, 2, 1);
    tall->plot(v);
    const auto plain_tall = draw();
    below->title("Title");
    const auto titled_tall = draw();
    check(close(titled_tall[2].bottom, plain_tall[2].bottom) &&
              close(titled_tall[2].top, plain_tall[2].top),
          "subplot with two rows", r->commands);
    check((titled_tall[0].bottom - titled_tall[1].top) * pixels > ticks + title,
          "title beside a subplot with two rows", r->commands);

    // axes inside other axes are not a row
    f->tiledlayout(1, 1);
    f->add_axes({.1f, .1f, .8f, .8f})->plot(v);
    auto low = f->add_axes({.5f, .2f, .2f, .2f});
    low->plot(v);
    f->add_axes({.5f, .45f, .2f, .2f})->plot(v);
    const auto plain_inside = draw();
    low->title("Title");
    const auto titled_inside = draw();
    for (size_t i = 0; i < 3; ++i) {
        check(close(titled_inside[i].bottom, plain_inside[i].bottom) &&
                  close(titled_inside[i].top, plain_inside[i].top),
              "axes inside other axes", r->commands);
    }

    return failures;
}
