// The environment chooses the default backend. The argument is its name.

#include <iostream>
#include <matplot/matplot.h>
#include <string>
#include <typeinfo>

int main(int argc, char **argv) {
    using namespace matplot;
    if (argc != 2) {
        std::cerr << "usage: backend_choice <backend>\n";
        return 2;
    }
    const auto chosen = create_default_backend();
    const backend::backend_interface &b = *chosen;
    const std::string name = typeid(b) == typeid(backend::gnuplot) ? "gnuplot"
                             : typeid(b) == typeid(backend::headless_gnuplot)
                                 ? "headless_gnuplot"
                             : typeid(b) == typeid(backend::noop) ? "noop"
                                                                  : "other";
    if (name != argv[1]) {
        std::cerr << "expected " << argv[1] << ", got " << name << "\n";
        return 1;
    }
    return 0;
}
