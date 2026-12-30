// The code of docs/src/user/common-scenarios/finance.md
#include "random_numbers.h"
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:data]
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>

using namespace matplot;
using std::string;
using std::vector;

constexpr size_t n_funds = 4;
constexpr size_t n_months = 120;

// The part of the money in each fund. The four parts add up to 1
using weights = std::array<double, n_funds>;
// What each fund returned in one month, 0.01 for 1%
using month_returns = std::array<double, n_funds>;

const std::array<string, n_funds> fund_names = {"Bonds", "Property", "Stocks",
                                                "Tech"};

// Ten years of monthly returns of four made-up funds
vector<month_returns> load_history(std::uint64_t seed) {
    // What the funds do on average, per year, and how much they swing
    const month_returns mean_of_year = {0.03, 0.06, 0.08, 0.11};
    const month_returns deviation_of_year = {0.05, 0.11, 0.16, 0.26};
    // Funds that tend to go up and down together
    const std::array<month_returns, n_funds> correlation = {
        {{1.0, 0.2, 0.0, -0.1},
         {0.2, 1.0, 0.5, 0.4},
         {0.0, 0.5, 1.0, 0.75},
         {-0.1, 0.4, 0.75, 1.0}}};

    // Cholesky factor, to make correlated numbers from independent ones
    std::array<month_returns, n_funds> factor{};
    for (size_t i = 0; i < n_funds; ++i) {
        for (size_t j = 0; j <= i; ++j) {
            double rest = correlation[i][j];
            for (size_t k = 0; k < j; ++k) {
                rest -= factor[i][k] * factor[j][k];
            }
            factor[i][j] = i == j ? std::sqrt(rest) : rest / factor[j][j];
        }
    }

    random_numbers numbers(seed);
    vector<month_returns> history(n_months);
    for (month_returns &month : history) {
        month_returns shock{};
        for (double &s : shock) {
            s = numbers.normal();
        }
        for (size_t i = 0; i < n_funds; ++i) {
            double together = 0.;
            for (size_t j = 0; j <= i; ++j) {
                together += factor[i][j] * shock[j];
            }
            month[i] = mean_of_year[i] / 12. +
                       deviation_of_year[i] / std::sqrt(12.) * together;
        }
    }
    return history;
}
// --8<-- [end:data]

// --8<-- [start:measure]
// The mean return of each fund in a month, and how the funds move together
struct statistics {
    month_returns mean{};
    std::array<month_returns, n_funds> covariance{};
};

// The statistics of the months in [first, last)
statistics measure(const vector<month_returns> &history, size_t first,
                   size_t last) {
    statistics s;
    const double count = static_cast<double>(last - first);
    for (size_t m = first; m < last; ++m) {
        for (size_t i = 0; i < n_funds; ++i) {
            s.mean[i] += history[m][i] / count;
        }
    }
    for (size_t m = first; m < last; ++m) {
        for (size_t i = 0; i < n_funds; ++i) {
            for (size_t j = 0; j < n_funds; ++j) {
                s.covariance[i][j] += (history[m][i] - s.mean[i]) *
                                      (history[m][j] - s.mean[j]) /
                                      (count - 1.);
            }
        }
    }
    return s;
}

// A mix of the funds, with its return and volatility per year
struct portfolio {
    weights part{};
    double yearly_return{0.};
    double volatility{0.};
    // Return for each unit of volatility
    double ratio() const { return yearly_return / volatility; }
};

portfolio evaluate(const statistics &s, const weights &part) {
    portfolio p;
    p.part = part;
    double variance = 0.;
    for (size_t i = 0; i < n_funds; ++i) {
        p.yearly_return += 12. * part[i] * s.mean[i];
        for (size_t j = 0; j < n_funds; ++j) {
            variance += part[i] * part[j] * s.covariance[i][j];
        }
    }
    p.volatility = std::sqrt(12. * variance);
    return p;
}
// --8<-- [end:measure]

