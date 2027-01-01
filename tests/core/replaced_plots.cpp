#include <functional>
#include <string>
#include <utility>
#include <vector>

#include <matplot/matplot.h>

#include "recorder.h"

// A plot that replaces another has the same commands as a plot in new axes
int main() {
    using namespace matplot;

    const std::vector<double> v = {1, 5, 2, 4};
    const std::vector<std::vector<double>> m = {{1, 2, 3}, {4, 5, 6}};
    const std::vector<std::string> names = {"a", "b", "c", "d"};
    using plot_function = std::function<void(axes_handle)>;
    using steps = std::vector<plot_function>;

    auto f = figure(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);
    auto draw = [&](const steps &functions) {
        // a figure with no axes
        f->tiledlayout(1, 1);
        const auto ax = f->add_axes();
        for (const auto &function : functions) {
            function(ax);
        }
        // what the last draw sends, and not the commands for the other plots
        r->commands.clear();
        f->draw();
        return r->commands;
    };

    const plot_function plot_v = [&](axes_handle ax) { ax->plot(v); };
    const plot_function heatmap_m = [&](axes_handle ax) { ax->heatmap(m); };
    const plot_function clear = [](axes_handle ax) { ax->clear(); };
    const plot_function settings = [](axes_handle ax) {
        ax->title("Speed");
        ax->xlabel("Time");
        ax->ylim({0, 10});
        ax->color("yellow");
    };

    const std::vector<std::pair<std::string, plot_function>> plots = {
        {"plot", plot_v},
        {"heatmap", heatmap_m},
        {"pcolor", [&](axes_handle ax) { ax->pcolor(m); }},
        {"imagesc", [&](axes_handle ax) { ax->imagesc(m); }},
        {"bar", [&](axes_handle ax) { ax->bar(v); }},
        {"barstacked", [&](axes_handle ax) { ax->barstacked(m); }},
        {"barstacked with x",
         [&](axes_handle ax) { ax->barstacked({2, 4}, m); }},
        {"candle", [&](axes_handle ax) { ax->candle(v, v, v, v); }},
        {"long bar", [&](axes_handle ax) { ax->bar(iota(1, 9)); }},
        {"hist", [&](axes_handle ax) { ax->hist(v); }},
        {"pareto", [&](axes_handle ax) { ax->pareto(v, names); }},
        {"pie", [&](axes_handle ax) { ax->pie(v); }},
        {"boxplot", [&](axes_handle ax) { ax->boxplot(v, names); }},
        {"stem", [&](axes_handle ax) { ax->stem(v); }},
        {"wordcloud", [&](axes_handle ax) { ax->wordcloud(names, v); }},
        {"polarplot", [&](axes_handle ax) { ax->polarplot(v, v); }},
        {"scatter3", [&](axes_handle ax) { ax->scatter3(v, v, v); }},
        {"graph", [&](axes_handle ax) { ax->graph({{0, 1}, {1, 2}}); }}};
    std::vector<std::string> expected;
    for (const auto &[name, function] : plots) {
        expected.emplace_back(draw({function}));
    }
    for (const auto &[first_name, first] : plots) {
        for (size_t i = 0; i < plots.size(); ++i) {
            const auto &[second_name, second] = plots[i];
            const std::string commands = draw({first, second});
            check(commands == expected[i], first_name + ", then " + second_name,
                  commands + "----\n" + expected[i]);
        }
        check(draw({first, clear, plot_v}) == expected[0],
              first_name + ", clear, then plot");
        check(draw({settings, first, plot_v}) == draw({settings, plot_v}),
              first_name + ", then plot, with settings");
    }

    // the points of a parallel plot have random positions
    check(draw({[&](axes_handle ax) { ax->parallelplot(m); }, plot_v}) ==
              expected[0],
          "parallelplot, then plot");

    // the map functions add to the map that is there
    const plot_function map = [&](axes_handle ax) { ax->geoplot(v, v); };
    check(draw({map, plot_v}) == expected[0], "map, then plot");
    check(contains(draw({map, map}), "Longitude"), "two lines on a map");

    // settings that the user changes after the first plot are not lost
    check(draw({heatmap_m, settings, plot_v}) == draw({settings, plot_v}),
          "settings after a heatmap");
    const plot_function ticks = [](axes_handle ax) {
        ax->x_axis().tick_values({1, 4});
    };
    check(contains(draw({heatmap_m, ticks, plot_v}), "set xtics"),
          "ticks after a heatmap");
    check(draw({heatmap_m, ticks, plot_v}) == draw({ticks, plot_v}),
          "only the ticks of the user after a heatmap");

    // what only adds to a plot keeps its settings
    const plot_function text = [](axes_handle ax) { ax->text(1, 1, "a"); };
    const plot_function arrow = [](axes_handle ax) { ax->arrow(1, 1, 2, 2); };
    check(contains(draw({heatmap_m, text, arrow}), "reverse"),
          "annotations over a heatmap", draw({heatmap_m, text, arrow}));
    check(draw({heatmap_m, text, plot_v}) == draw({plot_v}),
          "annotated heatmap, then plot");
    const plot_function hold_on = [](axes_handle ax) { ax->hold(true); };
    const plot_function hold_off = [](axes_handle ax) { ax->hold(false); };
    check(contains(draw({heatmap_m, hold_on, plot_v}), "reverse"),
          "plot over a heatmap");
    check(draw({heatmap_m, hold_on, plot_v, hold_off, plot_v}) ==
              draw({plot_v}),
          "plot after hold(off)");

    // a new size of the axes fits the limits of axis(equal) again, as the user
    // does not
    const plot_function pie = [&](axes_handle ax) { ax->pie(v); };
    const plot_function resize = [](axes_handle ax) {
        ax->position({.13f, .11f, .775f, .4f});
        ax->parent()->draw();
    };
    check(draw({pie, resize, plot_v}) == draw({resize, plot_v}),
          "plot after a pie in axes with a new size",
          draw({pie, resize, plot_v}) + "----\n" + draw({resize, plot_v}));

    // a plot in a copy of the axes does not change the record of the axes
    const plot_function plot_in_copy = [&](axes_handle ax) {
        ax->copy(f)->plot(v);
    };
    check(draw({heatmap_m, plot_in_copy, plot_v}) == expected[0],
          "heatmap, copy, then plot");

    return failures;
}
