// A live view of the search for a short route through the capitals of Europe.
// Page: docs/src/user/advanced-scenarios/logistics.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <numeric>
#include <random>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:cities]
// The stops of the route, in place of your own
struct city_list {
    std::vector<std::string> names;
    std::vector<double> lat, lon;
};

// clang-format off
city_list capitals() {
    return {
        {"Tirana",     "Andorra la Vella", "Vienna",    "Minsk",
         "Brussels",   "Sarajevo",         "Sofia",     "Zagreb",
         "Prague",     "Copenhagen",       "Tallinn",   "Helsinki",
         "Paris",      "Berlin",           "Athens",    "Budapest",
         "Reykjavik",  "Dublin",           "Rome",      "Pristina",
         "Riga",       "Vaduz",            "Vilnius",   "Luxembourg",
         "Valletta",   "Chisinau",         "Monaco",    "Podgorica",
         "Amsterdam",  "Skopje",           "Oslo",      "Warsaw",
         "Lisbon",     "Bucharest",        "Moscow",    "San Marino",
         "Belgrade",   "Bratislava",       "Ljubljana", "Madrid",
         "Stockholm",  "Bern",             "Kiev",      "London"},
        {41.3317, 42.5075, 48.2092, 53.9678, 50.8371, 43.8608, 42.7105,
         45.8150, 50.0878, 55.6763, 59.4389, 60.1699, 48.8567, 52.5235,
         37.9792, 47.4984, 64.1353, 53.3441, 41.8955, 42.6740, 56.9465,
         47.1411, 54.6896, 49.6100, 35.9042, 47.0167, 43.7325, 42.4602,
         52.3738, 42.0024, 59.9138, 52.2297, 38.7072, 44.4479, 55.7558,
         43.9424, 44.8048, 48.2116, 46.0514, 40.4167, 59.3328, 46.9480,
         50.4422, 51.5002},
        {19.8172, 1.5218,   16.3728, 27.5766, 4.3676,  18.4214, 23.3238,
         15.9785, 14.4205,  12.5681, 24.7545, 24.9384, 2.3510,  13.4115,
         23.7166, 19.0408,  -21.8952, -6.2675, 12.4823, 21.1788, 24.1049,
         9.5215,  25.2799,  6.1296,  14.5189, 28.8497, 7.4189,  19.2595,
         4.8910,  21.4361,  10.7387, 21.0122, -9.1355, 26.0979, 37.6176,
         12.4578, 20.4781,  17.1547, 14.5060, -3.7033, 18.0645, 7.4481,
         30.5367, -0.1262}};
}
// clang-format on
// --8<-- [end:cities]

// --8<-- [start:search]
// The distance in a straight line between each two cities, on a sphere
using distances = std::vector<std::vector<double>>;

distances kilometers(const city_list &c) {
    const double radians = matplot::pi / 180;
    distances km(c.lat.size(), std::vector<double>(c.lat.size()));
    for (size_t i = 0; i < c.lat.size(); ++i) {
        for (size_t j = 0; j < c.lat.size(); ++j) {
            const double north = std::sin((c.lat[j] - c.lat[i]) * radians / 2);
            const double east = std::sin((c.lon[j] - c.lon[i]) * radians / 2);
            const double h = north * north + std::cos(c.lat[i] * radians) *
                                                 std::cos(c.lat[j] * radians) *
                                                 east * east;
            km[i][j] = 2 * 6371 * std::asin(std::sqrt(h));
        }
    }
    return km;
}

// The cities in the order of the visit. The route ends where it starts
using route = std::vector<size_t>;

double length(const route &r, const distances &km) {
    double sum = 0;
    for (size_t i = 0; i < r.size(); ++i) {
        sum += km[r[i]][r[(i + 1) % r.size()]];
    }
    return sum;
}

// Makes the one change that shortens the route most (2-opt): reverse the
// cities between two legs. False when no such change shortens it
bool shorten(route &r, const distances &km) {
    double best = -1e-9;
    size_t first = 0, last = 0;
    for (size_t i = 1; i < r.size(); ++i) {
        for (size_t j = i + 1; j < r.size(); ++j) {
            const size_t a = r[i - 1], b = r[i], c = r[j];
            const size_t d = r[(j + 1) % r.size()];
            const double change = km[a][c] + km[b][d] - km[a][b] - km[c][d];
            if (change < best) {
                best = change;
                first = i;
                last = j;
            }
        }
    }
    if (first == 0) {
        return false;
    }
    std::reverse(r.begin() + first, r.begin() + last + 1);
    return true;
}

