// The code of docs/src/contributor/how-to/new-plot-type.md
#include <algorithm>
#include <cmath>
#include <iostream>
#include <matplot/matplot.h>
#include <memory>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

#include "../core/recorder.h"
#include "pictures.h"

using namespace matplot;

static double radians(double degrees) { return degrees * pi / 180.; }

// Whole percentages that add up to 100: the largest remainders get one more
static std::vector<int> percentages(const std::vector<double> &values) {
    const double total = std::accumulate(values.begin(), values.end(), 0.);
    // No value, or values that add up to nothing: no piece to draw
    if (total <= 0) {
        return std::vector<int>(values.size(), 0);
    }
    std::vector<int> pieces;
    std::vector<std::pair<double, size_t>> rest;
    for (size_t i = 0; i < values.size(); ++i) {
        const double exact = 100. * values[i] / total;
        pieces.push_back(static_cast<int>(exact));
        rest.emplace_back(pieces.back() - exact, i);
    }
    std::sort(rest.begin(), rest.end());
    const int missing = 100 - std::accumulate(pieces.begin(), pieces.end(), 0);
    for (int i = 0; i < missing; ++i) {
        ++pieces[rest[static_cast<size_t>(i)].second];
    }
    return pieces;
}

// Each piece goes to the point of its slice farthest from the other pieces
// and from the cuts
static std::vector<std::pair<double, double>>
place_pepperoni(const std::vector<int> &pieces) {
    std::vector<std::pair<double, double>> places;
    unsigned seed = 7;
    auto random = [&seed]() {
        seed = seed * 1103515245u + 12345u;
        return static_cast<double>((seed >> 16) & 0x7fffu) / 32768.;
    };
    double from = 90.;
    for (const int n : pieces) {
        const double to = from + 3.6 * n;
        for (int k = 0; k < n; ++k) {
            std::pair<double, double> best;
            double best_distance = -10.;
            for (int candidate = 0; candidate < 300; ++candidate) {
                const double r = 0.8 * std::sqrt(random());
                const double a = from + (to - from) * random();
                const double x = r * std::cos(radians(a));
                const double y = r * std::sin(radians(a));
                const double cut =
                    r * std::sin(radians(std::min({a - from, to - a, 90.})));
                double distance = std::min(2. * cut, 2. * (0.83 - r));
                for (const auto &[px, py] : places) {
                    distance = std::min(distance, std::hypot(x - px, y - py));
                }
                if (distance > best_distance) {
                    best_distance = distance;
                    best = {x, y};
                }
            }
            places.push_back(best);
        }
        from = to;
    }
    return places;
}

// --8<-- [start:class]
/** A pie chart with one pepperoni for each percent of a slice */
class pizza_chart : public axes_object {
  public:
    pizza_chart(class axes_type *parent, const std::vector<double> &values,
                std::vector<std::string> names)
        : axes_object(parent), pieces_(percentages(values)),
          names_(std::move(names)), pepperoni_(place_pepperoni(pieces_)) {}

    const std::vector<int> &pieces() const { return pieces_; }

    double xmin() override { return -1.9; }
    double xmax() override { return 1.9; }
    double ymin() override { return -1.18; }
    double ymax() override { return 1.3; }
    bool requires_colormap() override { return false; }

    std::string plot_string() override;
    std::string data_string() override;

  private:
    std::vector<int> pieces_;
    std::vector<std::string> names_;
    std::vector<std::pair<double, double>> pepperoni_;
};
// --8<-- [end:class]

// --8<-- [start:plot]
std::string pizza_chart::plot_string() {
    const std::string disc =
        "'-' with circles fillstyle solid 1.0 noborder linecolor rgb ";
    // Crust, cheese, pepperoni, the cuts, and the names: one element for each
    return disc + "\"#c98a45\", " + disc + "\"#f6cf65\", " +
           "'-' with points pointtype 7 pointsize 1.9 linecolor rgb "
           "\"#b23a24\", " +
           "'-' with vectors nohead linewidth 3 linecolor rgb \"#fff6dc\", " +
           "'-' with labels";
}
// --8<-- [end:plot]

