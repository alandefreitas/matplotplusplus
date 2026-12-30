// The code of docs/src/user/common-scenarios/scientific-research.md
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:data]
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// A square plate of side 1. The top edge is at 100 sin(pi x) degrees and the
// other edges are at 0 degrees
double top_edge(double x) { return 100. * std::sin(pi * x); }

// The exact temperature, known for this problem
double exact_temperature(double x, double y) {
    return top_edge(x) * std::sinh(pi * y) / std::sinh(pi);
}

// The finite difference solution on a grid with n intervals in each direction.
// temperature[j][i] is at x = i / n and y = j / n
vector<vector<double>> solve_plate(size_t n) {
    vector<vector<double>> u(n + 1, vector<double>(n + 1, 0.));
    for (size_t i = 0; i <= n; ++i) {
        u[n][i] = top_edge(static_cast<double>(i) / static_cast<double>(n));
    }
    // Successive over-relaxation: each point moves towards the average of its
    // four neighbors
    const double omega = 2. / (1. + std::sin(pi / static_cast<double>(n)));
    double largest_change = 1.;
    while (largest_change > 1e-10) {
        largest_change = 0.;
        for (size_t j = 1; j < n; ++j) {
            for (size_t i = 1; i < n; ++i) {
                const double average =
                    (u[j - 1][i] + u[j + 1][i] + u[j][i - 1] + u[j][i + 1]) /
                    4.;
                const double change = omega * (average - u[j][i]);
                u[j][i] += change;
                largest_change = std::max(largest_change, std::abs(change));
            }
        }
    }
    return u;
}

// The largest distance between the solution and the exact temperature
double largest_error(size_t n) {
    const auto u = solve_plate(n);
    const double h = 1. / static_cast<double>(n);
    double error = 0.;
    for (size_t j = 0; j <= n; ++j) {
        for (size_t i = 0; i <= n; ++i) {
            const double exact = exact_temperature(static_cast<double>(i) * h,
                                                   static_cast<double>(j) * h);
            error = std::max(error, std::abs(u[j][i] - exact));
        }
    }
    return error;
}
// --8<-- [end:data]

// --8<-- [start:temperature]
void plot_temperature(axes_handle ax) {
    auto [x, y] = meshgrid(linspace(0., 1., 65));
    const auto temperature = solve_plate(64);
    // A color for each 10 degrees. The two levels around 0 give the band from
    // 0 to 10 degrees its own color, down to the edges of the plate
    vector<double> levels = {-0.001, 0.001};
    for (double level : iota(10., 10., 100.)) {
        levels.push_back(level);
    }
    auto bands = ax->contourf(x, y, temperature, levels);
    // No lines between the bands, the colors show the levels. The line color
    // is {transparency, red, green, blue}
    bands->color({1.f, 0.f, 0.f, 0.f});
    ax->color_box(true);
    ax->color_box_range(0., 100.);
    ax->xlabel("x");
    ax->ylabel("y");
}
// --8<-- [end:temperature]

// --8<-- [start:convergence]
void plot_convergence(axes_handle ax) {
    const vector<size_t> grids = {4, 8, 16, 32, 64, 128};
    vector<double> spacing, error, second_order;
    for (size_t n : grids) {
        spacing.push_back(1. / static_cast<double>(n));
        error.push_back(largest_error(n));
    }
    // A line that falls with the square of the spacing, to compare the slope
    for (double h : spacing) {
        second_order.push_back(2. * error[0] * std::pow(h / spacing[0], 2));
    }

    auto reference = ax->loglog(spacing, second_order, "--");
    reference->color("black").line_width(1);
    ax->hold(true);
    auto measured = ax->loglog(spacing, error, "o-");
    measured->color("blue").line_width(2).marker_size(7);
    measured->marker_face(true);

    ax->xlim({1. / 180., 1. / 3.});
    ax->ylim({1e-3, 100.});
    ax->x_axis().tick_values(
        {1. / 128, 1. / 64, 1. / 32, 1. / 16, 1. / 8, 1. / 4});
    ax->x_axis().ticklabels({"1/128", "1/64", "1/32", "1/16", "1/8", "1/4"});
    ax->xlabel("Grid spacing h");
    ax->ylabel("Largest error (degrees)");
    auto l = matplot::legend(ax, {"Order 2", "Computed"});
    l->location(legend::general_alignment::topleft);
}
// --8<-- [end:convergence]

// --8<-- [start:figure]
void plot_paper_figure(figure_handle f) {
    auto plate = f->add_axes({0.08f, 0.17f, 0.465f, 0.70f});
    plot_temperature(plate);
    plate->title("(a) Temperature");

    auto convergence = f->add_axes({0.67f, 0.17f, 0.31f, 0.70f});
    plot_convergence(convergence);
    convergence->title("(b) Largest error (degrees)");
    // The title says it, and the label would run into the color bar in a PDF
    convergence->ylabel("");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_scientific_research() {
    // --8<-- [start:save]
    auto f = figure(true);
    f->size(900, 540);
    plot_paper_figure(f);
    f->save("scientific_research.svg");
    // The same figure for a LaTeX document
    f->save("scientific_research.pdf");
    // --8<-- [end:save]

    auto g = figure(true);
    g->size(560, 440);
    auto plate = g->add_axes({0.11f, 0.13f, 0.70f, 0.82f});
    plot_temperature(plate);
    plate->font_size(12);
    g->save("temperature.svg");

    auto c = figure(true);
    c->size(700, 440);
    auto errors = c->add_axes({0.12f, 0.13f, 0.83f, 0.82f});
    plot_convergence(errors);
    errors->font_size(12);
    c->save("convergence.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_paper_figure(f);

    // What the page says about these numbers
    double previous = 0.;
    bool second_order = true;
    for (size_t n : {4, 8, 16, 32, 64, 128}) {
        const double error = largest_error(n);
        std::cout << "n = " << n << ": error " << error;
        if (previous != 0.) {
            const double order = std::log2(previous / error);
            std::cout << ", order " << order;
            second_order = second_order && std::abs(order - 2.) < 0.2;
        }
        std::cout << "\n";
        previous = error;
    }
    const auto u = solve_plate(64);
    std::cout << "Center of the plate: " << u[32][32] << " degrees\n";
    return second_order ? 0 : 1;
}
