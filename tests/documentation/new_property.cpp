// The code of docs/src/contributor/how-to/new-property.md
#include <array>
#include <iostream>
#include <memory>

#include "../core/recorder.h"
#include "coffee_line.h"
#include "pictures.h"

using namespace matplot;

// The vertices that a drawing backend receives, which a recorder does not see
class path_backend : public backend::backend_interface {
  public:
    void draw_rectangle(double, double, double, double,
                        const std::array<float, 4> &) override {}
    void draw_path(const std::vector<double> &, const std::vector<double> &y,
                   const std::array<float, 4> &) override {
        if (y.size() == points) {
            vertices = y;
        }
    }
    bool render_data() override { return true; }

    size_t points{0};
    std::vector<double> vertices;
};

// Three lines with the same shape, from the calmest to the most awake
std::shared_ptr<coffee_line> three_lines() {
    // --8<-- [start:use]
    const std::vector<double> x = linspace(0, 10, 200);
    hold(on);
    std::shared_ptr<coffee_line> l;
    for (int cups : {0, 3, 9}) {
        const std::vector<double> y =
            transform(x, [&](double v) { return std::sin(v) + 0.4 * cups; });
        l = std::make_shared<coffee_line>(gca().get(), x, y);
        l->cups_of_coffee(cups).line_width(2);
        l->display_name(num2str(cups) + " cups");
        gca()->emplace_object(l);
    }
    // --8<-- [end:use]
    return l;
}

// Not called by main: it writes the picture of the page
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(700, 440);
    three_lines();
    xlim({0, 10});
    ylim({-2, 7});
    legend();
    page_pictures::readable(2.f);
    f->save(dir + "/coffee.svg");
}

int main() {
    auto f = figure_no_backend(true);
    auto r = std::make_shared<recorder>();
    f->backend(r);
    auto l = three_lines();
    const std::vector<double> y = l->y_data();

    f->draw();

    // The tremble is in the data of the plot, not in the data of the user
    if (l->y_data() != y || r->commands.empty()) {
        std::cerr << "Drawing should keep the data of the line" << std::endl;
        return 1;
    }
    const std::string awake = l->data_string();
    l->cups_of_coffee(1);
    if (l->data_string() == awake) {
        std::cerr << "The number of cups should change the line" << std::endl;
        return 1;
    }

    // Step 4 of the page: the drawing calls, with limits that do not move
    auto g = figure_no_backend(true);
    auto backend = std::make_shared<path_backend>();
    g->backend(backend);
    const std::vector<double> x = linspace(0, 10, 20);
    const std::vector<double> smooth =
        transform(x, [](double v) { return std::sin(v); });
    backend->points = smooth.size();
    g->current_axes()->xlim({0, 10});
    g->current_axes()->ylim({-2, 2});
    auto awake_line =
        std::make_shared<coffee_line>(g->current_axes().get(), x, smooth);
    g->current_axes()->emplace_object(awake_line);
    g->draw();
    const std::vector<double> sober = backend->vertices;
    awake_line->cups_of_coffee(9);
    g->draw();
    // The tremble is in the vertices, and the first point does not move
    if (backend->vertices == sober ||
        backend->vertices.front() != sober.front()) {
        std::cerr << "The drawing calls should tremble with the cups"
                  << std::endl;
        return 1;
    }
    return 0;
}
