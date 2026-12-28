#include <iostream>
#include <matplot/matplot.h>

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

int main() {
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

    return failures;
}
