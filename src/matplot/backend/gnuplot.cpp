//
// Created by Alan Freitas on 26/08/20.
//

#include <matplot/backend/gnuplot.h>

#include "environment.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <matplot/util/common.h>
#include <matplot/util/popen.h>
#include <thread>

#ifdef __has_include
#if __has_include(<filesystem>)
#include <filesystem>
#else
#define CXX_NO_FILESYSTEM
#endif
#else
#define CXX_NO_FILESYSTEM
#endif

#ifdef MATPLOT_HAS_FBUFSIZE

#include <stdio_ext.h>

static size_t gnuplot_pipe_capacity(FILE *f) {
    size_t sz = __fbufsize(f);
    return sz != 0 ? sz : matplot::backend::gnuplot::pipe_capacity_worst_case;
}

#else

static size_t gnuplot_pipe_capacity(FILE *) {
    return matplot::backend::gnuplot::pipe_capacity_worst_case;
}

#endif // MATPLOT_HAS_FBUFSIZE

// The text of the version, such as "gnuplot 6.0 patchlevel 6", or an empty
// text when the output holds no version. A shell prints a warning before the
// version when a setting of the environment, such as the locale, is not
// valid, and that warning can hold the word gnuplot itself, so the version is
// the first "gnuplot " that a number follows. The error of a shell without
// gnuplot has no such text.
static std::string_view version_text_of(const std::string &output) {
    // sizeof("gnuplot ") - 1
    constexpr size_t after = 8;
    for (size_t at = output.find("gnuplot "); at != std::string::npos;
         at = output.find("gnuplot ", at + 1)) {
        // The first character of the number
        if (at + after < output.size() &&
            std::isdigit(static_cast<unsigned char>(output[at + after])) != 0) {
            return std::string_view{output}.substr(at);
        }
    }
    return {};
}

// A path as one word of a command
static std::string shell_word(const std::string &path) {
#ifdef _WIN32
    return '"' + path + '"';
#else
    std::string word = "'";
    for (const char c : path) {
        if (c == '\'') {
            word += "'\\''";
        } else {
            word += c;
        }
    }
    return word + "'";
#endif
}

// The command that starts this gnuplot. With an empty GNUTERM, gnuplot lists
// its terminals and waits for a key, so it starts without the variable.
static std::string start_command(const std::string &executable) {
#ifndef _WIN32
    const char *terminal = std::getenv("GNUTERM");
    if (terminal != nullptr && *terminal == '\0') {
        return "unset GNUTERM; exec " + shell_word(executable);
    }
#endif
    return shell_word(executable);
}

// What we know about the gnuplot in use, read once for each executable
struct gnuplot_info {
    std::string executable;
    std::string version_output;
    std::string default_terminal;
    std::tuple<int, int, int> version{0, 0, 0};
};

// Both outputs of gnuplot with these arguments
static std::string output_of_gnuplot(const std::string &executable,
                                     const std::string &arguments) {
    std::string command = start_command(executable) + " " + arguments;
#ifndef _WIN32
    // On Windows, there is no shell, and both outputs are read anyway
    command += " 2>&1";
#endif
    return matplot::run_and_get_output(command);
}

static gnuplot_info read_gnuplot_info(const std::string &executable) {
    gnuplot_info info;
    info.executable = executable;
    info.version_output = output_of_gnuplot(executable, "--version");
    return info;
}

static gnuplot_info find_gnuplot() {
    gnuplot_info in_path = read_gnuplot_info("gnuplot");
#ifndef _WIN32
    if (version_text_of(in_path.version_output).empty()) {
        // On macOS, a program that starts from the Finder or from an IDE does
        // not get the PATH of the terminal, which has these directories
        for (const char *path :
             {"/opt/homebrew/bin/gnuplot", "/usr/local/bin/gnuplot",
              "/opt/local/bin/gnuplot"}) {
            if (access(path, X_OK) == 0) {
                gnuplot_info found = read_gnuplot_info(path);
                if (!version_text_of(found.version_output).empty()) {
                    return found;
                }
            }
        }
    }
#endif
    return in_path;
}

static gnuplot_info &current_gnuplot() {
    static gnuplot_info info = find_gnuplot();
    return info;
}

static std::string gnuplot_command() {
    return start_command(current_gnuplot().executable);
}

static std::string_view gnuplot_version_text() {
    return version_text_of(current_gnuplot().version_output);
}

