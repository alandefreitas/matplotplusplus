// The code of docs/src/reference/research/plotting-alternatives.md
#include <cmath>
#include <fstream>

void export_csv() {
    // --8<-- [start:csv]
    std::ofstream file("sine.csv");
    for (int i = 0; i < 100; ++i) {
        double x = i * 10.0 / 99;
        file << x << ',' << std::sin(x) << '\n';
    }
    // --8<-- [end:csv]
}

int main() {
    export_csv();
}
