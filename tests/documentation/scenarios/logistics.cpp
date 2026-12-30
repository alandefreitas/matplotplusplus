// The code of docs/src/user/common-scenarios/logistics.md, also shown in
// docs/src/user/figures/when-a-figure-is-drawn.md
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <vector>

using namespace matplot;
using namespace std;

// A backend that draws nothing, so the test needs no gnuplot
class silent_backend : public backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    void run_command(const std::string &) override {}
    void include_comment(const std::string &) override {}
    bool render_data() override { return true; }
    unsigned int width() override { return 560; }
    unsigned int height() override { return 420; }
};

// --8<-- [start:interface]
class eurotrip_solver {
  public:
    eurotrip_solver(const vector<double> &lat, const vector<double> &lon,
                    const vector<string> &names, axes_handle ax);
    void run(size_t iterations = 100);

  private:
    void setup_starting_point(size_t iteration);
    double tour_distance(const vector<size_t> &tour);
    void iteration();
    static vector<vector<size_t>>
    get_neighbors(const std::vector<size_t> &tour);
    bool update_if_better(const vector<size_t> &neighbor);
    void draw_if_improvement();
    void draw();

  private:
    vector<double> lat_;
    vector<double> lon_;
    vector<string> names_;
    axes_handle ax_;

    // Current tour
    double curr_dist_{0.0};
    vector<size_t> curr_tour_;

    // Best tour
    double min_dist_{0.0};
    vector<size_t> best_tour_;
};
// --8<-- [end:interface]

eurotrip_solver::eurotrip_solver(const vector<double> &lat,
                                 const vector<double> &lon,
                                 const vector<string> &names, axes_handle ax)
    : lat_(lat), lon_(lon), names_(names), ax_(ax) {}

// --8<-- [start:run]
void eurotrip_solver::run(size_t iterations) {
    for (size_t i = 0; i < iterations; ++i) {
        setup_starting_point(i);
        iteration();
    }
    ax_->draw();
    ax_->parent()->save("eurotrip.svg");
}
// --8<-- [end:run]

void eurotrip_solver::setup_starting_point(size_t iteration) {
    std::cout << "Starting point " << iteration << std::endl;
    if (iteration < names_.size()) {
        auto [lon_ignore, lat_ignore, tour] =
            greedy_tsp_with_idx(lon_, lat_, iteration);
        (void) lon_ignore;
        (void) lat_ignore;
        curr_tour_ = tour;
        curr_dist_ = tour_distance(curr_tour_);
    } else {
        static std::mt19937 g((std::random_device())());
        std::iota(curr_tour_.begin(), curr_tour_.end(), 0);
        std::shuffle(curr_tour_.begin(), curr_tour_.end(), g);
        curr_dist_ = tour_distance(curr_tour_);
    }
    if (iteration == 0 || curr_dist_ < min_dist_) {
        best_tour_ = curr_tour_;
        min_dist_ = curr_dist_;
    }
}

vector<vector<size_t>>
eurotrip_solver::get_neighbors(const std::vector<size_t> &tour) {
    vector<vector<size_t>> neighbors;
    constexpr size_t n_movements = 2;
    for (size_t i = 0; i < tour.size() - 1; ++i) {
        for (size_t j = i + 1; j < tour.size(); ++j) {
            for (size_t movement = 0; movement < n_movements; ++movement) {
                vector<size_t> neighbor = tour;
                if (movement == 0) {
                    std::swap(neighbor[i], neighbor[j]);
                } else {
                    std::reverse(neighbor.begin() + i,
                                 neighbor.begin() + j + 1);
                }
                neighbors.emplace_back(neighbor);
            }
        }
    }
    return neighbors;
}

// --8<-- [start:iteration]
void eurotrip_solver::iteration() {
    bool improvement = true;
    while (improvement) {
        improvement = false;
        for (const auto &neighbor : get_neighbors(curr_tour_)) {
            improvement = update_if_better(neighbor);
            draw_if_improvement();
            if (improvement) {
                break;
            }
        }
    }
}
// --8<-- [end:iteration]