// The shell opens the pipe even without gnuplot, and then writing to the pipe
// ends the program with SIGPIPE. On Windows, opening the pipe fails instead.
static bool gnuplot_can_run() {
#ifdef _WIN32
    return true;
#else
    // The output, because a program that ignores SIGCHLD gets no exit status
    return !gnuplot_version_text().empty();
#endif
}

// The extension of a file, such as ".png", or an empty text
static std::string extension_of(const std::string &filename) {
#ifndef CXX_NO_FILESYSTEM
    return std::filesystem::path{filename}.extension().string();
#else
    const size_t name = filename.find_last_of("/\\");
    const size_t dot = filename.find_last_of('.');
    const bool has_extension =
        dot != std::string::npos &&
        (name == std::string::npos ? dot != 0 : dot > name + 1);
    return has_extension ? filename.substr(dot) : std::string{};
#endif
}

namespace matplot::backend {
    bool gnuplot::consumes_gnuplot_commands() { return true; }

    gnuplot::gnuplot() {
        // 1st option: terminal in GNUTERM environment variable
        const std::string environment_terminal =
            detail::environment_variable("GNUTERM");
        if (!environment_terminal.empty()) {
            if (terminal_is_available(environment_terminal)) {
                terminal_ = environment_terminal;
            }
#if defined(_WIN32) || defined(_WIN64) || defined(__MINGW32__)
        } else if (terminal_is_available("wxt")) {
            // 2nd option: wxt on windows, even if not default
            terminal_ = "wxt";
#endif
        } else if (terminal_is_available("qt")) {
            // 3rd option: qt
            terminal_ = "qt";
        } else {
            // 4rd option: default terminal type
            terminal_ = default_terminal_type();
        }

        // Open the gnuplot pipe_
        int perr = 0;
        if (gnuplot_can_run()) {
            if constexpr (windows_should_persist_by_default) {
                perr = pipe_.open(gnuplot_command() + " --persist");
            } else {
                perr = pipe_.open(gnuplot_command());
            }
        }

        // Check if everything is OK
        if (perr != 0 || !pipe_.opened()) {
            std::cerr << "Opening the gnuplot failed: ";
            std::cerr << (perr != 0 ? pipe_.error()
                                    : "cannot run " + executable())
                      << std::endl;
            std::cerr << "Please install gnuplot 5.2.6+: http://www.gnuplot.info"
                << std::endl;
        }
        if constexpr (!allow_using_mouse) {
            run_command("unset mouse");
        }
    }

    gnuplot::~gnuplot() {
        if constexpr (dont_let_it_close_too_fast) {
            auto time_since_last_flush =
                std::chrono::high_resolution_clock::now() - last_flush_;
            if (time_since_last_flush < std::chrono::seconds(5)) {
                std::this_thread::sleep_for(std::chrono::seconds(5) -
                                            time_since_last_flush);
            }
        }
        flush_commands();
        run_command("exit");
        flush_commands();
    }

    bool gnuplot::is_interactive() { return output_.empty(); }

    const std::string &gnuplot::output() { return output_; }

    const std::string &gnuplot::output_format() { return terminal_; }

#ifdef STRING_VIEW_CONSTEXPR_BUG
#define SV_CONSTEXPR
#else
#define SV_CONSTEXPR constexpr
#endif

    bool gnuplot::output(const std::string &filename) {
        if (filename.empty()) {
            output_ = filename;
            terminal_ = default_terminal_type();
            return true;
        }

        // look at the extension
        const std::string ext = extension_of(filename);

        // check terminal for that extension
        SV_CONSTEXPR auto exts = extension_terminal();
        auto it = std::find_if(exts.begin(), exts.end(),
                               [&](const auto &e) { return e.first == ext; });

        // if there is a terminal
        if (it != exts.end()) {
            // terminal name is the file format
            return output(filename, std::string(it->second));
        } else {
            // set file format to dumb
            std::cerr << "No gnuplot terminal for " << ext << " files"
                      << std::endl;
            std::cerr << "Setting terminal to \"dumb\"" << std::endl;
            output(filename, "dumb");
            return false;
        }
    }

