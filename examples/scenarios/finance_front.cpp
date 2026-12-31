// A live view of the search of the Pareto front of the mixes of four made-up
// funds. Page: docs/src/user/advanced-scenarios/finance.md
#include "portfolios.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:front]
// A random mix, with all mixes equally likely
weights random_mix(std::mt19937 &random) {
    weights part{};
    double total = 0;
    for (double &w : part) {
        w = -std::log(uniform(random));
        total += w;
    }
    for (double &w : part) {
        w /= total;
    }
    return part;
}

// The front has the portfolios that no other one matches with at most as much
// volatility and at least as much return. It is sorted by volatility
void add_to_front(std::vector<portfolio> &front, const portfolio &p) {
    auto next = std::upper_bound(
        front.begin(), front.end(), p.volatility,
        [](double v, const portfolio &q) { return v < q.volatility; });
    if (next != front.begin() &&
        std::prev(next)->yearly_return >= p.yearly_return) {
        return;
    }
    // The ones with more volatility and no more return leave the front
    auto last = next;
    while (last != front.end() && last->yearly_return <= p.yearly_return) {
        ++last;
    }
    front.insert(front.erase(next, last), p);
}

// The return of the front at a volatility, 0 before the front starts
double return_at(const std::vector<portfolio> &front, double volatility) {
    double result = 0;
    for (const portfolio &p : front) {
        if (p.volatility <= volatility) {
            result = p.yearly_return;
        }
    }
    return result;
}

// The most that the front went up, at any volatility of the old one
double rise(const std::vector<portfolio> &before,
            const std::vector<portfolio> &after) {
    double largest = 0;
    for (const portfolio &p : before) {
        largest =
            std::max(largest, return_at(after, p.volatility) - p.yearly_return);
    }
    return largest;
}
// --8<-- [end:front]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 680);
    // The font of the figure places the y labels, so it is the one of the ticks
    f->font_size(14);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<std::array<float, 4>, funds> fund_colors = {
        {{0.f, 0.f, 0.25f, 0.55f},
         {0.f, 0.35f, 0.70f, 0.90f},
         {0.f, 0.80f, 0.47f, 0.65f},
         {0.f, 0.90f, 0.55f, 0.f}}};
    const std::vector<double> zero = {0};

    // Above, the portfolios tried so far and their front
    auto top = f->add_axes({0.13f, 0.44f, 0.83f, 0.50f});
    top->hold(true);
    auto cloud = top->plot(zero, zero, ".");
    cloud->color({0.f, 0.65f, 0.65f, 0.65f}).marker_size(4);
    auto early_line = top->plot(zero, zero, "--");
    early_line->color("black").line_width(1.5);
    auto front_line = top->plot(zero, zero);
    front_line->color("black").line_width(3);
    auto best_dot = top->plot(zero, zero, "d");
    best_dot->color({0.f, 0.90f, 0.55f, 0.f}).marker_size(13).marker_face(true);
    top->xlim({4, 28});
    top->ylim({0, 16});
    top->ylabel("Return per year (%)");
    top->y_axis().label_font_size(14);
    top->font_size(14);
    auto key = matplot::legend(
        top, std::vector<std::string>{"Portfolios", "Front after 100",
                                      "Front now", "Best ratio"});
    key->location(legend::general_alignment::bottomright);
    key->font_size(13);
    key->box(false);

    // Below, the parts of the funds in the portfolios of the front, stacked
    auto bottom = f->add_axes({0.13f, 0.09f, 0.83f, 0.26f});
    bottom->hold(true);
    // The areas cover each other, so the one of all four funds goes first
    std::array<filled_area_handle, funds> areas;
    for (size_t k = funds; k-- > 0;) {
        areas[k] = bottom->area(zero, zero);
        areas[k]->face_color(fund_colors[k]);
        // The line is also the key of the area in the legend
        areas[k]->color(fund_colors[k]).line_width(3);
        areas[k]->plot_base_line(false);
        areas[k]->stacked(false);
    }
    bottom->xlim({4, 28});
    bottom->ylim({0, 135});
    bottom->yticks({0, 50, 100});
    bottom->xlabel("Volatility per year (%)");
    bottom->ylabel("Parts (%)");
    bottom->x_axis().label_font_size(14);
    bottom->y_axis().label_font_size(14);
    bottom->font_size(14);
    auto names =
        matplot::legend(bottom, std::vector<std::string>{"Tech", "Stocks",
                                                         "Property", "Bonds"});
    names->location(legend::general_alignment::topright);
    names->horizontal(true);
    names->font_size(13);
    names->box(false);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::vector<double> cloud_x, cloud_y;
    std::vector<portfolio> early, previous;

    auto update_figure = [&](int tried, const std::vector<portfolio> &front,
                             const portfolio &best) {
        std::vector<double> x, y, early_x, early_y;
        std::array<std::vector<double>, funds> stacked;
        for (const portfolio &p : front) {
            x.push_back(100 * p.volatility);
            y.push_back(100 * p.yearly_return);
            // Each line is the part of its fund plus the ones below it
            double sum = 0;
            for (size_t k = 0; k < funds; ++k) {
                sum += 100 * p.part[k];
                stacked[k].push_back(sum);
            }
        }
        for (const portfolio &p : early) {
            early_x.push_back(100 * p.volatility);
            early_y.push_back(100 * p.yearly_return);
        }

        cloud->x_data(cloud_x).y_data(cloud_y);
        early_line->x_data(early_x).y_data(early_y);
        front_line->x_data(x).y_data(y);
        best_dot->x_data({100 * best.volatility})
            .y_data({100 * best.yearly_return});
        for (size_t k = 0; k < funds; ++k) {
            areas[k]->x_data(x).y_data(stacked[k]);
        }

        top->title(std::to_string(tried) + " portfolios, front up " +
                   num2str(100 * rise(previous, front), "%.2f") +
                   " since the last plot");
        previous = front;
        f->draw();

        // These portfolios are instant, so wait to make the changes visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace with the statistics of your own returns
    const statistics past = measure(made_up_returns(3), 0, 60);

    std::mt19937 random(1);
    std::vector<portfolio> front;
    portfolio best = evaluate(past, random_mix(random));
    int next_update = 20;

    for (int tried = 1; tried <= 30000; ++tried) {
        const portfolio p = evaluate(past, random_mix(random));
        add_to_front(front, p);
        if (p.yearly_return / p.volatility >
            best.yearly_return / best.volatility) {
            best = p;
        }
        // One portfolio in 10 is enough to show the cloud
        if (tried % 10 == 0) {
            cloud_x.push_back(100 * p.volatility);
            cloud_y.push_back(100 * p.yearly_return);
        }
        if (tried <= 100) {
            early = front;
        }
        if (tried == next_update || tried == 30000) {
            update_figure(tried, front, best);
            next_update += next_update / 8;
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
