#include "recorder.h"
#include <cmath>
#include <functional>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace matplot;
using v1 = std::vector<double>;
using v2 = std::vector<v1>;

const v1 x = {1, 2, 3};
const v1 y = {2, 4, 3};
const v2 powers = {{1, 10, 100}, {1000, 10000, 100000}};

// The commands of one figure
std::string
commands(const std::function<void(axes_handle)> &setup,
         const std::shared_ptr<recorder> &r = std::make_shared<recorder>()) {
    auto f = figure(true);
    f->backend(r);
    setup(f->current_axes());
    r->commands.clear();
    f->draw();
    return r->commands;
}

// The number after a text, such as "set rmargin at screen "
double number_after(const std::string &text, const std::string &before) {
    const size_t at = text.find(before);
    return at == std::string::npos ? std::nan("")
                                   : std::stod(text.substr(at + before.size()));
}

template <class F> bool is_invalid(const F &call) {
    try {
        call();
    } catch (const std::invalid_argument &) {
        return true;
    }
    return false;
}

void colors() {
    check(is_invalid([] { to_array("gren"); }), "a wrong color name");
    check(is_invalid([] { to_array("#12"); }), "a wrong hex color");
    for (int i = 0; i < 256; ++i) {
        const color_array color = {0.f, i / 255.f, 0.f, 0.f};
        const std::string text = to_string(color);
        check(to_string(to_array(text)) == text, "the same color again", text);
    }
    auto f = figure(true);
    f->color("#DBE7F3");
    check(std::lround(f->color()[3] * 255) == 0xF3, "hex figure color");
}

void legends() {
    const auto rmargin = [](bool inside, legend::horizontal_alignment where) {
        const auto drawn = commands([&](axes_handle ax) {
            ax->plot(x, y);
            auto l = ::matplot::legend(ax, {"one"});
            l->inside(inside);
            l->horizontal_location(where);
        });
        return number_after(drawn, "set rmargin at screen ");
    };
    using side = legend::horizontal_alignment;
    check(rmargin(false, side::right) < rmargin(true, side::right),
          "room for a legend at the right");
    check(rmargin(false, side::left) == rmargin(true, side::left),
          "no room at the right for a legend at the left");

    // One name is not a boolean
    auto f = figure(true);
    auto ax = f->current_axes();
    ax->plot(x, y);
    check(::matplot::legend(ax, {"one"})->strings().size() == 1, "{name}");
    check(::matplot::legend({"one"})->strings().size() == 1, "current {name}");
    check(::matplot::legend(ax, "two")->strings().front() == "two", "name");
    check(::matplot::legend("two")->strings().size() == 1, "current name");
    check(::matplot::legend({})->strings().empty(), "no names");
    check(!::matplot::legend(false)->visible(), "hidden legend");
    // 0 is also a null pointer to a name
    check(::matplot::legend(1)->visible() && !::matplot::legend(0)->visible(),
          "legend(0)");
    check(::matplot::legend(ax, 1)->visible() &&
              !::matplot::legend(ax, 0)->visible(),
          "legend(ax, 0)");
}

void axes_settings() {
    const auto log_bar = [](axes_handle ax) {
        ax->imagesc(powers);
        ax->color_box(true);
        ax->color_box_log_scale(true);
    };
    check(contains(commands(log_bar), "set logscale cb"), "log color bar");
    check(!contains(commands([](axes_handle ax) { ax->imagesc(powers); }),
                    "set logscale cb"),
          "linear color bar");
    check(contains(commands([](axes_handle ax) {
                       ax->imagesc(powers);
                       ax->color_box(false);
                       ax->color_box_range(0, 7);
                   }),
                   "set cbrange [0.000000:7.000000]"),
          "color range without a color bar");

    // The grid of a log scale, after a draw with it
    const std::string no_grid = commands([](axes_handle ax) {
        ax->loglog(x, y);
        ax->grid(true);
        ax->draw();
        ax->grid(false);
    });
    check(!contains(no_grid, "set grid mxtics"), "no minor grid", no_grid);

    // A unit has the same length in both axes, also under a figure title
    for (const bool title : {false, true}) {
        const std::string circle = commands([&](axes_handle ax) {
            ax->plot(v1{-1, 0, 1, 0}, v1{0, 1, 0, -1});
            ax->axis(equal);
            if (title) {
                ax->parent()->title("Title");
            }
        });
        const double width =
            560 * (number_after(circle, "set rmargin at screen ") -
                   number_after(circle, "set lmargin at screen "));
        const double height =
            420 * (number_after(circle, "set tmargin at screen ") -
                   number_after(circle, "set bmargin at screen "));
        const double x_length = -2 * number_after(circle, "set xrange [");
        const double y_length = -2 * number_after(circle, "set yrange [");
        check(std::abs(width / x_length - height / y_length) < 1.,
              "round circle",
              std::to_string(width / x_length) + " and " +
                  std::to_string(height / y_length));
    }

    // Limits after axis(equal) stay
    check(contains(commands([](axes_handle ax) {
                       ax->plot(x, y);
                       ax->axis(equal);
                       ax->xlim({5, 8});
                   }),
                   "set xrange [5.000000:8.000000]"),
          "limits after axis(equal)");
}