// --8<-- [start:portfolios]
// Each fund alone, and then random mixes of the four
vector<portfolio> random_portfolios(const statistics &s, size_t count) {
    vector<portfolio> result;
    for (size_t i = 0; i < n_funds; ++i) {
        weights alone{};
        alone[i] = 1.;
        result.push_back(evaluate(s, alone));
    }
    random_numbers numbers(1);
    while (result.size() < count) {
        weights part{};
        double total = 0.;
        for (double &w : part) {
            // The cube gives many mixes with almost nothing of some fund
            w = std::pow(-std::log(numbers.uniform()), 3.);
            total += w;
        }
        for (double &w : part) {
            w /= total;
        }
        result.push_back(evaluate(s, part));
    }
    return result;
}

// --8<-- [end:portfolios]

// --8<-- [start:pareto]
// One portfolio beats another with at least as much return and no more
// volatility, when it is better in one of the two. The front has the
// portfolios that no other one beats, from the least to the most volatile
vector<portfolio> pareto_front(vector<portfolio> all) {
    std::sort(all.begin(), all.end(),
              [](const portfolio &a, const portfolio &b) {
                  return a.volatility < b.volatility ||
                         (a.volatility == b.volatility &&
                          a.yearly_return > b.yearly_return);
              });
    vector<portfolio> front;
    for (const portfolio &p : all) {
        // Going to more volatility is only worth it for more return
        if (front.empty() || p.yearly_return > front.back().yearly_return) {
            front.push_back(p);
        }
    }
    return front;
}

// --8<-- [end:pareto]

// --8<-- [start:mixes]
// A mix of two good portfolios is often good too: add mixes of portfolios of
// the front, and the front fills up
void add_mixes(const statistics &s, vector<portfolio> &all) {
    random_numbers numbers(2);
    for (int round = 0; round < 3; ++round) {
        const auto front = pareto_front(all);
        auto pick = [&]() {
            const double i =
                numbers.uniform() * static_cast<double>(front.size() - 1);
            return front[static_cast<size_t>(std::round(i))].part;
        };
        for (int i = 0; i < 20000; ++i) {
            const weights a = pick();
            const weights b = pick();
            const double t = numbers.uniform();
            weights part{};
            for (size_t k = 0; k < n_funds; ++k) {
                part[k] = t * a[k] + (1. - t) * b[k];
            }
            all.push_back(evaluate(s, part));
        }
    }
}

// The front of the funds in some months
vector<portfolio> front_of(const statistics &s) {
    vector<portfolio> all = random_portfolios(s, 50000);
    add_mixes(s, all);
    return pareto_front(all);
}

// The portfolio of the front with the most return for its volatility
portfolio best_ratio(const vector<portfolio> &front) {
    return *std::max_element(front.begin(), front.end(),
                             [](const portfolio &a, const portfolio &b) {
                                 return a.ratio() < b.ratio();
                             });
}
// --8<-- [end:mixes]

// --8<-- [start:drawing]
// The front has thousands of portfolios: to draw it, one for each 0.1% of
// volatility is enough
vector<portfolio> thin(const vector<portfolio> &front) {
    vector<portfolio> result = {front.front()};
    for (const portfolio &p : front) {
        if (p.volatility - result.back().volatility >= 0.001) {
            result.push_back(p);
        }
    }
    result.push_back(front.back());
    return result;
}

// Colors are {transparency, red, green, blue}
const std::array<std::array<float, 4>, n_funds> fund_colors = {
    {{0.f, 0.00f, 0.45f, 0.70f},
     {0.f, 0.00f, 0.62f, 0.45f},
     {0.f, 0.90f, 0.62f, 0.00f},
     {0.f, 0.80f, 0.27f, 0.20f}}};

// --8<-- [end:drawing]

