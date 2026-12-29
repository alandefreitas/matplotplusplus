// The code of docs/src/user/data-and-plots/change-a-plot.md
#include <matplot/matplot.h>
#include <vector>

using namespace matplot;

static const std::vector<double> x = {1, 2, 3, 4};
static const std::vector<double> y = {1, 4, 9, 16};

void object_handle() {
    // --8<-- [start:object-handle]
    // Using the line handle
    auto p = plot(x,y,"--gs");
    p->line_width(2);
    p->marker_size(10);
    p->marker_color("b");
    p->marker_face_color({.5,.5,.5});
    // --8<-- [end:object-handle]
}

void method_chaining() {
    // --8<-- [start:method-chaining]
    // Method chaining
    plot(x,y,"--gs")
      ->line_width(2)
      .marker_size(10)
      .marker_color("b")
      .marker_face_color({.5,.5,.5});
    // --8<-- [end:method-chaining]
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    object_handle();
    method_chaining();
}
