#include <cmath>
#include <iostream>
#include <matplot/matplot.h>

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

// Keeps the gnuplot commands and counts the frames, without running gnuplot
class recording_backend : public matplot::backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    void run_command(const std::string &text) override {
        commands += text + "\n";
    }
    void include_comment(const std::string &) override {}
    bool render_data() override {
        ++frames;
        return true;
    }
    unsigned int width() override { return 800; }
    unsigned int height() override { return 400; }
    const std::string &output() override { return file; }
    bool output(const std::string &filename) override {
        file = filename;
        return filename.find(".unknown") == std::string::npos;
    }
    bool output(const std::string &filename, const std::string &) override {
        return output(filename);
    }

    std::string file;
    std::string commands;
    size_t frames{0};
};

// The grid command of the only axes in a new frame, empty if there is none
std::string draw_grid(const matplot::figure_handle &f,
                      recording_backend &backend) {
    backend.commands.clear();
    f->draw();
    size_t begin = backend.commands.find("set grid");
    if (begin == std::string::npos) {
        return "";
    }
    size_t end = backend.commands.find('\n', begin);
    return backend.commands.substr(begin, end - begin);
}

bool contains(const std::string &str, const std::string &pattern) {
    return str.find(pattern) != std::string::npos;
}

void check_grids() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recording_backend>();
    f->backend(backend);
    auto ax = f->current_axes();
    const std::vector<double> x = {1, 2, 3};
    ax->plot(x, x);

    ax->x_minor_grid(true);
    check(contains(draw_grid(f, *backend), " mxtics"), "x_minor_grid");
    check(contains(backend->commands, "set mxtics"), "x minor ticks");

    ax->y_grid(true);
    check(contains(draw_grid(f, *backend), " ytics"), "y_grid");
    ax->z_grid(true);
    check(contains(draw_grid(f, *backend), " ztics"), "z_grid");

    ax->y_minor_grid(true);
    check(contains(draw_grid(f, *backend), " mytics"), "y_minor_grid");
    ax->z_minor_grid(true);
    check(contains(draw_grid(f, *backend), " mztics"), "z_minor_grid");

    // The minor grids stay when the major grid changes, drawing in between
    f->quiet_mode(false);
    ax->x_minor_grid(true);
    ax->grid(true);
    f->quiet_mode(true);
    std::string grid = draw_grid(f, *backend);
    check(contains(grid, " xtics mxtics ytics mytics ztics mztics"),
          "minor grid after grid(true): " + grid);

    // A minor grid does not turn off the major grid that 3d plots have
    ax->hold(false);
    auto g = matplot::figure(true);
    g->backend(backend);
    auto ax3 = g->current_axes();
    const std::vector<std::vector<double>> z = {{0, 1}, {1, 2}};
    ax3->surf(z, z, z);
    ax3->x_minor_grid(true);
    grid = draw_grid(g, *backend);
    check(contains(grid, " xtics mxtics"), "3d x_minor_grid: " + grid);

    auto h = matplot::figure(true);
    h->backend(backend);
    auto polar = h->current_axes();
    polar->polarplot(x, x);
    polar->r_minor_grid(true);
    grid = draw_grid(h, *backend);
    check(contains(grid, " polar mrtics"), "r_minor_grid: " + grid);
}

// Fewer base values than points: the missing ones are 0
void check_short_base_data() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recording_backend>();
    f->backend(backend);
    auto ax = f->current_axes();
    const std::vector<double> x = {1, 2, 3};
    const std::vector<double> y = {5, 6, 7};
    for (bool stacked : {false, true}) {
        auto area = ax->area(x, y, 0., stacked);
        area->plot_base_line(true);
        f->quiet_mode(false);
        backend->commands.clear();
        area->base_data({1., 2.});
        f->quiet_mode(true);
        // the filled curve and the base line
        check(contains(backend->commands, "3 0 7\n"),
              "short base_data in the filled curve");
        check(contains(backend->commands, "3 0\n"),
              "short base_data in the base line");
    }
}

// A backend that does not take gnuplot commands must receive none after save
class drawing_backend : public recording_backend {
  public:
    bool consumes_gnuplot_commands() override { return false; }
    void draw_background(const std::array<float, 4> &) override {}
};

