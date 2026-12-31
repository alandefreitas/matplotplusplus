// A live view of a test of a portfolio rule on many made-up histories. Page:
// docs/src/user/advanced-scenarios/finance.md
#include "portfolios.h"
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:rule]
// Every mix with steps of 5% of the money
std::vector<weights> all_mixes() {
    std::vector<weights> mixes;
    for (int a = 0; a <= 20; ++a) {
        for (int b = 0; a + b <= 20; ++b) {
            for (int c = 0; a + b + c <= 20; ++c) {
                mixes.push_back(
                    {a / 20., b / 20., c / 20., (20 - a - b - c) / 20.});
            }
        }
    }
    return mixes;
}

// The rule under test: the mix with the most return for its volatility
portfolio best_ratio(const statistics &s, const std::vector<weights> &mixes) {
    portfolio best = evaluate(s, mixes.front());
    for (const weights &part : mixes) {
        const portfolio p = evaluate(s, part);
        if (p.yearly_return / p.volatility >
            best.yearly_return / best.volatility) {
            best = p;
        }
    }
    return best;
}
// --8<-- [end:rule]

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
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};
    const std::vector<double> zero = {0};

    // Above, one point for each history: the return the rule showed against
    // the return of the same mix in the next five years
    auto top = f->add_axes({0.13f, 0.50f, 0.83f, 0.44f});
    top->hold(true);
    auto dots = top->plot(zero, zero, ".");
    dots->color({0.f, 0.80f, 0.47f, 0.65f}).marker_size(7);
    auto diagonal = top->plot(std::vector<double>{-10, 35},
                              std::vector<double>{-10, 35}, "--");
    diagonal->color("black").line_width(1.5);
    top->text(17, 31, "same return twice")->font_size(13);
    top->xlim({-10, 35});
    top->ylim({-10, 35});
    top->xlabel("Years 1 to 5 (% per year)");
    top->ylabel("Years 6 to 10 (% per year)");
    top->x_axis().label_font_size(14);
    top->y_axis().label_font_size(14);
    top->font_size(14);

    // Below, the two returns averaged over the histories so far
    auto bottom = f->add_axes({0.13f, 0.09f, 0.83f, 0.25f});
    bottom->hold(true);
    auto promised_line = bottom->plot(zero, zero);
    promised_line->color(orange).line_width(3);
    auto later_line = bottom->plot(zero, zero);
    later_line->color(blue).line_width(3);
    bottom->xlim({0, 500});
    bottom->ylim({2, 12});
    bottom->title("Average return so far (% per year)");
    bottom->xlabel("Histories tested");
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    auto names = matplot::legend(
        bottom, std::vector<std::string>{"Years 1 to 5", "Years 6 to 10"});
    names->location(legend::general_alignment::topright);
    names->font_size(13);
    names->horizontal(true);
    names->box(false);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    // Returns of the chosen mix in percent, one of each for each history
    std::vector<double> promised, later;
    std::vector<double> tested, average_promised, average_later;

    auto update_figure = [&] {
        tested.push_back(static_cast<double>(promised.size()));
        average_promised.push_back(matplot::mean(promised));
        average_later.push_back(matplot::mean(later));

        dots->x_data(promised).y_data(later);
        promised_line->x_data(tested).y_data(average_promised);
        later_line->x_data(tested).y_data(average_later);

        int below = 0;
        for (size_t i = 0; i < later.size(); ++i) {
            below += later[i] < promised[i];
        }
        top->title(std::to_string(below) + " of " +
                   std::to_string(later.size()) + " below the dashed line");
        f->draw();

        // These histories are instant, so wait to make the changes visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    const std::vector<weights> mixes = all_mixes();

    for (unsigned history = 1; history <= 500; ++history) {
        // Replace with your data, such as a resample of your returns
        const auto returns = made_up_returns(history);

        // Choose with years 1 to 5, then hold the same mix for years 6 to 10
        const portfolio chosen = best_ratio(measure(returns, 0, 60), mixes);
        const portfolio next = evaluate(measure(returns, 60, 120), chosen.part);
        promised.push_back(100 * chosen.yearly_return);
        later.push_back(100 * next.yearly_return);

        if (history % 10 == 0) {
            update_figure();
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
