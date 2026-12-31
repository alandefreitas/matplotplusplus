#include <functional>
#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <vector>

#include "recorder.h"

using v1 = std::vector<double>;
using v2 = std::vector<std::vector<double>>;

// The columns of one line of data
std::vector<std::string> columns(const std::string &line) {
    std::vector<std::string> values;
    size_t position = 0;
    while (position < line.size()) {
        const size_t begin = line.find_first_not_of(" \t\r", position);
        if (begin == std::string::npos) {
            break;
        }
        const size_t end = line.find_first_of(" \t\r", begin);
        values.emplace_back(line.substr(begin, end - begin));
        position = end;
    }
    return values;
}

// The position and the value of each bar of each data block of the figure, in
// the order the blocks are sent, which is one bar chart per series of a
// stacked bar chart
std::vector<std::string> blocks(const std::string &commands) {
    std::vector<std::string> values;
    std::string current;
    bool in_block = false;
    size_t begin = 0;
    while (begin < commands.size()) {
        const size_t end = commands.find('\n', begin);
        const std::string line = commands.substr(begin, end - begin);
        const bool last = end == std::string::npos;
        const size_t first = line.find_first_not_of(" \t\r");
        if (first != std::string::npos && line.compare(first, 3, "EOD") == 0) {
            if (in_block) {
                if (!current.empty()) {
                    current.pop_back();
                }
                values.emplace_back(current);
                current.clear();
                in_block = false;
            }
        } else if (in_block) {
            const std::vector<std::string> fields = columns(line);
            if (fields.size() > 1) {
                current += fields[0] + " " + fields[1] + "\n";
            }
        } else if (line.find("<< EOD") != std::string::npos) {
            in_block = true;
        }
        if (last) {
            break;
        }
        begin = end + 1;
    }
    return values;
}

// The data blocks of a bar chart of one figure
std::vector<std::string> bar_blocks(
    const std::function<void(matplot::axes_handle)> &call) {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    call(f->current_axes());
    f->draw();
    return blocks(backend->commands);
}

// The data blocks of a stacked bar chart of one figure
std::vector<std::string> stacked_blocks(const v1 &x, const v2 &Y) {
    return bar_blocks([&](matplot::axes_handle ax) { ax->barstacked(x, Y); });
}

// The same data blocks when the positions are not given
std::vector<std::string> stacked_blocks(const v2 &Y) {
    return bar_blocks([&](matplot::axes_handle ax) { ax->barstacked(Y); });
}

// The values of the bars of each data block, without the positions, which
// depend on the number of series
std::vector<std::string> block_values(
    const std::function<void(matplot::axes_handle)> &call) {
    std::vector<std::string> values;
    for (const std::string &block : bar_blocks(call)) {
        std::string current;
        size_t begin = 0;
        while (begin < block.size()) {
            const size_t end = block.find('\n', begin);
            const std::vector<std::string> fields =
                columns(block.substr(begin, end - begin));
            if (!fields.empty()) {
                current += fields.back() + "\n";
            }
            if (end == std::string::npos) {
                break;
            }
            begin = end + 1;
        }
        if (!current.empty()) {
            current.pop_back();
        }
        values.emplace_back(current);
    }
    return values;
}

// A bar chart with one position only reads no position outside of that
// position, however wide the bar is
void check_bar_single_position() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    auto ax = f->current_axes();
    ax->bar(v1{3}, v1{4});
    f->draw();
    check(contains(backend->commands, "set xrange [2.000000:4.000000]"),
          "bar with one position: the axes range", backend->commands);
}

// A stacked bar chart with more series than positions stacks the values of
// each position, and reads no value outside of the series it has
void check_barstacked_more_series() {
    const v1 x = {1, 2};
    const v2 Y = {{1, 2}, {3, 4}, {5, 6}};
    const std::vector<std::string> values = stacked_blocks(x, Y);
    check(values.size() == 3, "barstacked with three series: the bars",
          std::to_string(values.size()));
    if (values.size() == 3) {
        check(values[0] == "1 9\n2 12",
              "barstacked with three series: the top of the stacks", values[0]);
        check(values[1] == "1 4\n2 6",
              "barstacked with three series: the middle of the stacks",
              values[1]);
        check(values[2] == "1 1\n2 2",
              "barstacked with three series: the bottom of the stacks",
              values[2]);
    }
    check(stacked_blocks(x, Y) == stacked_blocks(Y),
          "barstacked with three series: the positions change nothing",
          values.empty() ? "" : values[0]);
}

