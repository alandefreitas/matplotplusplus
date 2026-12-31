// The code of docs/src/user/annotations/shapes-and-boxes.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

void rectangles() {
    // --8<-- [start:rectangles]
    // x and y of the lower left corner, width, height and curvature
    rectangle(0, 0, 2, 2);
    rectangle(3, 0, 2, 2, 0.5);
    rectangle(6, 0, 2, 2, 1);
    // --8<-- [end:rectangles]
}

void ellipse_and_polygon() {
    // --8<-- [start:others]
    ellipse(0, 3, 2, 2);
    polygon(vector<double>{3, 5, 4}, vector<double>{3, 3, 5}, "g");
    // --8<-- [end:others]
}

void filled() {
    // --8<-- [start:filled]
    rectangle(6, 3, 2, 2)->fill(true).color("yellow");
    // --8<-- [end:filled]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(700, 450);
    hold(on);
    rectangles();
    ellipse_and_polygon();
    filled();
    text(1, -0.5, "curvature 0")->alignment(labels::alignment::center);
    text(4, -0.5, "curvature 0.5")->alignment(labels::alignment::center);
    text(7, -0.5, "curvature 1")->alignment(labels::alignment::center);
    text(1, 2.5, "ellipse")->alignment(labels::alignment::center);
    text(4, 2.5, "polygon")->alignment(labels::alignment::center);
    text(7, 2.5, "filled")->alignment(labels::alignment::center);
    axis(equal);
    xlim({-1, 9});
    ylim({-1, 6});
    f->save(dir + "/shapes.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    rectangles();
    ellipse_and_polygon();
    filled();
}
