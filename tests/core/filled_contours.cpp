//
// Every point of a filled contour plot has the color of its value
//

#include <cmath>
#include <iostream>
#include <limits>
#include <matplot/matplot.h>
#include <sstream>
#include <string>
#include <vector>

using namespace matplot;

struct color_band {
    std::vector<double> x;
    std::vector<double> y;
    // the level with the color, or NaN for the color of the axes
    double level{std::numeric_limits<double>::quiet_NaN()};

    bool contains(double px, double py) const {
        bool inside = false;
        for (size_t i = 0, j = x.size() - 1; i < x.size(); j = i++) {
            if ((y[i] > py) != (y[j] > py) &&
                px < (x[j] - x[i]) * (py - y[i]) / (y[j] - y[i]) + x[i]) {
                inside = !inside;
            }
        }
        return inside;
    }
};

// The filled polygons, in the order gnuplot draws them
std::vector<color_band> filled_polygons(contours &c) {
    const std::string plot = c.plot_string();
    size_t n = 0;
    for (size_t i = plot.find("filledcurve"); i != std::string::npos;
         i = plot.find("filledcurve", i + 1)) {
        ++n;
    }
    std::vector<color_band> result(1);
    std::istringstream data(c.data_string());
    std::string line;
    while (result.size() <= n && std::getline(data, line)) {
        std::istringstream fields(line);
        double x = 0;
        double y = 0;
        double level = 0;
        if (fields >> x >> y) {
            result.back().x.push_back(x);
            result.back().y.push_back(y);
            if (fields >> level) {
                result.back().level = level;
            }
        } else {
            result.emplace_back();
        }
    }
    result.pop_back();
    return result;
}

int failures = 0;

void check(const std::string &name, const vector_2d &X, const vector_2d &Y,
           const vector_2d &Z, const std::vector<double> &levels = {}) {
    auto f = figure(true);
    auto c = f->current_axes()->contourf(X, Y, Z);
    if (!levels.empty()) {
        c->levels(levels);
    }
    const auto polygons = filled_polygons(*c);
    const auto &ls = c->levels();
    const double tolerance = 0.1 * (c->zmax() - c->zmin());
    size_t n_checked = 0;
    size_t n_wrong = 0;
    for (size_t i = 0; i + 1 < Z.size(); ++i) {
        for (size_t j = 0; j + 1 < Z[i].size(); ++j) {
            auto center = [&](const vector_2d &v) {
                return (v[i][j] + v[i][j + 1] + v[i + 1][j] + v[i + 1][j + 1]) /
                       4;
            };
            for (size_t k = 0; k < 4; ++k) {
                // a point next to this corner of the cell
                const size_t row = i + k / 2;
                const size_t col = j + k % 2;
                double z = Z[row][col];
                const bool is_missing = !std::isfinite(
                    Z[i][j] + Z[i][j + 1] + Z[i + 1][j] + Z[i + 1][j + 1]);
                const double x = .99 * X[row][col] + .01 * center(X);
                const double y = .99 * Y[row][col] + .01 * center(Y);
                bool close_to_level = false;
                double expected = std::numeric_limits<double>::quiet_NaN();
                if (is_missing) {
                    // the cell has no color
                    z = std::numeric_limits<double>::quiet_NaN();
                } else if (levels.empty()) {
                    expected = 2 * ls[0] - ls[1];
                }
                for (const double level : ls) {
                    close_to_level |= std::abs(z - level) < tolerance * .2;
                    if (z > level) {
                        expected = level;
                    }
                }
                if (close_to_level) {
                    continue;
                }
                double level = std::numeric_limits<double>::quiet_NaN();
                for (const auto &p : polygons) {
                    if (p.contains(x, y)) {
                        level = p.level;
                    }
                }
                ++n_checked;
                const bool ok = std::isnan(expected)
                                    ? std::isnan(level)
                                    : std::abs(level - expected) < 1e-9;
                if (!ok) {
                    if (n_wrong++ == 0) {
                        std::cerr << name << ": (" << x << ", " << y
                                  << ") has value " << z << " and level "
                                  << level << ", not " << expected << "\n";
                    }
                }
            }
        }
    }
    std::cout << name << ": " << n_wrong << " of " << n_checked
              << " points are wrong\n";
    if (n_wrong != 0 || n_checked < 20) {
        ++failures;
    }
}