// --8<-- [start:growth]
void plot_growth(axes_handle ax, const vector<month_returns> &history) {
    const vector<double> years = linspace(0., 10., n_months + 1);
    for (size_t i = 0; i < n_funds; ++i) {
        vector<double> value = {100.};
        for (const month_returns &month : history) {
            value.push_back(value.back() * (1. + month[i]));
        }
        auto value_line = ax->plot(years, value);
        value_line->color(fund_colors[i]).line_width(2);
        ax->hold(true);
    }
    ax->xlabel("Years");
    ax->ylabel("Value of 100 put in at the start");
    auto key = matplot::legend(
        ax, vector<string>(fund_names.begin(), fund_names.end()));
    key->location(legend::general_alignment::topleft);
}
// --8<-- [end:growth]

// --8<-- [start:swings]
// The return of one fund in each month, in percent
void plot_swings(axes_handle ax, const vector<month_returns> &history,
                 size_t fund) {
    vector<double> month, percent;
    for (size_t m = 0; m < history.size(); ++m) {
        month.push_back(static_cast<double>(m + 1));
        percent.push_back(100. * history[m][fund]);
    }
    auto bars = ax->bar(month, percent);
    bars->face_color(fund_colors[fund]);
    bars->edge_color(fund_colors[fund]);
    // The same limits for every fund, so that the swings compare
    ax->xlim({0, 121});
    ax->ylim({-20, 30});
    ax->ylabel("Return (%)");
    ax->title(fund_names[fund]);
}
// --8<-- [end:swings]

// --8<-- [start:helpers]
// Volatility and return in percent, as the two vectors of a plot
std::array<vector<double>, 2> in_percent(const vector<portfolio> &portfolios) {
    std::array<vector<double>, 2> xy;
    for (const portfolio &p : portfolios) {
        xy[0].push_back(100. * p.volatility);
        xy[1].push_back(100. * p.yearly_return);
    }
    return xy;
}

// One marker, with a text next to it
line_handle mark(axes_handle ax, const portfolio &p, const char *marker,
                 const std::array<float, 4> &color, const string &label,
                 double dx, double dy) {
    const double x = 100. * p.volatility;
    const double y = 100. * p.yearly_return;
    auto point = ax->plot(vector<double>{x}, vector<double>{y}, marker);
    point->color(color).marker_face_color(color).marker_size(11);
    ax->text(x + dx, y + dy, label);
    return point;
}

// --8<-- [end:helpers]

// --8<-- [start:front]
void plot_front(axes_handle ax, const vector<portfolio> &all,
                const vector<portfolio> &front) {
    // Draw one portfolio in 40: all of them would make a solid blot
    vector<portfolio> some;
    for (size_t i = n_funds; i < 50000; i += 40) {
        some.push_back(all[i]);
    }
    const auto [cloud_x, cloud_y] = in_percent(some);
    auto cloud = ax->plot(cloud_x, cloud_y, ".");
    cloud->color({0.f, 0.65f, 0.65f, 0.65f}).marker_size(5);
    ax->hold(true);

    const auto [front_x, front_y] = in_percent(thin(front));
    auto front_line = ax->plot(front_x, front_y);
    front_line->color("black").line_width(3);

    // Each fund alone, in its color
    for (size_t i = 0; i < n_funds; ++i) {
        // The front passes over Property, so its name goes higher up
        const bool under_front = fund_names[i] == "Property";
        mark(ax, all[i], "o", fund_colors[i], fund_names[i],
             under_front ? -3. : 0.5, under_front ? 1. : -0.3);
    }
    // Two portfolios of the front
    mark(ax, front.front(), "s", {0.f, 0.f, 0.f, 0.f}, "Least volatile", 0.4,
         -0.4);
    mark(ax, best_ratio(front), "d", {0.f, 0.f, 0.f, 0.f}, "Best ratio", -3.0,
         0.5);

    ax->xlim({0, 30});
    ax->ylim({0, 17});
    ax->xlabel("Volatility per year (%)");
    ax->ylabel("Return per year (%)");
    auto key = matplot::legend(
        ax, vector<string>{"Random portfolios", "Pareto front"});
    key->location(legend::general_alignment::bottomright);
}
// --8<-- [end:front]

