//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_HISTOGRAM_H
#define MATPLOTPLUSPLUS_HISTOGRAM_H

#include <array>
#include <cmath>
#include <map>
#include <matplot/core/axes_object.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/detail/config.h>
#include <matplot/util/common.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>

namespace matplot {
    class axes_type;
    /** Histogram of one data series drawn with bars, stairs or petals

        Counts how many values fall in each bin and draws one bar per bin.
        The bin edges come from a binning algorithm, a target bin width, a
        target number of bins or fixed edges. The height of each bin can be
        the count or a normalized value.
    */
    class MATPLOT_EXPORTS histogram : public axes_object {
      public:
        /** Rules to choose the bin edges of a histogram

            The rules are used by histogram_edges(). In the formulas, n is
            the number of values in the data.
        */
        enum class binning_algorithm {
            /** Integers rule for values near integers and a range of at most
                50, Scott's rule otherwise */
            automatic,
            /** Scott's rule: bin width = 3.5 * stddev(x) * n^(-1/3) */
            scott,
            /** Freedman-Diaconis rule: bin width = 2 * IQR * n^(-1/3) */
            fd,
            /** Integer rule: bin width = 1 */
            integers,
            /** Sturges' rule: number of bins = ceil(1 + log2(n)) */
            sturges,
            /** Square root rule: number of bins = ceil(sqrt(n)) */
            sqrt
        };

        /** Ways to scale the count of each bin before drawing

            The normalized values are the heights of the bars.
        */
        enum class normalization {
            /** Number of values in each bin */
            count,
            /** Number of values in each bin divided by the bin width */
            count_density,
            /** Running sum of the bin counts from the first bin */
            cummulative_count,
            /** Number of values in each bin divided by the number of values */
            probability,
            /** Number of values in each bin divided by the bin width and
                the number of values */
            pdf,
            /** Cumulative count divided by the number of values

                The first bin stays 0, and the count of the first bin is
                not added to the other bins.
            */
            cdf
        };

      public:
        /** Create an empty histogram in the given axes

            If the y axis of the axes is in automatic mode, it starts at 0
            and has no upper limit.

            @param parent Axes where the histogram will be drawn
        */
        explicit histogram(class axes_type *parent);

        /** Create a histogram with a fixed number of bins

            The bin width and the first edge are rounded with bin_picker(),
            so the bin edges cover the data range at round values. If the y
            axis of the axes is in automatic mode, it starts at 0 and has
            no upper limit.

            @param parent Axes where the histogram will be drawn
            @param data Values to count
            @param n_bins Target number of bins
            @param normalization_alg Rule used to normalize the bin counts
            (default: count)
        */
        histogram(class axes_type *parent, const std::vector<double> &data,
                  size_t n_bins,
                  enum histogram::normalization normalization_alg =
                      histogram::normalization::count);

        /** Create a histogram with fixed bin edges

            If the y axis of the axes is in automatic mode, it starts at 0
            and has no upper limit.

            @param parent Axes where the histogram will be drawn
            @param data Values to count
            @param edges Bin edges from left to right
            @param normalization_alg Rule used to normalize the bin counts
            (default: count)
        */
        histogram(class axes_type *parent, const std::vector<double> &data,
                  const std::vector<double> &edges,
                  enum histogram::normalization normalization_alg =
                      histogram::normalization::count);

        /** Create a histogram with a binning algorithm

            If the y axis of the axes is in automatic mode, it starts at 0
            and has no upper limit.

            @param parent Axes where the histogram will be drawn
            @param data Values to count
            @param algorithm Rule used to choose the bin edges (default:
            automatic)
            @param normalization_alg Rule used to normalize the bin counts
            (default: count)
        */
        histogram(class axes_type *parent, const std::vector<double> &data,
                  binning_algorithm algorithm = binning_algorithm::automatic,
                  histogram::normalization normalization_alg =
                      histogram::normalization::count);

        /** Create a histogram from an axes handle

            The handle is converted to a raw pointer because the histogram
            does not own the axes.

            @param parent Axes handle where the histogram will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        histogram(const axes_handle &parent, Args &&...args)
            : histogram(parent.get(), std::forward<Args>(args)...) {}

        virtual ~histogram() = default;

      public /* xlim object virtual functions */:
        // std::string set_variables_string() override;
        /** Create the gnuplot command to draw the histogram

            If manual_face_color() is false, the face color is taken from
            the axes before the command is built.

            @return Gnuplot command with boxes or filled curves for 2D
            axes, or filled curves or lines for polar axes
        */
        std::string plot_string() override;

