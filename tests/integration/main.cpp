//
// Created by Alan Freitas on 05/10/20.
//
// A program that uses the installed library. The installation page shows it.

// --8<-- [start:program]
#include <matplot/matplot.h>

int main() {
    std::vector<double> x = {1, 2, 3, 4, 5};
    matplot::plot(x);
    matplot::show();
}
// --8<-- [end:program]
