// The code of docs/src/user/data/polar-and-3d-coordinates.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;

// A backend that draws nothing: polarplot asks for the size of the figure
class silent_backend : public backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    void run_command(const std::string &) override {}
    void include_comment(const std::string &) override {}
    bool render_data() override { return true; }
    unsigned int width() override { return 560; }
    unsigned int height() override { return 420; }
};

void polar() {
    // --8<-- [start:polar]
    std::vector<double> theta = linspace(0, 2 * pi);
    std::vector<double> rho =
        transform(theta, [](double t) { return 1 + cos(t); });
    polarplot(theta, rho);
    // --8<-- [end:polar]
}

void three_dimensions() {
    // --8<-- [start:three-dimensions]
    std::vector<double> t = linspace(0, 10 * pi, 500);
    std::vector<double> x = transform(t, [](double a) { return sin(a); });
    std::vector<double> y = transform(t, [](double a) { return cos(a); });
    plot3(x, y, t);
    // --8<-- [end:three-dimensions]
}

void plot3_chaining() {
    std::vector<double> x = {1, 2, 3};
    std::vector<double> y = {2, 4, 1};
    std::vector<double> z = {3, 1, 2};
    // --8<-- [start:plot3-chaining]
    plot3(x, y, z)->line_width(2).color("red");
    // --8<-- [end:plot3-chaining]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true)->backend(std::make_shared<silent_backend>());
    polar();
    three_dimensions();
    plot3_chaining();
}
