//
// Created by Alan Freitas on 11/07/20.
//

#include <algorithm>
#include <cmath>
#include <matplot/axes_objects/bars.h>
#include <matplot/core/axes_type.h>
#include <matplot/util/common.h>
#include <sstream>

#include "internal.h"

namespace matplot {

    void internal::swap_x_y_axes(axes_type &ax) {
        class axis_type &x = ax.x_axis();
        class axis_type &y = ax.y_axis();
        // one redraw at the end is enough
        const bool quiet_mode = ax.parent()->quiet_mode();
        ax.parent()->quiet_mode(true);
        const class axis_type old_x = x;
        const auto copy = [](const class axis_type &from, class axis_type &to) {
            to.limits(from.limits());
            to.limits_mode_auto(from.limits_mode_auto());
            // an empty list of labels also removes the tick values
            to.ticklabels(from.ticklabels());
            to.tick_values(from.tick_values());
            to.tick_values_automatic(from.tick_values_automatic());
            to.ticklabels_mode(from.ticklabels_mode());
            to.zero_axis(from.zero_axis());
        };
        copy(y, x);
        copy(old_x, y);
        ax.parent()->quiet_mode(quiet_mode);
    }

    /// Whether the bars are the first object of the plot, and choose its x axis
    static bool is_new_plot(const axes_type &ax) {
        return ax.children().empty() ||
               (ax.next_plot_replace() && ax.x_axis().limits_mode_auto() &&
                ax.x_axis().tick_values_automatic());
    }

    bars::bars(class axes_type *parent) : axes_object(parent) {}

    bars::bars(class axes_type *parent, const std::vector<double> &y)
        : bars(parent, std::vector<std::vector<double>>({y})) {}

    bars::bars(class axes_type *parent,
               const std::vector<std::vector<double>> &Y)
        : axes_object(parent), ys_(Y) {
        if (internal::has_values(ys_) && is_new_plot(*parent_)) {
            parent_->x_axis().limits({0, double(ys_[0].size() + 1)});
            if (ys_[0].size() <= 15) {
                parent_->x_axis().tick_values(
                    iota(1., static_cast<double>(ys_[0].size())));
            }
        }
        if (parent_->y_axis().limits_mode_auto()) {
            if (internal::matrix_min(ys_, 0.) > 0) {
                parent_->y_axis().limits({value_min(), inf});
            }
        }
        parent_->x_axis().zero_axis(true);
    }

    bars::bars(class axes_type *parent, const std::vector<double> &x,
               const std::vector<double> &y)
        : bars(parent, x, std::vector<std::vector<double>>({y})) {}

    bars::bars(class axes_type *parent, const std::vector<double> &x,
               const std::vector<std::vector<double>> &Y)
        : axes_object(parent), x_(x), ys_(Y) {
        if (!x_.empty() && internal::has_values(ys_) && is_new_plot(*parent_)) {
            const double min_x_diff = x_minimum_difference();
            parent_->x_axis().limits(
                {x.front() - min_x_diff, x.back() + min_x_diff});
            if (ys_[0].size() <= 15) {
                parent_->x_axis().tick_values(x);
            }
        }
        if (parent_->y_axis().limits_mode_auto()) {
            if (internal::matrix_min(ys_, 0.) > 0) {
                parent_->y_axis().limits({value_min(), inf});
            }
        }
        parent_->x_axis().zero_axis(true);
    }

    std::string bars::plot_string() {
        maybe_update_face_colors();
        if (!internal::has_any_values(ys_)) {
            // there is no data to plot, and no error
            return {};
        }
        std::string res;
        bool first = true;
        for (size_t i = 0; i < ys_.size(); ++i) {
            if (ys_[i].empty()) {
                // a series without values has no bars to plot
                continue;
            }
            if (!first) {
                res += ", ";
            }
            first = false;
            res += vertical_orientation_ ? " '-' with boxes"
                                         : " '-' with boxxyerror";
            res += " linewidth " + num2str(line_width_) +
                   internal::edge_dashtype(edge_style_) +
                   internal::fill_style(face_colors_[i]) + "border rgb '" +
                   to_string(edge_color_) + "'";

            res += " fillcolor '" + to_string(face_colors_[i]) + "'";
        }
        return res;
    }