    bool gnuplot::output(const std::string &filename,
                         const std::string &format) {
        // If filename is empty - format should be interactive
        // We don't check extension_terminal because that's only
        // for non-interactive terminal
        if (filename.empty()) {
            output_ = filename;
            terminal_ = format;
            return true;
        }

        // Check if file format is valid
        SV_CONSTEXPR auto exts = extension_terminal();
        auto it = std::find_if(exts.begin(), exts.end(), [&](const auto &e) {
            return e.second == format;
        });

        if (it == exts.end()) {
            std::cerr << format << " format does not exist for gnuplot backend"
                      << std::endl;
            return false;
        }

        if (!pipe_.opened()) {
            // the constructor has already said that gnuplot is missing
            return false;
        }

        // Create the directory if it does not exist
#ifndef CXX_NO_FILESYSTEM
        namespace fs = std::filesystem;
        fs::path p{filename};
        if (!p.parent_path().empty() && !fs::exists(p.parent_path())) {
            std::error_code ec;
            fs::create_directories(p.parent_path(), ec);
            if (!fs::exists(p.parent_path())) {
                std::cerr << "Could not find or create " << p.parent_path()
                          << std::endl;
                return false;
            }
        }
#endif

        // Append extension if needed
        std::string path = filename;
        if (extension_of(filename).empty()) {
            path += it->first;
        }

        // Gnuplot only reports that it cannot write a file in its own output,
        // so open the file here. This does not change the content of a file
        // that exists.
        if (!std::ofstream(path, std::ios::app)) {
            std::cerr << "Could not write to " << path << std::endl;
            return false;
        }

        output_ = path;
        terminal_ = format;
        return true;
    }

    unsigned int gnuplot::width() { return position_[2]; }

    unsigned int gnuplot::height() { return position_[3]; }

    void gnuplot::width(unsigned int new_width) {
        position_[2] = new_width;
        if (terminal_has_position_option(terminal_)) {
            run_command("set terminal " + terminal_ + " position " +
                        num2str(position_[0]) + "," + num2str(position_[1]));
        }
        if (terminal_ == "dumb") {
            run_command("set terminal dumb " + num2str(position_[2]) + " " +
                        num2str(position_[3]));
        } else {
            if (terminal_has_size_option(terminal_)) {
                run_command("set terminal " + terminal_ + " size " +
                            num2str(position_[2]) + "," +
                            num2str(position_[3]));
            }
        }
    }

    void gnuplot::height(unsigned int new_height) {
        position_[3] = new_height;
        if (terminal_has_position_option(terminal_)) {
            run_command("set terminal " + terminal_ + " position " +
                        num2str(position_[0]) + "," + num2str(position_[1]));
        }
        if (terminal_ == "dumb") {
            run_command("set terminal dumb " + num2str(position_[2]) + " " +
                        num2str(position_[3]));
        } else {
            if (terminal_has_size_option(terminal_)) {
                run_command("set terminal " + terminal_ + " size " +
                            num2str(position_[2]) + "," +
                            num2str(position_[3]));
            }
        }
    }

    unsigned int gnuplot::position_x() { return position_[0]; }

    unsigned int gnuplot::position_y() { return position_[1]; }

    void gnuplot::position_x(unsigned int new_position_x) {
        position_[0] = new_position_x;
        if (terminal_has_position_option(terminal_)) {
            run_command("set terminal " + terminal_ + " position " +
                        num2str(position_[0]) + "," + num2str(position_[1]));
        }
        if (terminal_has_size_option(terminal_)) {
            run_command("set terminal " + terminal_ + " size " +
                        num2str(position_[2]) + "," + num2str(position_[3]));
        }
    }

    void gnuplot::position_y(unsigned int new_position_y) {
        position_[1] = new_position_y;
        if (terminal_has_position_option(terminal_)) {
            run_command("set terminal " + terminal_ + " position " +
                        num2str(position_[0]) + "," + num2str(position_[1]));
        }
        if (terminal_has_size_option(terminal_)) {
            run_command("set terminal " + terminal_ + " size " +
                        num2str(position_[2]) + "," + num2str(position_[3]));
        }
    }

    bool gnuplot::new_frame() {
        // always accept starting a new frame
        return true;
    }

    bool gnuplot::render_data() { return flush_commands(); }

    bool gnuplot::flush_commands() {
        if constexpr (dont_let_it_close_too_fast) {
            last_flush_ = std::chrono::high_resolution_clock::now();
        }
        pipe_.flush("\n");
        bytes_in_pipe_ = 0;
        if constexpr (trace_commands) {
            std::cout << "\n\n\n\n" << std::endl;
        }
        return pipe_.opened();
    }

    bool gnuplot::supports_fonts() {
        return terminal_has_font_option(terminal_);
    }

