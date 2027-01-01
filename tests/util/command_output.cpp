// The output and the error output of a command, which the library reads to know
// the version and the terminals of gnuplot.

#include <iostream>
#include <matplot/util/common.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        return 1;
    }
    const std::string cmake = '"' + std::string{argv[1]} + '"';
    int failures = 0;
    const auto check = [&](const std::string &arguments,
                           const std::string &expected) {
        const std::string output =
            matplot::run_and_get_output(cmake + arguments);
        if (output.find(expected) == std::string::npos) {
            ++failures;
            std::cerr << arguments << " printed: " << output.substr(0, 200)
                      << "\n";
        }
    };
    check(" -E echo hello", "hello");
    // more than the buffer of a pipe
    const std::string word(500, 'x');
    std::string many;
    for (int i = 0; i < 12; ++i) {
        many += " " + word;
    }
    check(" -E echo" + many + " end", word + " end");
#ifdef _WIN32
    check(" -E no_such_command", "Usage");
#else
    check(" -E no_such_command 2>&1", "Usage");
#endif
    return failures;
}
