//
// Created by Alan Freitas on 2020-07-06.
//

#ifndef MATPLOTPLUSPLUS_KEYWORDS_H
#define MATPLOTPLUSPLUS_KEYWORDS_H

#include <limits>

namespace matplot {
    /** Empty type for the `automatic` keyword

        Functions such as `axis`, `xlim`, `xticks` and `xticklabels` have
        overloads that take it.
    */
    class keyword_automatic_type {};
    /** Keyword that lets the library choose axis limits, ticks or labels

        Pass it to functions such as `axis(automatic)`, `xlim(automatic)` or
        `xticks(automatic)` to turn automatic mode back on.
    */
    constexpr keyword_automatic_type automatic;

    /** Empty type for the `manual` keyword

        Functions such as `axis`, `xlim` and `limits_mode` have overloads
        that take it.
    */
    class keyword_manual_type {};
    /** Keyword that keeps the axis limits at the values already set

        Pass it to `axis(manual)` or `xlim(manual)` to stop the limits from
        changing when new plots are added.
    */
    constexpr keyword_manual_type manual;

    /** Empty type for the `equal` keyword

        `axis` has overloads that take it.
    */
    class keyword_equal_type {};
    /** Keyword that gives one unit on the x and y axes the same length

        `axis(equal)` changes the axis limits, expanding the shorter range
        around the data. It does nothing when the axes have no children.
    */
    constexpr keyword_equal_type equal;

    /** Empty type for the `square` keyword

        `axis` has overloads that take it.
    */
    class keyword_square_type {};
    /** Keyword that makes the axes square by changing the axes size

        `axis(square)` shrinks the longer side of the axes, which stays
        centered, until the width equals the height. The limits do not change.
    */
    constexpr keyword_square_type square;

    /** Empty type for the `tight` keyword

        `axis` has overloads that take it.
    */
    class keyword_tight_type {};
    /** Keyword that sets the axis limits to the exact range of the data

        `axis(tight)` sets the x and y limits to the smallest and largest
        data values, and the z limits too on 3D axes that are not maps. It
        does nothing when the axes have no children.
    */
    constexpr keyword_tight_type tight;

    /** Empty type for the `ij` keyword

        `axis` has overloads that take it.
    */
    class keyword_ij_type {};
    /** Keyword that reverses the y axis

        `axis(ij)` makes the y axis grow from top to bottom.
    */
    constexpr keyword_ij_type ij;

    /** Empty type for the `minor` keyword

        `grid` has overloads that take it.
    */
    class keyword_minor_type {};
    /** Keyword for minor grid lines

        `grid(matplot::minor)` shows the minor grid lines, or hides them if
        they are shown. The headers of some systems have another `minor`, so
        the name needs its namespace.
    */
    constexpr keyword_minor_type minor;

    /** Named `true` value for boolean options

        Use it as a readable `true` in calls such as `grid(on)`, `hold(on)`
        or `box(on)`.
    */
    constexpr bool on = true;
    /** Named `false` value for boolean options

        Use it as a readable `false` in calls such as `grid(off)`,
        `hold(off)` or `box(off)`.
    */
    constexpr bool off = false;

    /** Named `false` value for options that choose the left side

        It is a named `false` for boolean arguments. No function in the
        library uses it yet.
    */
    constexpr bool left = false;
    /** Named `true` value for options that choose the right side

        It is a named `true` for boolean arguments. No function in the
        library uses it yet.
    */
    constexpr bool right = true;

    /** Positive infinity, used as an open end of an axis range

        Pass it as a limit, as in `xlim({0, inf})`, to leave that end of the
        axis for gnuplot to scale automatically. The limits of most axes
        start as `{inf, inf}`.
    */
    constexpr double inf = std::numeric_limits<double>::infinity();

} // namespace matplot

#endif // MATPLOTPLUSPLUS_KEYWORDS_H
