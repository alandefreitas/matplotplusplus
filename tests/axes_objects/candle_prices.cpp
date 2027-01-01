// The bodies, wicks and limits of a candlestick chart.

#include "recorder.h"

using namespace matplot;

int main() {
    const auto f = figure<recorder>(true);
    const auto r = std::dynamic_pointer_cast<recorder>(f->backend());
    const auto ax = f->current_axes();
    const auto commands = [&] {
        r->commands.clear();
        f->draw();
        return r->commands;
    };
    // wicks, rising bodies and falling bodies
    const auto blocks = [](const std::string &text) {
        size_t n = contains(text, "with vectors") ? 1 : 0;
        for (size_t i = text.find("with boxxyerror"); i != std::string::npos;
             i = text.find("with boxxyerror", i + 1)) {
            ++n;
        }
        return n;
    };

    const vector_1d open = {10, 12, 11};
    const vector_1d high = {13, 14, 12};
    const vector_1d low = {9, 10, 10};
    const vector_1d close = {12, 11, 11};

    // one that rises, one that falls, and one with equal prices
    auto h = ax->candle(open, high, low, close);
    h->body_width(0.5f);
    check(contains(commands(), "1 9 0 4\n    2 10 0 4\n    3 10 0 2\n"),
          "wicks", r->commands);
    check(
        contains(r->commands, "1 10 0.75 1.25 10 12\n    3 11 2.75 3.25 11 11"),
        "rising bodies", r->commands);
    check(contains(r->commands, "2 12 1.75 2.25 11 12"), "falling bodies",
          r->commands);
    check(blocks(r->commands) == 3, "elements", r->commands);
    check(h->xmin() == 0.75 && h->xmax() == 3.25, "range of x");
    check(h->ymin() == 9 && h->ymax() == 14, "range of y");

    // the first and the last candle have space beside them
    ax->candle(open, high, low, close);
    check(ax->xlim()[0] == 0. && ax->xlim()[1] == 4., "limits of x",
          std::to_string(ax->xlim()[0]) + " " + std::to_string(ax->xlim()[1]));

    // the other forms of the function, which work as the ones of the bars
    const vector_1d x = {10, 30, 20};
    h = ax->candle(x, open, high, low, close);
    check(h->x() == x, "x positions");
    check(ax->xlim()[0] == 0. && ax->xlim()[1] == 40., "limits of given x");
    const double open_array[] = {10, 12, 11};
    check(ax->candle(open_array, high, low, close)->open() == open,
          "array of prices");
    figure(f);
    check(candle(open, high, low, close)->close() == close, "free function");
    check(candle(ax, x, open, high, low, close)->x() == x,
          "free function with axes");

    // only rising candles need one element less
    ax->candle({1, 2}, {3, 4}, {0, 1}, {2, 3});
    check(blocks(commands()) == 2, "no falling bodies", r->commands);

    // a missing price leaves a gap
    h = ax->candle(open, {13, NaN, 12}, low, close);
    check(blocks(commands()) == 2 && !contains(r->commands, "nan"),
          "missing price", r->commands);

    // one entry in the legend, and a chart that joins others
    ax->legend({"Price"});
    check(contains(commands(), "title \"Price\""), "legend", r->commands);
    ax->hold(true);
    ax->plot(close);
    check(ax->children().size() == 2, "line over the candles");
    ax->hold(false);

    h->rising_color("w").falling_color({0.f, 0.f, 1.f}).edge_color("b");
    check(h->falling_color() == color_array{0.f, 0.f, 0.f, 1.f}, "color");
    check(h->edge_color() == h->falling_color(), "color from a name");

    bool refused = false;
    try {
        ax->candle(open, high, low, {12});
    } catch (const std::invalid_argument &) {
        refused = true;
    }
    check(refused, "vectors of different sizes");
    return failures;
}
