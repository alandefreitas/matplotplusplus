#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <vector>

#include "recorder.h"

using v1 = std::vector<double>;

// The value of one quoted field of the commands, after a position
std::string field(const std::string &commands, size_t position,
                  const std::string &key) {
    const size_t at = commands.find(key, position);
    if (at == std::string::npos) {
        return {};
    }
    const size_t begin = at + key.size();
    const size_t end = commands.find('"', begin);
    return commands.substr(begin, end - begin);
}

// The name and the color of each legend entry, in the order of the entries
std::vector<std::string> legend_entries(const std::string &commands) {
    std::vector<std::string> entries;
    size_t position = commands.find("keyentry");
    while (position != std::string::npos) {
        entries.emplace_back(field(commands, position, "title \"") + " " +
                             field(commands, position, "rgb \""));
        position = commands.find("keyentry", position + 1);
    }
    return entries;
}

// A series without data keeps its name and its color in the legend, and the
// series with data takes the next color, before and after the first series
// gets data
void check_empty_series_legend() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    auto ax = f->current_axes();
    auto empty = ax->plot(v1{});
    matplot::hold(ax, true);
    ax->plot(v1{1, 2, 3});
    ax->legend({"empty", "data"});
    f->draw();
    const std::vector<std::string> entries =
        legend_entries(backend->commands);
    check(entries == std::vector<std::string>{"empty 0x000071BC",
                                              "data 0x00D85218"},
          "legend of an empty series: the names and the colors",
          backend->commands);
    check(contains(backend->commands,
                   "$data_1_1  with line linecolor rgb \"0x00D85218\""),
          "legend of an empty series: the color of the series with data",
          backend->commands);

    backend->commands.clear();
    empty->y_data(v1{4, 5, 6});
    f->draw();
    check(contains(backend->commands,
                   "$data_1_1  with line linecolor rgb \"0x000071BC\""),
          "legend of an empty series: the color of the first series once it "
          "has data",
          backend->commands);
    check(contains(backend->commands,
                   "$data_1_2  with line linecolor rgb \"0x00D85218\""),
          "legend of an empty series: the color of the second series",
          backend->commands);
    check(legend_entries(backend->commands) == entries,
          "legend of an empty series: the colors of the entries stay",
          backend->commands);
}

// Without any data there are no axes for the legend, so the plot is empty
void check_legend_without_data() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    auto ax = f->current_axes();
    ax->plot(v1{});
    ax->legend({"empty"});
    f->draw();
    check(contains(backend->commands, "plot 2 with lines") &&
              legend_entries(backend->commands).empty(),
          "legend without any data: an empty plot", backend->commands);
}

// The entry of an area is a box with the color of the area, and its border has
// the color of the line
void check_area_legend() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    auto ax = f->current_axes();
    auto a = ax->area(v1{1, 2, 3});
    a->face_color({0.f, 1.f, 0.f, 0.f});
    ax->legend({"area"});
    f->draw();
    check(contains(backend->commands,
                   "keyentry with boxes fillstyle transparent solid 1.0 "
                   "border rgb 'black' fillcolor 'red' title \"area\""),
          "legend of an area: a box", backend->commands);

    backend->commands.clear();
    a->line_spec(matplot::line_spec("o"));
    f->draw();
    check(contains(backend->commands,
                   "solid 1.0 noborder fillcolor 'red' title \"area\""),
          "legend of an area without a line: no border", backend->commands);
}

int main() {
    check_area_legend();
    check_empty_series_legend();
    check_legend_without_data();
    return failures;
}
