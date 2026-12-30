#include <array>
#include <iostream>
#include <matplot/matplot.h>

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

struct path {
    std::vector<double> x;
    std::vector<double> y;
};

// Draws vertices and keeps the paths
class path_backend : public matplot::backend::backend_interface {
  public:
    void draw_rectangle(const double, const double, const double, const double,
                        const std::array<float, 4> &) override {}
    void draw_path(const std::vector<double> &x, const std::vector<double> &y,
                   const std::array<float, 4> &) override {
        paths.push_back({x, y});
    }
    bool render_data() override { return true; }

    std::vector<path> paths;
};

// The path with three points is the line. The box and the ticks have more or
// fewer points.
path draw_line(const matplot::figure_handle &f, path_backend &backend) {
    backend.paths.clear();
    f->draw();
    for (const path &p : backend.paths) {
        if (p.y.size() == 3) {
            return p;
        }
    }
    return {};
}

// A figure that draws vertices on its own path_backend
matplot::figure_handle
vertex_figure(const std::shared_ptr<path_backend> &backend) {
    auto f = matplot::figure(true);
    f->backend(backend);
    return f;
}

// The x and y limits set by hand, so they don't come from the data
void set_limits(const matplot::figure_handle &f) {
    f->current_axes()->xlim({0, 10});
    f->current_axes()->ylim({0, 100});
}

// A line with no x values is drawn at x = 1, 2, 3, ..., as in gnuplot
int main() {
    using namespace matplot;
    auto f = figure(true);
    auto backend = std::make_shared<path_backend>();
    f->backend(backend);
    auto ax = f->current_axes();

    auto l = ax->plot(std::vector<double>{1.0, 0.7, 0.4});
    const path implicit_x = draw_line(f, *backend);
    check(implicit_x.x.size() == 3, "one x value for each y value");
    check(l->x_data().empty(), "the line keeps no x values");

    ax->plot(std::vector<double>{1, 2, 3}, std::vector<double>{1.0, 0.7, 0.4});
    const path explicit_x = draw_line(f, *backend);
    check(implicit_x.x == explicit_x.x && implicit_x.y == explicit_x.y,
          "same path as with x = 1, 2, 3");

    // A hidden line has no path
    auto hidden = ax->plot(std::vector<double>{1.0, 0.7, 0.4});
    hidden->visible(false);
    check(draw_line(f, *backend).y.empty(), "hidden line with no x values");
    hidden->x_data({1, 2, 3});
    check(draw_line(f, *backend).y.empty(), "hidden line with x values");

    // A function line with both limits set by hand: nothing asks for its
    // points before it is drawn
    auto identity = [](double x) { return x; };
    auto twice = [](double x) { return 2 * x; };
    const std::vector<double> x = {0, 5, 10};

    auto function_backend = std::make_shared<path_backend>();
    auto function_figure = vertex_figure(function_backend);
    auto function = function_figure->current_axes()->fplot(
        identity, std::array<double, 2>{0, 10});
    function->mesh_density(3);
    set_limits(function_figure);

    auto points_backend = std::make_shared<path_backend>();
    auto points_figure = vertex_figure(points_backend);
    auto points = points_figure->current_axes()->plot(x, x);
    set_limits(points_figure);

    const path first = draw_line(function_figure, *function_backend);
    const path first_points = draw_line(points_figure, *points_backend);
    check(first.x == first_points.x && first.y == first_points.y,
          "function line drawn for the first time");

    function->fn(twice);
    points->y_data({0, 10, 20});
    const path second = draw_line(function_figure, *function_backend);
    const path second_points = draw_line(points_figure, *points_backend);
    check(second.x == second_points.x && second.y == second_points.y,
          "function line with another function");

    return failures;
}
