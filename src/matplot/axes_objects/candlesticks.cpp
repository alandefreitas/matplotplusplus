#include <matplot/axes_objects/candlesticks.h>

#include <algorithm>
#include <cmath>
#include <matplot/core/axes_type.h>
#include <matplot/util/colors.h>
#include <matplot/util/common.h>
#include <sstream>
#include <stdexcept>

#include "internal.h"

namespace matplot {
    candlesticks::candlesticks(class axes_type *parent) : axes_object(parent) {}

    candlesticks::candlesticks(class axes_type *parent,
                               const std::vector<double> &open,
                               const std::vector<double> &high,
                               const std::vector<double> &low,
                               const std::vector<double> &close)
        : axes_object(parent), open_(open), high_(high), low_(low),
          close_(close) {
        if (high.size() != open.size() || low.size() != open.size() ||
            close.size() != open.size()) {
            throw std::invalid_argument(
                "candle needs the same number of open, high, low and close "
                "prices");
        }
        set_limits();
    }

    candlesticks::candlesticks(class axes_type *parent,
                               const std::vector<double> &x,
                               const std::vector<double> &open,
                               const std::vector<double> &high,
                               const std::vector<double> &low,
                               const std::vector<double> &close)
        : axes_object(parent), x_(x), open_(open), high_(high), low_(low),
          close_(close) {
        if (open.size() != x.size() || high.size() != x.size() ||
            low.size() != x.size() || close.size() != x.size()) {
            throw std::invalid_argument(
                "candle needs one open, high, low and close price for each x "
                "position");
        }
        set_limits();
    }

    void candlesticks::set_limits() {
        if (size() != 0 && internal::is_new_plot(*parent_)) {
            // some space between the candles and the axes
            const double space =
                absolute_width() / std::max<double>(body_width_, 1e-3) -
                absolute_width() / 2;
            parent_->x_axis().limits({xmin() - space, xmax() + space});
        }
    }

    std::string candlesticks::plot_string() {
        std::string res;
        const auto add = [&res](const std::string &element) {
            res += (res.empty() ? "" : ", ") + element;
        };
        if (!wick_data().empty()) {
            add(" '-' with vectors nohead linewidth " + num2str(line_width_) +
                " linecolor rgb '" + to_string(edge_color_) + "'");
        }
        for (const bool rising : {true, false}) {
            if (!body_data(rising).empty()) {
                const auto &color = rising ? rising_color_ : falling_color_;
                // the edge shows the candles whose open and close are equal
                add(" '-' with boxxyerror linewidth " + num2str(line_width_) +
                    internal::fill_style(color) + "border rgb '" +
                    to_string(edge_color_) + "' fillcolor '" +
                    to_string(color) + "'");
            }
        }
        return res;
    }

    std::string candlesticks::legend_string(std::string_view title) {
        return " keyentry with boxes" + internal::fill_style(rising_color_) +
               "border rgb '" + to_string(edge_color_) + "' fillcolor '" +
               to_string(rising_color_) + "' title \"" + escape(title) + "\"";
    }

    std::string candlesticks::data_string() {
        std::string res;
        for (const std::string &block :
             {wick_data(), body_data(true), body_data(false)}) {
            if (!block.empty()) {
                res += block + "    e\n";
            }
        }
        return res;
    }

    std::string candlesticks::wick_data() const {
        std::stringstream ss;
        ss.precision(15);
        for (size_t i = 0; i < size(); ++i) {
            if (is_drawn(i)) {
                ss << "    " << position(i) << " " << low_[i] << " 0 "
                   << high_[i] - low_[i] << "\n";
            }
        }
        return ss.str();
    }

    std::string candlesticks::body_data(bool rising) const {
        std::stringstream ss;
        ss.precision(15);
        const double half_width = absolute_width() / 2;
        for (size_t i = 0; i < size(); ++i) {
            if (is_drawn(i) && (close_[i] >= open_[i]) == rising) {
                const double x = position(i);
                ss << "    " << x << " " << open_[i] << " " << x - half_width
                   << " " << x + half_width << " "
                   << std::min(open_[i], close_[i]) << " "
                   << std::max(open_[i], close_[i]) << "\n";
            }
        }
        return ss.str();
    }

    size_t candlesticks::size() const {
        const size_t n =
            std::min({open_.size(), high_.size(), low_.size(), close_.size()});
        return x_.empty() ? n : std::min(n, x_.size());
    }

    double candlesticks::position(size_t i) const {
        return x_.empty() ? static_cast<double>(i + 1) : x_[i];
    }

    bool candlesticks::is_drawn(size_t i) const {
        return std::isfinite(position(i)) && std::isfinite(open_[i]) &&
               std::isfinite(high_[i]) && std::isfinite(low_[i]) &&
               std::isfinite(close_[i]);
    }

    double candlesticks::absolute_width() const {
        // the smallest distance between two candles, in any order
        std::vector<double> positions;
        for (size_t i = 0; i < size(); ++i) {
            if (std::isfinite(position(i))) {
                positions.emplace_back(position(i));
            }
        }
        std::sort(positions.begin(), positions.end());
        double distance = inf;
        for (size_t i = 1; i < positions.size(); ++i) {
            const double d = positions[i] - positions[i - 1];
            if (d > 0.) {
                distance = std::min(distance, d);
            }
        }
        return body_width_ * (std::isfinite(distance) ? distance : 1.);
    }

