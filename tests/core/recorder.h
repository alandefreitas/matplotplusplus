#ifndef MATPLOTPLUSPLUS_TESTS_CORE_RECORDER_H
#define MATPLOTPLUSPLUS_TESTS_CORE_RECORDER_H

#include <iostream>
#include <matplot/matplot.h>
#include <string>

// Records the commands of a window, or of a file while save() runs. Nothing is
// sent to gnuplot.
class recorder : public matplot::backend::backend_interface {
  public:
    explicit recorder(bool fonts = false) : fonts_(fonts) {}
    bool consumes_gnuplot_commands() override { return true; }
    bool supports_fonts() override { return fonts_; }
    void fonts(bool supported) { fonts_ = supported; }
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
    bool fonts_{false};
    std::string output_;
    std::string format_{"qt"};
};

// Tests that fail this many times, for main() to return
inline int failures = 0;

inline bool contains(const std::string &str, const std::string &pattern) {
    return str.find(pattern) != std::string::npos;
}

inline void check(bool ok, const std::string &name,
                  const std::string &result = "") {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << result << "\n";
    }
}

#endif // MATPLOTPLUSPLUS_TESTS_CORE_RECORDER_H