// --8<-- [start:weights]
void plot_weights(axes_handle ax, const vector<portfolio> &front) {
    const vector<portfolio> drawn = thin(front);
    const vector<double> volatility = in_percent(drawn)[0];
    // One row for each fund, stacked to 100%
    vector<vector<double>> percent(n_funds);
    for (const portfolio &p : drawn) {
        for (size_t i = 0; i < n_funds; ++i) {
            percent[i].push_back(100. * p.part[i]);
        }
    }
    auto areas = ax->area(volatility, percent);
    for (size_t i = 0; i < n_funds; ++i) {
        // The handles come back in the reverse order of the rows
        auto &filled = areas[n_funds - 1 - i];
        filled->face_color(fund_colors[i]);
        filled->color(fund_colors[i]);
        filled->plot_base_line(false);
    }
    // The names, on their bands. The band of Stocks is too thin for one
    ax->text(6.3, 22., "Bonds")->color("white");
    ax->text(12.8, 34., "Property")->color("white");
    ax->text(19., 65., "Tech")->color("white");
    ax->text(2.5, 95., "Stocks");
    ax->xlim({0, 30});
    ax->ylim({0, 100});
    ax->xlabel("Volatility per year (%)");
    ax->ylabel("Part of the money (%)");
}
// --8<-- [end:weights]

// --8<-- [start:later]
// The front of the first five years, and what the same mixes did in the next
void plot_later(axes_handle ax, const vector<month_returns> &history) {
    const statistics past = measure(history, 0, 60);
    const statistics next = measure(history, 60, 120);
    const auto promised = front_of(past);
    vector<portfolio> got;
    for (const portfolio &p : thin(promised)) {
        got.push_back(evaluate(next, p.part));
    }

    const auto [promised_x, promised_y] = in_percent(thin(promised));
    auto promised_line = ax->plot(promised_x, promised_y);
    promised_line->color("black").line_width(3);
    ax->hold(true);
    const auto [got_x, got_y] = in_percent(got);
    auto got_line = ax->plot(got_x, got_y, "--");
    got_line->color("red").line_width(2);

    const std::array<float, 4> black = {0.f, 0.f, 0.f, 0.f};
    const std::array<float, 4> red = {0.f, 0.80f, 0.f, 0.f};
    mark(ax, best_ratio(promised), "d", black, "Best ratio", -3.0, 0.9);
    mark(ax, evaluate(next, best_ratio(promised).part), "d", red,
         "The same mix later", 0.5, -0.9);

    ax->xlim({0, 30});
    ax->ylim({0, 25});
    ax->xlabel("Volatility per year (%)");
    ax->ylabel("Return per year (%)");
    auto key =
        matplot::legend(ax, vector<string>{"Front of years 1 to 5",
                                           "The same mixes in years 6 to 10"});
    key->location(legend::general_alignment::topleft);
}
// --8<-- [end:later]

// --8<-- [start:figure]
void plot_overview(figure_handle f, const vector<portfolio> &all,
                   const vector<portfolio> &front) {
    auto trade_off = f->add_axes({0.09f, 0.40f, 0.87f, 0.555f});
    plot_front(trade_off, all, front);
    trade_off->title("Return against volatility");
    // The panel below has the same axis
    trade_off->xlabel("");

    auto mixes = f->add_axes({0.09f, 0.07f, 0.87f, 0.25f});
    plot_weights(mixes, front);
    mixes->title("What is in the portfolios of the front");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_finance(std::uint64_t seed) {
    const auto history = load_history(seed);
    const statistics ten_years = measure(history, 0, n_months);
    auto all = random_portfolios(ten_years, 50000);
    add_mixes(ten_years, all);
    const auto front = pareto_front(all);

    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 800);
    plot_overview(f, all, front);
    f->save("finance.svg");
    // --8<-- [end:save]

    auto step = [&](auto plot_step, unsigned height, const char *file) {
        auto g = figure(true);
        g->size(800, height);
        plot_step(g);
        for (const auto &ax : g->children()) {
            ax->font_size(12);
        }
        g->save(file);
    };
    auto one = [](figure_handle g) {
        return g->add_axes({0.09f, 0.12f, 0.87f, 0.83f});
    };
    step([&](figure_handle g) { plot_growth(one(g), history); }, 420,
         "finance-growth.svg");
    step(
        [&](figure_handle g) {
            auto calm = g->add_axes({0.09f, 0.585f, 0.87f, 0.34f});
            plot_swings(calm, history, 0);
            auto wild = g->add_axes({0.09f, 0.11f, 0.87f, 0.34f});
            plot_swings(wild, history, 3);
            wild->xlabel("Month");
        },
        440, "finance-swings.svg");
    step([&](figure_handle g) { plot_front(one(g), all, front); }, 500,
         "finance-front.svg");
    step([&](figure_handle g) { plot_weights(one(g), front); }, 360,
         "finance-weights.svg");
    step([&](figure_handle g) { plot_later(one(g), history); }, 500,
         "finance-later.svg");
}

