#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

// Pictures of the gallery examples for the documentation.
//
// The headless backend draws the figure of an example to example.svg instead of
// a window. This program runs the examples that have no picture yet, moves the
// file of the figure to
// docs/src/user/examples/<example>.svg, and writes its thumbnail with
// rsvg-convert. An example that has a picture is not run and a picture that
// exists is not changed, so pictures of the examples we add can be made
// without disturbing the pictures of the others.
//
// Configure and build a directory with the examples, then run this program
// from the root of the repository:
//
//     cmake --preset debug
//     cmake --build build/debug --parallel 4
//     build/debug/utils/generate_examples/generate_examples
int main() {
    using namespace std;
    namespace fs = filesystem;

    const fs::path root_path = fs::current_path();

    // The programs of the gallery
    const fs::path source_examples_path = root_path / "examples" / "gallery";
    if (!fs::exists(source_examples_path)) {
        cerr << root_path << " has no examples/gallery directory" << endl;
        return 1;
    }

    // The documentation keeps the pictures next to the pages that show them
    const fs::path pictures_path = root_path / "docs" / "src" / "user" / "examples";

    // A build directory holds the programs of the gallery in the layout of the
    // source tree
    const auto build_directory = [&]() -> fs::path {
        vector<fs::path> candidates = {root_path / "cmake-build-debug",
                                       root_path / "build" / "debug",
                                       root_path / "build" / "release",
                                       root_path / "build" / "dist"};
        if (fs::exists(root_path / "build")) {
            for (const auto &entry : fs::directory_iterator(root_path / "build")) {
                candidates.push_back(entry.path());
            }
        }
        candidates.push_back(root_path / "build");
        for (const auto &candidate : candidates) {
            if (fs::exists(candidate / "examples" / "gallery")) {
                return candidate;
            }
        }
        return {};
    }();
    if (build_directory.empty()) {
        cerr << "No build directory holds the examples. Build them with "
                "MATPLOTPP_BUILD_EXAMPLES" << endl;
        return 1;
    }
    cout << "Build directory: " << build_directory.lexically_relative(root_path).string() << endl;

    // The programs the CMakeLists files of the gallery list
    vector<fs::path> programs;
    const regex example_command(R"(add_matplot_example\([^ ]+ ([^\) ]+\.cpp)\))");
    for (const auto &entry : fs::recursive_directory_iterator(source_examples_path)) {
        if (entry.path().filename().string() != "CMakeLists.txt") {
            continue;
        }
        ifstream cmake_file(entry.path());
        const string content((istreambuf_iterator<char>(cmake_file)), istreambuf_iterator<char>());
        for (sregex_iterator it(content.begin(), content.end(), example_command), end; it != end; ++it) {
            const fs::path program = entry.path().parent_path() / (*it)[1].str();
            if (fs::exists(program)) {
                programs.push_back(program);
            } else {
                cerr << "The CMakeLists lists a program with no source: "
                     << program.lexically_relative(root_path).string() << endl;
            }
        }
    }
    sort(programs.begin(), programs.end());

    // The programs take their backend from the environment
    const auto set_variable = [](const char *name, const char *value) {
#ifdef _WIN32
        _putenv_s(name, value);
#else
        setenv(name, value, 1);
#endif
    };
    set_variable("MATPLOT_BACKEND", "headless_gnuplot");
    set_variable("MATPLOT_HEADLESS_OUTPUT", "example.svg");

    // The images of the figures of a program: example.svg, example_2.svg, ...
    const auto figures_in = [](const fs::path &directory) {
        vector<fs::path> figures;
        for (const auto &entry : fs::directory_iterator(directory)) {
            const string stem = entry.path().stem().string();
            if (entry.path().extension() == ".svg" &&
                (stem == "example" || stem.rfind("example_", 0) == 0)) {
                figures.push_back(entry.path());
            }
        }
        return figures;
    };

    size_t made = 0;
    size_t kept = 0;
    bool failed = false;
    for (const fs::path &program : programs) {
        const fs::path relative = program.lexically_relative(source_examples_path);
        const fs::path picture = pictures_path / relative.parent_path() / relative.stem();
        const fs::path svg = picture.string() + ".svg";
        const fs::path png = picture.string() + ".png";
        const fs::path thumbnail = picture.string() + "_thumb.png";

        // A picture that exists is not changed
        if (fs::exists(svg) || fs::exists(png)) {
            ++kept;
            continue;
        }

        const fs::path program_in_build = build_directory / program.lexically_relative(root_path).parent_path() /
                                         ("example_" + relative.stem().string());
        if (!fs::exists(program_in_build)) {
            cerr << "The build directory has no " << program_in_build.filename().string()
                 << " for " << relative.string() << endl;
            failed = true;
            continue;
        }

        cout << relative.string() << " -> " << svg.lexically_relative(root_path).string() << flush;

        // The build copies the data files of an example next to its program
        const fs::path working_directory = program_in_build.parent_path();
        for (const fs::path &file : figures_in(working_directory)) {
            fs::remove(file);
        }
        const int status = system(("cd \"" + working_directory.string() + "\" && \"" +
                                   program_in_build.string() + "\"")
                                      .c_str());
        if (status != 0) {
            cerr << ": the program failed" << endl;
            failed = true;
            continue;
        }
        const vector<fs::path> figures = figures_in(working_directory);
        if (figures.empty()) {
            cerr << ": the program shows no figure" << endl;
            failed = true;
            continue;
        }
        // The documentation has the figure that the program showed last
        const fs::path produced =
            *max_element(figures.begin(), figures.end(), [](const fs::path &a, const fs::path &b) {
                return fs::last_write_time(a) < fs::last_write_time(b);
            });

        // The bitmaps are made first, so a failure leaves no picture behind and
        // the next run tries the example again
        fs::create_directories(svg.parent_path());
        const auto convert = [&](const string &options, const fs::path &output) {
            return system(("rsvg-convert " + options + "\"" + produced.string() + "\" -o \"" +
                           output.string() + "\"")
                              .c_str()) == 0;
        };
        if (!convert("-h 100 ", thumbnail) || !convert("", png)) {
            cerr << ": rsvg-convert, from librsvg, could not read the picture" << endl;
            fs::remove(thumbnail);
            fs::remove(png);
            failed = true;
            continue;
        }

        // An example whose vector picture is heavy is kept as a bitmap
        if (fs::file_size(produced) > 2 * fs::file_size(png)) {
            fs::remove(produced);
            cout << " (png)";
        } else {
            fs::copy_file(produced, svg);
            fs::remove(produced);
            fs::remove(png);
            cout << " (svg)";
        }
        cout << endl;

        ++made;
    }

    cout << made << " pictures made, " << kept << " kept" << endl;
    return failed ? 1 : 0;
}
