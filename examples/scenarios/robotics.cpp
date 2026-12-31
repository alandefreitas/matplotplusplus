// A live view of two Kalman filters that track a robot. Page:
// docs/src/user/advanced-scenarios/robotics.md
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:sensor]
struct point {
    double x, y;
};

// What the robot reports: its true position, known only in a test, and the
// noisy position of its sensor
struct reading {
    point truth, measured;
};

// The time between two readings of the sensor, in s, and its noise, in m
constexpr double reading_period = 0.5;
constexpr double sensor_noise = 0.8;

// A made-up robot that drives a figure eight in two minutes, in place of a
// real sensor or a log
class simulated_robot {
  public:
    reading next() {
        const double t = reading_period * step_++;
        const point p = {10 * std::sin(2 * matplot::pi * t / 120),
                         5 * std::sin(4 * matplot::pi * t / 120)};
        const double noise_x = sensor_noise * normal();
        const double noise_y = sensor_noise * normal();
        return {p, {p.x + noise_x, p.y + noise_y}};
    }

  private:
    // The same numbers with every compiler
    double uniform() { return (random_() + 1.) / 4294967297.; }
    double normal() {
        const double radius = std::sqrt(-2 * std::log(uniform()));
        return radius * std::cos(2 * matplot::pi * uniform());
    }

    std::mt19937 random_{5};
    int step_{0};
};
// --8<-- [end:sensor]

// --8<-- [start:filter]
// A Kalman filter that assumes the robot keeps its velocity, up to a random
// acceleration with the given deviation, in m/s²
class kalman_filter {
  public:
    // The sensor gives a position every `period` s, with `noise` m of noise
    kalman_filter(double acceleration, double period, double noise)
        : q_(acceleration * acceleration), period_(period), r_(noise * noise),
          pp_(r_) {}

    // Takes a measurement and returns the estimate of the position
    point step(const point &z) {
        if (first_) {
            x_.position = z.x;
            y_.position = z.y;
            first_ = false;
        } else {
            predict(period_);
            update(z);
        }
        return {x_.position, y_.position};
    }

    // The deviation that the filter expects in its error, in x and in y
    double sigma() const { return std::sqrt(pp_); }

  private:
    struct axis {
        double position{0}, velocity{0};
    };

    void predict(double dt) {
        x_.position += x_.velocity * dt;
        y_.position += y_.velocity * dt;
        pp_ += dt * (2 * pv_ + dt * vv_) + q_ * dt * dt * dt * dt / 4;
        pv_ += dt * vv_ + q_ * dt * dt * dt / 2;
        vv_ += q_ * dt * dt;
    }

    static void correct(axis &a, double measured, double gain_p,
                        double gain_v) {
        const double innovation = measured - a.position;
        a.position += gain_p * innovation;
        a.velocity += gain_v * innovation;
    }

    void update(const point &z) {
        const double s = pp_ + r_;
        const double gain_p = pp_ / s;
        const double gain_v = pv_ / s;
        correct(x_, z.x, gain_p, gain_v);
        correct(y_, z.y, gain_p, gain_v);
        vv_ -= gain_v * pv_;
        pv_ -= gain_p * pv_;
        pp_ -= gain_p * pp_;
    }

    double q_, period_, r_;
    axis x_, y_;
    // Covariance of position and velocity, the same in x and in y
    double pp_, pv_{0}, vv_{1};
    bool first_{true};
};
// --8<-- [end:filter]

// --8<-- [start:check]
// What one filter did so far, to plot it, and how many of its errors in y are
// outside two of the deviations that it expects
struct track {
    std::vector<double> x, y, error, upper, lower;
    int outside{0};

    void add(const point &estimate, double sigma, const point &truth) {
        x.push_back(estimate.x);
        y.push_back(estimate.y);
        error.push_back(estimate.y - truth.y);
        upper.push_back(2 * sigma);
        lower.push_back(-2 * sigma);
        outside += std::abs(error.back()) > upper.back();
    }
};

