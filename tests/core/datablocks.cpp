#include "recorder.h"
#include <iostream>
#include <set>
#include <sstream>

int failures = 0;

void check(bool ok, const std::string &name, const std::string &result) {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << result << "\n";
    }
}

bool has(const std::string &commands, const std::string &text) {
    return commands.find(text) != std::string::npos;
}

// Each datablock is defined once and before the command that reads it
std::set<std::string> check_datablocks(const std::string &commands) {
    std::set<std::string> defined;
    std::set<std::string> read;
    std::istringstream lines(commands);
    std::string line;
    bool in_block = false;
    while (std::getline(lines, line)) {
        if (in_block) {
            in_block = line != "EOD";
            continue;
        }
        const size_t end = line.find(" << EOD");
        if (end != std::string::npos) {
            // the commands of the axes are indented
            const size_t begin = line.find_first_not_of(' ');
            const std::string name = line.substr(begin, end - begin);
            check(defined.insert(name).second, "defined twice", name);
            in_block = true;
            continue;
        }
        bool in_string = false;
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '"' && (i == 0 || line[i - 1] != '\\')) {
                in_string = !in_string;
            } else if (!in_string && line.compare(i, 3, "'-'") == 0) {
                check(false, "data after the command", line);
            } else if (!in_string && line.compare(i, 6, "$data_") == 0) {
                const std::string name =
                    line.substr(i, line.find_first_of(" ,\\", i) - i);
                check(defined.count(name) == 1, "read before defined", name);
                read.insert(name);
            }
        }
    }
    check(read == defined, "datablocks that are not read", commands);
    return defined;
}

int main() {
    using namespace matplot;
    auto f = figure(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);
    const std::vector<double> x = {1, 2, 3, 4};
    const std::vector<double> y = {2, 4, 3, 5};
    const std::vector<double> error = {1, 1, 1, 1};

    auto lines = f->add_subplot(2, 2, 0);
    lines->hold(true);
    lines->plot(x, y, "-o")->display_name("'-'");
    lines->errorbar(x, y, error);
    lines->plot(x, std::vector<double>{})->display_name("empty");
    lines->plot(x, error)->use_y2(true);
    lines->plot(x, y)->visible(false);
    lines->title("'-' title");
    matplot::legend(lines, std::vector<std::string>{});

    auto areas = f->add_subplot(2, 2, 1);
    areas->hold(true);
    areas->area(y);
    areas->bar(y);
    areas->hist(y);
    areas->text(x, y, std::vector<std::string>{"'-'", "e", "EOD", "`a` @b"});

    auto [X, Y] = meshgrid(iota(1., 1., 5.));
    auto Z = transform(X, Y, [](double a, double b) { return a * b; });
    auto surfaces = f->add_subplot(2, 2, 2);
    surfaces->hold(true);
    surfaces->surf(X, Y, Z)->contour_base(true);
    surfaces->plot3(x, y, error);

    auto others = f->add_subplot(2, 2, 3);
    others->hold(true);
    others->contourf(X, Y, Z);
    others->quiver(x, y, error, error);
    others->graph({{0, 1}, {1, 2}})->show_labels(true);
    others->heatmap(Z);

    f->draw();
    const std::string first = r->commands;
    const std::set<std::string> names = check_datablocks(first);
    check(names.size() > 12, "datablocks", std::to_string(names.size()));
    check(has(first, "{/:Bold '-' title}"), "title with '-'", first);
    check(has(first, "title \"'-'\""), "legend with '-'", first);

    r->commands.clear();
    f->draw();
    check(check_datablocks(r->commands) == names, "names of the next draw",
          r->commands);

    // Titles and views plot the subplot again with the data that gnuplot has,
    // and not with "replot", which would repeat the settings it had
    auto single = figure(true);
    auto s = std::make_shared<recorder>();
    single->backend(s);
    auto ax = single->current_axes();
    ax->surf(X, Y, Z);
    single->quiet_mode(false);
    auto check_redraw = [&](const std::string &name, const std::string &text) {
        check(!has(s->commands, "replot") && has(s->commands, text) &&
                  has(s->commands, "splot") && !has(s->commands, "<< EOD"),
              name, s->commands);
        s->commands.clear();
    };
    single->draw();
    s->commands.clear();
    ax->title("new title");
    check_redraw("title", "new title");
    ax->view(30, 40);
    check_redraw("view", "set view");
    ax->azimuth(50);
    check_redraw("azimuth", "set view");
    ax->elevation(60);
    check_redraw("elevation", "set view");
    // The title of the figure needs a new draw, with the data
    single->title("figure");
    s->commands.clear();
    ax->view(10, 20);
    check(has(s->commands, "set multiplot title") && has(s->commands, "<< EOD"),
          "view with a figure title", s->commands);
    single->quiet_mode(true);

    return failures;
}
