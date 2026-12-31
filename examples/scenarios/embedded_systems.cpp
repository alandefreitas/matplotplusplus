// A live view of the log that a board sends to a computer. Page:
// docs/src/user/advanced-scenarios/embedded-systems.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <limits>
#include <matplot/matplot.h>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

// The supply under which the brown-out detector of the chip resets it
constexpr double brownout_volts = 2.8;

// --8<-- [start:board]
// The lines that a made-up board sends in a minute, one each 0.1 s. It is a
// battery device with a motor and a radio, and it resets when the supply
// falls under the limit
std::string made_up_log() {
    // The same numbers with every compiler
    std::mt19937 random(4);
    auto uniform = [&] { return (random() + 1.) / 4294967297.; };
    auto normal = [&] {
        const double radius = std::sqrt(-2 * std::log(uniform()));
        return radius * std::cos(2 * matplot::pi * uniform());
    };

    std::ostringstream log;
    log << "milliseconds,celsius,volts,motor,radio\n";
    double celsius = 30;
    double supply = 3.30;
    int reset_at = -1;
    for (int i = 0; i < 600; ++i) {
        const double t = 0.1 * i;
        // The motor runs three times, the radio sends for 1 s every 8 s
        bool motor = (i >= 50 && i < 150) || (i >= 220 && i < 320) ||
                     (i >= 400 && i < 520);
        const bool radio = i % 80 >= 30 && i % 80 < 40;
        // After a reset, the board takes 2 s to start, its clock starts at
        // zero, and the motor stays off
        int clock = i;
        if (reset_at >= 0) {
            motor = false;
            clock = i - reset_at;
        }
        celsius += ((motor ? 90 : 30) - celsius) * 0.004;
        if (reset_at >= 0 && clock < 20) {
            continue;
        }
        // The battery runs down, and each load takes the supply further down
        const double settled =
            3.30 - 0.003 * t - (motor ? 0.22 : 0) - (radio ? 0.17 : 0);
        supply += 0.8 * (settled - supply);
        const double volts = supply + 0.004 * normal();
        log << 100 * clock << ',' << celsius + 0.2 * normal() << ',' << volts
            << ',' << motor << ',' << radio << '\n';
        if (reset_at < 0 && settled < brownout_volts) {
            reset_at = i;
            supply = 3.30 - 0.003 * t;
        }
    }
    return log.str();
}
// --8<-- [end:board]

// --8<-- [start:log]
// One line of the board
struct sample {
    double milliseconds, celsius, volts, motor, radio;
};

// Reads "milliseconds,celsius,volts,motor,radio". False for any other line
bool parse(const std::string &line, sample &s) {
    std::istringstream fields(line);
    char comma;
    return static_cast<bool>(fields >> s.milliseconds >> comma >> s.celsius >>
                             comma >> s.volts >> comma >> s.motor >> comma >>
                             s.radio);
}

// The lines received so far, as columns to plot
struct history {
    std::vector<double> seconds, celsius, volts, motor, radio;
    // The lowest supply in each time the motor and the radio are on together
    std::vector<double> dip_time{-1}, dip_volts{3};
    double reset_time{-1}, lowest{10}, hottest{0};
    bool both{false};

    void add(double t, const sample &s) {
        seconds.push_back(t);
        celsius.push_back(s.celsius);
        volts.push_back(s.volts);
        // Each state has its own height: the radio below, the motor above
        motor.push_back(1.5 + s.motor);
        radio.push_back(s.radio);
        lowest = std::min(lowest, s.volts);
        hottest = std::max(hottest, s.celsius);
        if (s.motor == 1 && s.radio == 1) {
            if (!both) {
                dip_time.push_back(t);
                dip_volts.push_back(s.volts);
            } else if (s.volts < dip_volts.back()) {
                dip_time.back() = t;
                dip_volts.back() = s.volts;
            }
        }
        both = s.motor == 1 && s.radio == 1;

        // Only the last minute stays, so a long run does not fill the memory
        while (seconds.front() < t - 60) {
            for (auto *column : {&seconds, &celsius, &volts, &motor, &radio}) {
                column->erase(column->begin());
            }
        }
        while (dip_time.size() > 1 && dip_time[1] < t - 60) {
            dip_time.erase(dip_time.begin() + 1);
            dip_volts.erase(dip_volts.begin() + 1);
        }
    }