// An empty first row has no values of its own, and the bars of the series
// below it still stand on the axis
void check_barstacked_empty_first_row() {
    const v1 x = {1, 2};
    const v2 Y = {{}, {1, 2}};
    const std::vector<std::string> values = stacked_blocks(x, Y);
    check(values.size() == 2, "barstacked with an empty first row: the bars",
          std::to_string(values.size()));
    if (values.size() == 2) {
        check(values[0] == "1 1\n2 2",
              "barstacked with an empty first row: the bars of the series "
              "below",
              values[0]);
        check(values[1] == "1 0\n2 0",
              "barstacked with an empty first row: the empty series",
              values[1]);
    }
    check(stacked_blocks(x, Y) == stacked_blocks(Y),
          "barstacked with an empty first row: the positions change nothing",
          values.empty() ? "" : values[0]);
}

// A stacked bar chart with values of both signs stacks the values above the
// axis and the values below it, and the positions change nothing
void check_barstacked_mixed_signs() {
    const v1 x = {1, 2};
    const v2 Y = {{3, 1}, {-1, 2}};
    const std::vector<std::string> values = stacked_blocks(x, Y);
    check(values.size() == 2, "barstacked with mixed signs: the bars",
          std::to_string(values.size()));
    if (values.size() == 2) {
        check(values[0] == "1 -1\n2 3",
              "barstacked with mixed signs: the values below the axis",
              values[0]);
        check(values[1] == "1 3\n2 1",
              "barstacked with mixed signs: the values above the axis",
              values[1]);
    }
    check(stacked_blocks(x, Y) == stacked_blocks(Y),
          "barstacked with mixed signs: the positions change nothing",
          values.empty() ? "" : values[0]);
}

// A missing value has no bar of its own, and the next series still stands on
// the values below it
void check_barstacked_missing_value() {
    const v1 x = {1, 2, 3};
    const v2 Y = {{1, 2, 3}, {matplot::NaN, 1, 1}, {1, 1, 1}};
    const std::vector<std::string> values = stacked_blocks(x, Y);
    check(!values.empty() && values[0] == "1 2\n2 4\n3 5",
          "barstacked with a missing value: the top of the stacks",
          values.empty() ? "" : values[0]);
    check(values == stacked_blocks(Y),
          "barstacked with a missing value: the positions change nothing",
          values.empty() ? "" : values[0]);
}

// A bar chart with an empty first row draws the bars of the rows with values
void check_bar_empty_first_row() {
    const v1 x = {1, 2};
    const v2 Y = {{}, {1, 2}};
    const std::vector<std::string> with_positions =
        block_values([&](matplot::axes_handle ax) { ax->bar(x, Y); });
    const std::vector<std::string> without_positions =
        block_values([&](matplot::axes_handle ax) { ax->bar(Y); });
    check(with_positions.size() == 1, "bar with an empty first row: the bars",
          std::to_string(with_positions.size()));
    if (with_positions.size() == 1) {
        check(with_positions[0] == "1\n2",
              "bar with an empty first row: the values of the bars",
              with_positions[0]);
    }
    check(with_positions == without_positions,
          "bar with an empty first row: the positions change no value",
          without_positions.empty() ? "" : without_positions[0]);
    auto f = matplot::figure(true);
    const double xmax = f->current_axes()->bar(Y)->xmax();
    check(xmax == 3., "bar with an empty first row: the range of the bars",
          std::to_string(xmax));
}

int main() {
    check_bar_single_position();
    check_barstacked_more_series();
    check_barstacked_empty_first_row();
    check_barstacked_mixed_signs();
    check_barstacked_missing_value();
    check_bar_empty_first_row();
    return failures;
}
