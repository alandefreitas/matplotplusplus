// A live view of a convergence study of a finite difference solver. Page:
// docs/src/user/advanced-scenarios/scientific-research.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:solver]
// The temperature of a square plate of side 1. The top edge is at
// 100 sin(pi x) degrees and the other edges are at 0 degrees. The grid has n
// intervals in each direction
class plate {
  public:
    explicit plate(size_t n)
        : n_(n), u_((n + 1) * (n + 1), 0.), exact_(u_.size()),
          omega_(2 / (1 + std::sin(matplot::pi / static_cast<double>(n)))) {
        const double h = 1. / static_cast<double>(n);
        for (size_t j = 0; j <= n; ++j) {
            for (size_t i = 0; i <= n; ++i) {
                // This problem has an exact solution
                exact_[at(i, j)] =
                    100 * std::sin(matplot::pi * static_cast<double>(i) * h) *
                    std::sinh(matplot::pi * static_cast<double>(j) * h) /
                    std::sinh(matplot::pi);
            }
        }
        for (size_t i = 0; i <= n; ++i) {
            u_[at(i, n)] = exact_[at(i, n)];
        }
    }

    // One sweep of successive over-relaxation: each point moves towards the
    // average of its four neighbors. Returns the largest move
    double sweep() {
        double largest = 0;
        for (size_t j = 1; j < n_; ++j) {
            for (size_t i = 1; i < n_; ++i) {
                const double average = (u_[at(i - 1, j)] + u_[at(i + 1, j)] +
                                        u_[at(i, j - 1)] + u_[at(i, j + 1)]) /
                                       4;
                const double move = omega_ * (average - u_[at(i, j)]);
                u_[at(i, j)] += move;
                largest = std::max(largest, std::abs(move));
            }
        }
        return largest;
    }

    // The largest distance to the exact temperature
    double error() const {
        double largest = 0;
        for (size_t k = 0; k < u_.size(); ++k) {
            largest = std::max(largest, std::abs(u_[k] - exact_[k]));
        }
        return largest;
    }

  private:
    size_t at(size_t i, size_t j) const { return j * (n_ + 1) + i; }

    size_t n_;
    std::vector<double> u_, exact_;
    double omega_;
};
// --8<-- [end:solver]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 680);
    const std::vector<size_t> grids = {16, 32, 64, 128};
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::vector<std::array<float, 4>> colors = {
        {0.f, 0.90f, 0.55f, 0.f},
        {0.f, 0.f, 0.25f, 0.55f},
        {0.f, 0.80f, 0.47f, 0.65f},
        {0.f, 0.f, 0.f, 0.f}};

    // Above, the error of each grid while the solver runs
    auto top = f->add_axes({0.13f, 0.52f, 0.83f, 0.42f});
    top->hold(true);
    std::vector<line_handle> curves;
    for (size_t k = 0; k < grids.size(); ++k) {
        curves.push_back(
            top->semilogy(std::vector<double>{-1}, std::vector<double>{1}));
        curves[k]->color(colors[k]).line_width(3);
    }
    top->xlim({0, 600});
    top->ylim({0.001, 100});
    top->xlabel("Sweeps");
    top->x_axis().label_font_size(14);
    top->font_size(14);
    std::vector<std::string> names;
    for (size_t n : grids) {
        names.push_back("h = 1/" + std::to_string(n));
    }
    auto key = matplot::legend(top, names);
    key->location(legend::general_alignment::topright);
    key->font_size(14);
    key->box(false);

    // Below, the error that is left on each grid, against its spacing h
    auto bottom = f->add_axes({0.13f, 0.09f, 0.83f, 0.30f});
    // A line that falls with the square of h, through the coarsest grid
    auto second_order = bottom->loglog(std::vector<double>{1. / 16, 1. / 128},
                                       std::vector<double>{1, 1}, "--");
    second_order->color("black").line_width(1.5);
    bottom->hold(true);
    std::vector<line_handle> dots;
    for (size_t k = 0; k < grids.size(); ++k) {
        dots.push_back(bottom->loglog(std::vector<double>{1},
                                      std::vector<double>{1}, "o"));
        dots[k]->color(colors[k]).marker_size(11).marker_face(true);
    }
    bottom->xlim({1. / 180, 1. / 11});
    bottom->ylim({0.001, 0.3});
    bottom->x_axis().tick_values({1. / 128, 1. / 64, 1. / 32, 1. / 16});
    bottom->x_axis().ticklabels({"1/128", "1/64", "1/32", "1/16"});
    bottom->title("Error left (degrees), dashed line: order 2");
    bottom->xlabel("Grid spacing h");
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    auto update_figure = [&](size_t k, const std::vector<double> &sweeps,
                             const std::vector<double> &errors, bool done) {
        curves[k]->x_data(sweeps).y_data(errors);
        const std::string h = "1/" + std::to_string(grids[k]);
        if (done) {
            const double spacing = 1. / static_cast<double>(grids[k]);
            dots[k]->x_data({spacing}).y_data({errors.back()});
            // The line of order 2 starts at the coarsest grid
            if (k == 0) {
                second_order->y_data({errors.back(), errors.back() / 64});
            }
        }
        top->title("Largest error (degrees), h = " + h + ", sweep " +
                   std::to_string(sweeps.size()));
        f->draw();

        // These grids are small and fast, so wait to make the changes
        // visible. A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    for (size_t k = 0; k < grids.size(); ++k) {
        // Replace with your solver, one object for each grid
        plate solver(grids[k]);
        std::vector<double> sweeps, errors;
        bool done = false;

        while (!done) {
            done = solver.sweep() < 1e-8;
            sweeps.push_back(static_cast<double>(sweeps.size() + 1));
            errors.push_back(solver.error());

            if (done || sweeps.size() % 10 == 0) {
                update_figure(k, sweeps, errors, done);
            }
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
