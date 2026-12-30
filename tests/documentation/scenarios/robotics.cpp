// The code of docs/src/user/common-scenarios/robotics.md
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:data]
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// The same noise with every compiler, unlike std::normal_distribution
class noise {
  public:
    explicit noise(std::uint64_t seed) : state_(seed) {}
    // A number from a normal distribution with mean 0 and deviation 1
    double normal() {
        const double radius = std::sqrt(-2. * std::log(uniform()));
        return radius * std::cos(2. * matplot::pi * uniform());
    }

  private:
    // splitmix64, as a number in (0, 1]
    double uniform() {
        std::uint64_t z = (state_ += 0x9e3779b97f4a7c15);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
        z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
        z ^= z >> 31;
        return (static_cast<double>(z >> 11) + 1.) * 0x1.0p-53;
    }
    std::uint64_t state_;
};

// A Kalman filter for one axis, with a constant velocity model
struct kalman_filter {
    double position;
    double velocity{0.};
    // Covariance of position and velocity
    double p_pp, p_pv{0.}, p_vv{1.};

    void predict(double dt, double acceleration_variance) {
        const double q = acceleration_variance;
        position += velocity * dt;
        p_pp += dt * (2. * p_pv + dt * p_vv) + q * dt * dt * dt * dt / 4.;
        p_pv += dt * p_vv + q * dt * dt * dt / 2.;
        p_vv += q * dt * dt;
    }

    void update(double measurement, double measurement_variance) {
        const double s = p_pp + measurement_variance;
        const double gain_p = p_pp / s;
        const double gain_v = p_pv / s;
        const double innovation = measurement - position;
        position += gain_p * innovation;
        velocity += gain_v * innovation;
        p_vv -= gain_v * p_pv;
        p_pv -= gain_p * p_pv;
        p_pp -= gain_p * p_pp;
    }
};

struct robot_run {
    // Time, in seconds
    vector<double> t;
    // Positions, in meters
    vector<double> true_x, true_y, measured_x, measured_y, x, y;
    // Deviation the filter expects in its estimate, the same in x and in y
    vector<double> sigma;
};

// Two minutes on a figure eight, with a position measurement every 0.5 s
robot_run drive_robot() {
    constexpr double dt = 0.5;
    constexpr double sensor_deviation = 0.8;
    constexpr double sensor_variance = sensor_deviation * sensor_deviation;
    constexpr double acceleration_variance = 0.12 * 0.12;

    noise sensor(7);
    robot_run r;
    kalman_filter fx{0., 0., sensor_variance};
    kalman_filter fy{0., 0., sensor_variance};
    for (int i = 0; i <= 240; ++i) {
        const double t = i * dt;
        const double true_x = 10. * std::sin(2. * matplot::pi * t / 120.);
        const double true_y = 5. * std::sin(4. * matplot::pi * t / 120.);
        const double zx = true_x + sensor_deviation * sensor.normal();
        const double zy = true_y + sensor_deviation * sensor.normal();
        if (i == 0) {
            fx.position = zx;
            fy.position = zy;
        } else {
            fx.predict(dt, acceleration_variance);
            fy.predict(dt, acceleration_variance);
            fx.update(zx, sensor_variance);
            fy.update(zy, sensor_variance);
        }
        r.t.push_back(t);
        r.true_x.push_back(true_x);
        r.true_y.push_back(true_y);
        r.measured_x.push_back(zx);
        r.measured_y.push_back(zy);
        r.x.push_back(fx.position);
        r.y.push_back(fy.position);
        r.sigma.push_back(std::sqrt(fx.p_pp));
    }
    return r;
}
// --8<-- [end:data]

// --8<-- [start:measurements]
// A legend in one row at the top, above the path
void top_legend(axes_handle ax, const vector<std::string> &names) {
    auto l = matplot::legend(ax, names);
    l->location(legend::general_alignment::top);
    l->vertical(false);
}

void plot_measurements(axes_handle ax, const robot_run &r) {
    auto truth = ax->plot(r.true_x, r.true_y, "--");
    truth->color("black").line_width(1.5);
    ax->hold(true);
    auto measured = ax->plot(r.measured_x, r.measured_y, "o");
    measured->color({0.f, 0.90f, 0.45f, 0.10f}).marker_size(4);
    // The limits have the shape of the axes, 24 m on 696 pixels in x and
    // 14.5 m on 420 pixels in y, so 1 m is as long in x as in y
    ax->xlim({-12, 12});
    ax->ylim({-6.5, 8.0});
    ax->xlabel("x (m)");
    ax->ylabel("y (m)");
    top_legend(ax, {"True path", "Measurements"});
}
// --8<-- [end:measurements]

// --8<-- [start:estimate]
void plot_estimate(axes_handle ax, const robot_run &r) {
    plot_measurements(ax, r);
    auto estimate = ax->plot(r.x, r.y);
    estimate->color("blue").line_width(2);
    top_legend(ax, {"True path", "Measurements", "Estimate"});
}
// --8<-- [end:estimate]

// --8<-- [start:error]
// Distance from each point of a path to the true position
vector<double> distance_to_truth(const robot_run &r, const vector<double> &x,
                                 const vector<double> &y) {
    vector<double> d;
    for (size_t i = 0; i < r.t.size(); ++i) {
        d.push_back(std::hypot(x[i] - r.true_x[i], y[i] - r.true_y[i]));
    }
    return d;
}