        /** Create the gnuplot key entry for the histogram

            @param title Legend text of the entry
            @return Gnuplot keyentry command with a box in the edge color
            and fill color of the histogram
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the histogram

            The bins are computed first. For 2D axes, each line has the
            center x, the height and the width of one box, where the width
            is the bin width times bar_width(). For polar axes, each bin is
            a petal from radius 0 to its value, or a step between adjacent
            bins when stairs_only() is true.

            @return Inline data of the boxes or petals, then a line with "e"
        */
        std::string data_string() override;

        /** Get the maximum x value of the histogram

            @return Largest bin edge for 2D axes, or the largest bin value
            rounded with round_polar_max() for polar axes
        */
        double xmax() override;

        /** Get the minimum x value of the histogram

            @return Smallest bin edge for 2D axes, or minus the largest bin
            value rounded with round_polar_max() for polar axes
        */
        double xmin() override;

        /** Get the maximum y value of the histogram

            @return Largest normalized bin value, rounded with
            round_polar_max() for polar axes
        */
        double ymax() override;

        /** Get the minimum y value of the histogram

            @return Smallest normalized bin value for 2D axes, or minus the
            largest bin value rounded with round_polar_max() for polar axes
        */
        double ymin() override;

        /** Get the category of axes the histogram belongs to

            @return axes_category::polar when polar() is true, otherwise
            axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* useful functions for histograms */:
        /** Increase the number of bins of the histogram

            Sets the number of bins to ceil(n * (1 + bin_increase)), or one
            more when that does not change it, with at least one bin. The
            histogram switches to a fixed number of bins.

            @param bin_increase Fraction added to the number of bins
            (default 0.1)
            @return New number of bins
        */
        size_t morebins(double bin_increase = 0.1);

        /** Decrease the number of bins of the histogram

            Sets the number of bins to ceil(n * (1 - bin_decrease)), or one
            fewer when that does not change it, with at least one bin. The
            histogram switches to a fixed number of bins.

            @param bin_decrease Fraction subtracted from the number of bins
            (default 0.1)
            @return New number of bins
        */
        size_t fewerbins(double bin_decrease = 0.1);

        /** Find bin edges with rounded widths around a data range

            For non-constant data, the bin width is rounded to 1, 2, 3, 5
            or 10 times a power of ten, and the first edge is rounded down
            to a multiple of the bin width. When nbins is 0, the number of
            bins is the number of widths needed to reach xmax from that
            first edge. When nbins is not 0, there are nbins bins, with the
            bin width rounded up when there is more than one bin so the
            bins reach xmax. For constant data, the edges are snapped to
            multiples of 0.5 at least 0.25 away from xmin and xmax, and
            split into nbins equal bins, or one bin when nbins is 0. The
            last edge is never smaller than xmax.

            @param xmin Left end of the data range
            @param xmax Right end of the data range
            @param nbins Target number of bins, or 0 to find it from
            bin_width
            @param bin_width Target bin width, at least the spacing of
            doubles near the ends of the range
            @return Bin edges from left to right
        */
        static std::vector<double> bin_picker(double xmin, double xmax,
                                              size_t nbins, double bin_width);

        /** Find bin edges with a binning algorithm

            Throws std::logic_error for an algorithm that is not listed.

            @param data Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param algorithm Rule used to choose the bin edges (default:
            automatic)
            @param hard_limits True to keep the first edge at minx and the
            last edge at maxx, false to round the edges around the range
            (default: false)
            @return Bin edges from left to right
        */
        static std::vector<double> histogram_edges(
            const std::vector<double> &data, double minx, double maxx,
            binning_algorithm algorithm = binning_algorithm::automatic,
            bool hard_limits = false);

        /** Count values in bins given by their edges

            Each value goes to the first bin whose right edge is greater
            than or equal to the value, so a value equal to the last edge
            goes to the last bin. Values below the first edge are not
            counted.

            @param values Values to count
            @param edges Bin edges from left to right, with at least two
            elements
            @return Number of values in each bin, with one element for each
            pair of adjacent edges
        */
        static std::vector<size_t>
        histogram_count(const std::vector<double> &values,
                        const std::vector<double> &edges);

