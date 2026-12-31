#ifndef MATPLOTPLUSPLUS_TESTS_CORE_RECORDER_H
#define MATPLOTPLUSPLUS_TESTS_CORE_RECORDER_H

#include <matplot/matplot.h>
#include <string>

// Records the commands of a window, or of a file while save() runs. Nothing is
// sent to gnuplot.
class recorder : public matplot::backend::backend_interface {
  public:
    bool consumes_gnuplot_commands() override { return true; }
    const std::string &output() override { return output_; }
    const std::string &output_format() override { return format_; }
    bool output(const std::string &filename) override {
        output_ = filename;
        format_ = filename.empty() ? "qt" : "pngcairo";
        return true;
    }
    bool output(const std::string &filename,
                const std::string &format) override {
        output_ = filename;
        format_ = format;
        return true;
    }
    void run_command(const std::string &command) override {
        commands += command + "\n";
    }
    void include_comment(const std::string &) override {}
    bool render_data() override { return true; }
    std::string commands;

  private:
    std::string output_;
    std::string format_{"qt"};
};

#endif // MATPLOTPLUSPLUS_TESTS_CORE_RECORDER_H
