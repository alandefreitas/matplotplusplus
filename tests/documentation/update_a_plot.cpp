// The code of docs/src/user/common-scenarios/update-a-plot.md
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

class americas_trip_solver {
  public:
    americas_trip_solver(const vector<double> &lat, const vector<double> &lon,
                         const vector<string> &names, axes_handle ax);
    void run(size_t iterations = 100);

  private:
    // --8<-- [start:setup-axes-member]
    void setup_axes();
    // --8<-- [end:setup-axes-member]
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
    // --8<-- [start:line-handle-member]
    line_handle lh_;
    // --8<-- [end:line-handle-member]

    // Current tour
    double curr_dist_{0.0};
    vector<size_t> curr_tour_;

    // Best tour
    double min_dist_{0.0};
    vector<size_t> best_tour_;
};

americas_trip_solver::americas_trip_solver(const vector<double> &lat,
                                           const vector<double> &lon,
                                           const vector<string> &names,
                                           axes_handle ax)
    : lat_(lat), lon_(lon), names_(names), ax_(ax) {
    setup_axes();
}

void americas_trip_solver::run(size_t iterations) {
    for (size_t i = 0; i < iterations; ++i) {
        setup_starting_point(i);
        iteration();
    }
    ax_->draw();
    ax_->parent()->save("americastrip.svg");
}

void americas_trip_solver::setup_starting_point(size_t iteration) {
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
americas_trip_solver::get_neighbors(const std::vector<size_t> &tour) {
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

void americas_trip_solver::iteration() {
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

double americas_trip_solver::tour_distance(const vector<size_t> &tour) {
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

bool americas_trip_solver::update_if_better(const vector<size_t> &neighbor) {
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

void americas_trip_solver::draw_if_improvement() {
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

// The cities of the example, only a few of them
// --8<-- [start:cities]
vector<string> names = {"Marigot", "The Valley", "Saint John's" /*, ...*/};
vector<double> lat = {18.0731, 18.2166, 17.1166 /*, ...*/};
vector<double> lon = {-63.0822, -63.0500, -61.8500 /*, ...*/};
// --8<-- [end:cities]

int main() {
    // More cities than in the page, so that the search finds better tours
    const vector<string> many_names = {
        "Marigot",    "The Valley", "Saint John's", "Buenos Aires",
        "Oranjestad", "Nassau",     "Bridgetown",   "Belmopan"};
    const vector<double> many_lat = {18.0731, 18.2166, 17.1166, -34.5833,
                                     12.5166, 25.0833, 13.1,    17.25};
    const vector<double> many_lon = {-63.0822, -63.0500, -61.8500, -58.6666,
                                     -70.0333, -77.3500, -59.6166, -88.7666};

    figure_handle f = figure_no_backend(true);
    f->backend(std::make_shared<silent_backend>());
    americas_trip_solver s(many_lat, many_lon, many_names, f->current_axes());
    s.run(2);

    // Only draw() sets a title
    if (f->current_axes()->title().empty()) {
        std::cerr << "The solver never called draw()" << std::endl;
        return 1;
    }
}
