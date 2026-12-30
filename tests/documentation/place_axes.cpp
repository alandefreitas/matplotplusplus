// The code of docs/src/user/axes-and-subplots/place-axes.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 100, 1000);
static const vector<double> y =
    transform(x, [](double x) { return exp(-x / 20) * sin(x); });

void one_axes_at_a_position() {
    // --8<-- [start:position]
    // left, bottom, width, height, as fractions of the figure
    auto ax = axes({0.1f, 0.1f, 0.5f, 0.8f});
    ax->plot(x, y);
    // --8<-- [end:position]
}

void inset() {
    // --8<-- [start:inset]
    auto main_axes = axes({0.1f, 0.1f, 0.8f, 0.8f});
    main_axes->plot(x, y);

    auto zoom = axes({0.5f, 0.55f, 0.35f, 0.3f}); // on top of the first
    zoom->plot(x, y);
    zoom->xlim({0, 10});
    // --8<-- [end:inset]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto one = figure(true);
    one_axes_at_a_position();
    one->save(dir + "/position.svg");

    auto two = figure(true);
    inset();
    two->save(dir + "/inset.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    one_axes_at_a_position();
    gcf()->children({});
    inset();
    if (gcf()->children().size() != 2) {
        std::cerr << "axes() should keep the axes that only overlap"
                  << std::endl;
        return 1;
    }
    // The page says that subplot() removes them
    subplot({0.4f, 0.4f, 0.4f, 0.4f});
    if (gcf()->children().size() != 1) {
        std::cerr << "subplot() should remove the axes that overlap"
                  << std::endl;
        return 1;
    }
}