void objects() {
    // Hidden objects leave the plot, and the other ones stay
    const std::string hidden = commands([](axes_handle ax) {
        ax->hold(true);
        ax->bar(y)->visible(false);
        ax->plot(x, y);
        ax->hist(y)->visible(false);
        ax->text(1, 2, "hidden")->visible(false);
    });
    check(contains(hidden, "with line ") && !contains(hidden, "with boxes") &&
              !contains(hidden, "hidden"),
          "hidden objects", hidden);
    check(contains(commands([](axes_handle ax) {
                       ax->surf(powers, powers, powers)->visible(false);
                   }),
                   "splot 2 with lines"),
          "axes with only a hidden surface");

    // Markers without a point type in gnuplot
    const auto marker = [](const std::string &spec) {
        return commands([&](axes_handle ax) { ax->plot(x, y, spec); });
    };
    check(contains(marker("->"), "\"▷\""), "right triangle", marker("->"));
    check(contains(marker("-<f"), "\"◀\""), "filled left triangle",
          marker("-<f"));
    check(contains(marker("h"), "\"✡\""), "hexagram", marker("h"));
    check(contains(commands([](axes_handle ax) {
                       auto l = ax->plot(x, y);
                       l->line_spec().marker_style(
                           line_spec::marker_style::custom);
                       l->line_spec().custom_marker("@");
                   }),
                   "\"@\""),
          "custom marker");

    // The band above the last level has the color of that level
    check(!contains(commands([](axes_handle ax) {
                        auto [X, Y] = meshgrid(linspace(-3, 3, 30));
                        auto Z = transform(X, Y, [](double x1, double x2) {
                            return x1 * x1 + x2 * x2;
                        });
                        ax->contourf(X, Y, Z, std::vector<double>{2, 4, 6});
                    }),
                    "e+250"),
          "filled contour with values above the last level");

    // The text of the axes follows the font size of the figure
    commands([](axes_handle ax) {
        ax->parent()->font_size(20);
        check(ax->font_size() == 20.f && ax->x_axis().label_font_size() == 22.f,
              "axes with the font size of the figure");
        ax->font_size(30);
        ax->x_axis().label_font_size(8);
        check(ax->font_size() == 30.f && ax->x_axis().label_font_size() == 8.f,
              "axes with their own font size");
    });

    // With automatic levels, a valley and a hill use different colors for each
    // band: the background and the rings around it never share one
    {
        auto [X, Y] = meshgrid(linspace(-3, 3, 40));
        auto Z = transform(X, Y, [](double x1, double x2) {
            return 4 + 4 * std::exp(-std::pow(x1 + 1.5, 2) - x2 * x2) -
                   4 * std::exp(-std::pow(x1 - 1.5, 2) - x2 * x2);
        });
        auto f = matplot::figure_no_backend(true);
        auto c = f->current_axes()->contourf(X, Y, Z);
        std::istringstream data(c->data_string());
        std::set<double> bands;
        std::string line;
        while (std::getline(data, line)) {
            std::istringstream row(line);
            double x1 = 0, x2 = 0, z = 0;
            if (row >> x1 >> x2 >> z) {
                bands.insert(z);
            }
        }
        // one color for each region between, below and above the levels
        check(bands.size() == c->levels().size() + 1,
              "bands of a contour with automatic levels: " +
                  std::to_string(bands.size()) + " and " +
                  std::to_string(c->levels().size()) + " levels");
    }

    // Copied axes follow the font size of the new figure
    {
        auto original = matplot::figure_no_backend(true);
        original->font_size(14);
        auto axes = original->current_axes();
        axes->plot(y);
        axes->legend({"data"});
        auto target = matplot::figure_no_backend(true);
        target->font_size(20);
        auto copy = axes->copy(target);
        original.reset();
        axes.reset();
        check(copy->font_size() == 20.f &&
                  copy->x_axis().label_font_size() == 22.f &&
                  copy->legend()->font_size() == 22.f,
              "font size of copied axes");
    }

    // The region below the first level is empty, and a valley and a hill have
    // the same colors
    {
        const std::string valley = commands([](axes_handle ax) {
            auto [X, Y] = meshgrid(linspace(-3, 3, 30));
            auto Z = transform(
                X, Y, [](double x1, double x2) { return x1 * x1 + x2 * x2; });
            ax->contourf(X, Y, Z, std::vector<double>{2, 4, 6});
        });
        check(contains(valley, "filledcurve") &&
                  contains(valley, "linecolor rgb"),
              "empty region of a filled contour");
    }

    // The areas have the order of the rows
    commands([](axes_handle ax) {
        auto areas = ax->area({{1., 2.}, {3., 4.}, {5., 6.}});
        check(areas.size() == 3 && areas[0]->y_data()[0] == 1. &&
                  areas[2]->y_data()[0] == 5.,
              "order of the areas");
    });

    // The transparency of files other than SVG comes from the fill style
    check(contains(commands([](axes_handle ax) {
                       ax->bar(y)->face_color({0.25f, 1.f, 0.f, 0.f});
                   }),
                   "transparent solid 0.75"),
          "transparent bars");
    check(contains(commands([](axes_handle ax) { ax->hist(y); }),
                   "transparent solid 0.6"),
          "transparent histogram");
    check(contains(commands([](axes_handle ax) { ax->bar(y); }),
                   "transparent solid 1 "),
          "opaque bars");

    check(contains(commands([](axes_handle ax) {
                       ax->bar(y)->edge_style(line_spec("--"));
                   }),
                   "dashtype '--'"),
          "dashed edges of bars");

    // A missing value leaves a gap in the area
    const std::string gap =
        commands([](axes_handle ax) { ax->area(x, v1{1, std::nan(""), 2}); });
    check(!contains(gap, "nan"), "area with a missing value", gap);

    // A line spec from another object still redraws its new owner
    auto f = figure(false);
    auto r = std::make_shared<recorder>();
    f->backend(r);
    auto ax = f->current_axes();
    ax->hold(true);
    auto a = ax->plot(x, y);
    auto b = ax->plot(y, x);
    a->line_spec(b->line_spec());
    r->commands.clear();
    a->line_spec().line_width(7);
    check(contains(r->commands, "linewidth 7"), "redraw after a copy");
}

