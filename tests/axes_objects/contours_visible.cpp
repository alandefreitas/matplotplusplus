#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "recorder.h"

using v2 = std::vector<std::vector<double>>;

size_t count(const std::string &str, const std::string &pattern) {
    size_t n = 0;
    for (size_t pos = str.find(pattern); pos != std::string::npos;
         pos = str.find(pattern, pos + pattern.size())) {
        ++n;
    }
    return n;
}

// The lines of the data that are not the "e" that ends a block
size_t value_lines(const std::string &data) {
    size_t n = 0;
    size_t begin = 0;
    while (begin < data.size()) {
        const size_t end = data.find('\n', begin);
        const std::string line = data.substr(begin, end - begin);
        const size_t first = line.find_first_not_of(" \t\r");
        if (first != std::string::npos && line[first] != 'e') {
            ++n;
        }
        begin = end + 1;
    }
    return n;
}

// The blocks of data, which are the lines with only an "e" in them
size_t blocks(const std::string &data) {
    size_t n = 0;
    size_t begin = 0;
    while (begin < data.size()) {
        const size_t end = data.find('\n', begin);
        const std::string line = data.substr(begin, end - begin);
        const size_t first = line.find_first_not_of(" \t\r");
        if (first != std::string::npos && line[first] == 'e') {
            ++n;
        }
        begin = end + 1;
    }
    return n;
}

// A hidden contour plot has no layer in the plot command and sends no data
void check_visible() {
    v2 X = {{0, 1, 2}, {0, 1, 2}, {0, 1, 2}};
    v2 Y = {{0, 0, 0}, {1, 1, 1}, {2, 2, 2}};
    v2 Z = {{0, 1, 2}, {1, 2, 1}, {2, 1, 0}};

    auto f = matplot::figure(true);
    auto ax = f->current_axes();
    auto r = std::make_shared<recorder>();
    f->backend(r);
    auto c = ax->contour(X, Y, Z);

    check(c->visible(), "contours are visible by default", "");
    const std::string shown_plot = c->plot_string();
    const std::string shown_data = c->data_string();
    const size_t layers = count(shown_plot, "'-'");
    check(layers > 0, "the plot command has layers", std::to_string(layers));
    check(value_lines(shown_data) > 0, "the contours send data",
          std::to_string(value_lines(shown_data)));
    check(blocks(shown_data) == layers, "each layer has its data block",
          std::to_string(layers) + " layers and " +
              std::to_string(blocks(shown_data)) + " blocks");

    c->visible(false);
    check(!c->visible(), "the contours are hidden", "");
    r->commands.clear();
    f->draw();
    check(!contains(r->commands, "$data_"), "the hidden contours send no data",
          r->commands);

    c->visible(true);
    check(c->plot_string() == shown_plot && c->data_string() == shown_data,
          "the contours are visible again", "");
}

int main() {
    check_visible();
    return failures;
}
