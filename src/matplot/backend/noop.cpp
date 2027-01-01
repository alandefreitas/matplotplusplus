#include <matplot/backend/noop.h>

#include <matplot/core/figure_type.h>

namespace matplot::backend {
    bool noop::consumes_gnuplot_commands() { return true; }

    bool noop::is_interactive() { return false; }

    bool noop::output([[maybe_unused]] const std::string &filename) {
        return true;
    }

    bool noop::output([[maybe_unused]] const std::string &filename,
                      [[maybe_unused]] const std::string &file_format) {
        return true;
    }

    unsigned int noop::width() { return width_; }

    void noop::width(unsigned int new_width) { width_ = new_width; }

    unsigned int noop::height() { return height_; }

    void noop::height(unsigned int new_height) { height_ = new_height; }

    bool noop::render_data() { return true; }

    void noop::show(matplot::figure_type *f) { f->draw(); }

    bool noop::should_close() { return true; }

    void noop::run_command([[maybe_unused]] const std::string &text) {}

    void noop::include_comment([[maybe_unused]] const std::string &text) {}
} // namespace matplot::backend