    bool gnuplot::has_datablock(std::string_view command) {
        command.remove_prefix(
            std::min(command.find_first_not_of(' '), command.size()));
        const size_t name_end = command.find(" << ");
        if (command.empty() || command.front() != '$' ||
            name_end == std::string_view::npos ||
            command.substr(0, name_end).find('\n') != std::string_view::npos) {
            return false;
        }
        // gnuplot keeps its datablocks, so the same data goes only once
        const std::pair<size_t, size_t> content = {
            command.size(), std::hash<std::string_view>{}(command)};
        const auto [block, is_new] = datablocks_.try_emplace(
            std::string(command.substr(0, name_end)), content);
        if (!is_new && block->second == content) {
            return true;
        }
        block->second = content;
        return false;
    }

    void gnuplot::run_command(const std::string &command) {
        if (!pipe_.opened() || has_datablock(command)) {
            return;
        }
        size_t pipe_capacity = gnuplot_pipe_capacity(pipe_.file());
        // the command and its end of line
        const size_t command_bytes = command.size() + 1;
        if (command_bytes + 1 + bytes_in_pipe_ > pipe_capacity) {
            flush_commands();
        }
        if (!command.empty()) {
            pipe_.write(command);
        }
        // proc_write(&pipe_, "; ");
        pipe_.write("\n");
        bytes_in_pipe_ += command_bytes;
        // On Windows, Gnuplot 5.4 breaks the line that comes after these
        // commands, such as "se" and "t output", so this line is empty
        if (command.rfind("set terminal", 0) == 0 ||
            command.rfind("set output", 0) == 0) {
            pipe_.write("\n");
            ++bytes_in_pipe_;
        }
        if constexpr (trace_commands) {
            std::cout << command << std::endl;
        }
    }

    void gnuplot::include_comment(const std::string &comment) {
        if (include_comments_) {
            run_command("# " + comment);
        }
    }

    /** returns the next word in text after prefix terminated with white space.
    */
    static std::string_view word_after(std::string_view text, std::string_view prefix)
    {
        auto res = text.substr(0,0);
        if (auto b = text.find(prefix); b != std::string_view::npos) {
            b += prefix.length();
            while (b < text.length() && std::isspace(text[b]))
                ++b; // skip white space before word
            auto e = b;
            while (e < text.length() && !std::isspace(text[e]))
                ++e; // scan until white space or end
            res = text.substr(b, e-b);
        }
        return res;
    }

    const std::string &gnuplot::executable() {
        return current_gnuplot().executable;
    }

    void gnuplot::executable(const std::string &path) {
        current_gnuplot() =
            path.empty() ? find_gnuplot() : read_gnuplot_info(path);
    }

    std::string gnuplot::default_terminal_type() {
        std::string &terminal_type = current_gnuplot().default_terminal;
        const bool dont_know_term_type = terminal_type.empty();
        if (dont_know_term_type) {
            const std::string output =
                output_of_gnuplot(executable(), "-e \"show terminal\"");
            terminal_type = word_after(output, "terminal type is ");
            const bool still_dont_know_term_type = terminal_type.empty();
            if (still_dont_know_term_type) {
                terminal_type = "qt";
            }
        }
        return terminal_type;
    }

    bool gnuplot::terminal_is_available(std::string_view term) {
        if (term.empty()) {
            // gnuplot would list its terminals and wait for a key
            return false;
        }
        // Other output, such as a warning of the shell, does not matter. The
        // text to find is in two parts because the output of an error repeats
        // the commands.
        const std::string msg = output_of_gnuplot(
            executable(), "-e \"set terminal " + std::string{term} +
                              "; print 'terminal_is_'.'available'\"");
        return msg.find("terminal_is_available") != std::string::npos &&
               msg.find("unknown or ambiguous terminal") == std::string::npos;
    }

    template <typename T>
    void convert_to(std::string_view text, T& value) {
        // std::from_chars is not available in GCC 7
        value = static_cast<T>(
            std::strtol(std::string{text}.c_str(), nullptr, 10));
    }

    std::tuple<int, int, int> gnuplot::gnuplot_version() {
        constexpr auto version_zero = std::make_tuple(0, 0, 0);
        auto &version = current_gnuplot().version;
        if (version == version_zero) { // unknown version
            const std::string_view version_str = gnuplot_version_text();
            // gnuplot version_str example: "gnuplot 5.2 patchlevel 6"
            const auto major_minor = word_after(version_str, "gnuplot"); // "5.2"
            const auto minor = word_after(major_minor, "."); // "2"
            const auto patch = word_after(version_str, "patchlevel"); // "6"
            if (!major_minor.empty() && !minor.empty() && !patch.empty()) {
                convert_to(major_minor, std::get<0>(version));
                convert_to(minor, std::get<1>(version));
                convert_to(patch, std::get<2>(version));
            }
            if (version == version_zero) // still unknown
                version = {5, 2, 6}; // assume by convention
        }
        return version;
    }