        /** Normalize the bin counts with a normalization algorithm

            @param bin_count Number of values in each bin
            @param bin_edges Bin edges from left to right, used for the bin
            widths in count_density and pdf
            @param data_size Number of values in the original data, used by
            probability, pdf and cdf
            @param normalization_algorithm Rule used to normalize the counts
            @return Normalized value of each bin, with the same size as
            bin_count
        */
        static std::vector<double>
        histogram_normalize(const std::vector<size_t> &bin_count,
                            const std::vector<double> &bin_edges,
                            size_t data_size,
                            enum normalization normalization_algorithm);

      public /* getters and setters */:
        /** Get the original values of the histogram

            @return Values passed to the histogram, before binning
        */
        const std::vector<double> &data() const;

        /** Set the original values of the histogram

            The normalized values are cleared so the bins are computed again.

            @param data New values to count
            @return Reference to this object, so calls can be chained
        */
        class histogram &data(const std::vector<double> &data);

        /** Get the heights of the bins after normalization

            @return Value of each bin, empty until the bins are computed
        */
        const std::vector<double> &values() const;

        /** Set the heights of the bins directly

            While the values are not empty, the bins are not computed from
            the data, so the bin edges must be set with one more element
            than the values.

            @param values Height of each bin
            @return Reference to this object, so calls can be chained
        */
        class histogram &values(const std::vector<double> &values);

        /** Get the number of values in each bin

            @return Number of values in each bin, empty until the bins are
            computed
        */
        const std::vector<size_t> &bin_counts() const;

        /** Set the number of values in each bin directly

            The bars show these counts, with normalization(), instead of the
            counts of data(). The bins come from bin_edges(), which needs one
            edge more than there are counts: any other number throws
            std::invalid_argument when the figure is drawn. New data or new
            bins, other than bin_edges(), replace the counts. The figure is
            redrawn.

            @param bin_counts Number of values in each bin
            @return Reference to this object, so calls can be chained
        */
        class histogram &bin_counts(const std::vector<size_t> &bin_counts);

        /** Get the number of bins of the histogram

            @return Target number of bins when the number of bins is fixed and
            not 0, or the number of computed bins otherwise
        */
        size_t num_bins();

        /** Set the number of bins of the histogram

            Switches the histogram to a fixed number of bins and clears the
            normalized values so the bins are computed again.

            @param num_bins Target number of bins; 0 lets the algorithm decide
            @return Reference to this object, so calls can be chained
        */
        class histogram &num_bins(size_t num_bins);

        /** Get the binning algorithm of the histogram

            @return Rule used to choose the bin edges
        */
        binning_algorithm algorithm() const;

        /** Set the binning algorithm of the histogram

            The bins are computed again. The binning mode is not changed, so a
            histogram with a fixed number of bins, bin width or bin edges keeps
            it. To go back to the algorithm, set num_bins() to 0.

            @param algorithm Rule used to choose the bin edges
            @return Reference to this object, so calls can be chained
        */
        class histogram &algorithm(binning_algorithm algorithm);

        /** Get the bin edges of the histogram

            The bins are computed first when the normalized values are
            empty.

            @return Bin edges from left to right
        */
        std::vector<double> &bin_edges();

        /** Set the bin edges of the histogram

            Switches the histogram to fixed edges and clears the normalized
            values so the bins are computed again.

            @param bin_edges Bin edges from left to right
            @return Reference to this object, so calls can be chained
        */
        class histogram &bin_edges(const std::vector<double> &bin_edges);

        /** Get the bin width of the histogram

            @return Current bin width, 0 by default
        */
        double bin_width() const;

        /** Set the bin width of the histogram

            Switches the histogram to a fixed bin width and clears the
            normalized values so the bins are computed again. Setting the
            current bin width does nothing. The first edge is a multiple of
            the bin width at or below the smallest value, and there are at
            most 65536 bins.

            @param bin_width Bin width
            @return Reference to this object, so calls can be chained
        */
        class histogram &bin_width(double bin_width);

        /** Get the lower bin limit of the histogram

            @return Lower bin limit, or NaN when the smallest value is the
            limit
        */
        double bin_limits_min() const;

        /** Set the lower bin limit of the histogram

            The first bin starts at this limit, and smaller values are not
            counted. The last bin ends at bin_limits_max() or, if it is not
            set, at the largest value. The bins between them come from
            num_bins(), if set, or from the algorithm. A histogram with
            explicit bin edges keeps them.

            @param bin_limits_min Lower bin limit; NaN uses the smallest value
            @return Reference to this object, so calls can be chained
        */
        class histogram &bin_limits_min(double bin_limits_min);

        /** Get the upper bin limit of the histogram

            @return Upper bin limit, or NaN when the largest value is the limit
        */
        double bin_limits_max() const;

