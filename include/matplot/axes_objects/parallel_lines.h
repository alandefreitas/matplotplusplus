//
// Created by Alan Freitas on 15/07/20.
//

#ifndef MATPLOTPLUSPLUS_PARALLEL_LINES_H
#define MATPLOTPLUSPLUS_PARALLEL_LINES_H

#include <matplot/core/axes_object.h>
#include <matplot/core/axis_type.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/detail/config.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>
#include <set>

namespace matplot {
    class axes_type;
    /** Parallel coordinates plot with one axis per variable

        Each row of the data is one vertical axis and each column is one
        observation. A line connects the values of each observation across
        the axes. Each axis can have its own tick values and tick labels.
    */
    class MATPLOT_EXPORTS parallel_lines : public axes_object {
      public:
        /** Create an empty parallel lines object

            @param parent Axes where the lines will be drawn
        */
        explicit parallel_lines(class axes_type *parent);

        /** Create a parallel coordinates plot from data

            Each row of the data is one vertical axis and each column is
            one observation. One axis object is created for each row of
            data.

            @param parent Axes where the lines will be drawn
            @param data One row per vertical axis, with one value per
            observation
            @param line_spec Gnuplot line style (default "")
        */
        parallel_lines(class axes_type *parent,
                       const std::vector<std::vector<double>> &data,
                       std::string_view line_spec = "");

        /** Create a parallel lines object from an axes handle

            The handle is converted to a raw pointer because the parallel
            lines object does not own the axes.

            @param parent Axes handle where the lines will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        parallel_lines(const axes_handle &parent, Args &&...args)
            : parallel_lines(parent.get(), std::forward<Args>(args)...) {}

        virtual ~parallel_lines() = default;

      public /* mandatory virtual functions */:
        /** Create the gnuplot commands that set up the parallel plot

            Turns off the border. When the axes background color differs
            from the figure color, it hides object 2 and draws a rectangle
            in the axes color behind the axes, covering x from 1 to the
            number of dimensions. When the x axis of the parent axes uses
            the default tick label format and automatic tick values, it
            sets the x ticks every 1 unit with the format "x%g" and no
            tick marks.

            @return Gnuplot commands, each ending with a newline
        */
        std::string set_variables_string() override;

        /** Create the gnuplot command to draw the parallel lines

            The command has four plot elements separated by commas: the
            lines, the axes with their ticks, the tick labels on the left
            side, and the tick labels on the right side of the last axis.
            When line colors are set, the lines use the palette. Before
            the command is built, the line style gets a solid line when it
            has no line style, and the next color from the parent axes
            when no line colors or user color are set.

            @return Gnuplot command with the four plot elements
        */
        std::string plot_string() override;

        /** Create the gnuplot key entry for the parallel lines

            @param title Legend text
            @return Gnuplot key entry with the line style and the title
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the parallel lines

            The data has four blocks: the points of each observation
            across the axes, the axis lines with their ticks, and the tick
            labels on the left of each axis and on the right of the last
            axis. Values are normalized to the range 0 to 1, with the
            data range expanded by 3 percent on each side. When jitter is
            true, each value gets normal noise with standard deviation of
            1/100 of its axis range, reflected at the range limits. When
            line colors are set, each point also has its color value.
            Ticks come from the axis object of the dimension when its tick
            values are manual, and are calculated from the data otherwise.

            @return Gnuplot inline data blocks, each ending with "e"
        */
        std::string data_string() override;

        /** Create the gnuplot commands that undo the parallel plot settings

            There are no commands to undo, so the settings stay as they
            are.

            @return Always an empty string
        */
        std::string unset_variables_string() override;

        /** Get the category of the axes the parallel lines belong to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Get the line style of the parallel lines

            @return Line style of the parallel lines
        */
        const matplot::line_spec &line_spec() const;

        /** Set the line style of the parallel lines

            When the new style has no line style, a solid line is used
            before the lines are drawn.

            @param line_spec Gnuplot line style
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &line_spec(const matplot::line_spec &line_spec);

        /** Get the data of the parallel lines

            @return One row per vertical axis, with one value per
            observation
        */
        const std::vector<std::vector<double>> &data() const;

        /** Set the data of the parallel lines

            Axis objects are added or removed at the end to keep one per row.
            The figure is redrawn.

            @param data One row per vertical axis, with one value per
            observation
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &
        data(const std::vector<std::vector<double>> &data);

        /** Get the axis objects of the parallel dimensions

            Tick values and tick labels set manually on an axis object are
            used for that dimension. Ticks of dimensions whose axis has
            automatic tick values are calculated from the data.

            @return One axis object per dimension, created from the data
        */
        const std::vector<class axis_type> &axis() const;

        /** Get a mutable reference to the axis objects of the dimensions

            @return Reference to the axis objects, one per dimension
        */
        std::vector<class axis_type> &axis();

        /** Set the axis objects of the parallel dimensions

            Tick values and tick labels set manually on an axis object are
            used for that dimension.

            @param axis One axis object per dimension
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &axis(const std::vector<class axis_type> &axis);

        /** Check whether the parallel lines are visible

            @return True if the lines are visible (default true)
        */
        bool visible() const override;

        /** Set whether the parallel lines are visible

            @param visible True to show the lines, false to hide them
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &visible(bool visible);

        /** Check whether the values are jittered

            @return True if random noise is added to the values (default
            true)
        */
        bool jitter() const;

        /** Set whether the values are jittered

            When true, each value gets normal noise with standard
            deviation of 1/100 of the range of its dimension, and values
            outside the range are reflected back into it.

            @param jitter True to add random noise to the values
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &jitter(bool jitter);

        /** Get the width of each line

            @return Line widths, empty by default
        */
        const std::vector<float> &line_widths() const;

        /** Set the width of each line

            There is one line for each data point. The lines without a value
            in the vector use the width of line_spec(). The figure is
            redrawn.

            @param line_widths Width of each line
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &
        line_widths(const std::vector<float> &line_widths);

        /** Get the color value of each line

            Values are mapped through the colormap of the axes when the
            lines are drawn. An empty vector gives all lines the color of
            the line style.

            @return Colormap value of each observation, empty by default
        */
        const std::vector<double> &line_colors() const;

        /** Set the color value of each line

            Values are mapped through the colormap of the axes when the lines
            are drawn. There should be one value per observation; missing
            values use the first one. The figure is redrawn.

            @param line_colors Colormap value of each observation
            @return Reference to this object, so calls can be chained
        */
        class parallel_lines &
        line_colors(const std::vector<double> &line_colors);

      public /* getters and setters bypassing the line_spec */:
      protected:
        /** Prepare the line style before the parallel lines are drawn

            Sets the line style to a solid line when it has no line style.
            When no line colors are set and the line style has no user
            color, the line takes the next color from the parent axes.
        */
        void maybe_update_line_spec();

      protected:
        /** Keep one axis per dimension of the data */
        void maybe_resize_axis();

        class line_spec line_spec_;
        std::vector<std::vector<double>> data_{};
        std::vector<class axis_type> axis_{};
        std::vector<float> line_widths_{};
        std::vector<double> line_colors_{};
        bool jitter_{true};
        bool visible_{true};

      private:
        // Width of the line of a data point
        float line_width_at(size_t i) const;
        std::set<float> distinct_line_widths() const;
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_PARALLEL_LINES_H
