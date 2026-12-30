// The code of docs/src/user/axes-and-subplots/second-y-axis.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// Monthly temperature (°C) and rainfall (mm)
static const vector<double> temperature = {27, 27, 28, 28, 27, 27,
                                           27, 27, 26, 26, 26, 27};
static const vector<double> rainfall = {30,  10,  20,  60,  200, 240,
                                        170, 220, 250, 330, 270, 110};

void one_y_axis() {
    // --8<-- [start:one-axis]
    plot(temperature);
    hold(on);
    plot(rainfall);
    ::matplot::legend({"Temperature", "Rainfall"})->location(
        legend::general_alignment::topleft);
    // --8<-- [end:one-axis]
}

void second_y_axis() {
    // --8<-- [start:use-y2]
    plot(temperature);
    hold(on);
    plot(rainfall)->use_y2(true);

    xlabel("Month");
    ylabel("Temperature (°C)");
    y2label("Rainfall (mm)");
    ylim({24, 30});
    y2lim({0, 400});
    // --8<-- [end:use-y2]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto one = figure(true);
    one_y_axis();
    one->save(dir + "/one-y-axis.svg");

    auto two = figure(true);
    second_y_axis();
    two->save(dir + "/yyaxis.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    one_y_axis();
    hold(off);
    cla();
    second_y_axis();
}
