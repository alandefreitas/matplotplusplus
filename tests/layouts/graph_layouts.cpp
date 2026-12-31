#include <cmath>
#include <iostream>
#include <matplot/matplot.h>
#include <memory>
#include <string>

#include "recorder.h"

using edge_list = std::vector<std::pair<size_t, size_t>>;
using layout = matplot::network::layout;

// The number of data blocks of the commands
size_t data_blocks(const std::string &commands) {
    size_t blocks = 0;
    size_t position = commands.find("<< EOD");
    while (position != std::string::npos) {
        ++blocks;
        position = commands.find("<< EOD", position + 1);
    }
    return blocks;
}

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

// A graph draws its edges when the layout is computed while the axes are
// drawn, which is what happens when the algorithm is set after the graph is
// created or when the axes already have a graph
void check_graph_draws_with_a_late_layout() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>();
    f->backend(backend);
    auto ax = f->current_axes();
    const edge_list edges{{0, 1}, {1, 2}};
    auto g = ax->graph(edges);
    g->layout_algorithm(layout::force);
    f->draw();
    check(data_blocks(backend->commands) == 3,
          "graph with a late layout: the data of the graph",
          std::to_string(data_blocks(backend->commands)));

    auto f2 = matplot::figure(true);
    auto backend2 = std::make_shared<recorder>();
    f2->backend(backend2);
    auto ax2 = f2->current_axes();
    ax2->graph(edges);
    matplot::hold(ax2, true);
    ax2->graph(edges);
    f2->draw();
    check(data_blocks(backend2->commands) == 6,
          "graph after another graph: the data of both graphs",
          std::to_string(data_blocks(backend2->commands)));
}

int main() {
    auto f = matplot::figure(true);
    auto ax = f->current_axes();
    check_graph_draws_with_a_late_layout();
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
