#include "recorder.h"
#include <iostream>
#include <stdexcept>

int failures = 0;

void check(bool ok, const std::string &name, const std::string &result) {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << result << "\n";
    }
}

size_t count(const std::string &commands, const std::string &text) {
    size_t n = 0;
    for (size_t pos = commands.find(text); pos != std::string::npos;
         pos = commands.find(text, pos + text.size())) {
        ++n;
    }
    return n;
}

bool has(const std::string &commands, const std::string &text) {
    return commands.find(text) != std::string::npos;
}

std::string without_datablocks(std::string commands) {
    for (size_t begin = commands.find(" << EOD\n"); begin != std::string::npos;
         begin = commands.find(" << EOD\n")) {
        begin = commands.rfind('\n', begin) + 1;
        const size_t end = commands.find("\nEOD\n", begin) + 5;
        commands.erase(begin, end - begin);
    }
    return commands;
}

struct test_figure {
    matplot::figure_handle f = matplot::figure(true);
    std::shared_ptr<recorder> r = std::make_shared<recorder>();
    matplot::axes_handle ax;

    test_figure() {
        f->backend(r);
        ax = f->current_axes();
    }

    // The commands of one change in a reactive figure
    template <class Fn> std::string reactive(Fn change) {
        f->quiet_mode(false);
        r->commands.clear();
        change();
        f->quiet_mode(true);
        return r->commands;
    }

    std::string draw() {
        r->commands.clear();
        f->draw();
        return r->commands;
    }
};

// The subplot is plotted again, without the data
bool is_repeat(const std::string &commands) {
    return has(commands, "plot ") && !has(commands, "<< EOD") &&
           !has(commands, "set multiplot");
}

bool is_full_draw(const std::string &commands) {
    return has(commands, "set multiplot") && has(commands, "<< EOD");
}

// A repeated plot has the settings of the objects, as a full draw has
void check_object_settings(const std::string &name, test_figure &t,
                           const std::string &setting) {
    t.draw();
    const std::string repeat = t.reactive([&] { t.ax->title("new title"); });
    const std::string full = without_datablocks(t.draw());
    const std::string marker = "# Axes objects\n";
    const size_t begin = full.find(marker) + marker.size();
    const std::string objects =
        full.substr(begin, full.find("unset multiplot") - begin);
    check(is_repeat(repeat) && has(objects, setting) && has(repeat, objects),
          name, repeat + "--- full draw ---\n" + objects);
}

void check_settings() {
    using namespace matplot;
    const std::vector<double> x = {1, 2, 3};
    {
        test_figure t;
        t.ax->errorbar(x, x, x)->cap_size(12);
        check_object_settings("errorbar", t, "set bars");
    }
    {
        test_figure t;
        t.ax->boxplot(x)->cap_size(15);
        check_object_settings("boxplot", t, "set bars");
    }
    {
        test_figure t;
        t.ax->text(x, x, std::vector<std::string>{"a", "b", "c"})
            ->rectangles(true);
        check_object_settings("text", t, "rectangle at");
    }
}

void check_stale_commands() {
    using namespace matplot;
    const std::vector<double> x = {1, 2, 3};
    auto title = [](test_figure &t) {
        return t.reactive([&] { t.ax->title("t"); });
    };
    {
        test_figure t;
        t.ax->plot(x);
        t.draw();
        t.ax->plot(std::vector<double>{7, 8, 9});
        const std::string commands = title(t);
        check(is_full_draw(commands) && has(commands, "8"),
              "plot in quiet mode", commands);
    }
    {
        test_figure t;
        auto line = t.ax->plot(x);
        t.draw();
        line->line_width(3);
        const std::string commands = title(t);
        check(is_full_draw(commands), "object in quiet mode", commands);
    }
    {
        test_figure t;
        t.ax->plot(x);
        t.draw();
        t.ax->x_axis().label("x");
        const std::string commands = title(t);
        check(is_full_draw(commands), "axis in quiet mode", commands);
    }
    {
        test_figure t;
        t.ax->plot(x);
        auto legend = matplot::legend(t.ax, std::vector<std::string>{"a"});
        t.draw();
        legend->inside(false);
        const std::string commands = title(t);
        check(is_full_draw(commands), "legend in quiet mode", commands);
    }
    {
        test_figure t;
        t.ax->plot(x);
        t.draw();
        t.r = std::make_shared<recorder>();
        t.f->backend(t.r);
        const std::string commands = title(t);
        check(is_full_draw(commands), "another backend", commands);
    }
    {
        test_figure t;
        t.ax->plot(x);
        t.draw();
        auto other = std::make_shared<axes_type>(t.f.get());
        t.f->children({other});
        other->plot(std::vector<double>{4, 5});
        t.draw();
        t.f->children({t.ax});
        const std::string commands = title(t);
        check(is_full_draw(commands), "figure children", commands);
    }
    {
        test_figure t;
        t.ax->plot(x);
        t.f->quiet_mode(false);
        t.f->draw();
        auto other = t.f->add_axes(false);
        t.f->add_axes(std::array<float, 4>{t.ax->position()})->plot(x);
        const std::string commands = title(t);
        check(!is_repeat(commands), "removed axes", commands);
    }
}

