// A figure with no backend creates the default one when it needs it. This
// program replaces create_default_backend(), so it never starts gnuplot.

#include <iostream>
#include <matplot/matplot.h>

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

// Keeps what it is told and runs nothing
class fake_backend : public matplot::backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    void run_command(const std::string &) override {}
    void include_comment(const std::string &) override {}
    bool render_data() override {
        ++frames;
        return true;
    }
    void show(matplot::figure_type *) override { ++shows; }
    using backend_interface::width;
    using backend_interface::height;
    void width(unsigned w) override { new_width = w; }
    void height(unsigned h) override { new_height = h; }
    unsigned width() override { return new_width; }
    unsigned height() override { return new_height; }
    const std::string &output() override { return file; }
    bool output(const std::string &filename) override {
        file = filename;
        saved += filename;
        return true;
    }
    bool output(const std::string &filename, const std::string &) override {
        return output(filename);
    }

    unsigned new_width{560};
    unsigned new_height{420};
    std::string file;
    std::string saved;
    size_t frames{0};
    size_t shows{0};
};

std::shared_ptr<fake_backend> last_backend;

namespace matplot {
    std::shared_ptr<backend::backend_interface> create_default_backend() {
        last_backend = std::make_shared<fake_backend>();
        return last_backend;
    }
} // namespace matplot

// A new figure with no backend, a size and one axes
matplot::figure_handle new_figure() {
    last_backend.reset();
    auto f = matplot::figure_no_backend(true);
    f->size(100, 200);
    f->current_axes();
    check(!last_backend && !f->backend(), "size() creates no backend");
    return f;
}

void check_backend_got_size(const std::string &name) {
    check(last_backend && last_backend->new_width == 100 &&
              last_backend->new_height == 200,
          name + " creates a backend with the size");
}

int main() {
    auto f = new_figure();
    f->draw();
    check_backend_got_size("draw()");

    f = new_figure();
    f->show();
    check_backend_got_size("show()");
    check(last_backend && last_backend->shows == 1, "show()");

    f = new_figure();
    check(f->save("a.svg"), "save(filename)");
    check_backend_got_size("save(filename)");
    check(last_backend && last_backend->saved == "a.svg", "saved a.svg");

    f = new_figure();
    check(f->save("b.txt", "dumb"), "save(filename, format)");
    check_backend_got_size("save(filename, format)");

    // A visible figure draws these changes, instead of only replotting them
    f = new_figure();
    auto ax = f->current_axes();
    const std::vector<std::vector<double>> z = {{0, 1}, {1, 2}};
    ax->surf(z, z, z);
    f->quiet_mode(false);
    ax->title("title");
    check(last_backend && last_backend->frames == 1, "title draws the figure");
    for (int i = 0; i < 3; ++i) {
        f->backend(nullptr);
        last_backend.reset();
        if (i == 0) {
            ax->azimuth(10);
        } else if (i == 1) {
            ax->elevation(20);
        } else {
            ax->view(30, 40);
        }
        check(last_backend && last_backend->frames == 1,
              "view draws the figure");
    }
    f->quiet_mode(true);

    return failures;
}
