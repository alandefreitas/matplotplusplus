// The code of docs/src/user/common-scenarios/data-analysis.md
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:data]
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

using namespace matplot;
using std::string;
using std::vector;

// The same numbers with every compiler, unlike std::normal_distribution
class random_numbers {
  public:
    explicit random_numbers(std::uint64_t seed) : state_(seed) {}
    // Uniform in (0, 1]
    double uniform() {
        std::uint64_t z = (state_ += 0x9e3779b97f4a7c15);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
        z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
        z ^= z >> 31;
        return (static_cast<double>(z >> 11) + 1.) * 0x1.0p-53;
    }
    // Normal with mean 0 and deviation 1
    double normal() {
        const double radius = std::sqrt(-2. * std::log(uniform()));
        return radius * std::cos(2. * pi * uniform());
    }

  private:
    std::uint64_t state_;
};

// A table of rented apartments, one column in each vector
struct apartments {
    vector<string> neighborhood;
    vector<double> area;     // square meters
    vector<double> distance; // km to the center of the city
    vector<double> rent;     // per month
};

// Made-up data: 240 apartments in three neighborhoods
apartments load_apartments() {
    struct district {
        const char *name;
        int count;
        double area, area_deviation, nearest, farthest;
        double base_rent, per_square_meter, per_km;
    };
    const district districts[] = {
        {"Center", 60, 45., 9., 0.5, 3., 700., 20., 60.},
        {"Midtown", 80, 65., 12., 3., 7., 400., 14., 30.},
        {"Suburbs", 100, 95., 16., 7., 18., 250., 9., 12.}};

    random_numbers random(3);
    apartments table;
    for (const district &d : districts) {
        for (int i = 0; i < d.count; ++i) {
            const double square_meters =
                std::max(20., d.area + d.area_deviation * random.normal());
            const double km =
                d.nearest + (d.farthest - d.nearest) * random.uniform();
            const double rent = d.base_rent +
                                d.per_square_meter * square_meters -
                                d.per_km * km + 90. * random.normal();
            table.neighborhood.push_back(d.name);
            table.area.push_back(square_meters);
            table.distance.push_back(km);
            table.rent.push_back(rent);
        }
    }
    return table;
}

// The values of a column for one neighborhood
vector<double> select(const apartments &table, const vector<double> &column,
                      const string &neighborhood) {
    vector<double> values;
    for (size_t i = 0; i < column.size(); ++i) {
        if (table.neighborhood[i] == neighborhood) {
            values.push_back(column[i]);
        }
    }
    return values;
}

// The straight line y = slope * x + intercept closest to the points
struct straight_line {
    double slope, intercept;
    double at(double x) const { return slope * x + intercept; }
};

straight_line fit(const vector<double> &x, const vector<double> &y) {
    const double mx = mean(x);
    const double my = mean(y);
    double xy = 0.;
    double xx = 0.;
    for (size_t i = 0; i < x.size(); ++i) {
        xy += (x[i] - mx) * (y[i] - my);
        xx += (x[i] - mx) * (x[i] - mx);
    }
    return {xy / xx, my - xy / xx * mx};
}
// --8<-- [end:data]

// --8<-- [start:distribution]
void plot_distribution(axes_handle ax, const apartments &table) {
    ax->hist(table.rent, 16);
    ax->xlabel("Rent per month");
    ax->ylabel("Apartments");
}
// --8<-- [end:distribution]

// --8<-- [start:groups]
void plot_groups(axes_handle ax, const apartments &table,
                 const vector<double> &column, const string &label) {
    ax->boxplot(column, table.neighborhood);
    ax->ylabel(label);
}
// --8<-- [end:groups]

// --8<-- [start:pairs]
void plot_pairs(figure_handle f, const apartments &table) {
    const vector<vector<double>> columns = {table.area, table.distance,
                                            table.rent};
    const vector<string> names = {"Area (m²)", "Distance (km)", "Rent"};

    // One scatter plot for each pair, and a histogram on the diagonal
    auto [scatters, histograms, panels] = f->plotmatrix(columns, ".", true);
    for (size_t i = 0; i < names.size(); ++i) {
        panels[names.size() - 1][i]->xlabel(names[i]);
        panels[i][0]->ylabel(names[i]);
    }
    // Fewer ticks, so that the numbers of the rent do not touch each other
    panels[2][2]->xticks({600, 1000, 1400, 1800});
    // Small points, so that the shape of each cloud shows
    for (size_t i = 0; i < names.size(); ++i) {
        for (size_t j = 0; j < names.size(); ++j) {
            if (i != j) {
                scatters[i][j]->marker_size(3);
            }
        }
    }
}
// --8<-- [end:pairs]

