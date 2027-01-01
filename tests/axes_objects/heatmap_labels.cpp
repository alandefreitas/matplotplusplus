// The numbers in the cells of a heatmap fit in the cells, and have the format
// and the size that the user chooses.

#include "recorder.h"

#include <functional>

using namespace matplot;

int main() {
    const auto f = figure<recorder>(true);
    const auto r = std::dynamic_pointer_cast<recorder>(f->backend());
    const auto draw = [&](size_t rows, size_t columns, double value,
                          const std::function<void(matrix &)> &change) {
        vector_2d m(rows, vector_1d(columns, value));
        m[0][0] = 0.;
        change(*f->current_axes()->heatmap(m));
        r->commands.clear();
        f->draw();
        return r->commands;
    };
    const auto no_change = [](matrix &) {};
    const std::string labels = "with labels font";

    check(contains(draw(4, 4, 0.611382, no_change), "\"0.6114\""),
          "4 digits by default", r->commands);
    check(contains(
              draw(4, 4, 0.611382, [](matrix &h) { h.label_format("%.2f"); }),
              "\"0.61\""),
          "format with two decimals", r->commands);
    check(contains(
              draw(4, 4, 61., [](matrix &h) { h.label_format("%.0f \"%%\""); }),
              "\"61 \\\"%\\\"\""),
          "format with quotes", r->commands);

    // the number of cells does not hide the labels, only their size does
    check(contains(draw(20, 30, 50., no_change), labels), "20 x 30 cells",
          r->commands);
    check(!contains(draw(20, 30, 50.123, no_change), labels),
          "20 x 30 cells with long labels");
    check(!contains(draw(200, 200, 5., no_change), labels), "200 x 200 cells");

    // a size of the user is always used
    check(contains(
              draw(20, 30, 50.123, [](matrix &h) { h.label_font_size(3.f); }),
              ",3\" textcolor"),
          "small font size", r->commands);
    check(!contains(draw(4, 4, 5.,
                         [](matrix &h) {
                             h.label_font_size(12.f).always_hide_labels(true);
                         }),
                    labels),
          "hidden labels");

    // labels that are always on or always off, and the last call wins
    check(contains(
              draw(200, 200, 5., [](matrix &h) { h.always_show_labels(true); }),
              labels),
          "200 x 200 cells with labels");
    check(!contains(draw(4, 4, 5.,
                         [](matrix &h) {
                             h.always_show_labels(true).always_hide_labels(
                                 true);
                         }),
                    labels),
          "labels shown and then hidden");
    check(contains(draw(4, 4, 5.,
                        [](matrix &h) {
                            h.always_hide_labels(true).always_show_labels(true);
                        }),
                   labels),
          "labels hidden and then shown");

    // the cells are larger after a zoom
    check(contains(draw(200, 200, 5.,
                        [&](matrix &) {
                            f->current_axes()->xlim({1, 5});
                            f->current_axes()->ylim({1, 5});
                        }),
                   labels),
          "zoom into 200 x 200 cells");

    const auto h = f->current_axes()->heatmap({{1., 2.}, {3., 4.}});
    check(h->label_format() == "%.4g", "default format");
    check(h->label_font_size() == 0.f, "default font size");
    return failures;
}