// save closes the file, after the multiplot, so that gnuplot completes it
void check_save() {
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recording_backend>();
    f->backend(backend);
    f->add_subplot(1, 2, 0)->plot(std::vector<double>{1, 2, 3});
    f->add_subplot(1, 2, 1)->plot(std::vector<double>{3, 2, 1});
    const std::string end = "unset multiplot\nunset output\n";
    auto ends_closed = [&] {
        const std::string &c = backend->commands;
        return c.size() >= end.size() &&
               c.compare(c.size() - end.size(), end.size(), end) == 0;
    };

    check(f->save("chart.pdf"), "save result");
    check(contains(backend->commands, "set output \"chart.pdf\""),
          "save output");
    check(ends_closed(), "save closes the output");
    backend->commands.clear();
    check(f->save("chart.svg", "svg"), "save with format result");
    check(ends_closed(), "save with format closes the output");

    backend->commands.clear();
    f->draw();
    check(!contains(backend->commands, "unset output"),
          "draw closes the output");
    backend->commands.clear();
    check(!f->save("chart.unknown"), "failed save result");
    check(backend->commands.empty(), "failed save sends commands");

    auto g = matplot::figure(true);
    auto drawing = std::make_shared<drawing_backend>();
    g->backend(drawing);
    g->save("chart.svg");
    check(drawing->commands.empty(),
          "save sends commands to a drawing backend");
}

// Keeps the position and size it receives
class geometry_backend : public recording_backend {
  public:
    using backend_interface::height;
    using backend_interface::position_x;
    using backend_interface::position_y;
    using backend_interface::width;
    unsigned width() override { return 800; }
    unsigned height() override { return 400; }
    void position_x(unsigned x) override { add("x", x); }
    void position_y(unsigned y) override { add("y", y); }
    void width(unsigned w) override { add("w", w); }
    void height(unsigned h) override { add("h", h); }
    void add(const std::string &name, unsigned value) {
        calls += name + "=" + std::to_string(value) + " ";
    }

    std::string calls;
};

// A cell that already has axes makes them the current ones again
void check_current_axes() {
    auto f = matplot::figure_no_backend(true);
    auto first = f->add_subplot(1, 2, 0);
    auto second = f->add_subplot(1, 2, 1);
    check(f->add_subplot(1, 2, 0, first) == first && f->current_axes() == first,
          "current axes after add_subplot with axes");
    f->current_axes(second);
    check(f->add_subplot(1, 2, 0) == first && f->current_axes() == first,
          "current axes after add_subplot");
    f->add_subplot(1, 2, 1);
    f->tiledlayout(1, 2);
    first = f->nexttile();
    f->nexttile();
    check(f->nexttile() == first && f->current_axes() == first,
          "current axes after nexttile");
}

// clear() does not choose the grid for the user: log axes keep their grids
void check_grid_after_clear() {
    auto f = matplot::figure_no_backend(true);
    auto backend = std::make_shared<recording_backend>();
    f->backend(backend);
    auto ax = f->current_axes();
    const std::vector<double> x = {1, 10, 100};
    for (int i = 0; i < 2; ++i) {
        ax->loglog(x, x);
        std::string grid = draw_grid(f, *backend);
        check(contains(grid, " xtics mxtics ytics mytics"),
              "log grid after " + std::to_string(i) + " clear(): " + grid);
        ax->clear();
    }
    ax->x_minor_grid(true);
    ax->clear();
    check(!ax->x_minor_grid(), "clear() turns the minor grid off");

    // A minor grid turned off by the user stays off
    auto g = matplot::figure_no_backend(true);
    g->backend(backend);
    ax = g->current_axes();
    ax->loglog(x, x);
    ax->x_minor_grid(false);
    ax->clear();
    ax->loglog(x, x);
    std::string grid = draw_grid(g, *backend);
    check(contains(grid, " xtics ytics mytics"),
          "x_minor_grid(false) after clear(): " + grid);
}