// Whether the front is right: no portfolio beats one of the front, and each
// portfolio left out is matched or beaten by one of the front
bool check_front(const vector<portfolio> &all, const vector<portfolio> &front) {
    for (const portfolio &p : all) {
        // The last portfolio of the front with no more volatility than p
        auto next = std::upper_bound(
            front.begin(), front.end(), p.volatility,
            [](double v, const portfolio &f) { return v < f.volatility; });
        if (next == front.begin() ||
            std::prev(next)->yearly_return < p.yearly_return) {
            return false;
        }
    }
    for (size_t i = 1; i < front.size(); ++i) {
        if (front[i].volatility <= front[i - 1].volatility ||
            front[i].yearly_return <= front[i - 1].yearly_return) {
            return false;
        }
    }
    return true;
}

// What the best ratio of five years gives in the next five, on average over
// many other histories of the same funds
void check_other_histories(std::uint64_t count) {
    double promised_return = 0., promised_volatility = 0.;
    double later_return = 0., later_volatility = 0.;
    std::uint64_t lower_return = 0;
    for (std::uint64_t seed = 1; seed <= count; ++seed) {
        const auto history = load_history(seed);
        const auto past = measure(history, 0, 60);
        const auto front = pareto_front(random_portfolios(past, 3000));
        const portfolio promised = best_ratio(front);
        const portfolio later =
            evaluate(measure(history, 60, 120), promised.part);
        promised_return += promised.yearly_return;
        promised_volatility += promised.volatility;
        later_return += later.yearly_return;
        later_volatility += later.volatility;
        lower_return += later.yearly_return < promised.yearly_return;
    }
    const double n = static_cast<double>(count);
    std::cout << "Over " << count << " histories: promised "
              << 100. * promised_return / n << "% at "
              << 100. * promised_volatility / n << "%, later "
              << 100. * later_return / n << "% at "
              << 100. * later_volatility / n << "%, less return in "
              << lower_return << "\n";
}

int main() {
    const auto history = load_history(19);
    const statistics ten_years = measure(history, 0, n_months);
    auto all = random_portfolios(ten_years, 50000);
    add_mixes(ten_years, all);
    const auto front = pareto_front(all);
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_overview(f, all, front);
    plot_growth(f->add_subplot(3, 1, 0), history);
    plot_swings(f->add_subplot(3, 1, 1), history, 0);
    plot_later(f->add_subplot(3, 1, 2), history);

    // What the page says about these numbers
    auto show = [](const string &name, const portfolio &p) {
        std::cout << name << ": return " << 100. * p.yearly_return
                  << "%, volatility " << 100. * p.volatility << "%, parts";
        for (size_t i = 0; i < n_funds; ++i) {
            std::cout << " " << fund_names[i] << " " << 100. * p.part[i];
        }
        std::cout << "\n";
    };
    for (size_t i = 0; i < n_funds; ++i) {
        show(fund_names[i], all[i]);
    }
    show("Least volatile", front.front());
    show("Best ratio", best_ratio(front));
    show("Equal parts", evaluate(ten_years, {0.25, 0.25, 0.25, 0.25}));
    check_other_histories(1000);
    return check_front(all, front) ? 0 : 1;
}