std::string pizza_chart::data_string() {
    std::string data = "0 0 1\ne\n0 0 0.87\ne\n";
    for (const auto &[x, y] : pepperoni_) {
        data += num2str(x) + " " + num2str(y) + "\n";
    }
    data += "e\n";
    double from = 90.;
    for (const int n : pieces_) {
        data += "0 0 " + num2str(std::cos(radians(from))) + " " +
                num2str(std::sin(radians(from))) + "\n";
        from += 3.6 * n;
    }
    data += "e\n";
    from = 90.;
    for (size_t i = 0; i < pieces_.size(); ++i) {
        const double middle = radians(from + 1.8 * pieces_[i]);
        data += num2str(1.45 * std::cos(middle)) + " " +
                num2str(1.15 * std::sin(middle)) + " \"" +
                escape(i < names_.size() ? names_[i] : "") + " " +
                std::to_string(pieces_[i]) + "\"\n";
        from += 3.6 * pieces_[i];
    }
    return data + "e\n";
}

std::shared_ptr<pizza_chart> use_the_class() {
    // --8<-- [start:use]
    auto chart = std::make_shared<pizza_chart>(
        gca().get(), std::vector<double>{11, 6, 4, 2},
        std::vector<std::string>{"Pepperoni", "Margherita", "Mushroom",
                                 "Pineapple"});
    gca()->emplace_object(chart);
    gca()->xlim({chart->xmin(), chart->xmax()});
    gca()->ylim({chart->ymin(), chart->ymax()});
    axis(equal);
    gca()->visible(false);
    // --8<-- [end:use]
    return chart;
}

// An existing object with other settings, with no new class
void lollipop() {
    // --8<-- [start:lollipop]
    std::vector<double> y = {3, 7, 2, 8, 5};
    stem(y)->marker(line_spec::marker_style::circle).marker_face(true);
    // --8<-- [end:lollipop]
}

// Not called by main: it writes the picture of the page
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(700, 480);
    use_the_class();
    gca()->font_size(14);
    title("Votes for lunch, one piece per percent");
    gca()->position({0.05f, 0.02f, 0.9f, 0.86f});
    f->save(dir + "/pizza-chart.svg");
}

int main() {
    auto f = figure_no_backend(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);

    lollipop();
    cla();
    auto chart = use_the_class();

    // No value, or values that add up to nothing: a pizza with no piece
    if (pizza_chart(gca().get(), {}, {}).data_string() !=
        "0 0 1\ne\n0 0 0.87\ne\ne\ne\ne\n") {
        std::cerr << "An empty pizza should have no pieces" << std::endl;
        return 1;
    }
    // A slice with no name is a slice with an empty name, not a wrong read
    const std::string nameless =
        pizza_chart(gca().get(), {2., 1.}, {}).data_string();
    const std::string named =
        pizza_chart(gca().get(), {2., 1.}, {"", ""}).data_string();
    if (nameless != named) {
        std::cerr << "A slice without a name should write an empty label"
                  << std::endl;
        return 1;
    }

    // One piece for each percent, and the slices add up to the whole pizza
    const std::vector<int> expected = {48, 26, 17, 9};
    if (chart->pieces() != expected) {
        std::cerr << "The pieces should be the percentages of the values"
                  << std::endl;
        return 1;
    }
    // 2 discs, 100 pieces, 4 cuts, 4 names, and the end of each of 5 blocks
    const std::string data = chart->data_string();
    if (std::count(data.begin(), data.end(), '\n') != 2 + 100 + 4 + 4 + 5) {
        std::cerr << "The chart should write 100 pieces of pepperoni"
                  << std::endl;
        return 1;
    }
    f->draw();
    if (r->commands.find("with circles") == std::string::npos) {
        std::cerr << "The figure should draw the pizza" << std::endl;
        return 1;
    }
    return 0;
}
