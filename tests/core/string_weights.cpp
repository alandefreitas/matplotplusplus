#include <list>
#include <matplot/matplot.h>

// The build of each CALL must fail, see CMakeLists.txt
int main() {
    using namespace matplot;
    auto ax = figure(true)->current_axes();
    const std::list<std::pair<size_t, size_t>> edges = {{0, 1}, {1, 2}};
    const std::vector<std::pair<size_t, size_t>> pairs = {{0, 1}, {1, 2}};
    const std::string line_spec = "-or";
#if CALL == 1
    ax->graph(edges, line_spec);
#elif CALL == 2
    ax->digraph(pairs, line_spec);
#elif CALL == 3
    graph(pairs, line_spec);
#else
    digraph(ax, edges, line_spec);
#endif
    return 0;
}