double eurotrip_solver::tour_distance(const vector<size_t> &tour) {
    double sum = 0.;
    for (size_t i = 0; i < tour.size() - 1; ++i) {
        sum += distance(lon_[tour[i]], lat_[tour[i]], lon_[tour[i + 1]],
                        lat_[tour[i + 1]]);
    }
    sum += distance(lon_[tour[tour.size() - 1]], lat_[tour[tour.size() - 1]],
                    lon_[tour[0]], lat_[tour[0]]);
    return sum;
}

// --8<-- [start:draw]
void eurotrip_solver::draw() {
    ax_->clear();

    ax_->geolimits(min(lat_) - 5, max(lat_) + 5, min(lon_) - 2, max(lon_) + 10);

    vector<double> sorted_lat;
    vector<double> sorted_lon;
    for (const size_t &idx : best_tour_) {
        sorted_lat.emplace_back(lat_[idx]);
        sorted_lon.emplace_back(lon_[idx]);
    }
    sorted_lat.emplace_back(lat_[best_tour_[0]]);
    sorted_lon.emplace_back(lon_[best_tour_[0]]);
    ax_->geoplot(sorted_lat, sorted_lon);

    ax_->hold(true);
    ax_->geoscatter(lat_, lon_);

    auto [lon_c, lat_c, names_c] =
        clear_overlapping_labels(lon_, lat_, names_, 1, 1);
    ax_->text(lon_c, lat_c, names_c);

    ax_->title("Tour distance " + num2str(min_dist_, "%g"));

    ax_->draw();
}
// --8<-- [end:draw]

bool eurotrip_solver::update_if_better(const vector<size_t> &neighbor) {
    double d = tour_distance(neighbor);
    if (d < curr_dist_) {
        curr_tour_ = neighbor;
        curr_dist_ = d;
        if (d < min_dist_) {
            best_tour_ = curr_tour_;
            min_dist_ = d;
        }
        return true;
    }
    return false;
}

// --8<-- [start:draw-if-improvement]
void eurotrip_solver::draw_if_improvement() {
    static auto last_draw =
        chrono::high_resolution_clock::now() - chrono::seconds(1);
    static auto min_dist_when_last_draw = min_dist_;
    const auto current_time = chrono::high_resolution_clock::now();
    const bool its_been_a_while = current_time - last_draw > chrono::seconds(1);
    const bool things_are_better = min_dist_ < min_dist_when_last_draw;
    if (its_been_a_while && things_are_better) {
        last_draw = current_time;
        min_dist_when_last_draw = min_dist_;
        draw();
    }
}
// --8<-- [end:draw-if-improvement]

// The cities of the example, only a few of them
// --8<-- [start:cities]
vector<string> names = {"Tirana", "Andorra la Vella", "Vienna" /*, ...*/};
vector<double> lat = {+41.3317, +42.5075, +48.2092 /*, ...*/};
vector<double> lon = {+19.8172, +1.5218, +16.3728 /*, ...*/};
// --8<-- [end:cities]

// Not called by main: it opens a window
void plan_eurotrip() {
    // --8<-- [start:quiet-figure]
    figure_handle f = figure(true);
    eurotrip_solver s(lat, lon, names, f->current_axes());
    s.run();
    // --8<-- [end:quiet-figure]
    show();
}

int main() {
    // More cities than in the page, so that the search finds better tours
    const vector<string> many_names = {
        "Tirana",   "Andorra la Vella", "Vienna", "Minsk",
        "Brussels", "Sarajevo",         "Sofia",  "Zagreb"};
    const vector<double> many_lat = {+41.3317, +42.5075, +48.2092, +53.9678,
                                     +50.8371, +43.8608, +42.7105, +45.8150};
    const vector<double> many_lon = {+19.8172, +1.5218,  +16.3728, +27.5766,
                                     +4.3676,  +18.4214, +23.3238, +15.9785};

    figure_handle f = figure_no_backend(true);
    f->backend(std::make_shared<silent_backend>());
    eurotrip_solver s(many_lat, many_lon, many_names, f->current_axes());
    s.run(2);

    // Only draw() sets a title
    if (f->current_axes()->title().empty()) {
        std::cerr << "The solver never called draw()" << std::endl;
        return 1;
    }
}
