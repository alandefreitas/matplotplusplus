// The code of docs/src/user/figures/drawing-modes.md
#include <chrono>
#include <matplot/matplot.h>
#include <string>
#include <vector>

#include "pictures.h"

using namespace matplot;

static const std::vector<double> x = {1, 2, 3, 4};
static const std::vector<double> y = {1, 4, 9, 16};

// --8<-- [start:application]
class my_application {
  public:
    explicit my_application(axes_handle ax) : ax_(ax) {}

    void show_data(const std::vector<double> &data) {
        ax_->plot(data); // does not draw
        ax_->draw();     // draws
    }

  private:
    axes_handle ax_;
};
// --8<-- [end:application]

// --8<-- [start:rate-limit]
// Draws a change only if the last drawing was more than a second ago. A change
// that comes sooner stays pending for a later call
void draw_sometimes(axes_handle ax, bool &changed) {
    using clock = std::chrono::steady_clock;
    static auto last = clock::now() - std::chrono::seconds(2);
    if (changed && clock::now() - last > std::chrono::seconds(1)) {
        last = clock::now();
        ax->draw();
        changed = false;
    }
}
// --8<-- [end:rate-limit]

// Not called by main: these open a window and wait for the user
void reactive_mode() {
    // --8<-- [start:reactive]
    // Reactive mode
    auto f = figure(false);
    auto ax = f->current_axes();
    auto p = ax->plot(x, y);       // draws once
    p->color("red").line_width(2); // draws twice more
    show();                        // pause console
    // --8<-- [end:reactive]
}

void quiet_mode() {
    // --8<-- [start:quiet]
    // Quiet mode
    auto f = figure(true);
    auto ax = f->current_axes();
    auto p = ax->plot(x, y);       // does not draw
    p->color("red").line_width(2); // does not draw
    f->show();                     // draw only once and pause console
    // --8<-- [end:quiet]
}

void use_application() {
    // --8<-- [start:use-application]
    auto f = figure(true); // quiet
    my_application app(f->current_axes());
    app.show_data({1, 4, 9, 16});
    // --8<-- [end:use-application]
}

// Not called by main: they need gnuplot
void save_pictures(const std::string &dir) {
    // The figure of the reactive example, in its two states
    auto f = figure(true);
    f->size(640, 400);
    subplot(1, 2, 0);
    plot(x, y);
    title("After the First Line");
    gca()->font_size(13);
    subplot(1, 2, 1);
    plot(x, y)->color("red").line_width(2);
    title("After the Two Changes");
    // The width of the second line is one of the two changes of the example, so
    // the first line keeps the default width
    gca()->font_size(13);
    page_pictures::axes_top();
    f->save(dir + "/drawing-modes.svg");
}

int main() {
    figure_handle f = figure_no_backend(true);
    f->backend(std::make_shared<page_pictures::silent_backend>());
    my_application app(f->current_axes());
    app.show_data(y);
    bool changed = true;
    draw_sometimes(f->current_axes(), changed);
    if (f->current_axes()->children().empty()) {
        std::cerr << "The application did not plot" << std::endl;
        return 1;
    }
}
