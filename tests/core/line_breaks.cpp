#include <iostream>
#include <matplot/matplot.h>

int failures = 0;

void check(bool ok, const std::string &name, const std::string &result) {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << result << "\n";
    }
}

// Records the commands, with a terminal that has a window title. Nothing is
// sent to gnuplot.
class recorder : public matplot::backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    const std::string &output_format() override { return terminal_; }
    void run_command(const std::string &command) override {
        commands += command + "\n";
    }
    void include_comment(const std::string &) override {}
    bool render_data() override { return true; }
    std::string commands;

  private:
    std::string terminal_{"qt"};
};

// A line break in a text is written as \n, so it does not break the command
void check_escape() {
    auto check_one = [](const char *text, const std::string &expected) {
        const std::string result = matplot::escape(text);
        check(result == expected, "escape to " + expected, result);
    };
    check_one("a\nb", "a\\nb");
    check_one("a\r\nb", "a\\nb");
    check_one("a\rb", "a\rb");
    check_one("a\\nb", "a\\nb");
    check_one("max\\\\_value", "max\\\\_value");
    check_one("\"a\"\n", "\\\"a\\\"\\n");
}

int main() {
    using namespace matplot;
    check_escape();

    auto f = figure(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);
    f->name("say \"hi\"\nagain");
    auto ax = f->current_axes();
    ax->plot(std::vector<double>{1, 2, 3});
    auto draw = [&] {
        r->commands.clear();
        f->draw();
        return r->commands;
    };
    auto has = [](const std::string &commands, const std::string &text) {
        return commands.find(text) != std::string::npos;
    };
    auto top = [](const std::string &commands) {
        const std::string key = "set tmargin at screen ";
        return std::stod(commands.substr(commands.find(key) + key.size()));
    };

    ax->title("one");
    const std::string one_line = draw();
    check(has(one_line, "\"{/:Bold one}\""), "title", one_line);

    // gnuplot ends a group at a line break, so each line has its own
    ax->title("one\ntwo \"q\" max\\\\_value");
    ax->xlabel("x\\ny");
    matplot::legend(ax, std::vector<std::string>{"a"})->title("l\nm");
    f->title("f\ng");
    const std::string two_lines = draw();
    check(has(two_lines,
              "{/:Bold one}\\n{/:Bold two \\\"q\\\" max\\\\_value}"),
          "bold title with two lines", two_lines);
    check(has(two_lines, "{/:Bold l}\\n{/:Bold m}"), "legend title", two_lines);
    check(has(two_lines, "{/:Bold f}\\n{/:Bold g}"), "figure title", two_lines);
    check(has(two_lines, "title \"Figure 1: say \\\"hi\\\"\\nagain\""),
          "window title", two_lines);

    ax->x_axis().label_weight("italic");
    ax->title_font_weight("italic");
    const std::string italic = draw();
    check(has(italic, "{/:Italic one}\\n{/:Italic two"), "italic title", italic);
    check(has(italic, "{/:Italic x}\\n{/:Italic y}"), "italic label", italic);

    // The second line of the title needs room above the axes
    f->title("");
    ax->title("one");
    const double top_of_one_line = top(draw());
    ax->title("one\ntwo");
    check(top(draw()) < top_of_one_line, "room for two lines", r->commands);

    // unless the user moved the axes
    ax->position({.13f, .11f, .775f, .7f});
    ax->title("one");
    const double top_of_moved_axes = top(draw());
    ax->title("one\ntwo");
    check(top(draw()) == top_of_moved_axes, "moved axes", r->commands);

    // Labels of the vertices and edges of a graph
    auto g = ax->graph({{0, 1}});
    g->node_labels(std::vector<std::string>{"a\nb", "c \"d\""});
    g->edge_labels(std::vector<std::string>{"e\nf"});
    const std::string data = g->data_string();
    for (const char *label : {"\"a\\nb\"", "\"c \\\"d\\\"\"", "\"e\\nf\""}) {
        check(has(data, label), std::string("graph label ") + label, data);
    }

    return failures;
}
