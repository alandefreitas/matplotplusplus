// The code of docs/src/user/common-scenarios/embedded-systems.md
#include "random_numbers.h"
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:read]
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// The supply under which the brown-out detector of the chip resets it
constexpr double brownout_volts = 2.8;
// The temperature over which the firmware stops the device
constexpr double temperature_limit = 85.;
// The device writes one line in each period
constexpr double period_seconds = 0.1;

// The columns of the log
struct device_log {
    vector<double> seconds, celsius, volts, motor, radio;
    // When the last line before each gap was written
    vector<double> resets;
};

// Lines of "milliseconds,celsius,volts,motor,radio", after one header line
device_log read_log(std::istream &file) {
    device_log log;
    // The clock of the device may start again at zero after a reset. The
    // times of this boot count from `boot`, so that the time axis only grows
    double boot = 0.;
    double previous = 0.;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream fields(line);
        double ms, celsius, volts, motor, radio;
        if (!(fields >> ms >> celsius >> volts >> motor >> radio)) {
            // The last line of a device that lost power may be cut short
            continue;
        }
        // --8<-- [start:gap]
        const double last = log.seconds.empty() ? 0. : log.seconds.back();
        const bool restarted = ms < previous;
        previous = ms;
        if (restarted) {
            // At least two periods after the last line
            boot = last + std::max(0., 2. * period_seconds - ms / 1000.);
        }
        const double t = boot + ms / 1000.;
        if (!log.seconds.empty() &&
            (restarted || t - last > 3. * period_seconds)) {
            log.resets.push_back(last);
            // A value that is not a number leaves a gap in the plots
            const double gap = std::numeric_limits<double>::quiet_NaN();
            log.seconds.push_back(last + period_seconds);
            log.celsius.push_back(gap);
            log.volts.push_back(gap);
            log.motor.push_back(gap);
            log.radio.push_back(gap);
        }
        // --8<-- [end:gap]
        log.seconds.push_back(t);
        log.celsius.push_back(celsius);
        log.volts.push_back(volts);
        log.motor.push_back(motor);
        log.radio.push_back(radio);
    }
    return log;
}
// --8<-- [end:read]

// --8<-- [start:data]
// A made-up minute of a battery device with a motor and a radio
std::string write_log() {
    random_numbers numbers(4);
    std::ostringstream file;
    file << "milliseconds,celsius,volts,motor,radio\n";
    double celsius = 30.;
    int reset_at = -1;
    // The supply follows the load with a short delay
    double supply = 3.30;
    for (int i = 0; i < 600; ++i) {
        const double t = i * period_seconds;
        // The motor runs three times, the radio sends for 1 s every 8 s
        bool motor = (i >= 50 && i < 150) || (i >= 220 && i < 320) ||
                     (i >= 400 && i < 520);
        bool radio = i % 80 >= 30 && i % 80 < 40;
        // The device takes 2 s to start again, its clock starts at zero, and
        // then the motor stays off
        int clock = i;
        if (reset_at >= 0) {
            motor = false;
            clock = i - reset_at;
            if (clock < 20) {
                celsius += (30. - celsius) * 0.004;
                continue;
            }
        }
        celsius += ((motor ? 90. : 30.) - celsius) * 0.004;
        // The battery runs down, and each load takes the supply further down
        const double settled =
            3.30 - 0.003 * t - (motor ? 0.22 : 0.) - (radio ? 0.17 : 0.);
        supply += 0.8 * (settled - supply);
        const double volts = supply + 0.004 * numbers.normal();
        file << clock * 100 << ',' << celsius + 0.2 * numbers.normal() << ','
             << volts << ',' << motor << ',' << radio << '\n';
        // The chip resets as soon as the supply is under the limit, here
        // before the next line
        if (reset_at < 0 && settled < brownout_volts) {
            reset_at = i;
            supply = 3.30 - 0.003 * t;
        }
    }
    return file.str();
}
// --8<-- [end:data]

// --8<-- [start:time]
// A dashed horizontal line across the time axis
void limit_line(axes_handle ax, double first, double last, double value) {
    auto limit = ax->plot(vector<double>{first, last},
                          vector<double>{value, value}, "--");
    limit->color("red").line_width(1.5);
}

// Every plot of the log has the same time axis, and a line at each reset
void time_axis(axes_handle ax, const device_log &log, double first, double last,
               double bottom, double top) {
    for (double reset : log.resets) {
        // Just after the last line, so that the mark does not hide it
        const double at = reset + period_seconds / 2.;
        auto mark =
            ax->plot(vector<double>{at, at}, vector<double>{bottom, top}, ":");
        mark->color("black").line_width(1.5);
    }
    ax->xlim({first, last});
    ax->ylim({bottom, top});
}
// --8<-- [end:time]

// --8<-- [start:temperature]
void plot_temperature(axes_handle ax, const device_log &log, double first,
                      double last) {
    auto temperature = ax->plot(log.seconds, log.celsius);
    temperature->line_width(2);
    ax->hold(true);
    limit_line(ax, first, last, temperature_limit);
    time_axis(ax, log, first, last, 20., 100.);
    ax->ylabel("Temperature (°C)");
    ax->text(first + (last - first) / 60., temperature_limit + 7., "Limit");
}
// --8<-- [end:temperature]

// --8<-- [start:voltage]
void plot_voltage(axes_handle ax, const device_log &log, double first,
                  double last) {
    auto volts = ax->plot(log.seconds, log.volts);
    volts->line_width(2);
    ax->hold(true);
    limit_line(ax, first, last, brownout_volts);
    time_axis(ax, log, first, last, 2.6, 3.4);
    ax->ylabel("Supply (V)");
    ax->text(first + (last - first) / 60., brownout_volts - 0.07,
             "Brown-out limit");
}
// --8<-- [end:voltage]

