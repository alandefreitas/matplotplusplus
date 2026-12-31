#include <algorithm>
#include <cmath>
#include <iostream>
#include <matplot/matplot.h>
#include <set>
#include <sstream>

using bar_type = matplot::error_bar::type;

int failures = 0;

void check(bool ok, const std::string &name, const std::string &command) {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << command << "\n";
    }
}

size_t count(const std::string &str, const std::string &pattern) {
    size_t n = 0;
    for (size_t pos = str.find(pattern); pos != std::string::npos;
         pos = str.find(pattern, pos + pattern.size())) {
        ++n;
    }
    return n;
}

// Each '-' in the command is a layer, such as a line or its error bars, and
// each layer needs its own axes
template <class Handle>
void check_axes(const std::string &name, Handle h, size_t layers) {
    std::string left = h->plot_string();
    check(count(left, "'-'") == layers, name + " layers", left);
    check(count(left, "x1y2") == 0, name + " on the left axis", left);
    h->use_y2(true);
    std::string right = h->plot_string();
    check(count(right, "'-'") == layers, name + " layers", right);
    check(count(right, " axes x1y2") == layers, name + " on the right axis",
          right);
}

// Each '-' of a filled contour needs its block of data, which ends with "e"
void check_contourf_data() {
    auto f = matplot::figure_no_backend(true);
    auto ax = f->current_axes();
    auto [x, y] = matplot::meshgrid(matplot::iota(0., 1., 2.));
    const std::vector<std::vector<double>> z = {
        {0, 5, 10}, {5, 50, 15}, {10, 15, 100}};
    // The first level is below, at and above the minimum of the data
    for (double first : {-1., 0., 1.}) {
        auto c = ax->contourf(x, y, z, {first, 10, 50, 100});
        std::string command = c->plot_string();
        std::string data = "\n" + c->data_string();
        data.erase(std::remove(data.begin(), data.end(), ' '), data.end());
        check(count(command, "'-'") == count(data, "\ne\n"),
              "contourf data from level " + std::to_string(first), command);
    }
}

// Levels from the minimum to the maximum give one color to each band
void check_contourf_colors() {
    auto f = matplot::figure_no_backend(true);
    auto ax = f->current_axes();
    auto [x, y] = matplot::meshgrid(matplot::iota(0., 1., 10.));
    auto z = matplot::transform(x, y, [](double x, double y) {
        return 100 * std::exp(-((x - 5) * (x - 5) + (y - 5) * (y - 5)) / 8);
    });
    z[0][0] = 0;
    auto c = ax->contourf(x, y, z, matplot::iota(0., 10., 100.));
    std::istringstream data(c->data_string());
    std::set<double> colors;
    std::string line;
    double background = -1;
    while (std::getline(data, line)) {
        std::istringstream values(line);
        double px, py, color;
        if (values >> px >> py >> color) {
            if (colors.empty()) {
                background = color;
            }
            colors.insert(color);
        }
    }
    check(background == 0, "contourf background", std::to_string(background));
    for (double level : matplot::iota(0., 10., 90.)) {
        check(colors.count(level) == 1, "contourf band color",
              std::to_string(level));
    }
}

// The color of each filled polygon, which is the one of its first point
std::vector<double> polygon_colors(const std::string &data_string) {
    std::istringstream data(data_string);
    std::vector<double> colors;
    std::string line;
    bool first = true;
    while (std::getline(data, line)) {
        std::istringstream values(line);
        double x, y, color;
        if (first && values >> x >> y >> color) {
            colors.push_back(color);
            first = false;
        }
        const size_t text = line.find_first_not_of(' ');
        if (text != std::string::npos && line.substr(text) == "e") {
            first = true;
        }
    }
    return colors;
}