void plot_error(axes_handle ax, const robot_run &r) {
    auto measured = distance_to_truth(r, r.measured_x, r.measured_y);
    auto estimate = distance_to_truth(r, r.x, r.y);
    auto dots = ax->plot(r.t, measured, "o");
    dots->color({0.f, 0.90f, 0.45f, 0.10f}).marker_size(4);
    ax->hold(true);
    auto estimate_line = ax->plot(r.t, estimate);
    estimate_line->color("blue").line_width(2);
    ax->ylim({0, 4});
    ax->xlabel("Time (s)");
    ax->ylabel("Distance to the truth (m)");
    ax->legend({"Measurements", "Estimate"});
}
// --8<-- [end:error]

// --8<-- [start:band]
// The error of one coordinate, "x" or "y", inside the band of the filter
void plot_band(axes_handle ax, const robot_run &r,
               const vector<double> &estimate, const vector<double> &truth,
               const std::string &coordinate) {
    vector<double> upper, lower, error;
    for (size_t i = 0; i < r.t.size(); ++i) {
        upper.push_back(2. * r.sigma[i]);
        lower.push_back(-2. * r.sigma[i]);
        error.push_back(estimate[i] - truth[i]);
    }
    auto band = ax->area(r.t, upper);
    band->base_data(lower);
    // Colors are {transparency, red, green, blue}
    band->face_color({0.75f, 0.f, 0.f, 1.f});
    band->color({0.75f, 0.f, 0.f, 1.f});
    band->plot_base_line(false);
    ax->hold(true);
    auto error_line = ax->plot(r.t, error);
    error_line->color("blue").line_width(1.5);
    ax->ylim({-2, 2});
    ax->xlabel("Time (s)");
    ax->ylabel("Error in " + coordinate + " (m)");
    ax->legend({"±2σ of the filter", "Error of the estimate"});
}
// --8<-- [end:band]

// --8<-- [start:figure]
void plot_robot(figure_handle f, const robot_run &r) {
    auto path = f->add_axes({0.09f, 0.52f, 0.87f, 0.4375f});
    plot_estimate(path, r);
    path->title("Path of the robot");

    auto x_error = f->add_axes({0.09f, 0.265f, 0.87f, 0.17f});
    plot_band(x_error, r, r.x, r.true_x, "x");
    // The panel below shows the time
    x_error->xlabel("");
    auto y_error = f->add_axes({0.09f, 0.055f, 0.87f, 0.17f});
    plot_band(y_error, r, r.y, r.true_y, "y");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_robotics() {
    const robot_run r = drive_robot();

    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 960);
    plot_robot(f, r);
    f->save("robotics.svg");
    // --8<-- [end:save]

    auto step = [&](auto plot_step, unsigned height, const char *file) {
        auto g = figure(true);
        g->size(800, height);
        auto ax = g->add_axes({0.09f, 0.13f, 0.87f, 0.82f});
        plot_step(ax, r);
        ax->font_size(12);
        g->save(file);
    };
    step(plot_measurements, 512, "robotics-measurements.svg");
    step(plot_estimate, 512, "robotics-estimate.svg");
    step(plot_error, 360, "robotics-error.svg");
    auto g = figure(true);
    g->size(800, 520);
    auto x_error = g->add_axes({0.09f, 0.585f, 0.87f, 0.385f});
    plot_band(x_error, r, r.x, r.true_x, "x");
    x_error->font_size(12);
    auto y_error = g->add_axes({0.09f, 0.10f, 0.87f, 0.385f});
    plot_band(y_error, r, r.y, r.true_y, "y");
    y_error->font_size(12);
    g->save("robotics-band.svg");
}

int main() {
    const robot_run r = drive_robot();
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_robot(f, r);
    plot_measurements(f->add_subplot(2, 1, 0), r);
    plot_error(f->add_subplot(2, 1, 1), r);

    // What the page says about these numbers
    auto rms = [](const vector<double> &v) {
        double sum = 0.;
        for (double d : v) {
            sum += d * d;
        }
        return std::sqrt(sum / static_cast<double>(v.size()));
    };
    const double measured =
        rms(distance_to_truth(r, r.measured_x, r.measured_y));
    const double estimate = rms(distance_to_truth(r, r.x, r.y));
    size_t inside_x = 0;
    size_t inside_y = 0;
    for (size_t i = 0; i < r.t.size(); ++i) {
        inside_x += std::abs(r.x[i] - r.true_x[i]) <= 2. * r.sigma[i];
        inside_y += std::abs(r.y[i] - r.true_y[i]) <= 2. * r.sigma[i];
    }
    std::cout << "RMS distance to the truth: " << measured << " m measured, "
              << estimate << " m estimated\n"
              << "Errors inside 2σ, of " << r.t.size() << ": " << inside_x
              << " in x, " << inside_y << " in y\n";
    const size_t expected = r.t.size() * 95 / 100;
    const bool consistent = inside_x >= expected && inside_y >= expected;
    return estimate < measured / 2. && consistent ? 0 : 1;
}
