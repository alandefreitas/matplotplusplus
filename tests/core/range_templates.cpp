#include <iostream>
#include <list>
#include <matplot/matplot.h>
#include <set>
#if __has_include(<version>)
#include <version>
#endif
#ifdef __cpp_lib_span
#include <span>
#endif
#ifdef __cpp_lib_ranges
#include <ranges>
#endif

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

// The range templates have to work with only the required arguments, and with
// part of the optional ones
int main() {
    using namespace matplot;
    auto f = figure(true);
    auto ax = f->current_axes();

    const std::set<int> s = {1, 2, 3};
    const std::vector<std::set<int>> ss = {{1, 2}, {3, 4}};
    const std::list<std::pair<size_t, size_t>> edges = {{0, 1}, {1, 2}};
    const std::vector<std::string> words = {"a", "b", "c"};
    const std::vector<double> v = {1, 2, 3};

    check(ax->scatter(s, s)->y_data() == v, "scatter");
    ax->scatter(s, s, s);
    ax->scatter(s, s, 5.);
    check(ax->scatter3(s, s, s)->y_data() == v, "scatter3");
    ax->scatter3(s, s, s, s);
    check(ax->polarscatter(s, s)->y_data().size() == 3, "polarscatter");
    ax->polarscatter(s, s, s);
    check(ax->geoscatter(s, s)->y_data() == v, "geoscatter");
    ax->geoscatter(s, s, s);
    ax->geobubble(s, s);
    ax->geobubble(s, s, s);
    ax->geodensityplot(s, s);
    ax->pie(s);
    // missing explode values are 0, so only the second slice moves
    auto exploded = ax->pie(s, {0, 1});
    check(exploded->x()[1] != 0. && exploded->x()[2] == 0. &&
              exploded->y()[2] == 0.,
          "pie with fewer explode values than slices");
    // numbers in braces are the explode values and strings are the labels
    check(ax->pie(s, {0, 0, 0}) != nullptr, "pie with explode in braces");
    check(ax->pie(s, {"x", "y", "z"}) != nullptr, "pie with labels in braces");
    // two strings in braces are labels, not a pair of iterators
    check(ax->pie(v, {"x", "y"}) != nullptr, "pie with two labels");
    check(ax->pie(v, {0, 0}) != nullptr, "pie with two explode values");
    check(ax->pie({1., 2.}, {"x", "y"}) != nullptr, "pie with only braces");
    ax->wordcloud(words, s);
    check(ax->pie(s, words) != nullptr, "pie with labels");
    ax->wordcloud("a b c d", words, " ", 10, s);
    ax->fence(ss, ss, ss);
    ax->mesh(ss, ss, ss);
    ax->meshc(ss, ss, ss);
    ax->meshz(ss, ss, ss);
    ax->ribbon(ss, ss, ss);
    ax->surfc(ss, ss, ss);
    ax->waterfall(ss, ss, ss);
    ax->graph(edges);
    ax->graph(edges, s);
    ax->graph(edges, "-o");
    ax->digraph(edges);
    ax->stem3(ss);
    ax->boxchart(v);

    scatter(s, s);
    pie(s, words);
    pie(v, {0, 1});
    pie(v, {"x", "y"});
    pie(v, {0, 1}, {"x", "y"});
    pie(ax, v, {0, 1});
    pie(ax, v, {"x", "y"});
    const auto product = [](double a, double b) { return a * b; };
    fcontour(product, {-1., 1., -1., 1.});
    fcontour(ax, product, {-1., 1., -1., 1.});

    // anything that works in a range-based for is a range
    const int y[] = {1, 2, 3};
    double m[2][3] = {{1, 2, 3}, {4, 5, 6}};
    check(ax->plot(y, y)->y_data() == v, "plot of arrays");
    check(plot(y)->y_data() == v, "free plot of an array");
    check(plot(y, "--r")->y_data() == v, "plot of an array with a line spec");
    check(scatter(y, y)->y_data() == v, "scatter of arrays");
    bar(y);
    hist(y);
    check(polarplot(y)->y_data() == v, "polarplot of an array");
    check(polarplot(s, "--")->y_data() == v, "polarplot of a set");
    const std::list<double> c = {4, 5, 6};
    check(quiver(y, y, y, y, c)->y_data() == v, "quiver with colors");
    check(quiver3(y, y, y, y, y, y, c)->y_data() == v, "quiver3 with colors");
    quiver(m, m, m, m, m);
    quiver3(m, m, m, m, m);
    quiver3(m, m, m, m, m, m, m);
    const std::pair<int, int> array_of_edges[] = {{0, 1}, {1, 2}};
    graph(array_of_edges);
    digraph(array_of_edges);
    heatmap(m);
    surf(m, m, m);
#ifdef __cpp_lib_span
    const std::span<const int> span{y};
    check(plot(span, span)->y_data() == v, "plot of spans");
    area(span);
#endif
#ifdef __cpp_lib_ranges
    const auto numbers = std::views::iota(1, 4);
    const auto squares =
        numbers | std::views::transform([](int i) { return i * i; });
    check(plot(numbers, squares)->y_data() == std::vector<double>{1, 4, 9},
          "plot of views");
    bar(numbers, squares);
#endif

    // text is not a list of numbers
    static_assert(!is_iterable_value_v<char[4]>);
    static_assert(!is_iterable_value_v<wchar_t[4]>);
    static_assert(!is_iterable_value_v<const char *[2]>);
    static_assert(!is_iterable_v<double>);
    static_assert(is_iterable_value_v<double[3]>);
    static_assert(is_iterable_iterable_v<double[2][3]>);
    static_assert(!is_iterable_value_v<std::vector<std::string>>);
    static_assert(!is_iterable_iterable_v<std::vector<std::string>>);
    static_assert(!is_iterable_value_v<std::wstring>);
    static_assert(!is_iterable_value_v<std::u16string>);
    static_assert(is_iterable_value_v<std::vector<double>>);
    static_assert(is_iterable_iterable_v<std::vector<std::vector<double>>>);
    wordcloud("a b c d", words, " ", 10, s);
    surfc(ss, ss, ss);
    graph(edges);

    // A string after the required arguments is still a line spec
    const std::string spec = "o";
    ax->polarscatter(s, s, spec);
    ax->polarscatter(v, v, spec);
    ax->scatter3(s, s, s, spec);

    // A std::string is not a list of numbers, so it must not be a second line
    // made of its character codes
    ax->hold(false);
    const std::string dashed = "r--";
    auto is_dashed = [](auto line) {
        return line->line_spec().line_style() ==
               line_spec::line_style::dashed_line;
    };
    auto check_one = [&](auto line, const std::string &name) {
        check(is_dashed(line) && ax->children().size() == 1,
              name + " with a std::string line spec");
    };
    check_one(ax->plot(v, v, dashed), "plot");
    check_one(ax->plot(s, s, dashed), "plot of sets");
    check_one(ax->plot(v, dashed), "plot of y");
    check_one(ax->semilogx(v, v, dashed), "semilogx");
    check_one(ax->semilogy(v, v, dashed), "semilogy");
    check_one(ax->loglog(v, v, dashed), "loglog");
    check_one(ax->plot3(v, v, v, dashed), "plot3");
    check_one(ax->stairs(v, v, dashed), "stairs");
    check_one(ax->errorbar(v, v, v, dashed), "errorbar");
    check_one(ax->polarplot(v, v, dashed), "polarplot");
    check_one(ax->stem(v, v, dashed), "stem");
    check_one(ax->stem3(v, v, v, dashed), "stem3");
    // fill and geoplot keep the other objects of the axes
    for (const auto &line : {ax->fill(v, v, dashed), ax->geoplot(v, v, dashed)}) {
        check(is_dashed(line) && line->y_data() == v,
              "fill or geoplot with a std::string line spec");
    }
    check_one(semilogy(v, v, dashed), "free semilogy");
    check_one(ax->graph(edges, dashed), "graph");
    check_one(ax->digraph(edges, dashed), "digraph");

    // For the labels of a graph, a string is a list of letters
    auto labelled = ax->graph(edges);
    labelled->node_labels(std::string("ABC"));
    check(labelled->node_labels() == std::vector<std::string>{"A", "B", "C"}, "node labels of a string");
    labelled->node_labels(std::string_view("ABC"));
    check(labelled->node_labels() == std::vector<std::string>{"A", "B", "C"},
          "node labels of a string_view");
    labelled->edge_labels(std::string("de"));
    check(labelled->edge_labels().size() == 2, "edge labels of a string");

    return failures;
}