        /** Set the upper bin limit of the histogram

            The last bin ends at this limit, and larger values are not counted.
            The first bin starts at bin_limits_min() or, if it is not set, at
            the smallest value. The bins between them come from num_bins(), if
            set, or from the algorithm. A histogram with explicit bin edges
            keeps them.

            @param bin_limits_max Upper bin limit; NaN uses the largest value
            @return Reference to this object, so calls can be chained
        */
        class histogram &bin_limits_max(double bin_limits_max);

        /** Get the normalization of the histogram

            @return Rule used to normalize the bin counts
        */
        normalization normalization() const;

        /** Set the normalization of the histogram

            When the normalization changes, the normalized values are
            cleared so the bins are computed again with the new rule.

            @param normalization Rule used to normalize the bin counts
            @return Reference to this object, so calls can be chained
        */
        class histogram &normalization(enum normalization normalization);

        /** Get the face color of the bins

            @return Face color of the bins as {0.4, 0, 0, 0} until it is
            set or taken from the axes
        */
        const color_array &face_color() const;

        /** Set the face color of the bins

            The color is kept as set by the user, so manual_face_color()
            becomes true.

            @param face_color Color as alpha, red, green and blue values
            from 0 to 1, where alpha 0 is opaque

            @return Reference to this object, so calls can be chained
        */
        class histogram &face_color(const color_array &face_color);

        /** Set the face color of the bins from a list of values

            The values are alpha, red, green and blue from 0 to 1. Missing
            values at the end are 0. The color is kept as set by the user.

            @param face_color Up to four values (alpha, red, green, blue)
            @return Reference to this object, so calls can be chained
        */
        class histogram &face_color(std::initializer_list<float> face_color);

        /** Set the face color of the bins from a name or hex string

            The string can be a color name such as "red", a single color letter
            such as "r", or a hex string such as "#FF0000". The color is kept
            as set by the user.

            @param color Color name, single letter or hex string
            @return Reference to this object, so calls can be chained
        */
        class histogram &face_color(std::string_view color);

        /** Set the alpha of the face color

            When the user has not set a face color, the color is taken from the
            axes first. The plot then keeps the color and the alpha.

            @param alpha Alpha from 0 (opaque) to 1 (fully transparent)
            @return Reference to this object, so calls can be chained
        */
        class histogram &face_alpha(float alpha);

        /** Set the alpha of the edge color

            When stairs_only() is true and edge_color() was not set,
            plot_string() replaces the edge color with the face color.

            @param alpha Alpha from 0 (opaque) to 1 (fully transparent)
            @return Reference to this object, so calls can be chained
        */
        class histogram &edge_alpha(float alpha);

        /** Check whether the face color was set by the user

            plot_string() marks the face color as set after taking a color
            from the axes.

            @return True if the face color is kept, false if the plot takes
            a color from the axes (default false)
        */
        bool manual_face_color() const;

        /** Set whether the face color is set by the user

            When false, plot_string() takes a color from the axes, sets its
            alpha to 0.4 + 0.6 * alpha, and marks the face color as set.

            @param manual_face_color True to keep the face color, false to
            take a color from the axes
            @return Reference to this object, so calls can be chained
        */
        class histogram &manual_face_color(bool manual_face_color);

        /** Get the edge color of the bins

            @return Edge color of the bins, opaque black until it is set
        */
        const color_array &edge_color() const;

        /** Set the edge color of the bins

            The edge color is marked as set, so stairs-only drawing keeps
            it.

            @param edge_color Color as alpha, red, green and blue values
            from 0 to 1, where alpha 0 is opaque

            @return Reference to this object, so calls can be chained
        */
        class histogram &edge_color(const color_array &edge_color);

        /** Set the edge color of the bins from a list of values

            The values are alpha, red, green and blue from 0 to 1. Missing
            values at the end are 0.

            @param face_color Up to four values (alpha, red, green, blue)
            @return Reference to this object, so calls can be chained
        */
        class histogram &edge_color(std::initializer_list<float> face_color);

        /** Set the edge color of the bins from a name or hex string

            The string can be a color name such as "red", a single color
            letter such as "r", or a hex string such as "#FF0000".

            @param edge_color Color name, single letter or hex string
            @return Reference to this object, so calls can be chained
        */
        class histogram &edge_color(std::string_view edge_color);

        /** Get the line style of the bin edges

            @return Line style of the bin edges, "-" by default
        */
        const line_spec &edge_style() const;

