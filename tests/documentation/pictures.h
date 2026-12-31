// Helpers of the tests of this directory: the pictures that they draw for the
// pages, and a backend that draws nothing
#ifndef MATPLOTPP_DOCUMENTATION_PICTURES_H
#define MATPLOTPP_DOCUMENTATION_PICTURES_H

#include <matplot/matplot.h>

namespace page_pictures {

// A backend that draws nothing, so a test needs no gnuplot. The figure asks it
// for its size, which polarplot and the shapes of a plot need.
class silent_backend : public matplot::backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    void run_command(const std::string &) override {}
    void include_comment(const std::string &) override {}
    bool render_data() override { return true; }
    unsigned int width() override { return 560; }
    unsigned int height() override { return 420; }
};

// The snippets of the pages plot with the default line width and the default
// font size, which is small in a picture of the size of the page. A picture
// that is drawn by a snippet of the page stays the picture of that snippet,
// with a wider pen and numbers that read on the page. A line that the snippet
// draws wider than that keeps its width, which is what the picture shows.
inline void readable(float line_width = 2.f, float font_size = 13.f) {
    for (const auto &ax : matplot::gcf()->children()) {
        for (const auto &child : ax->children()) {
            if (auto l = std::dynamic_pointer_cast<class matplot::line>(child)) {
                if (l->line_width() < line_width) {
                    l->line_width(line_width);
                }
            }
        }
        ax->font_size(font_size);
    }
}

// The text of the snippets of the pages is written without a size of its own,
// which is smaller than the numbers of their axes: the pictures of the pages
// about text give it a size of its own.
inline void text_size(float size) {
    for (const auto &ax : matplot::gcf()->children()) {
        for (const auto &child : ax->children()) {
            if (auto t = std::dynamic_pointer_cast<class matplot::labels>(child)) {
                t->font_size(size);
            }
        }
    }
}

// A subplot cell leaves about a tenth of the figure above the axes for the
// title of the subplot, and a title of the size that reads on the page needs
// more than that: the top of the title falls outside the picture. This moves
// the top edge of the axes to `top` of the height of the figure, and keeps
// their bottom, their left and their width. The pictures whose subplots have no
// title take that room back, with a larger `top`.
inline void axes_top(float top = .88f) {
    for (const auto &ax : matplot::gcf()->children()) {
        const auto p = ax->position();
        ax->position({p[0], p[1], p[2], top - p[1]});
    }
}

} // namespace page_pictures

#endif // MATPLOTPP_DOCUMENTATION_PICTURES_H
