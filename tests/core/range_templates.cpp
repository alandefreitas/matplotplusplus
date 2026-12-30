#include <iostream>
#include <list>
#include <matplot/matplot.h>
#include <set>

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
    wordcloud("a b c d", words, " ", 10, s);
    surfc(ss, ss, ss);
    graph(edges);

    // A string after the required arguments is still a line spec
    const std::string spec = "o";
    ax->polarscatter(s, s, spec);
    ax->polarscatter(v, v, spec);
    ax->scatter3(s, s, s, spec);

    return failures;
}