// The same route with two of its parts swapped, at random places
route shaken(const route &r, std::mt19937 &random) {
    std::array<size_t, 3> cut;
    for (size_t &c : cut) {
        c = 1 + random() % (r.size() - 1);
    }
    std::sort(cut.begin(), cut.end());
    route other = r;
    std::rotate(other.begin() + cut[0], other.begin() + cut[1],
                other.begin() + cut[2]);
    return other;
}
// --8<-- [end:search]

// --8<-- [start:thin]
// Every drawing sends the whole map to gnuplot. Keeps the points of the coast
// that are 0.15 degrees or more apart, about a pixel here
void thin(const matplot::line_handle &coast) {
    const auto &x = coast->x_data();
    const auto &y = coast->y_data();
    std::vector<double> lon, lat;
    for (size_t i = 0; i < x.size(); ++i) {
        // False for the values that are not a number, between two coasts
        const bool close_by = !lon.empty() &&
                              std::abs(x[i] - lon.back()) < 0.15 &&
                              std::abs(y[i] - lat.back()) < 0.15;
        if (!close_by) {
            lon.push_back(x[i]);
            lat.push_back(y[i]);
        }
    }
    coast->x_data(lon).y_data(lat);
}
// --8<-- [end:thin]

int main() {
    using namespace matplot;

    const city_list europe = capitals();
    // A route needs two stops, and a list of your own may come out empty
    if (europe.names.size() < 2) {
        return 1;
    }
    const distances km = kilometers(europe);

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 720);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};
    const std::vector<double> nowhere = {-100};
    const std::vector<double> zero = {0};

    // Above, the map with the best route so far
    auto map = f->add_axes({0.08f, 0.38f, 0.89f, 0.57f});
    map->geolimits(33, 67, -25, 40);
    thin(map->geoplot());
    map->hold(true);
    auto route_line = map->geoplot(europe.lat, europe.lon);
    route_line->color(blue).line_width(2);
    auto stops = map->geoscatter(europe.lat, europe.lon);
    stops->marker_color(orange).marker_face_color(orange).marker_size(5);
    auto [lon, lat, names] =
        clear_overlapping_labels(europe.lon, europe.lat, europe.names, 3, 1.5);
    map->text(lon, lat, names);
    map->xlabel("");
    map->ylabel("");
    map->font_size(13);

    // Below, its length in thousands of km against the changes tried: the
    // first search on the left, and the whole run, zoomed, on the right
    auto panel = [&](float x_origin, const std::string &title, double changes,
                     const std::vector<double> &thousands) {
        auto ax = f->add_axes({x_origin, 0.08f, 0.34f, 0.21f});
        auto line = ax->stairs(zero, zero);
        line->color(blue).line_width(3);
        ax->xlim({0, changes});
        ax->xticks({0, changes / 2, changes});
        ax->ylim({thousands.front(), thousands.back()});
        ax->yticks(thousands);
        ax->title(title);
        ax->xlabel("Changes tried");
        ax->x_axis().label_font_size(14);
        ax->font_size(14);
        return line;
    };
    auto first_line = panel(0.11f, "First search (1000 km)", 40, {0, 35, 70});
    auto shaken_line = panel(0.60f, "Shaken route (1000 km)", 5000,
                             {18.6, 18.8, 19, 19.2, 19.4});
    // --8<-- [end:figure]

    // --8<-- [start:update]
    route tour(europe.names.size());
    std::iota(tour.begin(), tour.end(), 0);
    std::vector<double> changes, lengths;
    int made = 0;
    auto update_figure = [&] {
        std::vector<double> lats, lons;
        for (size_t i = 0; i <= tour.size(); ++i) {
            lats.push_back(europe.lat[tour[i % tour.size()]]);
            lons.push_back(europe.lon[tour[i % tour.size()]]);
        }
        route_line->x_data(lons).y_data(lats);
        changes.push_back(made);
        lengths.push_back(length(tour, km) / 1000);
        first_line->x_data(changes).y_data(lengths);
        shaken_line->x_data(changes).y_data(lengths);

        map->title("Route through " + std::to_string(tour.size()) +
                   " capitals: " + num2str(1000 * lengths.back(), "%.0f") +
                   " km");
        f->draw();

        // The search is instant for so few cities, so wait to make the
        // changes visible. A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace with your stops: here they start in the order of the list
    update_figure();
    while (shorten(tour, km)) {
        ++made;
        update_figure();
    }

    // No single change helps now. Shake the best route, shorten it again, and
    // keep it if it is shorter
    std::mt19937 random(1);
    for (int attempt = 1; attempt <= 1000; ++attempt) {
        route other = shaken(tour, random);
        for (++made; shorten(other, km); ++made) {
        }
        const bool shorter = length(other, km) < length(tour, km);
        if (shorter) {
            tour = other;
        }
        if (shorter || attempt % 100 == 0) {
            update_figure();
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
