// A live view of the frame times of a game loop. Page:
// docs/src/user/advanced-scenarios/games.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <thread>
#include <vector>

// The time of a frame at 60 frames per second, in milliseconds
constexpr double budget = 1000. / 60.;

// --8<-- [start:game]
// The frame times of a made-up game, in place of a real loop. The world gets
// busier and calmer, an autosave runs every 600 frames, a rare explosion costs
// some milliseconds more, and the game freezes once to load a part of the level
class made_up_game {
  public:
    double frame_milliseconds() {
        ++frame_;
        double ms = 10.5 + 1.5 * std::sin(2 * matplot::pi * frame_ / 2500);
        ms += 0.6 * std::sqrt(-2 * std::log(uniform())) *
              std::cos(2 * matplot::pi * uniform());
        if (frame_ % 600 == 0) {
            ms += 16 + 4 * uniform(); // autosave
        }
        if (uniform() < 0.001) {
            ms += 7 + 5 * uniform(); // explosion
        }
        if (frame_ == 6500) {
            ms = 120; // the freeze
        }
        return ms;
    }

  private:
    // The same numbers with every compiler
    double uniform() { return (random_() + 1.) / 4294967297.; }

    std::mt19937 random_{3};
    int frame_{0};
};
// --8<-- [end:game]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 640);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};
    const std::array<float, 4> pink = {0.f, 0.80f, 0.47f, 0.65f};
    const std::array<float, 4> black = {0.f, 0.f, 0.f, 0.f};
    const std::vector<double> nowhere = {-1};
    const std::vector<double> zero = {0};

    // Above, the time of each frame, with the slow ones marked
    auto top = f->add_axes({0.13f, 0.52f, 0.83f, 0.42f});
    top->hold(true);
    auto frame_line = top->plot(nowhere, zero);
    frame_line->color(blue).line_width(1.5);
    auto average_line = top->plot(nowhere, zero);
    average_line->color(orange).line_width(3);
    auto budget_line = top->plot(std::vector<double>{0, 7200},
                                 std::vector<double>{budget, budget}, "--");
    budget_line->color(black).line_width(1.5);
    auto slow_dots = top->plot(nowhere, zero, ".");
    slow_dots->color(pink).marker_size(11);
    // A frame too long for the panel is drawn at its top, with a triangle
    auto long_dots = top->plot(nowhere, zero, "^");
    long_dots->color(black).marker_size(14).marker_face(true);
    top->xlim({0, 7200});
    top->ylim({0, 48});
    top->yticks({0, 10, 20, 30, 40});
    top->xticks({0, 1800, 3600, 5400, 7200});
    top->xlabel("Frame");
    top->x_axis().label_font_size(14);
    top->font_size(14);
    auto names = matplot::legend(
        top, std::vector<std::string>{"Frame", "Average", "16.7 ms budget",
                                      "Over budget"});
    names->location(legend::general_alignment::top);
    names->horizontal(true);
    names->font_size(13);
    names->box(false);

    // Below, the number of frames for each half millisecond, on a log scale
    // so that a handful of slow frames can be seen
    auto bottom = f->add_axes({0.13f, 0.09f, 0.83f, 0.29f});
    std::vector<double> edges;
    for (int i = 10; i <= 70; ++i) {
        edges.push_back(0.5 * i);
    }
    auto counts = bottom->hist(std::vector<double>{10}, edges);
    counts->face_color(blue).edge_color(blue);
    bottom->hold(true);
    auto limit = bottom->plot(std::vector<double>{budget, budget},
                              std::vector<double>{0.5, 5000}, "--");
    limit->color(black).line_width(1.5);
    bottom->y_axis().scale(axis_type::axis_scale::log);
    bottom->xlim({5, 35});
    bottom->ylim({0.5, 5000});
    bottom->yticks({1, 10, 100, 1000});
    bottom->xlabel("Frame time (ms), the last bar 35 or more");
    bottom->ylabel("Frames");
    bottom->y_axis().label_font_size(14);
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::vector<double> frames, times, average, slow_frames = {-1},
                                                slow_times = {0};
    std::vector<double> long_frames = {-1}, long_times = {0};
    double total = 0, worst = 0;

    auto update_figure = [&] {
        // What does not fit goes to the top of the panel and to the last bar
        std::vector<double> drawn, counted;
        for (double ms : times) {
            drawn.push_back(std::min(ms, 37.));
            counted.push_back(std::min(ms, 34.75));
        }
        frame_line->x_data(frames).y_data(drawn);
        average_line->x_data(frames).y_data(average);
        slow_dots->x_data(slow_frames).y_data(slow_times);
        long_dots->x_data(long_frames).y_data(long_times);
        counts->data(counted);

        top->title("Frame time (ms): average " +
                   num2str(average.back(), "%.1f") + ", " +
                   std::to_string(slow_frames.size() - 1) + " over budget");
        bottom->title("Frames by time, the slowest " + num2str(worst, "%.1f") +
                      " ms");
        f->draw();

        // These frames are instant, so wait to make the motion visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace with your game, and time the work of each frame
    made_up_game game;

    for (int frame = 1; frame <= 7200; ++frame) {
        const double ms = game.frame_milliseconds();

        frames.push_back(frame);
        times.push_back(ms);
        total += ms;
        average.push_back(total / frame);
        worst = std::max(worst, ms);
        if (ms > budget) {
            slow_frames.push_back(frame);
            slow_times.push_back(std::min(ms, 37.));
        }
        if (ms > 37) {
            long_frames.push_back(frame);
            long_times.push_back(37);
        }

        // Draw outside the part that you time, and not on every frame
        if (frame % 200 == 0) {
            update_figure();
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
