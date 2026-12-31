#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <vector>

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

// A matrix can have rows of different sizes, or no rows
int main() {
    using matplot::vector_1d, matplot::vector_2d;
    const vector_2d long_first = {{1., 2., 3.}, {4.}, {}, {5., 6.}};
    const vector_2d short_first = {{}, {1.}, {2., 3., 4.}};
    const auto twice = [](double x) { return 2. * x; };
    const auto sum = [](double x, double y) { return x + y; };

    check(matplot::transform(long_first, twice) ==
              vector_2d{{2., 4., 6.}, {8.}, {}, {10., 12.}},
          "transform of a long first row");
    check(matplot::transform(short_first, twice) ==
              vector_2d{{}, {2.}, {4., 6., 8.}},
          "transform of a short first row");
    check(matplot::transform(long_first, short_first, sum) ==
              vector_2d{{}, {5.}, {}},
          "transform of two matrices");
    check(matplot::flatten(long_first) == vector_1d{1., 2., 3., 4., 5., 6.},
          "flatten of a long first row");
    check(matplot::flatten(short_first) == vector_1d{1., 2., 3., 4.},
          "flatten of a short first row");

    const vector_2d no_rows;
    check(matplot::transform(no_rows, twice).empty(), "transform of no rows");
    check(matplot::transform(no_rows, long_first, sum).empty(),
          "transform of no rows and a matrix");
    check(matplot::flatten(no_rows).empty(), "flatten of no rows");
    return failures;
}