// The lines of the error of one filter
struct error_plot {
    matplot::axes_handle axes;
    matplot::line_handle error, upper, lower;
};
// --8<-- [end:check]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 720);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};
    const std::array<float, 4> pink = {0.f, 0.80f, 0.47f, 0.65f};
    const std::array<float, 4> black = {0.f, 0.f, 0.f, 0.f};
    const std::vector<double> zero = {0};

    // Above, the map. The limits have the shape of the axes, so 1 m is as
    // long in x as in y
    auto map = f->add_axes({0.11f, 0.52f, 0.85f, 0.43f});
    map->hold(true);
    auto measured_dots = map->plot(zero, zero, ".");
    measured_dots->color(pink).marker_size(8);
    auto truth_line = map->plot(zero, zero, "--");
    truth_line->color(black).line_width(1.5);
    auto careful_path = map->plot(zero, zero);
    careful_path->color(blue).line_width(3);
    auto sure_path = map->plot(zero, zero);
    sure_path->color(orange).line_width(3);
    map->xlim({-13, 13});
    map->ylim({-7.5, 8.5});
    map->font_size(14);
    auto key =
        matplot::legend(map, std::vector<std::string>{"Measured", "True path",
                                                      "Careful", "Too sure"});
    key->location(legend::general_alignment::top);
    key->horizontal(true);
    key->font_size(13);
    key->box(false);

    // Below, the error of each filter in y, between the dashed lines of two
    // deviations that the filter itself expects
    auto error_panel = [&](float bottom_edge,
                           const std::array<float, 4> &color) {
        auto ax = f->add_axes({0.11f, bottom_edge, 0.85f, 0.15f});
        ax->hold(true);
        auto error = ax->plot(zero, zero);
        error->color(color).line_width(2.5);
        auto upper = ax->plot(zero, zero, "--");
        upper->color(black).line_width(1.5);
        auto lower = ax->plot(zero, zero, "--");
        lower->color(black).line_width(1.5);
        ax->xlim({0, 120});
        ax->ylim({-4, 4});
        ax->yticks({-4, -2, 0, 2, 4});
        ax->font_size(14);
        return error_plot{ax, error, upper, lower};
    };
    const error_plot careful_plot = error_panel(0.28f, blue);
    const error_plot sure_plot = error_panel(0.07f, orange);
    // The panel below has the same time axis
    careful_plot.axes->xticks({});
    sure_plot.axes->xlabel("Time (s)");
    sure_plot.axes->x_axis().label_font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::vector<double> time, true_x, true_y, measured_x, measured_y;
    track careful, sure;

    auto update_figure = [&] {
        measured_dots->x_data(measured_x).y_data(measured_y);
        truth_line->x_data(true_x).y_data(true_y);
        careful_path->x_data(careful.x).y_data(careful.y);
        sure_path->x_data(sure.x).y_data(sure.y);
        careful_plot.error->x_data(time).y_data(careful.error);
        careful_plot.upper->x_data(time).y_data(careful.upper);
        careful_plot.lower->x_data(time).y_data(careful.lower);
        sure_plot.error->x_data(time).y_data(sure.error);
        sure_plot.upper->x_data(time).y_data(sure.upper);
        sure_plot.lower->x_data(time).y_data(sure.lower);

        const std::string count =
            " of " + std::to_string(time.size()) + " errors outside";
        map->title("Position (m) after " + num2str(time.back(), "%.0f") + " s");
        careful_plot.axes->title("Error in y, careful (m): " +
                                 std::to_string(careful.outside) + count);
        sure_plot.axes->title("Error in y, too sure (m): " +
                              std::to_string(sure.outside) + count);
        f->draw();

        // These readings are instant, so wait to make the motion visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace with your sensor, log or message queue
    simulated_robot robot;
    // Two tunings of the same filter
    kalman_filter careful_filter(0.12, reading_period, sensor_noise);
    kalman_filter sure_filter(0.01, reading_period, sensor_noise);

    for (int i = 0; i <= 240; ++i) {
        const reading r = robot.next();
        const point a = careful_filter.step(r.measured);
        const point b = sure_filter.step(r.measured);

        time.push_back(reading_period * i);
        true_x.push_back(r.truth.x);
        true_y.push_back(r.truth.y);
        measured_x.push_back(r.measured.x);
        measured_y.push_back(r.measured.y);
        careful.add(a, careful_filter.sigma(), r.truth);
        sure.add(b, sure_filter.sigma(), r.truth);

        // Update the plot every 4 readings: 2 s of the robot
        if (i % 4 == 0) {
            update_figure();
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