int main() {
    auto peak = [](double x, double y) {
        return std::cos(2 * x) * std::exp(-y * y / 2) + x / 5;
    };

    // grids with points on x = 0 and y = 0
    for (size_t n : {5, 9, 21}) {
        auto [X, Y] = meshgrid(linspace(-2, 2, n), linspace(-2, 2, n));
        const auto Z = transform(X, Y, peak);
        const std::string name = "grid of " + std::to_string(n);
        check(name, X, Y, Z);
        check(name + " with levels", X, Y, Z, {-.5, 0., .25, .5});
    }

    // missing values in a row, in a column, alone and in the first position
    {
        auto [X, Y] = meshgrid(linspace(-2, 2, 21), linspace(-2, 2, 21));
        auto Z = transform(X, Y, peak);
        const double missing = std::numeric_limits<double>::quiet_NaN();
        Z[0][0] = missing;
        Z[4][15] = missing;
        for (size_t i = 0; i < 21; ++i) {
            Z[12][i] = missing;
            Z[i][5] = missing;
        }
        check("missing values", X, Y, Z);
        check("missing values with levels", X, Y, Z, {-.5, 0., .25, .5});
    }

    // constant values have no contours, and no error
    {
        auto [X, Y] = meshgrid(linspace(-1, 1, 5), linspace(-1, 1, 5));
        const vector_2d Z(5, vector_1d(5, 3.));
        for (bool is_filled : {true, false}) {
            auto f = figure(true);
            auto ax = f->current_axes();
            auto c = is_filled ? ax->contourf(X, Y, Z) : ax->contour(X, Y, Z);
            if (!c->plot_string().empty() || !c->data_string().empty()) {
                std::cerr << "constant values: unexpected contours\n";
                ++failures;
            }
            f->draw();
        }
    }

    // grids that are not rectangles
    for (double first_radius : {0., 1.}) {
        auto [R, T] =
            meshgrid(linspace(first_radius, 3, 7), linspace(0, 2 * pi, 17));
        const auto X =
            transform(R, T, [](double r, double t) { return r * std::cos(t); });
        const auto Y =
            transform(R, T, [](double r, double t) { return r * std::sin(t); });
        const auto Z = transform(X, Y, peak);
        const std::string name =
            "polar grid from " + std::to_string(first_radius);
        check(name, X, Y, Z);
        check(name + " with levels", X, Y, Z, {-.5, 0., .25, .5});

        // the corners of the axes are out of the grid
        auto f = figure(true);
        for (const auto &p :
             filled_polygons(*f->current_axes()->contourf(X, Y, Z))) {
            if (p.contains(2.9, 2.9)) {
                std::cerr << name << ": color out of the grid\n";
                ++failures;
                break;
            }
        }
    }

    // a line through the origin, far from the next point
    {
        const std::vector<double> v = {-3, -2.9, 0, 2.9, 3};
        auto [X, Y] = meshgrid(v, v);
        const auto Z =
            transform(X, Y, [](double x, double y) { return x + y; });
        auto f = figure(true);
        auto c = f->current_axes()->contour(X, Y, Z);
        c->levels({0.});
        std::istringstream line(c->data_string());
        double x = NaN;
        double y = NaN;
        size_t n_points = 0;
        while (line >> x >> y) {
            ++n_points;
        }
        if (n_points < 5) {
            std::cerr << "line through the origin: " << n_points << " points\n";
            ++failures;
        }
    }

    // levels above all the values
    auto [X, Y] = meshgrid(linspace(-1, 1, 5), linspace(-1, 1, 5));
    auto f = figure(true);
    auto c = f->current_axes()->contourf(X, Y, X);
    c->levels({5., 6.});
    if (!filled_polygons(*c).empty()) {
        std::cerr << "levels above the values: unexpected polygons\n";
        ++failures;
    }

    return failures;
}