    // A value that is not a number leaves a gap in the lines
    void reset() {
        reset_time = seconds.back();
        const double gap = std::numeric_limits<double>::quiet_NaN();
        seconds.push_back(reset_time + 0.1);
        for (auto *column : {&celsius, &volts, &motor, &radio}) {
            column->push_back(gap);
        }
    }
};
// --8<-- [end:log]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 680);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};
    const std::array<float, 4> pink = {0.f, 0.80f, 0.47f, 0.65f};
    const std::array<float, 4> black = {0.f, 0.f, 0.f, 0.f};
    const std::vector<double> nowhere = {-1};
    const std::vector<double> zero = {0};

    // Three panels with the same time axis, and a mark at a reset
    auto panel = [&](float bottom, float height, double low, double high) {
        auto ax = f->add_axes({0.12f, bottom, 0.84f, height});
        ax->hold(true);
        ax->xlim({0, 60});
        ax->ylim({low, high});
        ax->font_size(14);
        return ax;
    };
    auto limit = [&](axes_handle ax, double value) {
        auto line = ax->plot(std::vector<double>{0, 60},
                             std::vector<double>{value, value}, "--");
        line->color(black).line_width(1.5);
        return line;
    };
    auto reset_mark = [&](axes_handle ax) {
        auto line = ax->plot(nowhere, zero, ":");
        line->color(black).line_width(2);
        return line;
    };

    auto supply = panel(0.54f, 0.40f, 2.7, 3.4);
    auto volts_line = supply->plot(nowhere, zero);
    volts_line->color(blue).line_width(2.5);
    auto dip_dots = supply->plot(nowhere, zero, ".");
    dip_dots->color(orange).marker_size(14);
    auto volts_limit = limit(supply, brownout_volts);
    auto volts_label = supply->text(1, 2.76, "Brown-out limit 2.8 V");
    volts_label->font_size(13);
    auto supply_reset = reset_mark(supply);
    supply->xticks({});

    auto states = panel(0.34f, 0.13f, -0.4, 2.9);
    auto motor_line = states->stairs(nowhere, zero);
    motor_line->color(orange).line_width(2.5);
    auto radio_line = states->stairs(nowhere, zero);
    radio_line->color(pink).line_width(2.5);
    auto states_reset = reset_mark(states);
    states->title("Loads");
    states->yticks({0.5, 2});
    states->yticklabels({"Radio", "Motor"});
    states->xticks({});

    auto heat = panel(0.09f, 0.17f, 20, 100);
    auto celsius_line = heat->plot(nowhere, zero);
    celsius_line->color(blue).line_width(2.5);
    auto heat_limit = limit(heat, 85);
    auto heat_label = heat->text(1, 92, "Temperature limit 85 °C");
    heat_label->font_size(13);
    auto heat_reset = reset_mark(heat);
    heat->yticks({20, 40, 60, 80, 100});
    heat->xlabel("Time (s)");
    heat->x_axis().label_font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    history log;

    auto update_figure = [&] {
        // No line yet, such as from a port that did not open
        if (log.seconds.empty()) {
            return;
        }
        // The time axis holds a minute, and slides once the log is longer
        const double end = std::max(60., log.seconds.back());
        for (const auto &ax : {supply, states, heat}) {
            ax->xlim({end - 60, end});
        }
        volts_limit->x_data(std::vector<double>{end - 60, end});
        heat_limit->x_data(std::vector<double>{end - 60, end});
        volts_label->x({end - 59});
        heat_label->x({end - 59});

        volts_line->x_data(log.seconds).y_data(log.volts);
        dip_dots->x_data(log.dip_time).y_data(log.dip_volts);
        motor_line->x_data(log.seconds).y_data(log.motor);
        radio_line->x_data(log.seconds).y_data(log.radio);
        celsius_line->x_data(log.seconds).y_data(log.celsius);
        if (log.reset_time >= 0) {
            const std::vector<double> at = {log.reset_time, log.reset_time};
            supply_reset->x_data(at).y_data(std::vector<double>{2.7, 3.4});
            states_reset->x_data(at).y_data(std::vector<double>{-0.4, 2.9});
            heat_reset->x_data(at).y_data(std::vector<double>{20, 100});
        }

        const std::string lowest = num2str(log.lowest, "%.2f");
        supply->title(log.reset_time < 0
                          ? "Supply (V), lowest " + lowest + ": " +
                                num2str(log.lowest - brownout_volts, "%.2f") +
                                " V to spare"
                          : "Supply (V), lowest " + lowest + ": reset at " +
                                num2str(log.reset_time, "%.0f") + " s");
        heat->title("Temperature (°C), highest " +
                    num2str(log.hottest, "%.0f"));
        f->draw();

        // These lines are instant, so wait to make the motion visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace with your board, such as a std::ifstream on its serial port
    std::istringstream board(made_up_log());

    std::string line;
    sample s;
    double boot = 0, previous = 0;
    int lines = 0;
    while (std::getline(board, line)) {
        if (!parse(line, s)) {
            continue; // the header, or a line cut short
        }
        if (s.milliseconds < previous) { // the clock restarted: a reset
            log.reset();
            boot = log.reset_time;
        }
        previous = s.milliseconds;
        log.add(boot + s.milliseconds / 1000, s);
        if (++lines % 10 == 0) { // each second of the board
            update_figure();
        }
    }
    update_figure();
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
