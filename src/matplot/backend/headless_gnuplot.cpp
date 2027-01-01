#include <matplot/backend/headless_gnuplot.h>

#include "environment.h"
#include <algorithm>
#include <atomic>
#include <matplot/core/figure_type.h>
#include <stdexcept>

// GCC 7 has no <filesystem>
#ifdef __has_include
#if __has_include(<filesystem>)
#include <filesystem>
#else
#define CXX_NO_FILESYSTEM
#endif
#else
#define CXX_NO_FILESYSTEM
#endif

namespace matplot::backend {
    namespace {
#ifdef _WIN32
        constexpr const char *discarded = "NUL";
#else
        constexpr const char *discarded = "/dev/null";
#endif

        // Position of the extension, or the end of a name without one
        size_t extension_position(const std::string &filename) {
            const size_t dot = filename.find_last_of('.');
            const size_t directory = filename.find_last_of("/\\");
            const bool has_extension =
                dot != std::string::npos &&
                (directory == std::string::npos || dot > directory);
            return has_extension ? dot : filename.size();
        }

        // Terminal that save() uses for a file with this name
        std::string format_of(const std::string &filename) {
            const std::string extension =
                filename.substr(extension_position(filename));
            const auto formats = gnuplot::extension_terminal();
            const auto found = std::find_if(
                formats.begin(), formats.end(),
                [&](const auto &f) { return f.first == extension; });
            if (found == formats.end()) {
                throw std::invalid_argument(
                    "There is no format for the image \"" + filename +
                    "\" of the headless backend. Use an extension such as "
                    ".png or .svg.");
            }
            return std::string(found->second);
        }

        // File of the next figure: chart.png, chart_2.png, ...
        std::string next_file(const std::string &filename) {
            static std::atomic<unsigned> figures{0};
            const unsigned number = ++figures;
            if (number == 1) {
                return filename;
            }
            const size_t extension = extension_position(filename);
            return filename.substr(0, extension) + "_" +
                   std::to_string(number) + filename.substr(extension);
        }
    } // namespace

    headless_gnuplot::headless_gnuplot()
        : headless_gnuplot(
              detail::environment_variable("MATPLOT_HEADLESS_OUTPUT")) {}

    headless_gnuplot::headless_gnuplot(const std::string &filename) {
        if (filename.empty()) {
            window_file_ = discarded;
        } else {
            window_format_ = format_of(filename);
            window_file_ = next_file(filename);
#ifndef CXX_NO_FILESYSTEM
            // gnuplot reports the directory that it cannot write
            const auto directory =
                std::filesystem::path(window_file_).parent_path();
            if (!directory.empty()) {
                std::error_code ignored;
                std::filesystem::create_directories(directory, ignored);
            }
#endif
        }
        gnuplot::output("", window_format_);
    }

    bool headless_gnuplot::is_interactive() { return false; }

    const std::string &headless_gnuplot::output() {
        const std::string &file = gnuplot::output();
        return file.empty() ? window_file_ : file;
    }

    bool headless_gnuplot::output(const std::string &filename) {
        // save() gives back the file of the window when it ends
        if (filename.empty() || filename == window_file_) {
            return gnuplot::output("", window_format_);
        }
        return gnuplot::output(filename);
    }

    bool headless_gnuplot::output(const std::string &filename,
                                  const std::string &file_format) {
        if (filename.empty() || filename == window_file_) {
            return gnuplot::output("", window_format_);
        }
        return gnuplot::output(filename, file_format);
    }

    void headless_gnuplot::show(matplot::figure_type *f) { f->draw(); }

    bool headless_gnuplot::should_close() { return true; }
} // namespace matplot::backend
