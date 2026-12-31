// The code of docs/src/reference/research/cpp-for-scientific-computing.md
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <variant>
#include <vector>

void modern_cpp() {
    // --8<-- [start:modern]
    constexpr double pi = 3.14159265358979;
    std::map<std::string, double> radius = {{"small", 1.0}, {"large", 3.0}};
    auto area = [](double r) { return pi * r * r; };
    for (const auto &[name, r] : radius) {
        std::cout << name << ": " << area(r) << '\n';
    }
    std::variant<double, std::string> cell = 2.5;
    auto samples = std::make_unique<std::vector<double>>(1000);
    // --8<-- [end:modern]
}

void iterative_heuristic() {
    // --8<-- [start:heuristic]
    auto cost = [](double x) { return (x - 2) * (x - 2) + std::sin(5 * x); };
    std::mt19937 generator(42);
    std::normal_distribution<double> step(0.0, 0.1);
    double best = 10.0;
    for (int i = 0; i < 1'000'000; ++i) {
        double candidate = best + step(generator);
        if (cost(candidate) < cost(best)) {
            best = candidate;
        }
    }
    // --8<-- [end:heuristic]
    std::cout << best << '\n';
}

void data_structures() {
    // --8<-- [start:structures]
    // The next event of a simulation is always at the top
    using event = std::pair<double, std::string>;
    std::priority_queue<event, std::vector<event>, std::greater<>> events;
    events.push({2.5, "departure"});
    events.push({1.0, "arrival"});
    while (!events.empty()) {
        auto [time, name] = events.top();
        events.pop();
        std::cout << time << ": " << name << '\n';
    }
    // --8<-- [end:structures]
}

int main() {
    modern_cpp();
    iterative_heuristic();
    data_structures();
}
