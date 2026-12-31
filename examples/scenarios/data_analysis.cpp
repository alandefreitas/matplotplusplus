// A live view of the analysis of a stream of apartment rents. Page:
// docs/src/user/common-scenarios/data-analysis.md
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:file]
struct apartment {
    int neighborhood; // 0 center, 1 midtown, 2 suburbs
    double area;      // square meters
    double rent;      // per month
};

// Made-up records that stand for the lines of a large file
class apartment_file {
  public:
    apartment next() {
        ++record_;
        const double share = uniform();
        const int k = share < 0.25 ? 0 : share < 0.6 ? 1 : 2;
        const std::array<double, 3> area = {45, 65, 95};
        const std::array<double, 3> deviation = {9, 12, 16};
        const std::array<double, 3> base = {600, 300, 100};
        const std::array<double, 3> per_square_meter = {20, 14, 9};
        const double square_meters = area[k] + deviation[k] * normal();
        double rent =
            base[k] + per_square_meter[k] * square_meters + 90 * normal();
        // Bad data: a stretch of the file has 0 where the rent is missing
        if (record_ > 1200 && record_ <= 1300) {
            rent = 0;
        }
        return {k, square_meters, rent};
    }

  private:
    // The same numbers with every compiler
    double uniform() { return (random_() + 1.) / 4294967297.; }
    double normal() {
        const double radius = std::sqrt(-2 * std::log(uniform()));
        return radius * std::cos(2 * matplot::pi * uniform());
    }

    std::mt19937 random_{3};
    int record_{0};
};
// --8<-- [end:file]

// --8<-- [start:line]
// The straight line closest to the points, updated one point at a time
struct straight_line {
    double n{0}, x{0}, y{0}, xx{0}, xy{0};

    void add(double px, double py) {
        ++n;
        x += px;
        y += py;
        xx += px * px;
        xy += px * py;
    }
    double slope() const { return (n * xy - x * y) / (n * xx - x * x); }
    double at(double px) const { return (y + slope() * (n * px - x)) / n; }
};
// --8<-- [end:line]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 640);
    const std::vector<std::string> names = {"Center", "Midtown", "Suburbs",
                                            "All together"};
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::vector<std::array<float, 4>> colors = {
        {0.f, 0.93f, 0.62f, 0.f},
        {0.f, 0.f, 0.25f, 0.55f},
        {0.f, 0.80f, 0.47f, 0.65f},
        {0.f, 0.f, 0.f, 0.f}};
    const std::vector<double> zero = {0};

    // Above, every record and a line for each group
    auto top = f->add_axes({0.11f, 0.52f, 0.85f, 0.42f});
    top->hold(true);
    std::vector<line_handle> points, lines, slopes;
    for (size_t k = 0; k < 3; ++k) {
        points.push_back(top->plot(zero, zero, "."));
        points[k]->color(colors[k]).marker_size(8);
    }
    for (size_t k = 0; k < 4; ++k) {
        lines.push_back(top->plot(zero, zero, k < 3 ? "-" : "--"));
        lines[k]->color(colors[k]).line_width(3);
    }
    top->xlim({0, 150});
    top->ylim({-100, 2900});
    top->font_size(14);
    lines[3]->display_name(names[3]);
    auto key = matplot::legend(
        top, std::vector<std::string>{names[0], names[1], names[2]});
    key->location(legend::general_alignment::topright);
    key->font_size(13);
    key->box(false);

    // Below, the slope of each line, to see it settle
    auto bottom = f->add_axes({0.11f, 0.09f, 0.85f, 0.30f});
    bottom->hold(true);
    for (size_t k = 0; k < 4; ++k) {
        slopes.push_back(bottom->plot(zero, zero, k < 3 ? "-" : "--"));
        slopes[k]->color(colors[k]).line_width(3);
    }
    bottom->xlim({0, 2000});
    bottom->ylim({-6, 23});
    bottom->title("Rent per extra m²");
    bottom->xlabel("Records read");
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::array<straight_line, 4> trend; // 3 neighborhoods and all together
    std::array<std::vector<double>, 3> area, rent;
    std::array<std::vector<double>, 4> slope;
    std::vector<double> read;

    auto update_figure = [&](int records) {
        read.push_back(records);
        for (size_t k = 0; k < 3; ++k) {
            points[k]->x_data(area[k]).y_data(rent[k]);
        }
        for (size_t k = 0; k < 4; ++k) {
            const double first = k < 3 ? min(area[k]) : 20;
            const double last = k < 3 ? max(area[k]) : 135;
            lines[k]
                ->x_data({first, last})
                .y_data({trend[k].at(first), trend[k].at(last)});
            slope[k].push_back(trend[k].slope());
            slopes[k]->x_data(read).y_data(slope[k]);
        }
        top->title("Rent against area (m²): " + std::to_string(records) +
                   " records");
        f->draw();

        // These records are instant, so wait to make the changes visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    apartment_file file;
    for (int record = 1; record <= 2000; ++record) {
        const apartment a = file.next();
        area[a.neighborhood].push_back(a.area);
        rent[a.neighborhood].push_back(a.rent);
        trend[a.neighborhood].add(a.area, a.rent);
        trend[3].add(a.area, a.rent);

        // Update the plot after each block of 20 records
        if (record % 20 == 0) {
            update_figure(record);
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