// A hole in a band has the color of the band above it, around a peak, or
// below it, around a bowl
void check_contourf_hole_colors() {
    auto [x, y] = matplot::meshgrid(matplot::iota(0., 1., 10.));
    for (bool bowl : {false, true}) {
        auto f = matplot::figure_no_backend(true);
        auto z = matplot::transform(x, y, [&](double x, double y) {
            const double peak =
                100 * std::exp(-((x - 5) * (x - 5) + (y - 5) * (y - 5)) / 8);
            return bowl ? 100 - peak : peak;
        });
        if (!bowl) {
            z[0][0] = 0;
        }
        auto c = f->current_axes()->contourf(x, y, z,
                                             matplot::iota(0., 10., 100.));
        // the background, then each band, the largest first, and its hole.
        // The smallest band has no hole.
        std::vector<double> expected = {0};
        for (int i = 0; i < 9; ++i) {
            const double level = bowl ? 90 - 10 * i : 10 * i;
            expected.push_back(level);
            expected.push_back(bowl ? level - 10 : level + 10);
        }
        expected.push_back(bowl ? 0 : 90);
        const std::vector<double> colors = polygon_colors(c->data_string());
        std::string got;
        for (double color : colors) {
            got += std::to_string(static_cast<int>(color)) + " ";
        }
        check(colors == expected,
              bowl ? "contourf holes of a bowl" : "contourf holes of a peak",
              got);
    }
}

void check_axis_square() {
    auto f = matplot::figure_no_backend(true);
    auto ax = f->current_axes();
    ax->plot(std::vector<double>{-1, 1}, std::vector<double>{-1, 1});
    ax->axis(matplot::square);
    check(ax->x_axis().limits_mode_auto() && ax->y_axis().limits_mode_auto(),
          "axis(square) limits", "automatic limits became manual");
    const float width = ax->width() * f->width();
    const float height = ax->height() * f->height();
    check(std::abs(width - height) < 0.5f, "axis(square) box",
          std::to_string(width) + " x " + std::to_string(height));
}

struct command_log : matplot::backend::backend_interface {
    std::string commands;

    void run_command(const std::string &text) override {
        commands += text + "\n";
    }
};

void check_annotation_legends() {
    auto f = matplot::figure_no_backend(true);
    auto log = std::make_shared<command_log>();
    f->backend(log);
    auto ax = f->current_axes();
    ax->hold(true);
    const std::vector<double> x = {1, 2};
    auto lines = ax->plot(x, x, "r", x, x, "b");
    auto key = matplot::legend({lines[0], lines[1]}, {"first", "second"});
    key->num_columns(2);
    auto box = ax->textbox(1., 1., 1., 1., "boxed");
    auto text = ax->text(1., 2., "note");
    ax->arrow(1., 1., 2., 2.);
    ax->textarrow(1., 1., 2., 2., "pointed");

    const auto &cmd = log->commands;
    ax->run_commands();
    check(key->strings() == std::vector<std::string>{"data1", "data2"},
          "annotations do not append default titles", cmd);
    check(count(cmd, "keyentry") == 2 && count(cmd, "title \"first\"") == 1 &&
              count(cmd, "title \"second\"") == 1 &&
              count(cmd, "maxrows 1") == 1,
          "only the named lines in the legend", cmd);
    check(count(cmd, "with labels") == 3 && count(cmd, "<< EOD") == 8,
          "draw the annotations", cmd);

    log->commands.clear();
    text->tag("note");
    box.first->tag("caption");
    box.second->tag("border");
    auto line = ax->plot(x, x);
    line->tag("annotation");
    ax->run_commands();
    check(key->size() == 3 && count(cmd, "keyentry") == 3 &&
              count(cmd, "title \"data1\"") == 1 &&
              count(cmd, "keyentry with boxes") == 0,
          "custom tags do not change legend entries", cmd);

    log->commands.clear();
    text->display_name("label");
    box.second->display_name("frame");
    ax->run_commands();
    check(count(cmd, "keyentry") == 5 && count(cmd, "title \"label\"") == 1 &&
              count(cmd, "title \"frame\"") == 1 &&
              count(cmd, "title \"data") == 1,
          "explicit annotation names and a new line", cmd);

    log->commands.clear();
    ax->clear();
    ax->text(1., 1., "before");
    key = matplot::legend();
    ax->run_commands();
    check(key->empty() && count(cmd, "keyentry") == 0 &&
              count(cmd, "set key off") == 1,
          "no legend for text alone", cmd);

    log->commands.clear();
    ax->plot(x, x, "r", x, x, "b");
    matplot::legend({"red", "blue"});
    ax->run_commands();
    check(count(cmd, "keyentry") == 2 && count(cmd, "title \"red\"") == 1 &&
              count(cmd, "title \"blue\"") == 1 &&
              count(cmd, "keyentry with boxes") == 0,
          "annotations do not consume line titles", cmd);

    // the room for a legend out of the axes does not count the text
    key->location(matplot::legend::general_alignment::topright);
    key->inside(false);
    const auto margin = [&] {
        log->commands.clear();
        ax->run_commands();
        const std::string before = "set rmargin at screen ";
        const auto at = cmd.find(before);
        return cmd.substr(at, cmd.find('\n', at) - at);
    };
    const auto only_lines = margin();
    ax->text(1., 1., "a text that is much longer than the names of the lines");
    check(count(only_lines, "rmargin") == 1 && margin() == only_lines,
          "margin of an outside legend", only_lines);
    key->inside(true);

    log->commands.clear();
    ax->plot(x, x);
    ax->run_commands();
    check(key->size() == 3 && (*key)[2] == "data 3" &&
              count(cmd, "title \"data 3\"") == 1,
          "a third line gets the next default title", cmd);

    key->visible(false);
    key->strings({});
    key->visible(true);
    check(key->strings() == std::vector<std::string>{"data1", "data2", "data3"},
          "showing the legend again skips annotations", cmd);

    const auto original = ax->children();
    auto more = original;
    more.push_back(std::make_shared<class matplot::line>(ax, x, x));
    check(key->size() == 3, "an unplotted line gets no title", cmd);
    ax->children(more);
    check(key->size() == 4 && (*key)[3] == "data 4",
          "batch insertion counts only lines", cmd);
    for (const auto &names : {std::vector<std::string>{"one"},
                              std::vector<std::string>{"a", "b", "c", "d"}}) {
        ax->children(original);
        key->strings(names);
        ax->children(more);
        check(key->strings() == names, "keep custom title lists", cmd);
    }

    log->commands.clear();
    ax->clear();
    auto a = ax->plot(x, x);
    auto b = ax->plot(x, x);
    key = matplot::legend(ax, {"A", "B"});
    ax->children({a});
    auto c = std::make_shared<class matplot::line>(ax, x, x);
    ax->children({a, b, c});
    ax->run_commands();
    check(key->strings() == std::vector<std::string>{"A", "B", "data 3"} &&
              count(cmd, "title \"data 3\"") == 1,
          "reuse existing titles before adding new ones", cmd);
}