void uneven_data() {
    const v2 uneven = {{1, 2}, {}};
    const v2 even = {{1, 2}, {1, 2}};
    auto ax = figure(true)->current_axes();
    check(is_invalid([&] { ax->contour(even, even, uneven); }), "contour");
    check(is_invalid([&] { ax->surf(even, even, uneven); }), "surf");
    check(is_invalid([&] {
              commands([&](axes_handle a) { a->parallelplot(uneven); });
          }),
          "parallelplot");
    check(is_invalid([&] {
              commands([&](axes_handle a) { a->hist(v1{1, 2}, v1{1}); });
          }),
          "one bin edge");
    check(is_invalid([&] {
              commands([&](axes_handle a) { a->hist(v1{})->values({1, 2}); });
          }),
          "histogram values without edges");
}

bool has(const std::string &text, const std::string &part) {
    return text.find(part) != std::string::npos;
}

// Settings that were stored and never drawn
void settings_that_draw() {
    const auto bars_of = [](bool vertical) {
        return commands([&](axes_handle ax) {
            ax->bar(v1{3, 7})->vertical_orientation(vertical);
        });
    };
    check(has(bars_of(true), "with boxes ") &&
              has(bars_of(false), "with boxxyerror ") &&
              has(bars_of(false), "0 2 0 7 1.5"),
          "horizontal bars");
    check(has(bars_of(false), "set yrange [0.000000:3.000000]") &&
              has(bars_of(false), "set ytics (\"1\" 1") &&
              has(bars_of(false), "set xtics "),
          "axes of horizontal bars");
    const std::string two = commands([](axes_handle ax) {
        ax->hold(true);
        ax->bar(v1{3, 7})->vertical_orientation(false);
        ax->bar(v1{1, 2})->vertical_orientation(false);
    });
    check(has(two, "set yrange [0.000000:3.000000]"),
          "axes of two horizontal bars");

    const std::string counts = commands([](axes_handle ax) {
        ax->hist(v1{1, 1}, v1{0, 1, 2})->bin_counts({5, 9}).line_width(4);
    });
    check(has(counts, "0.5 5 1") && has(counts, "1.5 9 1") &&
              has(counts, "linewidth 4"),
          "bin counts and line width");
    check(is_invalid([] {
              commands([](axes_handle ax) {
                  ax->hist(v1{1, 1}, v1{0, 1, 2})->bin_counts({5});
              });
          }),
          "one bin count for two bins");
    check(has(commands([](axes_handle ax) {
                  ax->hist(v1{1, 1}, v1{0, 1, 2})->vertical_orientation(false);
              }),
              "with boxxyerror"),
          "horizontal histogram");

    const std::string lines = commands([](axes_handle ax) {
        ax->parallelplot(v2{{1, 2}, {2, 1}})->line_widths({3, 7});
    });
    check(has(lines, "linewidth 3") && has(lines, "linewidth 7"),
          "widths of parallel lines");

    const auto vectors_with = [](const std::function<void(vectors_handle)> &f) {
        return commands([&](axes_handle ax) {
            f(ax->quiver(v1{1, 2}, v1{3, 4}, v1{1, 1}, v1{1, 1}, 0.));
        });
    };
    check(has(vectors_with([](vectors_handle q) { q->impulse(true); }),
              "with vectors nohead"),
          "vectors without heads");
    check(has(vectors_with([](vectors_handle q) { q->fill(true); }),
              "with vectors filled"),
          "vectors with filled heads");
    const std::string markers = vectors_with([](vectors_handle q) {
        q->line_style("-o").marker_indices({1});
        q->marker_size(v1{12, 24}).marker_colors({5, 6});
    });
    check(has(markers, "with points") && has(markers, "pointsize variable") &&
              has(markers, "linecolor palette") && has(markers, "2  4  4  6"),
          "markers of vectors");

    struct with_fonts : recorder {
        bool supports_fonts() override { return true; }
    };
    const std::string text = commands(
        [](axes_handle ax) {
            ax->plot(v1{1, 2});
            ax->font_weight("bold");
            ax->legend({"one"});
            ax->legend()->font_angle("italic");
        },
        std::make_shared<with_fonts>());
    check(has(text, ":Bold,") && has(text, "title \"{/:Italic one}\""),
          "bold ticks and italic legend");

    const std::string styles = commands([](axes_handle ax) {
        ax->colororder(std::vector<std::string>{"red"});
        ax->line_style_order("-|--");
        ax->hold(true);
        ax->plot(v1{1, 2});
        ax->plot(v1{1, 2});
        ax->plot(v1{1, 2}, ":");
        ax->plot(v1{1, 2}, "-");
    });
    const size_t dashed = styles.find("dashtype '--'");
    check(dashed != std::string::npos && has(styles, "dashtype '.'") &&
              styles.find("dashtype '--'", dashed + 1) == std::string::npos,
          "line style order");

    auto f = figure(true);
    f->backend(std::make_shared<recorder>());
    auto big = f->current_axes();
    auto small = f->add_axes({0.6f, 0.6f, 0.2f, 0.2f});
    check(f->current_axes() == small, "last axes are the current ones");
    small->handle_visibility(false);
    check(f->current_axes() == big, "hidden axes are not the current ones");

    auto ax = f->current_axes();
    grid(ax, matplot::minor);
    const bool shown = ax->minor_grid();
    grid(ax, matplot::minor);
    check(shown && !ax->minor_grid(), "minor grid");
}

