#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "recorder.h"

using v1 = std::vector<double>;
using v2 = std::vector<std::vector<double>>;
using v2c = std::vector<std::vector<unsigned char>>;
using edges = std::vector<std::pair<size_t, size_t>>;

// Where the empty call goes in the figure
enum class layout { alone, subplot, same_axes };

// A plot with data, on a grid when the empty call makes its axes
// three-dimensional: Gnuplot draws the contours of a mesh or a surface on the
// data of the axes, and a line is not a grid
void plot_companion(matplot::axes_handle ax, bool three_dimensional) {
    if (three_dimensional) {
        ax->surf(v2{{0, 1}, {0, 1}}, v2{{0, 0}, {1, 1}}, v2{{1, 2}, {3, 4}});
    } else {
        ax->plot(v1{1, 2, 3}, v1{1, 4, 9});
    }
}

// The commands of a figure with one empty call, and then a line with data in
// the other subplot or in the same axes
std::string commands_of(const std::function<void(matplot::axes_handle)> &call,
                        layout where) {
    auto f = matplot::figure_no_backend(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    switch (where) {
    case layout::alone:
        call(f->current_axes());
        break;
    case layout::subplot:
        call(matplot::subplot(f, 1, 2, 0));
        matplot::subplot(f, 1, 2, 1)->plot(v1{1, 2, 3}, v1{1, 4, 9});
        break;
    case layout::same_axes: {
        auto ax = f->current_axes();
        call(ax);
        ax->hold(matplot::on);
        plot_companion(ax, ax->is_3d());
        break;
    }
    }
    f->draw();
    return backend->commands;
}

// True when the empty call leaves its axes three-dimensional
bool makes_3d(const std::function<void(matplot::axes_handle)> &call) {
    auto f = matplot::figure_no_backend(true);
    auto ax = f->current_axes();
    call(ax);
    return ax->is_3d();
}

// The values of the last data block of a subplot, which are the data of the
// plot drawn after the empty call, or an empty string when the block or the
// command that reads it is missing
std::string line_values(const std::string &commands, size_t subplot) {
    const std::string prefix = "$data_" + std::to_string(subplot) + "_";
    std::string values;
    size_t position = 0;
    while (position < commands.size()) {
        const size_t found = commands.find(prefix, position);
        if (found == std::string::npos) {
            break;
        }
        const size_t digits = commands.find_first_not_of(
            "0123456789", found + prefix.size());
        if (digits == std::string::npos ||
            commands.compare(digits, 8, " << EOD\n") != 0) {
            position = found + prefix.size();
            continue;
        }
        const std::string name = commands.substr(found, digits - found);
        const size_t begin = digits + 8;
        // The line that ends the block holds "EOD", indented by the object
        const size_t terminator = commands.find("EOD", begin);
        if (terminator == std::string::npos) {
            break;
        }
        const size_t newline = commands.rfind('\n', terminator);
        const size_t end =
            newline == std::string::npos ? terminator : newline + 1;
        if (commands.find(name, end) != std::string::npos) {
            values = commands.substr(begin, end - begin);
        }
        position = end;
    }
    return values;
}

// The values of the plot with data in a figure of its own
std::string reference_data(bool three_dimensional) {
    auto f = matplot::figure_no_backend(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    plot_companion(f->current_axes(), three_dimensional);
    f->draw();
    return line_values(backend->commands, 1);
}

std::vector<std::string> command_lines(const std::string &commands) {
    std::vector<std::string> lines;
    size_t begin = 0;
    while (begin < commands.size()) {
        const size_t end = commands.find('\n', begin);
        lines.emplace_back(commands.substr(begin, end - begin));
        if (end == std::string::npos) {
            break;
        }
        begin = end + 1;
    }
    return lines;
}

// The commands of every figure of the test, with the name of the figure, in
// the order the figures are checked. One run of gnuplot at the end of the test
// reads them all: one process for each figure of the test would take a minute.
std::vector<std::pair<std::string, std::string>> &recorded_figures() {
    static std::vector<std::pair<std::string, std::string>> figures;
    return figures;
}

// The commands of a figure without the lines that choose the terminal and the
// output: the terminal of the recorded commands would open a window
std::string portable_commands(const std::string &commands) {
    std::string portable;
    for (const std::string &line : command_lines(commands)) {
        if (line.rfind("set terminal", 0) != 0 &&
            line.rfind("set output", 0) != 0) {
            portable += line + "\n";
        }
    }
    return portable;
}

// Gnuplot runs when its version, "gnuplot 5.2 patchlevel 6", is in the output.
// The error of a shell without gnuplot holds the name gnuplot as well, so the
// test looks for the part that only a version has.
bool gnuplot_is_available() {
    return contains(matplot::run_and_get_output("gnuplot --version 2>&1"),
                    "patchlevel");
}

// The commands of a figure must not carry empty data, nor break the command
// of the other plot of the figure
void check_commands(const std::string &name, const std::string &what,
                    const std::string &commands) {
    check(!contains(commands, "nan"), name + " " + what + ": no NaN", commands);
    check(!contains(commands, "inf"), name + " " + what + ": finite", commands);
    check(!contains(commands, "plot ,"), name + " " + what + ": no empty element",
          commands);
    check(!contains(commands, "splot \n"),
          name + " " + what + ": no empty splot", commands);
    check(!contains(commands, "'-'"),
          name + " " + what + ": no inline data left", commands);
    recorded_figures().emplace_back(name + " " + what,
                                    portable_commands(commands));
}

// Gnuplot must accept the commands of every figure of the test. A line with
// the name of a figure comes before its commands, and the line number of an
// error points back at the figure that caused it. Both files go to the
// temporary directory, so that no run of the test leaves anything behind.
void check_gnuplot_errors() {
    const std::vector<std::pair<std::string, std::string>> &figures =
        recorded_figures();
    if (figures.empty() || !gnuplot_is_available()) {
        return;
    }
    const std::filesystem::path script =
        std::filesystem::temp_directory_path() / "matplot_empty_data.gp";
    const std::filesystem::path output =
        std::filesystem::temp_directory_path() / "matplot_empty_data.txt";
    // The line of the script where the commands of each figure begin, and the
    // name of the figure
    std::vector<std::pair<size_t, std::string>> beginnings;
    std::string text;
    for (const auto &[name, commands] : figures) {
        beginnings.emplace_back(std::count(text.begin(), text.end(), '\n') + 1,
                                name);
        text += "# " + name + "\n";
        text += "reset\n";
        text += "unset multiplot\n";
        text += "set terminal dumb\n";
        text += "set output \"" + output.string() + "\"\n";
        text += commands;
    }
    text += "unset output\n";
    {
        std::ofstream out(script);
        out << text;
    }
    const std::string errors =
        matplot::run_and_get_output("gnuplot \"" + script.string() + "\" 2>&1");
    std::filesystem::remove(script);
    std::filesystem::remove(output);
    // The errors of gnuplot, under the name of the figure whose commands come
    // before the line of the error
    std::map<std::string, std::string> by_figure;
    std::string unattributed;
    size_t begin = 0;
    while (begin < errors.size()) {
        const size_t end = errors.find('\n', begin);
        const std::string error = errors.substr(begin, end - begin);
        const bool last = end == std::string::npos;
        if (!last) {
            begin = end + 1;
        }
        if (error.empty()) {
            if (last) {
                break;
            }
            continue;
        }
        size_t line = 0;
        if (const size_t at = error.find("line "); at != std::string::npos) {
            line = std::strtoul(error.c_str() + at + 5, nullptr, 10);
        }
        std::string *where = &unattributed;
        for (const auto &[first, name] : beginnings) {
            if (line != 0 && first <= line) {
                where = &by_figure[name];
            }
        }
        *where += error + "\n";
        if (last) {
            break;
        }
    }
    for (const auto &[name, figure_errors] : by_figure) {
        check(figure_errors.empty(), name + ": no gnuplot error",
              figure_errors);
    }
    check(unattributed.empty(), "gnuplot: no error of its own", unattributed);
}

// A call with empty data draws an empty plot: it neither crashes, nor sends
// NaN or infinite values, nor leaves the other plot of the figure incomplete
void empty_call(const std::string &name,
                const std::function<void(matplot::axes_handle)> &call) {
    const std::string alone = commands_of(call, layout::alone);
    const std::string subplot = commands_of(call, layout::subplot);
    const std::string same_axes = commands_of(call, layout::same_axes);
    check_commands(name, "alone", alone);
    check_commands(name, "in a subplot", subplot);
    check_commands(name, "after another plot", same_axes);
    check(line_values(subplot, 2) == reference_data(false),
          name + " in a subplot: the other plot is complete",
          line_values(subplot, 2));
    check(line_values(same_axes, 1) == reference_data(makes_3d(call)),
          name + " after another plot: the other plot is complete",
          line_values(same_axes, 1));
}

// plotmatrix draws its own grid of subplots of the figure
void check_empty_plotmatrix(const std::string &name, const v2 &X) {
    auto f = matplot::figure_no_backend(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    f->plotmatrix(X);
    f->draw();
    check_commands(name, "alone", backend->commands);
}

// The bins of a histogram with its own edges exist without values: the figure
// draws them, and its axis covers the edges of 0 to 2
void check_hist_with_edges() {
    const std::string no_values = commands_of(
        [](matplot::axes_handle ax) { ax->hist(v1{}, v1{0, 1, 2}); },
        layout::alone);
    check(!contains(no_values, "plot 2 with lines"),
          "hist with edges and no values: the bins are drawn", no_values);
    check(contains(line_values(no_values, 1), "0.5 0"),
          "hist with edges and no values: the first bin at 0.5",
          line_values(no_values, 1));
    check(contains(line_values(no_values, 1), "1.5 0"),
          "hist with edges and no values: the last bin at 1.5",
          line_values(no_values, 1));
    const std::string later = commands_of(
        [](matplot::axes_handle ax) {
            auto h = ax->hist(v1{}, v1{0, 1, 2});
            h->values(v1{1, 2});
        },
        layout::alone);
    check(!contains(later, "plot 2 with lines") &&
              contains(line_values(later, 1), "0.5 1"),
          "hist with edges that gets values: the values reach the bins", later);
}

// There is always one bin at least, with and without values
void check_fewer_bins() {
    auto f = matplot::figure_no_backend(true);
    auto ax = f->current_axes();
    const size_t without_values = ax->hist(v1{})->fewerbins(0.1);
    check(without_values == 1, "fewer bins of an empty histogram: one bin",
          std::to_string(without_values));
    const size_t with_values = ax->hist(v1{1, 2, 3, 4})->fewerbins(1.5);
    check(with_values == 1, "fewer bins by more than all: one bin",
          std::to_string(with_values));
}

// True when the call is rejected
bool rejected(const std::function<void(matplot::axes_handle)> &call) {
    auto f = matplot::figure_no_backend(true);
    f->backend(std::make_shared<recorder>());
    try {
        call(f->current_axes());
        f->draw();
    } catch (const std::exception &) {
        return true;
    }
    return false;
}

// Data without values is empty data, but a missing argument is a mistake of
// the caller: the calls whose arguments cannot describe a plot are rejected
// instead of drawing an empty one
void check_rejected() {
    check(rejected([](matplot::axes_handle ax) {
              ax->contour(v2{{0, 1, 2}, {0, 1, 2}, {0, 1, 2}},
                          v2{{0, 0, 0}, {1, 1, 1}, {2, 2, 2}}, v2{});
          }),
          "contour with no values and the coordinates of a plot: an error", "");
    check(rejected([](matplot::axes_handle ax) { ax->hist(v1{1, 2}, v1{}); }),
          "hist with no bin edges: an error", "");
}

int main() {

    // Lines
    empty_call("plot(y)", [](auto ax) { ax->plot(v1{}); });
    empty_call("plot(x, y)", [](auto ax) { ax->plot(v1{}, v1{}); });
    empty_call("plot(x, y, spec)", [](auto ax) { ax->plot(v1{}, v1{}, "-"); });
    empty_call("plot(x, y, x2, y2)",
               [](auto ax) { ax->plot(v1{}, v1{}, v1{}, v1{}); });
    empty_call("plot3", [](auto ax) { ax->plot3(v1{}, v1{}, v1{}); });
    empty_call("plot3 matrix",
               [](auto ax) { ax->plot3(v2{{}}, v2{{}}, v2{{}}); });
    empty_call("loglog", [](auto ax) { ax->loglog(v1{}, v1{}); });
    empty_call("semilogx", [](auto ax) { ax->semilogx(v1{}, v1{}); });
    empty_call("semilogy", [](auto ax) { ax->semilogy(v1{}, v1{}); });
    empty_call("stairs", [](auto ax) { ax->stairs(v1{}, v1{}); });
    empty_call("stairs matrix", [](auto ax) { ax->stairs(v2{{}}); });
    empty_call("errorbar", [](auto ax) { ax->errorbar(v1{}, v1{}, v1{}); });
    empty_call("area", [](auto ax) { ax->area(v1{}); });
    empty_call("area(x, y)", [](auto ax) { ax->area(v1{}, v1{}); });
    empty_call("area matrix", [](auto ax) { ax->area(v2{{}}); });
    empty_call("fill", [](auto ax) { ax->fill(v1{}, v1{}); });
    empty_call("scatter", [](auto ax) { ax->scatter(v1{}, v1{}); });
    empty_call("scatter sizes", [](auto ax) { ax->scatter(v1{}, v1{}, v1{}); });
    empty_call("scatter sizes and colors",
               [](auto ax) { ax->scatter(v1{}, v1{}, v1{}, v1{}); });
    empty_call("scatter3", [](auto ax) { ax->scatter3(v1{}, v1{}, v1{}); });
    empty_call("scatter3 sizes",
               [](auto ax) { ax->scatter3(v1{}, v1{}, v1{}, v1{}); });
    empty_call("stem", [](auto ax) { ax->stem(v1{}); });
    empty_call("stem(x, y)", [](auto ax) { ax->stem(v1{}, v1{}); });
    empty_call("stem matrix", [](auto ax) { ax->stem(v2{{}}); });
    empty_call("stem3", [](auto ax) { ax->stem3(v1{}, v1{}, v1{}); });
    empty_call("boxplot", [](auto ax) { ax->boxplot(v1{}); });
    empty_call("boxplot matrix", [](auto ax) { ax->boxplot(v2{{}}); });
    empty_call("boxchart", [](auto ax) { ax->boxchart(v1{}); });
    empty_call("wordcloud", [](auto ax) { ax->wordcloud({}, v1{}); });
    empty_call("pareto", [](auto ax) { ax->pareto(v1{}); });

    // Bars and histograms
    empty_call("bar(y)", [](auto ax) { ax->bar(v1{}); });
    empty_call("bar(x, y)", [](auto ax) { ax->bar(v1{}, v1{}); });
    empty_call("bar matrix", [](auto ax) { ax->bar(v2{{}}); });
    empty_call("bar matrix empty rows", [](auto ax) { ax->bar(v2{{}, {}}); });
    empty_call("bar(x, matrix)", [](auto ax) { ax->bar(v1{}, v2{{}}); });
    empty_call("barstacked", [](auto ax) { ax->barstacked(v2{}); });
    empty_call("barstacked matrix", [](auto ax) { ax->barstacked(v2{{}}); });
    empty_call("barstacked(x, matrix)",
               [](auto ax) { ax->barstacked(v1{}, v2{}); });
    empty_call("candle", [](auto ax) { ax->candle(v1{}, v1{}, v1{}, v1{}); });
    empty_call("candle with x",
               [](auto ax) { ax->candle(v1{}, v1{}, v1{}, v1{}, v1{}); });
    empty_call("hist", [](auto ax) { ax->hist(v1{}); });
    empty_call("hist with empty edges", [](auto ax) { ax->hist(v1{}, v1{}); });
    empty_call("hist with 0 bins", [](auto ax) { ax->hist(v1{}, 0); });
    empty_call("hist2", [](auto ax) { ax->hist2(v1{}, v1{}); });
    empty_call("hist2 with a number of bins",
               [](auto ax) { ax->hist2(v1{}, v1{}, 3, 3); });
    empty_call("binscatter", [](auto ax) { ax->binscatter(v1{}, v1{}); });
    empty_call("binscatter with a number of bins",
               [](auto ax) { ax->binscatter(v1{}, v1{}, 3, 3); });
    check_hist_with_edges();
    check_fewer_bins();
    empty_call("pie", [](auto ax) { ax->pie(v1{}); });
    empty_call("pie with labels",
               [](auto ax) { ax->pie(v1{}, std::vector<std::string>{}); });

    // Matrices
    empty_call("heatmap", [](auto ax) { ax->heatmap(v2{}); });
    empty_call("heatmap empty row", [](auto ax) { ax->heatmap(v2{{}}); });
    empty_call("pcolor", [](auto ax) { ax->pcolor(v2{}); });
    empty_call("pcolor empty row", [](auto ax) { ax->pcolor(v2{{}}); });
    empty_call("image", [](auto ax) { ax->image(v2{}); });
    empty_call("image rgb", [](auto ax) { ax->image(v2{}, v2{}, v2{}); });
    empty_call("imagesc", [](auto ax) { ax->imagesc(v2{}); });
    empty_call("imshow gray", [](auto ax) { ax->imshow(v2c{}); });
    empty_call("rgbplot", [](auto ax) { ax->rgbplot(v2{}); });
    empty_call("rgbplot empty row", [](auto ax) { ax->rgbplot(v2{{}}); });
    check_empty_plotmatrix("plotmatrix", v2{});
    check_empty_plotmatrix("plotmatrix empty row", v2{{}});
    check_empty_plotmatrix("plotmatrix one empty column", v2{{1, 2}, {}});

    // Surfaces
    empty_call("surf", [](auto ax) { ax->surf(v2{}, v2{}, v2{}); });
    empty_call("surf empty row",
               [](auto ax) { ax->surf(v2{{}}, v2{{}}, v2{{}}); });
    empty_call("mesh", [](auto ax) { ax->mesh(v2{}, v2{}, v2{}); });
    empty_call("meshc", [](auto ax) { ax->meshc(v2{}, v2{}, v2{}); });
    empty_call("meshz", [](auto ax) { ax->meshz(v2{}, v2{}, v2{}); });
    empty_call("surfc", [](auto ax) { ax->surfc(v2{}, v2{}, v2{}); });
    empty_call("ribbon", [](auto ax) { ax->ribbon(v2{}, v2{}, v2{}); });
    empty_call("waterfall", [](auto ax) { ax->waterfall(v2{}, v2{}, v2{}); });
    empty_call("fence", [](auto ax) { ax->fence(v2{}, v2{}, v2{}); });
    empty_call("contour", [](auto ax) { ax->contour(v2{}, v2{}, v2{}); });
    empty_call("contourf", [](auto ax) { ax->contourf(v2{}, v2{}, v2{}); });

    // Vectors
    empty_call("quiver", [](auto ax) { ax->quiver(v1{}, v1{}, v1{}, v1{}); });
    empty_call("quiver3",
               [](auto ax) { ax->quiver3(v1{}, v1{}, v1{}, v1{}, v1{}, v1{}); });
    empty_call("compass", [](auto ax) { ax->compass(v1{}, v1{}); });
    empty_call("feather", [](auto ax) { ax->feather(v1{}, v1{}); });

    // Polar coordinates
    empty_call("polarplot", [](auto ax) { ax->polarplot(v1{}, v1{}); });
    empty_call("polarscatter", [](auto ax) { ax->polarscatter(v1{}, v1{}); });
    empty_call("polarhistogram",
               [](auto ax) { ax->polarhistogram(v1{}, 10); });

    // Geographic coordinates
    empty_call("geoplot", [](auto ax) { ax->geoplot(v1{}, v1{}); });
    empty_call("geoscatter", [](auto ax) { ax->geoscatter(v1{}, v1{}, v1{}); });
    empty_call("geobubble", [](auto ax) { ax->geobubble(v1{}, v1{}, v1{}); });
    empty_call("geodensityplot",
               [](auto ax) { ax->geodensityplot(v1{}, v1{}); });

    // Parallel coordinates and graphs
    empty_call("parallelplot", [](auto ax) { ax->parallelplot(v2{}); });
    empty_call("parallelplot empty row",
               [](auto ax) { ax->parallelplot(v2{{}}); });
    empty_call("graph", [](auto ax) { ax->graph(edges{}); });

    check_rejected();

    check_gnuplot_errors();

    return failures;
}