// --8<-- [start:relation]
void plot_relation(axes_handle ax, const apartments &table) {
    const vector<string> names = {"Center", "Midtown", "Suburbs"};
    // Colors are {transparency, red, green, blue}
    const vector<std::array<float, 4>> colors = {{0.f, 0.85f, 0.33f, 0.10f},
                                                 {0.f, 0.00f, 0.45f, 0.74f},
                                                 {0.f, 0.30f, 0.60f, 0.10f}};
    for (size_t k = 0; k < names.size(); ++k) {
        const auto areas = select(table, table.area, names[k]);
        const auto rent = select(table, table.rent, names[k]);
        auto points = ax->plot(areas, rent, "o");
        points->color(colors[k]).marker_size(5);
        ax->hold(true);
    }

    // The line of each neighborhood
    for (size_t k = 0; k < names.size(); ++k) {
        const auto areas = select(table, table.area, names[k]);
        const straight_line trend =
            fit(areas, select(table, table.rent, names[k]));
        const auto [first, last] =
            std::minmax_element(areas.begin(), areas.end());
        auto l = ax->plot(vector<double>{*first, *last},
                          vector<double>{trend.at(*first), trend.at(*last)});
        l->color(colors[k]).line_width(3);
    }

    // The line that ignores the neighborhoods
    const straight_line all = fit(table.area, table.rent);
    auto l = ax->plot(vector<double>{20., 130.},
                      vector<double>{all.at(20.), all.at(130.)}, "--");
    l->color("black").line_width(2);
    l->display_name("All together");

    ax->xlim({15., 135.});
    ax->ylim({400., 2300.});
    ax->xlabel("Area (m²)");
    ax->ylabel("Rent per month");
    // The names are for the points, the first three plots. The lines of the
    // neighborhoods have the same colors and need no name
    auto key = matplot::legend(ax, names);
    key->location(legend::general_alignment::topright);
}
// --8<-- [end:relation]

// --8<-- [start:figure]
void plot_overview(figure_handle f, const apartments &table) {
    auto distribution = f->add_axes({0.09f, 0.66f, 0.38f, 0.28f});
    plot_distribution(distribution, table);
    distribution->title("All the rents");

    auto groups = f->add_axes({0.58f, 0.66f, 0.38f, 0.28f});
    plot_groups(groups, table, table.rent, "Rent per month");
    groups->title("By neighborhood");

    auto relation = f->add_axes({0.09f, 0.08f, 0.87f, 0.46f});
    plot_relation(relation, table);
    relation->title("Rent against area");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_data_analysis() {
    const apartments table = load_apartments();

    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 850);
    plot_overview(f, table);
    f->save("data_analysis.svg");
    // --8<-- [end:save]

    auto step = [&](auto plot_step, unsigned width, unsigned height,
                    const char *file) {
        auto g = figure(true);
        g->size(width, height);
        plot_step(g);
        for (const auto &ax : g->children()) {
            ax->font_size(12);
        }
        g->save(file);
    };
    auto one = [](figure_handle g) {
        return g->add_axes({0.10f, 0.13f, 0.86f, 0.82f});
    };
    step([&](figure_handle g) { plot_distribution(one(g), table); }, 800, 340,
         "rent-distribution.svg");
    step(
        [&](figure_handle g) {
            auto first = g->add_axes({0.09f, 0.11f, 0.38f, 0.80f});
            plot_groups(first, table, table.rent, "Rent per month");
            auto right_side = g->add_axes({0.58f, 0.11f, 0.38f, 0.80f});
            plot_groups(right_side, table, table.area, "Area (m²)");
        },
        800, 360, "rent-groups.svg");
    step([&](figure_handle g) { plot_pairs(g, table); }, 800, 700,
         "rent-pairs.svg");
    step([&](figure_handle g) { plot_relation(one(g), table); }, 800, 500,
         "rent-relation.svg");
}

int main() {
    const apartments table = load_apartments();
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_overview(f, table);
    plot_pairs(f, table);

    // What the page says about these numbers
    const double all = fit(table.area, table.rent).slope;
    std::cout << "All: rent per m2 " << all << "\n";
    bool opposite = all < 0.;
    for (const char *name : {"Center", "Midtown", "Suburbs"}) {
        const auto areas = select(table, table.area, name);
        const auto rent = select(table, table.rent, name);
        const straight_line trend = fit(areas, rent);
        std::cout << name << ": " << areas.size() << " apartments, mean area "
                  << mean(areas) << ", mean rent " << mean(rent)
                  << ", rent per m2 " << trend.slope << "\n";
        opposite = opposite && trend.slope > 0.;
    }
    const auto [low, high] =
        std::minmax_element(table.rent.begin(), table.rent.end());
    std::cout << "Rents from " << *low << " to " << *high << "\n";
    return opposite ? 0 : 1;
}