// A chart with many bars has automatic ticks, but its labels still show
void bar_labels() {
    const std::vector<double> y(16, 1.);
    std::vector<std::string> names;
    for (size_t i = 0; i < y.size(); ++i) {
        names.emplace_back("bar " + std::to_string(i + 1));
    }

    const auto first = [&](const std::string &axis) {
        return "set " + axis + "tics (\"bar 1\" 1";
    };
    const auto vertical = commands([&](axes_handle ax) {
        ax->bar(y);
        ax->xticklabels(names);
    });
    check(contains(vertical, first("x")) &&
              contains(vertical, "\"bar 16\" 16)"),
          "labels of vertical bars", vertical);
    const auto horizontal = commands([&](axes_handle ax) {
        ax->bar(y)->vertical_orientation(false);
        ax->yticklabels(names);
    });
    check(contains(horizontal, first("y")) &&
              contains(horizontal, "\"bar 16\" 16)"),
          "labels of horizontal bars", horizontal);
    const auto with_x = commands([&](axes_handle ax) {
        ax->bar(iota(10., 10., 160.), {y, y});
        ax->xticklabels({"a", "b"});
    });
    check(contains(with_x, "set xtics (\"a\" 10, \"b\" 20)"),
          "labels of groups of bars", with_x);
    const auto chosen = commands([&](axes_handle ax) {
        ax->bar(y);
        ax->xticks({4., 8.});
        ax->xticklabels({"a", "b"});
    });
    check(contains(chosen, "set xtics (\"a\" 4, \"b\" 8)"),
          "labels at chosen ticks", chosen);
    const auto unlabeled = commands([&](axes_handle ax) { ax->bar(y); });
    check(!contains(unlabeled, "set xtics ("), "automatic ticks", unlabeled);
}

