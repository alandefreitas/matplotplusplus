#include "recorder.h"
#include <iostream>
#include <limits>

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

const std::string background = "set object 1 rectangle from screen";
const std::string axes_background = "set object 2 rectangle from graph";
const std::string label_title = "set label 9999 \"{/:Bold Title}\"";
const std::string multiplot_title = "set multiplot title \"{/:Bold Title}\"";

struct test_figure {
    matplot::figure_handle f = matplot::figure(true);
    std::shared_ptr<recorder> r = std::make_shared<recorder>();

    test_figure() {
        f->backend(r);
        f->current_axes()->plot(std::vector<double>{1, 2, 3});
    }

    std::string window() {
        r->commands.clear();
        f->draw();
        return r->commands;
    }

    std::string file() {
        r->commands.clear();
        f->save("figure.png");
        return r->commands;
    }
};

// A figure that never set a color has a background only in windows with no
// title, and gnuplot draws the title
void check_default_color() {
    test_figure t;
    check(count(t.window(), background) == 1, "window", t.r->commands);
    check(count(t.file(), background) == 0 &&
              count(t.r->commands, axes_background) == 0,
          "file", t.r->commands);
    t.f->title("Title");
    for (const std::string &commands : {t.window(), t.file()}) {
        check(count(commands, background) == 0 &&
                  count(commands, label_title) == 0 &&
                  count(commands, multiplot_title) == 1,
              "title", commands);
    }
}

// A custom color and its title are drawn alone first. A single subplot in a
// window draws them again.
void check_custom_color(const std::string &name, test_figure &t,
                        const std::string &color, bool single = true) {
    const std::string window = t.window();
    const std::string file = t.file();
    for (const std::string &commands : {window, file}) {
        const size_t times = single && commands == window ? 2 : 1;
        check(count(commands, background) == times &&
                  count(commands, "fillcolor rgb \"" + color + "\"") >= 1,
              name + ", background", commands);
        check(count(commands, label_title) == times &&
                  count(commands, multiplot_title) == 0 &&
                  commands.find(background) < commands.find(label_title),
              name + ", title", commands);
    }
}

// A subplot that draws nothing does not take the background and the title
void check_empty_subplot() {
    using namespace matplot;
    const double nan = std::numeric_limits<double>::quiet_NaN();
    for (const size_t subplots : {1, 2}) {
        test_figure t;
        t.f->children({});
        t.f->color("yellow");
        t.f->title("Fig");
        t.f->add_subplot(1, subplots, 0)->plot(std::vector<double>{nan, nan});
        if (subplots == 2) {
            t.f->add_subplot(1, subplots, 1)->plot(std::vector<double>{1, 2});
        }
        const std::string commands = t.window();
        const size_t background = commands.find("set object 1 rectangle");
        const size_t title = commands.find("set label 9999");
        const size_t empty = commands.find("plot 2 with lines");
        const size_t reset = commands.find("    reset", empty);
        const size_t first = commands.find("$data_1_1 << EOD");
        check(background < empty && title < empty && empty < reset &&
                  reset < first && first != std::string::npos,
              "empty subplot", commands);
    }
}

int main() {
    using namespace matplot;
    check_default_color();

    {
        test_figure t;
        t.f->color("yellow");
        check(count(t.file(), background) == 1 &&
                  count(t.r->commands, axes_background) == 1,
              "file with no title", t.r->commands);
        t.f->title("Title");
        check_custom_color("one subplot", t,
                           to_string(to_array(color::yellow)));
    }
    {
        test_figure t;
        t.f->color("yellow");
        t.f->title("Title");
        t.f->add_subplot(1, 2, 0)->plot(std::vector<double>{1, 2});
        t.f->add_subplot(1, 2, 1)->plot(std::vector<double>{2, 1});
        check_custom_color("subplots", t, to_string(to_array(color::yellow)),
                           false);
    }
    {
        test_figure t;
        t.f->color("yellow");
        t.f->title("Title");
        t.f->current_axes()->plot3(std::vector<double>{1, 2},
                                   std::vector<double>{1, 2},
                                   std::vector<double>{1, 2});
        check_custom_color("3D", t, to_string(to_array(color::yellow)));
    }
    {
        test_figure t;
        t.f->color(std::array<float, 3>{0.f, 1.f, 0.f});
        t.f->title("Title");
        check_custom_color("three values", t,
                           to_string(color_array{0, 0, 1, 0}));
    }
    {
        test_figure t;
        t.f->color("white");
        t.f->title("Title");
        check_custom_color("white", t, to_string(to_array(color::white)));
    }

    check_empty_subplot();

    return failures;
}
