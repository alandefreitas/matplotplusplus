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

    const auto &cmd = log->commands;
    ax->run_commands();
    check(key->strings() == std::vector<std::string>{"data1", "data2"},
          "annotations do not append default titles", cmd);
    check(count(cmd, "keyentry") == 2 && count(cmd, "title \"first\"") == 1 &&
              count(cmd, "title \"second\"") == 1 &&
              count(cmd, "maxrows 1") == 1,
          "only the named lines in the legend", cmd);
    check(count(cmd, "with labels") == 2 && count(cmd, "'-'") == 5,
          "draw both annotations and the frame", cmd);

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