void check_map_views() {
    using namespace matplot;
    const std::vector<std::vector<double>> Z = {{1, 2}, {3, 4}};
    auto surface = [&](test_figure &t, float azimuth, float elevation) {
        t.ax->surf(std::vector<std::vector<double>>{{1, 2}, {1, 2}},
                   std::vector<std::vector<double>>{{1, 1}, {2, 2}}, Z);
        t.ax->view(azimuth, elevation);
        t.draw();
    };
    auto check_full = [](const std::string &name, const std::string &commands) {
        check(is_full_draw(commands), name, commands);
    };
    {
        test_figure t;
        surface(t, 0, 60);
        check_full("elevation to a map",
                   t.reactive([&] { t.ax->elevation(90); }));
        check_full("elevation from a map",
                   t.reactive([&] { t.ax->elevation(20); }));
    }
    {
        test_figure t;
        surface(t, 30, 90);
        check_full("azimuth to a map", t.reactive([&] { t.ax->azimuth(0); }));
        check_full("azimuth from a map",
                   t.reactive([&] { t.ax->azimuth(40); }));
    }
    {
        test_figure t;
        surface(t, 0, 90);
        check_full("view from a map", t.reactive([&] { t.ax->view(60, 20); }));
        const std::string commands = t.reactive([&] { t.ax->view(40, 30); });
        check(is_repeat(commands), "view", commands);
    }
    {
        test_figure t;
        t.ax->surf(std::vector<std::vector<double>>{{1, 2}, {1, 2}},
                   std::vector<std::vector<double>>{{1, 1}, {2, 2}}, Z)
            ->surface_in_2d(true);
        t.draw();
        check_full("view of a map surface",
                   t.reactive([&] { t.ax->view(60, 20); }));
    }
}

// Each data element has a datablock, and none is left as inline data
void check_blocks(const std::string &name, test_figure &t) {
    const std::string commands = t.draw();
    const std::string rest = without_datablocks(commands);
    const size_t blocks = count(commands, " << EOD\n");
    check(!has(rest, "'-'") && blocks > 0 && count(rest, "$data_") == blocks,
          name, commands);
}

void check_contour_labels() {
    using namespace matplot;
    auto [X, Y] = meshgrid(iota(-1., .25, 1.), iota(-1., .25, 1.));
    auto Z = transform(X, Y, [](double a, double b) { return a * b; });
    {
        test_figure t;
        t.ax->contour(X, Y, Z, std::vector<double>{-5, -.5, 0, .5})
            ->contour_text(true);
        check_blocks("level with no line", t);
        check(count(t.r->commands, " with labels") == 3 &&
                  has(t.r->commands, "\"0.5\""),
              "label of the last level", t.r->commands);
    }
    for (const int style : {0, 1, 2, 3}) {
        test_figure t;
        auto s = t.ax->surf(X, Y, Z);
        s->contour_base(true).contour_text(true);
        s->fences(style == 0);
        s->waterfall(style == 1 || style == 2);
        s->curtain(style == 2);
        s->ribbons(style == 3);
        check_blocks("surface " + std::to_string(style), t);
    }
}

// A plot type of the user, with its own strings
class custom : public matplot::axes_object {
  public:
    custom(matplot::axes_type *parent, std::string plot, std::string data)
        : axes_object(parent), plot_(std::move(plot)), data_(std::move(data)) {}
    std::string plot_string() override { return plot_; }
    std::string data_string() override { return data_; }
    std::string plot_;
    std::string data_;
};

std::string draw_custom(const std::string &plot, const std::string &data) {
    test_figure t;
    t.ax->emplace_object(std::make_shared<custom>(t.ax.get(), plot, data));
    return t.draw();
}