    bool gnuplot::gnuplot_includes_legends() {
        return gnuplot_version() >= std::make_tuple(5, 2, 6);
    }
    bool gnuplot::gnuplot_has_wall_option() {
        return gnuplot_version() >= std::make_tuple(5, 5, 0);
    }
    bool gnuplot::gnuplot_supports_keyentry() {
        return gnuplot_version() >= std::make_tuple(5, 2, 6);
    }

    bool gnuplot::terminal_has_title_option(const std::string &t) {
        SV_CONSTEXPR std::string_view whitelist[] = {
            "qt", "aqua", "caca", "canvas", "windows", "wxt", "x11"};
        return std::find(std::begin(whitelist), std::end(whitelist), t) !=
               std::end(whitelist);
    }

    bool gnuplot::terminal_has_size_option(const std::string &t) {
        // Terminals that have the size option *in the way we expect it to work*
        // This includes only the size option with {width, height} and not
        // the size option for cropping or scaling
        SV_CONSTEXPR std::string_view whitelist[] = {
            "qt",       "aqua",    "caca", "canvas", "eepic",    "emf",
            "gif",      "jpeg",    "pbm",  "png",    "pngcairo", "sixelgd",
            "tkcanvas", "windows", "wxt",  "svg"};
        return std::find(std::begin(whitelist), std::end(whitelist), t) !=
               std::end(whitelist);
    }

    bool gnuplot::terminal_has_position_option(const std::string &t) {
        SV_CONSTEXPR std::string_view whitelist[] = {"qt", "windows", "wxt"};
        return std::find(std::begin(whitelist), std::end(whitelist), t) !=
               std::end(whitelist);
    }

    bool gnuplot::terminal_has_enhanced_option(const std::string &t) {
        SV_CONSTEXPR std::string_view whitelist[] = {
            "canvas",     "postscript", "qt",       "aqua",     "caca",
            "canvas",     "dumb",       "emf",      "enhanced", "jpeg",
            "pdf",        "pdfcairo",   "pm",       "png",      "pngcairo",
            "postscript", "sixelgd",    "tkcanvas", "windows",  "wxt",
            "x11",        "ext",        "wxt"};
        return std::find(std::begin(whitelist), std::end(whitelist), t) !=
               std::end(whitelist);
    }

    bool gnuplot::terminal_has_color_option(const std::string &t) {
        SV_CONSTEXPR std::string_view whitelist[] = {
            "postscript", "aifm",     "caca",     "cairolatex", "context",
            "corel",      "eepic",    "emf",      "epscairo",   "epslatex",
            "fig",        "lua tikz", "mif",      "mp",         "pbm",
            "pdf",        "pdfcairo", "pngcairo", "postscript", "pslatex",
            "pstex",      "tgif",     "windows"};
        return std::find(std::begin(whitelist), std::end(whitelist), t) !=
               std::end(whitelist);
    }

    bool gnuplot::terminal_has_font_option(const std::string &t) {
        // This includes terminals that don't have the font option
        // and terminals for which we want to use only the default fonts
        // We prefer a blacklist because it's better to get a warning
        // in a false positive than remove the fonts in a false negative.
        SV_CONSTEXPR std::string_view blacklist[] = {
            "dxf",     "eepic",   "emtex",   "hpgl",     "latex",
            "mf",      "pcl5",    "pslatex", "pstex",    "pstricks",
            "qms",     "tek40xx", "tek410x", "texdraw",  "tkcanvas",
            "vttek",   "xterm",   "jpeg",    "dumb",     "tpic",
            "sixelgd", "png",     "lua",     "jpeg",     "epslatex",
            "canvas",  "dumb",    "dxy800a", "emxvga",   "cgi",
            "gif",     "gpic",    "grass",   "hp2623a",  "hp2648",
            "hp500c",  "hpgl",    "pcl5",    "hpljii",   "hppj",
            "imagen",  "linux",   "lua",     "lua tikz", "mf",
            "mif",     "mp",      "pbm",     "pm",       "qms",
            "regis",   "svga",    "texdraw", "tikz",     "tpic",
            "vgagl",   "vws"};
        return std::find(std::begin(blacklist), std::end(blacklist), t) ==
               std::end(blacklist);
    }

} // namespace matplot::backend
