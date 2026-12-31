// The code of docs/src/contributor/common-scenarios/new-plot-type.md
#include <algorithm>
#include <matplot/matplot.h>
#include <memory>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>

#include "../core/recorder.h"

using namespace matplot;

// A lollipop is a stem plot whose points are markers
void existing_objects() {
    // --8<-- [start:lollipop]
    std::vector<double> x = {1, 2, 3, 4, 5};
    std::vector<double> y = {3, 7, 2, 8, 5};
    stem(x, y, "-o");
    // --8<-- [end:lollipop]
}

void combination() {
    // --8<-- [start:combine]
    std::vector<double> change = {12, -5, 8, -14, 6, -3};

    // The top of each bar is the running total of the changes
    std::vector<double> top(change.size());
    std::partial_sum(change.begin(), change.end(), top.begin());
    bar(top);
    // --8<-- [end:combine]
}

// --8<-- [start:class]
class bridge_chart : public axes_object {
  public:
    bridge_chart(class axes_type *parent, const std::vector<double> &change,
                 double start = 0.)
        : axes_object(parent), change_(change) {
        double total = start;
        for (const double value : change_) {
            const double next = total + value;
            low_.push_back(std::min(total, next));
            high_.push_back(std::max(total, next));
            total = next;
        }
    }

    // Each setter redraws the figure
    bridge_chart &rise_color(std::string_view color) {
        rise_color_ = to_array(color);
        touch();
        return *this;
    }
    bridge_chart &fall_color(std::string_view color) {
        fall_color_ = to_array(color);
        touch();
        return *this;
    }

    double xmin() override { return 0.5; }
    double xmax() override {
        return static_cast<double>(change_.size()) + 0.5;
    }
    // The range always holds zero, so limits from it cut no bar
    double ymin() override {
        return change_.empty()
                   ? 0.
                   : std::min(0., *std::min_element(low_.begin(), low_.end()));
    }
    double ymax() override {
        // An empty chart still needs a range for the axes
        return change_.empty()
                   ? 1.
                   : std::max(0., *std::max_element(high_.begin(), high_.end()));
    }
    bool requires_colormap() override { return false; }

    std::string plot_string() override {
        return "'-' using 1:2:3:4:5:6 with boxxyerror fillstyle solid 1.0 "
               "linecolor rgb \"" +
               to_string(rise_color_) +
               "\", '-' using 1:2:3:4:5:6 with boxxyerror fillstyle solid 1.0 "
               "linecolor rgb \"" +
               to_string(fall_color_) + "\"";
    }

    std::string data_string() override {
        std::string data;
        for (const bool rise : {true, false}) {
            for (size_t i = 0; i < change_.size(); ++i) {
                if ((change_[i] >= 0.) == rise) {
                    data += row(i);
                }
            }
            data += "e\n";
        }
        return data;
    }

  private:
    std::string row(size_t i) const {
        const double x = static_cast<double>(i + 1);
        return num2str(x - half_width_) + " " + num2str(low_[i]) + " " +
               num2str(x - half_width_) + " " + num2str(x + half_width_) + " " +
               num2str(low_[i]) + " " + num2str(high_[i]) + "\n";
    }

    static constexpr double half_width_ = 0.35;
    std::vector<double> change_;
    std::vector<double> low_;
    std::vector<double> high_;
    color_array rise_color_ = to_array("#4c78a8");
    color_array fall_color_ = to_array("#e08a3c");
};
// --8<-- [end:class]

std::shared_ptr<bridge_chart> use_the_class() {
    // --8<-- [start:use]
    std::vector<double> change = {12, -5, 8, -14, 6, -3};
    auto chart = std::make_shared<bridge_chart>(gca().get(), change);
    chart->rise_color("#4c78a8").fall_color("#e08a3c");
    gca()->emplace_object(chart);
    gca()->xlim({chart->xmin(), chart->xmax()});
    gca()->ylim({chart->ymin(), chart->ymax() + 1});
    // --8<-- [end:use]
    return chart;
}

// Not called by main: it writes the two pictures of the page
void save_pictures(const std::string &dir) {
    {
        auto f = figure(true);
        f->current_axes()->title("Bars from zero");
        combination();
        xlim({0.5, 6.5});
        ylim({0, 16});
        f->save(dir + "/bridge-bars.svg");
    }
    {
        auto f = figure(true);
        f->current_axes()->title("A bridge chart");
        use_the_class();
        f->save(dir + "/bridge.svg");
    }
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot, and
    // a recorder keeps the commands of the figure
    auto f = figure_no_backend(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);

    // The three sections of the page
    existing_objects();
    combination();
    auto chart = use_the_class();

    // The range holds zero and every bar
    if (chart->xmin() != 0.5 || chart->xmax() != 6.5 || chart->ymin() != 0. ||
        chart->ymax() != 15.) {
        std::cerr << "The chart should cover x from 0.5 to 6.5 and y from 0 to "
                     "15"
                  << std::endl;
        return 1;
    }
    // A start of the running total above zero does not move the zero of the
    // axis
    const std::vector<double> change = {12, -5, 8, -14, 6, -3};
    auto started = std::make_shared<bridge_chart>(gca().get(), change, 20.);
    if (started->ymin() != 0. || started->ymax() != 35.) {
        std::cerr << "The chart should keep the zero of the axis with a start "
                     "above zero"
                  << std::endl;
        return 1;
    }

    // One row per change, and one end of a block per color
    const std::string data = chart->data_string();
    if (std::count(data.begin(), data.end(), '\n') != 6 + 2) {
        std::cerr << "The chart should write six rows of data in two blocks"
                  << std::endl;
        return 1;
    }

    // A chart with no change draws no bar and still has a range
    auto empty =
        std::make_shared<bridge_chart>(gca().get(), std::vector<double>{});
    if (empty->ymin() >= empty->ymax()) {
        std::cerr << "An empty chart should still have a range" << std::endl;
        return 1;
    }
    auto empty_figure = figure_no_backend(true);
    empty_figure->backend(r);
    empty_figure->current_axes()->emplace_object(empty);
    empty_figure->draw();

    // The figure draws one element for each color
    r->commands.clear();
    f->draw();
    const auto first = r->commands.find("boxxyerror");
    if (first == std::string::npos ||
        r->commands.find("boxxyerror", first + 1) == std::string::npos) {
        std::cerr << "The figure should draw the rises and the falls apart"
                  << std::endl;
        return 1;
    }

    // The setter of a color redraws the chart with it
    chart->rise_color("yellow");
    r->commands.clear();
    f->draw();
    if (r->commands.find(to_string(color::yellow)) == std::string::npos) {
        std::cerr << "The color of the rises should reach the figure"
                  << std::endl;
        return 1;
    }
    return 0;
}
