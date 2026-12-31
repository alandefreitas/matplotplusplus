// A live view of the statistics of repeated runs of a made-up experiment.
// Page: docs/src/user/advanced-scenarios/scientific-research.md
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:experiment]
// One run of a made-up experiment: the yield of a reaction, in percent,
// with no catalyst, with catalyst A, or with catalyst B
double run_experiment(size_t condition, std::mt19937 &random) {
    const std::array<double, 3> true_mean = {62, 70, 73};
    // The same numbers with every compiler
    auto uniform = [&] { return (random() + 1.) / 4294967297.; };
    const double radius = std::sqrt(-2 * std::log(uniform()));
    const double normal = radius * std::cos(2 * matplot::pi * uniform());
    return true_mean[condition] + 6 * normal;
}
// --8<-- [end:experiment]

// --8<-- [start:interval]
// The 97.5% point of Student's t distribution, for the two sides of a 95%
// interval. This series is within 0.3% from 4 degrees of freedom on
double t_975(double df) {
    const double z = 1.959964;
    const double z3 = z * z * z;
    const double z5 = z3 * z * z;
    const double z7 = z5 * z * z;
    return z + (z3 + z) / (4 * df) +
           (5 * z5 + 16 * z3 + 3 * z) / (96 * df * df) +
           (3 * z7 + 19 * z5 + 17 * z3 - 15 * z) / (384 * df * df * df);
}

// A value with the half width of its 95% confidence interval
struct estimate {
    double value, half_width;
};

// The variance of the mean of the runs
double variance_of_mean(const std::vector<double> &runs) {
    const double mean = matplot::mean(runs);
    double squares = 0;
    for (double v : runs) {
        squares += (v - mean) * (v - mean);
    }
    const auto n = static_cast<double>(runs.size());
    return squares / (n - 1) / n;
}

estimate mean_of(const std::vector<double> &runs) {
    const auto n = static_cast<double>(runs.size());
    return {matplot::mean(runs),
            t_975(n - 1) * std::sqrt(variance_of_mean(runs))};
}

// The mean of b minus the mean of a, with Welch's interval, which lets the
// two conditions have different variances
estimate difference(const std::vector<double> &a,
                    const std::vector<double> &b) {
    const double va = variance_of_mean(a);
    const double vb = variance_of_mean(b);
    const double df = (va + vb) * (va + vb) /
                      (va * va / (static_cast<double>(a.size()) - 1) +
                       vb * vb / (static_cast<double>(b.size()) - 1));
    return {matplot::mean(b) - matplot::mean(a),
            t_975(df) * std::sqrt(va + vb)};
}
// --8<-- [end:interval]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 680);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<std::array<float, 4>, 3> colors = {
        {{0.f, 0.90f, 0.55f, 0.f},
         {0.f, 0.f, 0.25f, 0.55f},
         {0.f, 0.80f, 0.47f, 0.65f}}};
    const std::vector<double> zero = {0};

    // Above, each run as a point, and beside them the mean of the condition
    // with its interval
    auto top = f->add_axes({0.11f, 0.52f, 0.85f, 0.42f});
    top->hold(true);
    std::array<line_handle, 3> points;
    std::array<error_bar_handle, 3> means;
    for (size_t k = 0; k < 3; ++k) {
        points[k] = top->plot(zero, zero, "o");
        points[k]->color(colors[k]).marker_face_color(colors[k]).marker_size(5);
        means[k] = top->errorbar(zero, zero, zero);
        means[k]->color("black").line_width(2).marker("o");
        means[k]->marker_face(true).marker_size(7);
        means[k]->cap_size(8);
    }
    top->xlim({-0.5, 2.6});
    top->ylim({45, 90});
    top->xticks({0, 1, 2});
    top->x_axis().ticklabels({"No catalyst", "Catalyst A", "Catalyst B"});
    top->font_size(14);

    // Below, the difference between the two catalysts, with its interval
    auto bottom = f->add_axes({0.11f, 0.09f, 0.85f, 0.30f});
    bottom->hold(true);
    auto band = bottom->errorbar(zero, zero, zero);
    band->filled_curve(true);
    band->color({0.f, 0.80f, 0.80f, 0.80f});
    auto gap_line = bottom->plot(zero, zero);
    gap_line->color("black").line_width(3);
    bottom->plot(std::vector<double>{0, 64}, std::vector<double>{0, 0}, "--")
        ->color("black")
        .line_width(1.5);
    bottom->xlim({0, 64});
    bottom->ylim({-10, 15});
    bottom->xlabel("Runs of each condition");
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::array<std::vector<double>, 3> place, yields;
    std::vector<double> counted, gap, half_width;

    auto update_figure = [&] {
        for (size_t k = 0; k < 3; ++k) {
            points[k]->x_data(place[k]).y_data(yields[k]);
            const estimate mean = mean_of(yields[k]);
            means[k]->y_negative_delta({mean.half_width});
            means[k]->y_positive_delta({mean.half_width});
            means[k]
                ->x_data({static_cast<double>(k) + 0.35})
                .y_data({mean.value});
        }

        const estimate d = difference(yields[1], yields[2]);
        counted.push_back(static_cast<double>(yields[1].size()));
        gap.push_back(d.value);
        half_width.push_back(d.half_width);
        band->y_negative_delta(half_width);
        band->y_positive_delta(half_width);
        band->x_data(counted).y_data(gap);
        gap_line->x_data(counted).y_data(gap);

        top->title("Yield (%) after " + std::to_string(yields[0].size()) +
                   " runs of each");
        bottom->title("B minus A: " + num2str(d.value, "%.1f") +
                      " (95%: " + num2str(d.value - d.half_width, "%.1f") +
                      " to " + num2str(d.value + d.half_width, "%.1f") + ")");
        f->draw();

        // These runs are instant, so wait to make the changes visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Set before the first run, and not changed after looking
    constexpr int planned_runs = 64;
    std::mt19937 random(19);

    for (int run = 1; run <= planned_runs; ++run) {
        for (size_t k = 0; k < 3; ++k) {
            // Spreads the points of a condition, to tell them apart
            const double jitter = ((run * 37) % 21 - 10) / 60.;
            place[k].push_back(static_cast<double>(k) + jitter);
            // Replace with a run of your experiment or simulation
            yields[k].push_back(run_experiment(k, random));
        }

        // An interval needs a few runs
        if (run >= 5) {
            update_figure();
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