    std::string bars::legend_string(std::string_view title) {
        std::string res;
        for (size_t i = 0; i < ys_.size(); ++i) {
            res += " keyentry with boxes" +
                   internal::edge_dashtype(edge_style_) +
                   internal::fill_style(face_colors_[i]) + "border rgb '" +
                   to_string(edge_color_) + "' fillcolor '" +
                   to_string(face_colors_[i]) + "' title \"" + escape(title) +
                   "\"";
            if (i != ys_.size() - 1) {
                res += ", ";
            }
        }
        return res;
    }

    std::vector<double> bars::positions() const {
        size_t n = 0;
        for (const auto &y : ys_) {
            n = std::max(n, y.size());
        }
        std::vector<double> values;
        values.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            values.emplace_back(i < x_.size() ? x_[i]
                                              : static_cast<double>(i + 1));
        }
        return values;
    }

    double bars::x_minimum_difference() {
        double min_x_diff = 1.;
        if (x_.size() > 1) {
            min_x_diff = x_[1] - x_[0];
            for (size_t i = 1; i < x_.size() - 1; ++i) {
                double x_diff = x_[i + 1] - x_[i];
                if (x_diff < min_x_diff) {
                    min_x_diff = x_diff;
                }
            }
        }
        return min_x_diff;
    }

    double bars::cluster_width() {
        // actual width of the cluster (clusters don't take all their space)
        return range_for_cluster() * (ys_.size() == 1 ? 1.0 : cluster_width_);
    }

    double bars::range_for_cluster() {
        // double min_x_diff = x_minimum_difference();
        const size_t n_bar_groups = ys_.size();
        // space taken by the cluster in the x axis
        return bar_width_ / n_bar_groups;
    }

    double bars::x_end_point(size_t cluster_index, size_t i) {
        // get the x_value (automatic or manual)
        double x_value = x_.size() > i ? x_[i] : i + 1;
        // go to point where bar width starts
        x_value -= bar_width_ / 2;
        // advance according to the group index
        x_value += range_for_cluster() * cluster_index;
        // center
        x_value += range_for_cluster() / 2;
        return x_value;
    }

    std::string bars::data_string() {
        std::stringstream ss;
        ss.precision(15);
        double m = x_minimum_difference();
        double cw = cluster_width();
        for (size_t bar_group = 0; bar_group < ys_.size(); ++bar_group) {
            if (ys_[bar_group].empty()) {
                // a series without values sends no data block
                continue;
            }
            if (!vertical_orientation_) {
                const double base =
                    internal::horizontal_base(*parent_, ys_[bar_group]);
                for (size_t i = 0; i < ys_[bar_group].size(); ++i) {
                    if (std::isfinite(ys_[bar_group][i])) {
                        ss << internal::horizontal_box(
                            x_end_point(bar_group, i), ys_[bar_group][i],
                            m * cw, base);
                    }
                }
                ss << "e\n";
                continue;
            }
            for (size_t i = 0; i < ys_[bar_group].size(); ++i) {
                // <box center>    <box height>    <box width>
                ss << "    " << x_end_point(bar_group, i) << " "
                   << ys_[bar_group][i] << " " << m * cw << "\n";
            }
            ss << "e\n";
        }
        return ss.str();
    }

    bool bars::requires_colormap() { return false; }

    double bars::xmax() {
        return vertical_orientation_ ? position_max() : value_max();
    }

    double bars::xmin() {
        return vertical_orientation_ ? position_min() : value_min();
    }

    double bars::ymax() {
        return vertical_orientation_ ? value_max() : position_max();
    }

    double bars::ymin() {
        return vertical_orientation_ ? value_min() : position_min();
    }

    double bars::position_max() {
        if (!x_.empty()) {
            return *std::max_element(x_.begin(), x_.end());
        }
        // an empty series has no positions of its own
        const auto row = std::find_if(ys_.begin(), ys_.end(),
                                      [](const auto &y) { return !y.empty(); });
        return row != ys_.end() ? static_cast<double>(row->size() + 1)
                                : axes_object::xmax();
    }

    double bars::position_min() {
        if (!x_.empty()) {
            return *std::min_element(x_.begin(), x_.end());
        } else {
            return 0.;
        }
    }

    double bars::value_max() {
        return internal::matrix_max(ys_, axes_object::ymax());
    }

    double bars::value_min() {
        return std::min(internal::matrix_min(ys_, axes_object::ymin()), 0.);
    }

    enum axes_object::axes_category bars::axes_category() {
        return axes_object::axes_category::two_dimensional;
    }

    void bars::maybe_update_face_colors() {
        if (!manual_face_color_) {
            face_colors_.clear();
            for (size_t i = 0; i < ys_.size(); ++i) {
                face_colors_.emplace_back(parent_->get_color_and_bump());
            }
            manual_face_color_ = true;
        }
    }

    const color_array &bars::face_color() const { return face_colors_[0]; }

    class bars &bars::face_color(const color_array &face_color) {
        face_colors_[0] = face_color;
        manual_face_color_ = true;
        touch();
        return *this;
    }

    class bars &bars::face_color(const std::array<float, 3> &face_color) {
        color_array c = {0, face_color[0], face_color[1], face_color[2]};
        face_colors_[0] = c;
        manual_face_color_ = true;
        touch();
        return *this;
    }

    class bars &bars::face_color(std::initializer_list<float> color) {
        if (color.size() == 3) {
            face_color(to_array<3>(color));
        } else {
            face_color(to_array<4>(color));
        }
        return *this;
    }

    class bars &bars::face_color(std::string_view color) {
        face_color(to_array(color));
        return *this;
    }

    bool bars::manual_face_color() const { return manual_face_color_; }

    class bars &bars::manual_face_color(bool manual_face_color) {
        manual_face_color_ = manual_face_color;
        touch();
        return *this;
    }

    const color_array &bars::edge_color() const { return edge_color_; }

    class bars &bars::edge_color(const color_array &edge_color) {
        edge_color_ = edge_color;
        touch();
        return *this;
    }

    class bars &bars::edge_color(const std::array<float, 3> &edge_color) {
        color_array c = {0, edge_color[0], edge_color[1], edge_color[2]};
        edge_color_ = c;
        touch();
        return *this;
    }

    class bars &bars::edge_color(std::initializer_list<float> color) {
        if (color.size() == 3) {
            edge_color(to_array<3>(color));
        } else {
            edge_color(to_array<4>(color));
        }
        return *this;
    }

    class bars &bars::edge_color(std::string_view color) {
        edge_color(to_array(color));
        return *this;
    }

    const line_spec &bars::edge_style() const { return edge_style_; }

    class bars &bars::edge_style(const line_spec &edge_style) {
        edge_style_ = edge_style;
        touch();
        return *this;
    }

    float bars::line_width() const { return line_width_; }

    class bars &bars::line_width(float line_width) {
        line_width_ = line_width;
        touch();
        return *this;
    }

    bool bars::vertical_orientation() const { return vertical_orientation_; }

    class bars &bars::vertical_orientation(bool vertical_orientation) {
        if (vertical_orientation != vertical_orientation_) {
            vertical_orientation_ = vertical_orientation;
            const auto &children = parent_->children();
            const bool axes_have_the_orientation = std::any_of(
                children.begin(), children.end(), [this](const auto &c) {
                    const auto *other = dynamic_cast<const bars *>(c.get());
                    return other != nullptr && other != this &&
                           other->vertical_orientation_ ==
                               vertical_orientation_;
                });
            if (!axes_have_the_orientation) {
                internal::swap_x_y_axes(*parent_);
            }
            touch();
        }
        return *this;
    }

    bool bars::visible() const { return visible_; }

    class bars &bars::visible(bool visible) {
        visible_ = visible;
        touch();
        return *this;
    }

    float bars::bar_width() const { return bar_width_; }

    class bars &bars::bar_width(float bar_width) {
        if (bar_width != bar_width_) {
            bar_width_ = bar_width;
            touch();
        }
        return *this;
    }

    const std::vector<color_array> &bars::face_colors() const {
        return face_colors_;
    }

    std::vector<color_array> &bars::face_colors() { return face_colors_; }

    class bars &bars::face_colors(const std::vector<color_array> &face_colors) {
        face_colors_ = face_colors;
        touch();
        return *this;
    }

} // namespace matplot