    bool candlesticks::requires_colormap() { return false; }

    double candlesticks::xmax() {
        double res = -inf;
        for (size_t i = 0; i < size(); ++i) {
            if (is_drawn(i)) {
                res = std::max(res, position(i));
            }
        }
        return std::isfinite(res) ? res + absolute_width() / 2
                                  : axes_object::xmax();
    }

    double candlesticks::xmin() {
        double res = inf;
        for (size_t i = 0; i < size(); ++i) {
            if (is_drawn(i)) {
                res = std::min(res, position(i));
            }
        }
        return std::isfinite(res) ? res - absolute_width() / 2
                                  : axes_object::xmin();
    }

    double candlesticks::ymax() {
        double res = -inf;
        for (size_t i = 0; i < size(); ++i) {
            if (is_drawn(i)) {
                res = std::max(res, high_[i]);
            }
        }
        return std::isfinite(res) ? res : axes_object::ymax();
    }

    double candlesticks::ymin() {
        double res = inf;
        for (size_t i = 0; i < size(); ++i) {
            if (is_drawn(i)) {
                res = std::min(res, low_[i]);
            }
        }
        return std::isfinite(res) ? res : axes_object::ymin();
    }

    enum axes_object::axes_category candlesticks::axes_category() {
        return axes_object::axes_category::two_dimensional;
    }

    const std::vector<double> &candlesticks::x() const { return x_; }

    class candlesticks &candlesticks::x(const std::vector<double> &x) {
        x_ = x;
        touch();
        return *this;
    }

    const std::vector<double> &candlesticks::open() const { return open_; }

    class candlesticks &candlesticks::open(const std::vector<double> &open) {
        open_ = open;
        touch();
        return *this;
    }

    const std::vector<double> &candlesticks::high() const { return high_; }

    class candlesticks &candlesticks::high(const std::vector<double> &high) {
        high_ = high;
        touch();
        return *this;
    }

    const std::vector<double> &candlesticks::low() const { return low_; }

    class candlesticks &candlesticks::low(const std::vector<double> &low) {
        low_ = low;
        touch();
        return *this;
    }

    const std::vector<double> &candlesticks::close() const { return close_; }

    class candlesticks &candlesticks::close(const std::vector<double> &close) {
        close_ = close;
        touch();
        return *this;
    }

    const color_array &candlesticks::rising_color() const {
        return rising_color_;
    }

    class candlesticks &
    candlesticks::rising_color(const color_array &rising_color) {
        rising_color_ = rising_color;
        touch();
        return *this;
    }

    class candlesticks &
    candlesticks::rising_color(const std::array<float, 3> &rising_color) {
        return this->rising_color(
            color_array{0, rising_color[0], rising_color[1], rising_color[2]});
    }

    class candlesticks &
    candlesticks::rising_color(std::initializer_list<float> rising_color) {
        if (rising_color.size() == 3) {
            return this->rising_color(to_array<3>(rising_color));
        }
        return this->rising_color(to_array<4>(rising_color));
    }

    class candlesticks &
    candlesticks::rising_color(std::string_view rising_color) {
        return this->rising_color(to_array(rising_color));
    }

    const color_array &candlesticks::falling_color() const {
        return falling_color_;
    }

    class candlesticks &
    candlesticks::falling_color(const color_array &falling_color) {
        falling_color_ = falling_color;
        touch();
        return *this;
    }

    class candlesticks &
    candlesticks::falling_color(const std::array<float, 3> &falling_color) {
        return this->falling_color(color_array{
            0, falling_color[0], falling_color[1], falling_color[2]});
    }

    class candlesticks &
    candlesticks::falling_color(std::initializer_list<float> falling_color) {
        if (falling_color.size() == 3) {
            return this->falling_color(to_array<3>(falling_color));
        }
        return this->falling_color(to_array<4>(falling_color));
    }

    class candlesticks &
    candlesticks::falling_color(std::string_view falling_color) {
        return this->falling_color(to_array(falling_color));
    }

    const color_array &candlesticks::edge_color() const { return edge_color_; }

    class candlesticks &
    candlesticks::edge_color(const color_array &edge_color) {
        edge_color_ = edge_color;
        touch();
        return *this;
    }

    class candlesticks &
    candlesticks::edge_color(const std::array<float, 3> &edge_color) {
        return this->edge_color(
            color_array{0, edge_color[0], edge_color[1], edge_color[2]});
    }

    class candlesticks &
    candlesticks::edge_color(std::initializer_list<float> edge_color) {
        if (edge_color.size() == 3) {
            return this->edge_color(to_array<3>(edge_color));
        }
        return this->edge_color(to_array<4>(edge_color));
    }

    class candlesticks &candlesticks::edge_color(std::string_view edge_color) {
        return this->edge_color(to_array(edge_color));
    }

    float candlesticks::body_width() const { return body_width_; }

    class candlesticks &candlesticks::body_width(float body_width) {
        body_width_ = body_width;
        touch();
        return *this;
    }

    float candlesticks::line_width() const { return line_width_; }

    class candlesticks &candlesticks::line_width(float line_width) {
        line_width_ = line_width;
        touch();
        return *this;
    }

    bool candlesticks::visible() const { return visible_; }

    class candlesticks &candlesticks::visible(bool visible) {
        visible_ = visible;
        touch();
        return *this;
    }
} // namespace matplot