        /** Set the line style of the bin edges

            Dashed, dotted and dash-dot edges change the plot. The color and
            the width of the edges have their own functions.

            @param edge_style Line style for the edges of the bins
            @return Reference to this object, so calls can be chained
        */
        class histogram &edge_style(const line_spec &edge_style);

        /** Get the line width of the bin edges

            @return Line width of the bin edges (default 0.5)
        */
        float line_width() const;

        /** Set the line width of the bin edges

            The figure is redrawn.

            @param line_width Line width of the bin edges (default 1)
            @return Reference to this object, so calls can be chained
        */
        class histogram &line_width(float line_width);

        /** Check whether the bins are drawn vertically

            @return True if the bins are vertical (default true)
        */
        bool vertical_orientation() const;

        /** Set whether the bins are drawn vertically

            Horizontal bins grow along the x axis. The limits, the tick
            values and the zero line of the x and y axes change places, so
            set the ones of your own after this function. It has no effect
            on polar axes. The figure is redrawn.

            @param vertical_orientation True for vertical bins
            @return Reference to this object, so calls can be chained
        */
        class histogram &vertical_orientation(bool vertical_orientation);

        /** Check whether the histogram is visible

            @return True if the histogram is visible (default true)
        */
        bool visible() const override;

        /** Set whether the histogram is visible

            @param visible True to show the histogram, false to hide it
            @return Reference to this object, so calls can be chained
        */
        class histogram &visible(bool visible);

        /** Get the bar width as a fraction of the bin width

            @return Fraction of each bin width used by the box of the bin
            (default 1)
        */
        float bar_width() const;

        /** Set the bar width as a fraction of the bin width

            In 2D axes, the box of each bin has a width of the bin width
            times this value. It has no effect on polar axes.

            @param bar_width Fraction of each bin width used by the box
            @return Reference to this object, so calls can be chained
        */
        class histogram &bar_width(float bar_width);

        /** Check whether the histogram is drawn in polar coordinates

            @return True if the histogram is polar (default false)
        */
        bool polar() const;

        /** Set whether the histogram is drawn in polar coordinates

            In polar coordinates, each bin is a petal from angle
            bin_edges()[i] to bin_edges()[i + 1] with radius equal to the
            value of the bin, and the axes category becomes polar.

            @param polar True to draw petals in polar coordinates, false
            for boxes
            @return Reference to this object, so calls can be chained
        */
        class histogram &polar(bool polar);

        /** Check whether the histogram is drawn as stairs only

            @return True if the bins are drawn as stairs only (default
            false)
        */
        bool stairs_only() const;

        /** Set whether the histogram is drawn as stairs only

            The bins keep only their outline: boxes without fill in 2D
            axes, or a line between adjacent bins instead of filled petals
            in polar axes. In stairs-only mode, an edge color that was not
            set is replaced with the face color.

            @param stairs_only True to draw only the outline of the bins
            @return Reference to this object, so calls can be chained
        */
        class histogram &stairs_only(bool stairs_only);

        /** Get bin edges with Scott's rule

            The bin width is 3.5 * stddev(x) / n^(1/3), where n is the
            number of values. When hard_limits is false, the edges are
            rounded with bin_picker() around minx and maxx. When
            hard_limits is true, the first edge is minx and the last edge
            is maxx.

            @param x Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param hard_limits True to keep minx and maxx as the first and
            last edges, false to round the edges
            @return Bin edges from left to right
        */
        static std::vector<double> scotts_rule(const std::vector<double> &x,
                                               double minx, double maxx,
                                               bool hard_limits);

        /** Get bin edges with the Freedman-Diaconis rule

            The bin width is 2 * IQR * n^(-1/3), where n is the number of
            values and IQR is the interquartile range of x, at least one
            tenth of the data range. With one value or none, the bin width
            is 1. When hard_limits is false, the edges are rounded with
            bin_picker() around minx and maxx. When hard_limits is true,
            the first edge is minx and the last edge is maxx.

            @param x Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param hard_limits True to keep minx and maxx as the first and
            last edges, false to round the edges
            @return Bin edges from left to right
        */
        static std::vector<double> fd_rule(const std::vector<double> &x,
                                           double minx, double maxx,
                                           bool hard_limits);

