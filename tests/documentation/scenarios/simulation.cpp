// The code of docs/src/user/common-scenarios/simulation.md
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:data]
#include <cmath>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// A pendulum of 1 m with friction: angle from the bottom and angular velocity
constexpr double gravity = 9.81;
constexpr double length = 1.;
constexpr double friction = 0.3;

struct state {
    double angle;
    double velocity;
};

// The equations of motion
state derivative(const state &s) {
    return {s.velocity,
            -gravity / length * std::sin(s.angle) - friction * s.velocity};
}

state advance(const state &s, const state &d, double dt) {
    return {s.angle + dt * d.angle, s.velocity + dt * d.velocity};
}

// The classic fourth order Runge-Kutta step
state runge_kutta_step(const state &s, double dt) {
    const state k1 = derivative(s);
    const state k2 = derivative(advance(s, k1, dt / 2.));
    const state k3 = derivative(advance(s, k2, dt / 2.));
    const state k4 = derivative(advance(s, k3, dt));
    return advance(
        s,
        {(k1.angle + 2. * k2.angle + 2. * k3.angle + k4.angle) / 6.,
         (k1.velocity + 2. * k2.velocity + 2. * k3.velocity + k4.velocity) /
             6.},
        dt);
}

// The simplest method, to compare
state euler_step(const state &s, double dt) {
    return advance(s, derivative(s), dt);
}

// Kinetic plus potential energy, per kilogram
double energy(const state &s) {
    const double speed = length * s.velocity;
    return speed * speed / 2. + gravity * length * (1. - std::cos(s.angle));
}

struct solution {
    vector<double> t, angle, velocity, energy;
};

// 20 s from an angle of 2.8 rad (160 degrees), at rest
template <class Step> solution integrate(Step step, double dt) {
    state s{2.8, 0.};
    solution r;
    const int steps = static_cast<int>(std::round(20. / dt));
    for (int i = 0; i <= steps; ++i) {
        r.t.push_back(i * dt);
        r.angle.push_back(s.angle);
        r.velocity.push_back(s.velocity);
        r.energy.push_back(energy(s));
        s = step(s, dt);
    }
    return r;
}
// --8<-- [end:data]

// --8<-- [start:position]
void plot_position(axes_handle ax, const solution &r) {
    // The formula for small angles, a common first check
    const double w = std::sqrt(gravity / length - friction * friction / 4.);
    vector<double> small_angle;
    for (double t : r.t) {
        small_angle.push_back(
            2.8 * std::exp(-friction * t / 2.) *
            (std::cos(w * t) + friction / (2. * w) * std::sin(w * t)));
    }

    auto formula = ax->plot(r.t, small_angle, "--");
    formula->color("black").line_width(1);
    ax->hold(true);
    auto simulated = ax->plot(r.t, r.angle);
    simulated->color("blue").line_width(2);
    ax->ylim({-3.5, 5});
    ax->xlabel("Time (s)");
    ax->ylabel("Angle (rad)");
    auto l = matplot::legend(ax, {"Small angle formula", "Simulation"});
    l->location(legend::general_alignment::topright);
}
// --8<-- [end:position]

// --8<-- [start:phase]
void plot_phase(axes_handle ax, const solution &r) {
    // The direction of motion at each point of the plane
    auto [angle, velocity] =
        meshgrid(linspace(-3., 3., 16), linspace(-6., 6., 11));
    auto d_angle = transform(angle, velocity, [](double a, double v) {
        return derivative({a, v}).angle;
    });
    auto d_velocity = transform(angle, velocity, [](double a, double v) {
        return derivative({a, v}).velocity;
    });
    auto field = ax->quiver(angle, velocity, d_angle, d_velocity);
    // Colors are {transparency, red, green, blue}
    field->color({0.f, 0.5f, 0.5f, 0.5f});

    ax->hold(true);
    auto path = ax->plot(r.angle, r.velocity);
    path->color("blue").line_width(2);
    auto start = ax->plot(vector<double>{r.angle.front()},
                          vector<double>{r.velocity.front()}, "o");
    start->color("red").marker_size(9).marker_face(true);

    ax->xlim({-3.4, 3.4});
    ax->ylim({-7.5, 7.5});
    ax->xlabel("Angle (rad)");
    ax->ylabel("Angular velocity (rad/s)");
}
// --8<-- [end:phase]