int main() {
    check_contourf_data();
    check_contourf_colors();
    check_contourf_hole_colors();
    check_axis_square();

    auto f = matplot::figure(true);
    auto ax = f->current_axes();
    ax->hold(true);
    const std::vector<double> x = {1, 2};
    const std::vector<double> y = {5, 6};
    const std::vector<double> error = {1, 2};

    // Bars have the automatic color of the line or markers in their series. The
    // first line takes the first color, which is also the default for the bars.
    ax->plot(x, y)->plot_string();
    for (const char *line_spec : {"-", "o"}) {
        std::string command =
            ax->errorbar(x, y, error, line_spec)->plot_string();
        const std::string color = "linecolor rgb ";
        size_t bars = command.find(color);
        size_t series = command.rfind(color);
        check(bars != series && command.substr(bars, color.size() + 12) ==
                                    command.substr(series, color.size() + 12),
              std::string("bar color with ") + line_spec, command);
    }

    check_axes("vertical error bars", ax->errorbar(x, y, error), 2);
    check_axes("horizontal error bars",
               ax->errorbar(x, y, error, bar_type::horizontal), 2);
    check_axes("error bars in both directions",
               ax->errorbar(x, y, error, bar_type::both), 2);
    auto band = ax->errorbar(x, y, error);
    band->filled_curve(true);
    check_axes("filled error band", band, 2);
    check_axes("quiver", ax->quiver(x, y, x, y), 1);
    auto g = ax->graph({{0, 1}, {1, 2}});
    g->show_labels(true);
    check_axes("graph", g, 3);

    // The command has no layer for the bars when there are no errors
    std::string command =
        ax->errorbar(x, y, std::vector<double>{}, "-")->plot_string();
    check(count(command, ",") == 0 && count(command, "'-'") == 1, "no errors",
          command);

    check_annotation_legends();
    return failures;
}
