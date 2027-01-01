#include <matplot/backend/default_backend.h>

#include <matplot/backend/backend_registry.h>

namespace matplot::backend {
    default_backend::default_backend() : target_(create_default_backend()) {}

    const std::shared_ptr<backend_interface> &default_backend::target() const {
        return target_;
    }

    bool default_backend::is_interactive() { return target_->is_interactive(); }

    const std::string &default_backend::output() { return target_->output(); }

    const std::string &default_backend::output_format() {
        return target_->output_format();
    }

    bool default_backend::output(const std::string &filename) {
        return target_->output(filename);
    }

    bool default_backend::output(const std::string &filename,
                                 const std::string &file_format) {
        return target_->output(filename, file_format);
    }

    unsigned int default_backend::width() { return target_->width(); }

    unsigned int default_backend::height() { return target_->height(); }

    void default_backend::width(unsigned int new_width) {
        target_->width(new_width);
    }

    void default_backend::height(unsigned int new_height) {
        target_->height(new_height);
    }

    unsigned int default_backend::position_x() { return target_->position_x(); }

    unsigned int default_backend::position_y() { return target_->position_y(); }

    void default_backend::position_x(unsigned int new_position_x) {
        target_->position_x(new_position_x);
    }

    void default_backend::position_y(unsigned int new_position_y) {
        target_->position_y(new_position_y);
    }

    void default_backend::window_title(const std::string &title) {
        target_->window_title(title);
    }

    std::string default_backend::window_title() {
        return target_->window_title();
    }

    bool default_backend::new_frame() { return target_->new_frame(); }

    bool default_backend::render_data() { return target_->render_data(); }

    void default_backend::show(matplot::figure_type *f) { target_->show(f); }

    bool default_backend::should_close() { return target_->should_close(); }

    bool default_backend::supports_fonts() { return target_->supports_fonts(); }

    void default_backend::draw_background(const std::array<float, 4> &color) {
        target_->draw_background(color);
    }

    void default_backend::draw_rectangle(const double x1, const double x2,
                                         const double y1, const double y2,
                                         const std::array<float, 4> &color) {
        target_->draw_rectangle(x1, x2, y1, y2, color);
    }

    void default_backend::draw_path(const std::vector<double> &x,
                                    const std::vector<double> &y,
                                    const std::array<float, 4> &color) {
        target_->draw_path(x, y, color);
    }

    void default_backend::draw_markers(const std::vector<double> &x,
                                       const std::vector<double> &y,
                                       const std::vector<double> &z) {
        target_->draw_markers(x, y, z);
    }

    void default_backend::draw_text(const std::vector<double> &x,
                                    const std::vector<double> &y,
                                    const std::vector<double> &z) {
        target_->draw_text(x, y, z);
    }

    void
    default_backend::draw_image(const std::vector<std::vector<double>> &x,
                                const std::vector<std::vector<double>> &y,
                                const std::vector<std::vector<double>> &z) {
        target_->draw_image(x, y, z);
    }

    void default_backend::draw_triangle(const std::vector<double> &x,
                                        const std::vector<double> &y,
                                        const std::vector<double> &z) {
        target_->draw_triangle(x, y, z);
    }

    bool default_backend::consumes_gnuplot_commands() {
        return target_->consumes_gnuplot_commands();
    }

    void default_backend::run_command(const std::string &text) {
        target_->run_command(text);
    }

    void default_backend::include_comment(const std::string &text) {
        target_->include_comment(text);
    }
} // namespace matplot::backend
