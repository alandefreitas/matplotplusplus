// The code of docs/src/user/data/plot-updates.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

using namespace matplot;
using namespace std;

static const std::vector<double> x = {1, 2, 3, 4};
static const std::vector<double> y = {1, 4, 9, 16};

void change_the_look() {
    // --8<-- [start:look]
    auto p = plot(x, y);
    p->line_width(3).color("red");
    p->marker_style(line_spec::marker_style::circle);
    p->display_name("squares");
    // --8<-- [end:look]
}

// The page says that a new plot replaces the plot of the handle
static bool a_new_plot_replaces_the_old() {
    auto p = plot(x, y);
    plot(y, x);
    p->line_width(3);
    return gca()->children().size() == 1;
}

// --8<-- [start:interface]
class americas_trip_solver {
  public:
    americas_trip_solver(const vector<double> &lat, const vector<double> &lon,
                         const vector<string> &names, axes_handle ax);
    void setup_axes();
    void draw();

    // The best route found so far, which the search changes
    vector<size_t> best_tour_;
    double min_dist_{0.0};

  private:
    vector<double> lat_;
    vector<double> lon_;
    vector<string> names_;
    axes_handle ax_;
    line_handle lh_;
};
// --8<-- [end:interface]

americas_trip_solver::americas_trip_solver(const vector<double> &lat,
                                           const vector<double> &lon,
                                           const vector<string> &names,
                                           axes_handle ax)
    : lat_(lat), lon_(lon), names_(names), ax_(ax) {
    setup_axes();
}

// --8<-- [start:setup-axes]
void americas_trip_solver::setup_axes() {
    ax_->clear();
    ax_->geolimits(min(lat_) - 5, max(lat_) + 5, min(lon_) - 30,
                   max(lon_) + 50);
    lh_ = ax_->geoplot(lat_, lon_);
    ax_->hold(true);
    ax_->geoscatter(lat_, lon_);
    auto [lon_c, lat_c, names_c] =
        clear_overlapping_labels(lon_, lat_, names_, 2, 2);
    ax_->text(lon_c, lat_c, names_c);
    ax_->draw();
}
// --8<-- [end:setup-axes]

// --8<-- [start:draw]
void americas_trip_solver::draw() {
    vector<double> sorted_lat;
    vector<double> sorted_lon;
    for (const size_t &idx : best_tour_) {
        sorted_lat.emplace_back(lat_[idx]);
        sorted_lon.emplace_back(lon_[idx]);
    }
    sorted_lat.emplace_back(lat_[best_tour_[0]]);
    sorted_lon.emplace_back(lon_[best_tour_[0]]);
    lh_->x_data(sorted_lon);
    lh_->y_data(sorted_lat);
    ax_->title("Tour distance " + num2str(min_dist_, "%g"));
    ax_->draw();
}
// --8<-- [end:draw]

// The cities of the example, only a few of them
// --8<-- [start:cities]
vector<string> names = {"Marigot", "The Valley", "Saint John's" /*, ...*/};
vector<double> lat = {18.0731, 18.2166, 17.1166 /*, ...*/};
vector<double> lon = {-63.0822, -63.0500, -61.8500 /*, ...*/};
// --8<-- [end:cities]

void change_data(figure_handle f) {
    // --8<-- [start:change-data]
    auto ax = f->current_axes();
    auto l = ax->plot(x, y);
    std::vector<double> values = y;
    for (int step = 1; step <= 3; ++step) {
        for (double &value : values) {
            value += step;
        }
        l->y_data(values); // does not draw
        ax->draw();        // draws once for each step
    }
    // --8<-- [end:change-data]
}

// Not called by main: these draw with gnuplot
void change_data_in_a_quiet_figure() {
    // --8<-- [start:change-data-figure]
    auto f = figure(true); // quiet
    // --8<-- [end:change-data-figure]
    change_data(f);
}

void solve_route() {
    // --8<-- [start:route-figure]
    figure_handle f = figure(true);
    americas_trip_solver s(lat, lon, names, f->current_axes());
    // --8<-- [end:route-figure]
    s.best_tour_ = {2, 0, 1};
    s.draw();
}

void object_handle() {
    // --8<-- [start:object-handle]
    // Using the line handle
    auto p = plot(x,y,"--gs");
    p->line_width(2);
    p->marker_size(10);
    p->marker_color("b");
    p->marker_face_color({.5,.5,.5});
    // --8<-- [end:object-handle]
}

void method_chaining() {
    // --8<-- [start:method-chaining]
    // Method chaining
    plot(x,y,"--gs")
      ->line_width(2)
      .marker_size(10)
      .marker_color("b")
      .marker_face_color({.5,.5,.5});
    // --8<-- [end:method-chaining]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 2, 0);
    plot(x, y);
    title("Before");
    subplot(1, 2, 1);
    change_the_look();
    title("After");
    page_pictures::readable();
    page_pictures::axes_top();
    f->save(dir + "/change-the-look.svg");

    // The plot of the first section, which both snippets make
    auto chained = figure(true);
    chained->size(560, 420);
    object_handle();
    page_pictures::readable();
    chained->save(dir + "/method-chaining.svg");

    // The data of a plot after the first step of the loop and after the last
    auto data = figure(true);
    data->size(640, 420);
    subplot(1, 2, 0);
    plot(x, transform(y, [](double value) { return value + 1; }));
    // The same limits on both sides: each subplot would otherwise pick its own,
    // and the two steps would look the same
    ylim({0, 25});
    title("After One Step");
    subplot(1, 2, 1);
    plot(x, transform(y, [](double value) { return value + 6; }));
    ylim({0, 25});
    title("After Three Steps");
    page_pictures::readable();
    page_pictures::axes_top();
    data->save(dir + "/change-data.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    object_handle();
    method_chaining();
    change_the_look();
    if (!a_new_plot_replaces_the_old()) {
        std::cerr << "A new plot should replace the old one" << std::endl;
        return 1;
    }

    figure_handle plain = figure_no_backend(true);
    plain->backend(std::make_shared<page_pictures::silent_backend>());
    change_data(plain);
    auto changed = std::dynamic_pointer_cast<class matplot::line>(
        plain->current_axes()->children().front());
    if (!changed || changed->y_data().back() != y.back() + 6) {
        std::cerr << "The line did not get the new data" << std::endl;
        return 1;
    }

    figure_handle f = figure_no_backend(true);
    f->backend(std::make_shared<page_pictures::silent_backend>());
    americas_trip_solver s(lat, lon, names, f->current_axes());
    s.best_tour_ = {2, 0, 1};
    s.draw();

    // The line of the route also goes back to its first city
    for (const auto &child : f->current_axes()->children()) {
        auto route = std::dynamic_pointer_cast<class matplot::line>(child);
        if (route && route->x_data().size() == names.size() + 1) {
            return 0;
        }
    }
    std::cerr << "The line did not get the new route" << std::endl;
    return 1;
}