// --8<-- [start:energy]
void plot_energy(axes_handle ax, const solution &runge_kutta,
                 const solution &euler) {
    auto euler_line = ax->plot(euler.t, euler.energy);
    euler_line->color("red").line_width(2);
    ax->hold(true);
    auto runge_kutta_line = ax->plot(runge_kutta.t, runge_kutta.energy);
    runge_kutta_line->color("blue").line_width(2);
    ax->xlabel("Time (s)");
    ax->ylabel("Energy (J/kg)");
    matplot::legend(ax, {"Euler", "Runge-Kutta"});
}
// --8<-- [end:energy]

// --8<-- [start:figure]
void plot_pendulum(figure_handle f, const solution &r) {
    auto position = f->add_axes({0.09f, 0.66f, 0.87f, 0.29f});
    plot_position(position, r);
    position->title("The angle over time");

    auto phase = f->add_axes({0.09f, 0.07f, 0.87f, 0.48f});
    plot_phase(phase, r);
    phase->title("Phase portrait");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_simulation() {
    const solution r = integrate(runge_kutta_step, 0.01);
    // The same step for both, so only the method differs
    const solution runge_kutta = integrate(runge_kutta_step, 0.05);
    const solution euler = integrate(euler_step, 0.05);

    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 850);
    plot_pendulum(f, r);
    f->save("simulation.svg");
    // --8<-- [end:save]

    auto step = [&](auto plot_step, unsigned height, const char *file) {
        auto g = figure(true);
        g->size(800, height);
        auto ax = g->add_axes({0.09f, 0.13f, 0.87f, 0.82f});
        plot_step(ax);
        ax->font_size(12);
        g->save(file);
    };
    step([&](axes_handle ax) { plot_position(ax, r); }, 340,
         "simulation-position.svg");
    step([&](axes_handle ax) { plot_phase(ax, r); }, 480,
         "simulation-phase.svg");
    step([&](axes_handle ax) { plot_energy(ax, runge_kutta, euler); }, 360,
         "simulation-energy.svg");
}

int main() {
    const solution r = integrate(runge_kutta_step, 0.01);
    const solution runge_kutta = integrate(runge_kutta_step, 0.05);
    const solution euler = integrate(euler_step, 0.05);
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_pendulum(f, r);
    plot_energy(f->add_subplot(1, 1, 0), runge_kutta, euler);

    // What the page says about these numbers
    auto increases = [](const vector<double> &v) {
        int n = 0;
        for (size_t i = 1; i < v.size(); ++i) {
            n += v[i] > v[i - 1] + 1e-9;
        }
        return n;
    };
    // Times of the largest angles to one side, from the release on
    vector<double> swings = {0.};
    for (size_t i = 1; i + 1 < r.angle.size(); ++i) {
        if (r.angle[i] > r.angle[i - 1] && r.angle[i] >= r.angle[i + 1]) {
            swings.push_back(r.t[i]);
        }
    }
    const double first_period = swings[1] - swings[0];
    const double last_period = swings.back() - swings[swings.size() - 2];
    std::cout << "Steps in which the energy goes up: "
              << increases(runge_kutta.energy) << " with Runge-Kutta, "
              << increases(euler.energy) << " with Euler\n"
              << "Energy: " << runge_kutta.energy.front()
              << " J/kg at the start, " << runge_kutta.energy.back()
              << " at the end; Euler ends at " << euler.energy.back() << "\n"
              << "Period: " << first_period << " s first, " << last_period
              << " s last\n";
    const bool energy_as_expected =
        increases(runge_kutta.energy) == 0 && increases(euler.energy) > 0;
    return energy_as_expected ? 0 : 1;
}