// A figure without a backend keeps what it is told and has default sizes
void check_no_backend() {
    auto f = matplot::figure_no_backend(true);
    auto ax = f->current_axes();
    check(f->width() == 560 && f->height() == 420, "default size");
    check(f->x_position() == 680 && f->y_position() == 558,
          "default position");
    check(!f->should_close(), "should_close without a backend");
    ax->xlim({1, 2});
    check(ax->xlim()[0] == 1 && ax->xlim()[1] == 2, "xlim without a backend");
    check(contains(ax->x_axis().label_string(), "\"\""),
          "label without a backend");
    ax->run_command("unset key");
    ax->plot(std::vector<double>{1, 2});
    ax->axis(matplot::equal);

    // The position and size set without a backend
    f->x_position(5);
    check(f->x_position() == 5 && f->y_position() == 558, "x_position is kept");
    f->position({1, 2, 300, 200});
    check(f->position() == std::array<unsigned, 4>{1, 2, 300, 200},
          "position is kept");
    check(!f->backend(), "the position needs no backend");

    // A backend given by the program only receives what was set
    auto all = std::make_shared<geometry_backend>();
    f->backend(all);
    check(all->calls == "x=1 y=2 w=300 h=200 ", "kept values: " + all->calls);
    auto g = matplot::figure_no_backend(true);
    g->height(100);
    auto one = std::make_shared<geometry_backend>();
    g->backend(one);
    check(one->calls == "h=100 " && g->width() == 800,
          "only the values set: " + one->calls);
    // and they are given only once
    auto next = std::make_shared<geometry_backend>();
    g->backend(next);
    check(next->calls.empty(), "values given twice: " + next->calls);
}

int main() {
    check_current_axes();
    check_grid_after_clear();
    check_no_backend();
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recording_backend>();
    f->backend(backend);
    auto ax = f->current_axes();

    // An empty plot has the same range in both axes
    f->draw();
    check(backend->commands.find("set xrange [0:1]") != std::string::npos,
          "x range of an empty plot");
    check(backend->commands.find("set yrange [0:1]") != std::string::npos,
          "y range of an empty plot");

    ax->hold(true);
    const std::vector<double> x = {1, 2, 3};
    auto equation = ax->fplot("x");
    auto text = ax->plot(x, x);
    auto string_function =
        std::make_shared<class matplot::string_function>(ax.get(), "x", "-");
    ax->emplace_object(string_function);
    auto area = ax->area(x, x);
    auto surface = ax->surf(std::vector<std::vector<double>>{{0, 1}, {0, 1}},
                            std::vector<std::vector<double>>{{0, 0}, {1, 1}},
                            std::vector<std::vector<double>>{{0, 1}, {1, 2}});

    size_t before = backend->frames;
    string_function->equation("x*x");
    check(backend->frames == before, "equation draws a quiet figure");

    f->quiet_mode(false);
    auto draws = [&](const std::string &name, auto setter) {
        size_t n = backend->frames;
        setter();
        check(backend->frames > n, name + " does not draw");
    };
    draws("equation", [&] { string_function->equation("x"); });
    draws("stacked", [&] { area->stacked(false); });
    draws("base_data", [&] { area->base_data({1.}); });
    draws("plot_base_line", [&] { area->plot_base_line(true); });
    draws("face_color", [&] { area->face_color({0, 1, 0, 0}); });
    draws("fill_user_color", [&] { area->fill_user_color(true); });
    draws("contour_line_spec",
          [&] { surface->contour_line_spec(matplot::line_spec("r")); });
    draws("x_minor_grid", [&] { ax->x_minor_grid(true); });
    draws("y_minor_grid", [&] { ax->y_minor_grid(true); });
    draws("z_minor_grid", [&] { ax->z_minor_grid(true); });
    draws("r_minor_grid", [&] { ax->r_minor_grid(true); });
    draws("marker_user_color",
          [&] { text->line_spec().marker_user_color(true); });
    draws("marker_face_user_color",
          [&] { text->line_spec().marker_face_user_color(true); });
    f->quiet_mode(true);

    // A square axes box, from a box that is taller than wide and one that is
    // wider than tall
    for (const auto &position :
         {std::array<float, 4>{0.1f, 0.1f, 0.2f, 0.8f},
          std::array<float, 4>{0.1f, 0.1f, 0.8f, 0.8f}}) {
        for (bool free_function : {false, true}) {
            ax->position(position);
            if (free_function) {
                matplot::axis(ax, matplot::square);
            } else {
                ax->axis(matplot::square);
            }
            check(std::abs(ax->width() * 800 - ax->height() * 400) < 0.01,
                  free_function ? "free axis(square)" : "axis(square)");
        }
    }

    check_grids();
    check_short_base_data();
    check_save();

    return failures;
}