// The part of a line inside the axes shows even if both of its ends are out
void line_through_axes() {
    const auto drawn = commands([](axes_handle ax) {
        ax->plot({0., 10.}, {0., 10.});
        ax->xlim({4., 6.});
    });
    check(contains(drawn, "set clip two"), "line through the axes", drawn);
}

// Text and legends use the font of the axes. Files that gnuplot draws with
// libgd do not name Helvetica, because their text would be missing.
void font_names() {
    const auto f = std::make_shared<figure_type>();
    f->quiet_mode(true);
    const auto r = std::make_shared<recorder>(true);
    f->backend(r);
    const auto ax = f->current_axes();
    ax->hold(true);
    ax->plot({1., 2., 3.});
    ax->text(1., 2., "word");
    f->title("Title");
    const auto saved = [&](const std::string &format) {
        r->commands.clear();
        f->save("file", format);
        return r->commands;
    };
    const auto cairo = saved("pngcairo");
    check(contains(cairo, "with labels") &&
              contains(cairo, "font \"Helvetica,"),
          "Helvetica in cairo", cairo);
    r->fonts(false);
    for (const std::string format : {"jpeg", "gif", "png"}) {
        const auto drawn = saved(format);
        check(contains(drawn, "font \",") && contains(drawn, "font ',") &&
                  !contains(drawn, "Helvetica"),
              "no Helvetica in " + format, drawn);
    }
    r->fonts(true);
    ax->font("Hack");
    ::matplot::legend(ax, {"line"});
    const auto hack = saved("jpeg");
    check(contains(hack, "set key on font \"Hack,"), "font of legend", hack);
    r->fonts(false);
    const auto text = saved("jpeg");
    check(contains(text, "font \"Hack,"), "font of text", text);
}

void closed_figures() {
    const auto first = figure_no_backend(true);
    auto second = figure_no_backend(true);
    const auto r = std::make_shared<recorder>();
    second->backend(r);
    const std::weak_ptr<figure_type> life = second;
    const auto position = second->position();
    ::matplot::close(second);
    check(r.use_count() == 1 && !second->backend(), "backend of closed figure");
    check(gcf() == first, "current figure after another one closes");
    check(second->position() == position, "position of a closed figure");
    second.reset();
    check(life.expired(), "a closed figure is not kept");

    ::matplot::close(nullptr);
    check(gcf() == first, "no figure to close");
    ::matplot::close();
    // a new figure gets the lowest number that is free
    check(figure_no_backend(true)->number() == first->number(),
          "the current figure closes");
    ::matplot::close();
}

int main() {
    settings_that_draw();
    colors();
    legends();
    axes_settings();
    objects();
    uneven_data();
    bar_labels();
    line_through_axes();
    closed_figures();
    font_names();
    return failures;
}
