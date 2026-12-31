#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

int failures = 0;

void check(bool ok, const std::string &name, const std::string &result = "") {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << result << "\n";
    }
}

std::string values(const std::vector<double> &v) {
    std::string text;
    for (double x : v) {
        text += std::to_string(x) + " ";
    }
    return text;
}

void check_iota(const std::string &name, const std::vector<double> &got,
                const std::vector<double> &expected) {
    check(got == expected, name, values(got));
}

int main() {
    try {
        // The interval of a lower bound after the upper bound has no values,
        // and it does not ask for the memory of an interval of a size the
        // bounds cannot describe
        check_iota("iota(1, 0)", matplot::iota(1., 0.), {});
        check_iota("iota(0, -1)", matplot::iota(0., -1.), {});
        check_iota("iota(0, -1, -3)", matplot::iota(0., -1., -3.), {});
        check_iota("iota(1, 1)", matplot::iota(1., 1.), {1.});
        check_iota("iota(0, 3)", matplot::iota(0., 3.), {0., 1., 2., 3.});
        check_iota("iota(0, 0.5, 2)", matplot::iota(0., 0.5, 2.),
                   {0., 0.5, 1., 1.5, 2.});
    } catch (const std::exception &error) {
        check(false, "iota of an interval with no values", error.what());
    }
    return failures;
}