// --8<-- [start:states]
void plot_states(axes_handle ax, const device_log &log, double first,
                 double last) {
    // Each state has its own height: off at the bottom, on one unit above
    auto motor = ax->stairs(log.seconds, transform(log.motor, [](double state) {
                                return 1.5 + state;
                            }));
    motor->line_width(2);
    ax->hold(true);
    auto radio = ax->stairs(log.seconds, log.radio);
    radio->line_width(2);
    time_axis(ax, log, first, last, -0.5, 3.);
    ax->yticks({0.5, 2.});
    ax->yticklabels({"Radio", "Motor"});
}
// --8<-- [end:states]

// --8<-- [start:reset]
// The lines of the log around a reset, each with its own marker
void plot_reset(figure_handle f, const device_log &log) {
    if (log.resets.empty()) {
        return;
    }
    const double first = log.resets.front() - 1.05;
    const double last = log.resets.front() + 0.2;

    auto voltage = f->add_axes({0.09f, 0.50f, 0.87f, 0.43f});
    auto volts = voltage->plot(log.seconds, log.volts, "-o");
    volts->line_width(2).marker_size(6);
    voltage->hold(true);
    limit_line(voltage, first, last, brownout_volts);
    time_axis(voltage, log, first, last, 2.6, 3.4);
    voltage->ylabel("Supply (V)");

    auto states = f->add_axes({0.09f, 0.13f, 0.87f, 0.30f});
    auto motor = states->plot(
        log.seconds,
        transform(log.motor, [](double state) { return 1.5 + state; }), "o");
    motor->marker_size(6);
    states->hold(true);
    auto radio = states->plot(log.seconds, log.radio, "o");
    radio->marker_size(6);
    time_axis(states, log, first, last, -0.5, 3.);
    states->yticks({0., 1., 1.5, 2.5});
    states->yticklabels({"Radio off", "Radio on", "Motor off", "Motor on"});
    states->xlabel("Time (s)");

    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:reset]

// --8<-- [start:figure]
void plot_log(figure_handle f, const device_log &log, double first,
              double last) {
    auto voltage = f->add_axes({0.09f, 0.66f, 0.87f, 0.29f});
    plot_voltage(voltage, log, first, last);
    voltage->title("Why did it reset?");
    auto states = f->add_axes({0.09f, 0.41f, 0.87f, 0.19f});
    plot_states(states, log, first, last);
    auto temperature = f->add_axes({0.09f, 0.08f, 0.87f, 0.27f});
    plot_temperature(temperature, log, first, last);
    temperature->xlabel("Time (s)");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

device_log load_log() {
    std::istringstream file(write_log());
    return read_log(file);
}

// Not called by main: it saves the pictures of the page
void save_embedded_systems() {
    const device_log log = load_log();

    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 700);
    plot_log(f, log, 0., 60.);
    f->save("embedded-systems.svg");
    // --8<-- [end:save]

    auto step = [&](auto plot_step, unsigned height, const char *file) {
        auto g = figure(true);
        g->size(800, height);
        auto ax = g->add_axes({0.09f, 0.19f, 0.87f, 0.75f});
        plot_step(ax, log, 0., 60.);
        ax->xlabel("Time (s)");
        ax->font_size(12);
        g->save(file);
    };
    step(plot_temperature, 300, "embedded-temperature.svg");
    step(plot_voltage, 320, "embedded-voltage.svg");
    step(plot_states, 260, "embedded-states.svg");
    auto g = figure(true);
    g->size(800, 460);
    plot_reset(g, log);
    g->save("embedded-reset.svg");
}

// The lowest supply in [first, last) with the motor and the radio both on
double lowest_with_both(const device_log &log, double first, double last) {
    double lowest = 10.;
    for (size_t i = 0; i < log.seconds.size(); ++i) {
        if (log.seconds[i] >= first && log.seconds[i] < last &&
            log.motor[i] == 1. && log.radio[i] == 1.) {
            lowest = std::min(lowest, log.volts[i]);
        }
    }
    return lowest;
}

int main() {
    const device_log log = load_log();
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_log(f, log, 0., 60.);
    plot_reset(figure_no_backend(true), log);
    if (log.resets.size() != 1) {
        return 1;
    }

    // What the page says about these numbers
    double hottest = 0.;
    size_t under_limit = 0;
    double lowest = 10.;
    for (size_t i = 0; i < log.seconds.size(); ++i) {
        if (std::isfinite(log.volts[i])) {
            hottest = std::max(hottest, log.celsius[i]);
            under_limit += log.volts[i] < brownout_volts;
            lowest = std::min(lowest, log.volts[i]);
        }
    }
    size_t end = 0;
    while (std::isfinite(log.volts[end + 1])) {
        ++end;
    }
    vector<double> no_load;
    for (size_t i = 0; i < log.seconds.size(); ++i) {
        if (log.motor[i] == 0. && log.radio[i] == 0.) {
            no_load.push_back(log.volts[i]);
        }
    }
    std::cout << "Reset at " << log.resets.front() << " s, last supply "
              << log.volts[end] << " V, lowest " << lowest
              << " V\nHottest: " << hottest
              << " degrees\nLines under the limit: " << under_limit
              << "\nLowest supply with motor and radio: "
              << lowest_with_both(log, 0., 20.) << " V, "
              << lowest_with_both(log, 20., 40.) << " V, "
              << lowest_with_both(log, 40., 50.)
              << " V\nSupply with no load: " << no_load.front()
              << " V at the start, " << no_load.back() << " V at the end\n";
    return under_limit == 0 && log.volts[end] == lowest &&
                   hottest < temperature_limit
               ? 0
               : 1;
}
