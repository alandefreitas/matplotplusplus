// A live view of the simulation of a pendulum with friction, solved by two
// methods. Page: docs/src/user/common-scenarios/simulation.md
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <thread>
#include <vector>

// --8<-- [start:model]
// A pendulum of 1 m with friction: angle from the bottom and angular velocity
constexpr double gravity = 9.81;
constexpr double friction = 0.3;

struct state {
    double angle;
    double velocity;
};

// The equations of motion
state derivative(const state &s) {
    return {s.velocity, -gravity * std::sin(s.angle) - friction * s.velocity};
}

state advance(const state &s, const state &d, double dt) {
    return {s.angle + dt * d.angle, s.velocity + dt * d.velocity};
}

// The simplest method
state euler_step(const state &s, double dt) {
    return advance(s, derivative(s), dt);
}

// The classic fourth order Runge-Kutta method
state runge_kutta_step(const state &s, double dt) {
    const state k1 = derivative(s);
    const state k2 = derivative(advance(s, k1, dt / 2));
    const state k3 = derivative(advance(s, k2, dt / 2));
    const state k4 = derivative(advance(s, k3, dt));
    const state mean = {
        (k1.angle + 2 * k2.angle + 2 * k3.angle + k4.angle) / 6,
        (k1.velocity + 2 * k2.velocity + 2 * k3.velocity + k4.velocity) / 6};
    return advance(s, mean, dt);
}

// Kinetic plus potential energy, per kilogram
double energy(const state &s) {
    return s.velocity * s.velocity / 2 + gravity * (1 - std::cos(s.angle));
}
// --8<-- [end:model]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 640);
    // Colors are {transparency, red, green, blue}
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.30f, 0.65f};

    // Above, the two pendulums
    auto top = f->add_axes({0.09f, 0.55f, 0.87f, 0.38f});
    top->hold(true);
    auto euler_rod =
        top->plot(std::vector<double>{0, 0}, std::vector<double>{0, -1}, "-o");
    euler_rod->color(orange).line_width(3).marker_size(12).marker_face(true);
    auto runge_kutta_rod =
        top->plot(std::vector<double>{0, 0}, std::vector<double>{0, -1}, "-o");
    runge_kutta_rod->color(blue).line_width(3).marker_size(12).marker_face(
        true);
    auto pivot = top->plot(std::vector<double>{0}, std::vector<double>{0}, "o");
    pivot->color("black").marker_size(8).marker_face(true);
    top->xticks({});
    top->yticks({});
    top->xlim({-2.2, 2.2});
    top->ylim({-1.15, 1.15});
    top->font_size(14);

    // Below, their energy
    auto bottom = f->add_axes({0.09f, 0.09f, 0.87f, 0.37f});
    bottom->hold(true);
    auto euler_energy =
        bottom->plot(std::vector<double>{0}, std::vector<double>{0});
    euler_energy->color(orange).line_width(3);
    auto runge_kutta_energy =
        bottom->plot(std::vector<double>{0}, std::vector<double>{0});
    runge_kutta_energy->color(blue).line_width(3);
    bottom->xlim({0, 20});
    bottom->ylim({0, 26});
    bottom->xlabel("Time (s)");
    bottom->title("Energy (J/kg)");
    bottom->font_size(14);
    bottom->x_axis().label_font_size(14);
    auto names = matplot::legend(bottom, {"Euler", "Runge-Kutta"});
    names->font_size(14);
    names->box(false);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    // The data of the energy plot, which the loop fills
    std::vector<double> time, euler_values, runge_kutta_values;

    auto update_figure = [&](const state &euler, const state &runge_kutta) {
        euler_rod->x_data({0, std::sin(euler.angle)})
            .y_data({0, -std::cos(euler.angle)});
        runge_kutta_rod->x_data({0, std::sin(runge_kutta.angle)})
            .y_data({0, -std::cos(runge_kutta.angle)});
        euler_energy->x_data(time).y_data(euler_values);
        runge_kutta_energy->x_data(time).y_data(runge_kutta_values);
        top->title("t = " + num2str(time.back(), "%.1f") + " s");
        f->draw();

        // This model is instant, so wait to make the motion visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    const double dt = 0.05;
    // Both let go from 2.8 rad (160 degrees), at rest
    state euler{2.8, 0};
    state runge_kutta{2.8, 0};

    for (int step = 0; step <= 400; ++step) {
        time.push_back(step * dt);
        euler_values.push_back(energy(euler));
        runge_kutta_values.push_back(energy(runge_kutta));

        // Update the plot every 4 steps: 0.2 s of the simulation
        if (step % 4 == 0) {
            update_figure(euler, runge_kutta);
        }

        euler = euler_step(euler, dt);
        runge_kutta = runge_kutta_step(runge_kutta, dt);
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
