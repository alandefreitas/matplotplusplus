#include <cmath>
#include <iostream>
#include <matplot/matplot.h>

using edge_list = std::vector<std::pair<size_t, size_t>>;
using layout = matplot::network::layout;

// The path 0 - 1 - 2 has vertex 1 halfway between the other two
bool is_path(matplot::axes_handle ax, layout algorithm,
             const edge_list &edges) {
    auto g = ax->digraph(edges);
    g->layout_algorithm(algorithm);
    // The limits depend on the positions, so this runs the layout
    g->xmax();
    const auto &x = g->x_data();
    const auto &y = g->y_data();
    auto distance = [&](size_t a, size_t b) {
        return std::hypot(x[a] - x[b], y[a] - y[b]);
    };
    double half = distance(0, 2) / 2;
    return std::abs(distance(0, 1) - half) < 0.1 * half &&
           std::abs(distance(1, 2) - half) < 0.1 * half;
}

int main() {
    auto f = matplot::figure(true);
    auto ax = f->current_axes();
    int failures = 0;
    for (layout algorithm : {layout::kawai, layout::force}) {
        for (const edge_list &edges :
             {edge_list{{0, 1}, {1, 2}}, edge_list{{2, 1}, {1, 0}},
              edge_list{{0, 1}, {2, 1}},
              edge_list{{0, 1}, {1, 0}, {1, 2}, {2, 1}}}) {
            if (!is_path(ax, algorithm, edges)) {
                ++failures;
                std::cerr << (algorithm == layout::kawai ? "kawai" : "force")
                          << ": wrong layout for the edges";
                for (const auto &[from, to] : edges) {
                    std::cerr << " " << from << "->" << to;
                }
                std::cerr << "\n";
            }
        }
    }
    return failures;
}