        /** Get bin edges with the integer rule

            The bin width is 1, or a power of ten when the data range is more
            than 65536 or the spacing of doubles near the largest absolute
            value is more than 1. When hard_limits is false, the edges are half
            a bin width away from multiples of the bin width around the rounded
            data range; with empty data they are -0.5 and 0.5. When hard_limits
            is true, the first edge is minx, the last edge is maxx, and the
            inner edges are spaced by the bin width from the first multiple of
            the bin width above minx plus half a bin width.

            @param x Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param hard_limits True to keep minx and maxx as the first and
            last edges, false to round the edges
            @return Bin edges from left to right
        */
        static std::vector<double> integers_rule(const std::vector<double> &x,
                                                 double minx, double maxx,
                                                 bool hard_limits);

        /** Get bin edges with the square root rule

            The number of bins is max(ceil(sqrt(n)), 1) for n values. When
            hard_limits is false, the edges are rounded with bin_picker()
            around minx and maxx. When hard_limits is true, the edges are
            evenly spaced from minx to maxx.

            @param x Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param hard_limits True to keep minx and maxx as the first and
            last edges, false to round the edges
            @return Bin edges from left to right
        */
        static std::vector<double> sqrt_rule(const std::vector<double> &x,
                                             double minx, double maxx,
                                             bool hard_limits);

        /** Get bin edges with Sturges' rule

            The number of bins is max(ceil(log2(n) + 1), 1) for n values.
            When hard_limits is false, the edges are rounded with
            bin_picker() around minx and maxx. When hard_limits is true,
            the edges are evenly spaced from minx to maxx.

            @param x Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param hard_limits True to keep minx and maxx as the first and
            last edges, false to round the edges
            @return Bin edges from left to right
        */
        static std::vector<double> sturges_rule(const std::vector<double> &x,
                                                double minx, double maxx,
                                                bool hard_limits);

        /** Get bin edges with the automatic rule

            The integers rule is used when every value in x is within 0.01
            of an integer and maxx - minx is at most 50. Otherwise, Scott's
            rule is used.

            @param x Values to count
            @param minx Lower limit for the bin edges
            @param maxx Upper limit for the bin edges
            @param hard_limits True to keep minx and maxx as the first and
            last edges, false to round the edges
            @return Bin edges from left to right
        */
        static std::vector<double> automatic_rule(const std::vector<double> &x,
                                                  double minx, double maxx,
                                                  bool hard_limits);

      public /* getters and setters bypassing the histogram_spec */:
      private:
        /** If the user has not set the face color,
            we get a color from the xlim
        */
        void maybe_update_face_color();

        /** Make sure we have already calculated the normalized values
            for the current parameters. We reset the normalized values
            every time the user changes the algorithm.
        */
        void make_sure_data_is_preprocessed();

      protected:
        // original data
        std::vector<double> data_;

        // normalized values (in the simplest case, values_ = bin_counts_)
        std::vector<double> values_;

        // number of elements in each bin
        std::vector<size_t> bin_counts_;
        bool manual_bin_counts_{false};

        // target num of bins (0 indicates no target: the algorithm should
        // decide)
        size_t num_bins_{0};

        // algorithm we use to create the bins
        binning_algorithm algorithm_{binning_algorithm::automatic};

        // where edges start
        std::vector<double> bin_edges_;

        // binning mode
        /** Ways to choose the bin edges of the histogram

            The setters num_bins(), bin_width() and bin_edges() switch the
            histogram to the matching mode and clear the normalized values.
            bin_limits_min() and bin_limits_max() do the same, unless the
            edges are explicit.
        */
        enum binning_mode_type {
            /** Bin edges from the binning algorithm over the data range */
            use_algorithm,
            /** Bin edges from the algorithm between the bin limits */
            use_bin_limits,
            /** Target number of bins from num_bins() */
            use_fixed_num_bins,
            /** Bin width from bin_width() */
            use_fixed_bin_width,
            /** Bin edges from bin_edges() */
            use_fixed_edges,
        };
        binning_mode_type binning_mode_{binning_mode_type::use_algorithm};

        // bin width (if zero, the algorithm determines the bin width)
        double bin_width_{0.0};

        // bin limits (if NaN, the limit comes from the data)
        double bin_limits_min_{NaN};
        double bin_limits_max_{NaN};

        // normalization algorithm
        enum normalization normalization_ { normalization::count };

        // color and style
        color_array face_color_{0.4f, 0, 0, 0};
        bool manual_face_color_{false};
        color_array edge_color_{0, 0, 0, 0};
        bool manual_edge_color_{false};
        line_spec edge_style_{"-"};
        float line_width_{1.0};
        bool vertical_orientation_{true};
        float bar_width_{1.0};
        bool polar_{false};
        bool stairs_only_{false};

        // True if visible
        bool visible_{true};
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_HISTOGRAM_H