void check_custom_objects() {
    auto check_named = [](const std::string &name, const std::string &plot,
                          const std::string &data, const std::string &named) {
        const std::string commands = draw_custom(plot, data);
        check(has(commands, named) &&
                  !has(without_datablocks(commands), "plot '-'"),
              name, commands);
    };
    const std::string one = "$data_1_1 << EOD\n1 2\nEOD\n";
    const std::string two = one + "    $data_1_2 << EOD\n3 4\nEOD\n";
    check_named("end with a space", "'-' with lines", "1 2\ne \n", one);
    check_named("end with tabs", "'-' with lines", "1 2\n\te\t\n", one);
    check_named("longer end", "'-' with lines", "1 2\nend\n", one);
    check_named("no last newline", "'-' with lines", "1 2\ne", one);
    check_named("double quotes", "\"-\" with lines", "1 2\ne\n", one);
    check_named("empty name", "'-' with lines, '' with points",
                "1 2\ne\n3 4\ne\n", two);
    check_named("empty double quotes", "\"-\" with lines,\\\n \"\" w p",
                "1 2\ne\n3 4\ne\n", two);
    check_named("titles", "'-' using 1:2 title '-' with lines", "1 2\ne\n",
                "plot $data_1_1 using 1:2 title '-'");

    // What does not match goes to gnuplot as it is
    auto check_inline = [](const std::string &name, const std::string &plot,
                           const std::string &data) {
        const std::string commands = draw_custom(plot, data);
        const size_t command = commands.find("plot " + plot);
        check(command != std::string::npos && !has(commands, "<< EOD") &&
                  commands.find(data, command) != std::string::npos,
              name, commands);
    };
    check_inline("data after the end", "'-' with lines", "1 2\ne\n3 4\n");
    check_inline("no end", "'-' with lines", "1 2\n");
    check_inline("missing block", "'-' w l, '-' w p", "1 2\ne\n");
    check_inline("extra block", "'-' w l", "1 2\ne\n3 4\ne\n");
    check_inline("range before the name", "[0:1] '-' w l", "1 2\ne\n");

    // An empty name sent as it is would repeat the datablock before it
    test_figure t;
    t.ax->plot(std::vector<double>{1, 2});
    t.ax->hold(true);
    t.ax->emplace_object(std::make_shared<custom>(t.ax.get(), "'' w l",
                                                  "1 4\ne\nset label 2 'x'\n"));
    const std::string commands = t.draw();
    check(has(commands, "'-' w l") && !has(commands, "'' w l"),
          "empty name after a datablock", commands);
}

// Throws the first time the axes asks for its plot command
class throws_once : public custom {
  public:
    explicit throws_once(matplot::axes_type *parent)
        : custom(parent, "'-' w l", "1 2\ne\n") {}
    std::string plot_string() override {
        if (!thrown_) {
            thrown_ = true;
            throw std::runtime_error("plot_string");
        }
        return custom::plot_string();
    }

  private:
    bool thrown_{false};
};

// A draw that throws leaves the figure able to draw, and save() keeps the
// output
void check_exceptions() {
    {
        test_figure t;
        t.ax->emplace_object(std::make_shared<throws_once>(t.ax.get()));
        bool thrown = false;
        try {
            t.f->draw();
        } catch (const std::runtime_error &) {
            thrown = true;
        }
        check(thrown && has(t.draw(), "<< EOD"), "draw after an exception",
              t.r->commands);
    }
    for (const bool with_format : {false, true}) {
        test_figure t;
        t.ax->emplace_object(std::make_shared<throws_once>(t.ax.get()));
        const bool saved = with_format ? t.f->save("figure.png", "pngcairo")
                                       : t.f->save("figure.png");
        check(!saved && t.r->output().empty(), "save after an exception",
              t.r->output());
    }
}

// Draws nothing and has no function to set the output
class window_only : public matplot::backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    void run_command(const std::string &) override {}
    void include_comment(const std::string &) override {}
    bool render_data() override { return true; }
};

// Has only one of the two functions to set the output
class file_only : public window_only {
  public:
    using window_only::output;
    const std::string &output() override { return output_; }
    bool output(const std::string &file) override {
        output_ = file;
        return true;
    }

  private:
    std::string output_;
};

void check_partial_backends() {
    {
        auto f = matplot::figure(true);
        f->backend(std::make_shared<window_only>());
        check(!f->save("figure.svg"), "save with no output function", "");
    }
    {
        auto b = std::make_shared<file_only>();
        auto f = matplot::figure(true);
        f->backend(b);
        check(f->save("figure.svg") && b->output().empty(),
              "save with one output function", b->output());
    }
}

int main() {
    check_partial_backends();
    check_exceptions();
    check_settings();
    check_stale_commands();
    check_map_views();
    check_contour_labels();
    check_custom_objects();
    return failures;
}
