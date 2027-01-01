//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_AXES_TYPE_H
#define MATPLOTPLUSPLUS_AXES_TYPE_H

#include <matplot/detail/config.h>

#include <matplot/util/colors.h>
#include <matplot/util/handle_types.h>
#include <matplot/util/keywords.h>

#include <matplot/core/axis_type.h>
#include <matplot/core/legend.h>
#include <matplot/core/line_spec.h>

#include <matplot/axes_objects/error_bar.h>
#include <matplot/axes_objects/function_line.h>
#include <matplot/axes_objects/histogram.h>
#include <matplot/axes_objects/line.h>

#include <optional>

namespace matplot {
    /** Axes in a figure that holds and draws plot objects

        The axes owns the plot objects in the figure, its axis settings,
        title, legend, grid and colormap. The `plot`, `bar`, `surf` and other
        member functions create plot objects and add them to the axes.

        @note An axes is one subplot: a plot area with its own set of x, y
        and z axes. The name is historical and comes from Matlab.
    */
    class MATPLOT_EXPORTS axes_type
        : public std::enable_shared_from_this<class axes_type> {
      public:
        /** Default insets of a subplot cell in `{left, bottom, right, top}`

            The `subplot` function uses these fractions to compute the
            position of the axes inside each subplot cell.
        */
        static constexpr std::array<float, 4> default_subplot_inset{.2f, .18f,
                                                                    .04f, .1f};
        /** Default axes position in the figure as `{x, y, width, height}` */
        static constexpr std::array<float, 4> default_axes_position{
            .13f, .11f, .775f, .815f};

      public:
        /** Create an axes with no parent figure

            The axes uses the default position and polar angle ticks from 0
            to 330 degrees.
        */
        axes_type();

        /** Create an axes on a figure with the default position

            @param parent Figure where the axes is drawn
        */
        explicit axes_type(class figure_type *parent);

        /** Create an axes on a figure at the given position

            @param parent Figure where the axes is drawn
            @param position Position as `{x, y, width, height}` fractions
        */
        axes_type(class figure_type *parent, std::array<float, 4> position);

        /** Create an axes on a figure handle with the default position

            @param parent Figure handle where the axes is drawn
        */
        explicit axes_type(figure_handle parent);

        /** Create an axes on a figure handle at the given position

            @param parent Figure handle where the axes is drawn
            @param position Position as `{x, y, width, height}` fractions
        */
        axes_type(figure_handle parent, std::array<float, 4> position);

        virtual ~axes_type() = default;

      public /* functions that operate the axes */:
        /** Draw the parent figure */
        void draw();

        /** Tell the parent figure that the axes changed */
        void touch();

        /** Add a plot object to the axes

            When next_plot_replace is true, the existing objects are removed
            and the color order index is reset before adding the object. The
            settings that the previous plot functions changed, such as the
            reversed y axis of a heatmap, also return to what they were. The
            settings that the user changed do not.

            @param obj Object to add to the axes
        */
        void emplace_object(axes_object_handle obj);

        /** Add a plot object derived from axes_object to the axes

            @param obj Object to add to the axes
        */
        template <class T> void emplace_object(std::shared_ptr<T> obj) {
            std::enable_if_t<std::is_base_of_v<axes_object, T>,
                             axes_object_handle>
                ah = std::dynamic_pointer_cast<axes_object>(obj);
            emplace_object(ah);
        }

        /** Run commands to plot axes on the parent figure */
        void run_commands();

        /** Run draw commands to draw the axes on the backend

            Draws the background, grid, box, axes, labels, title, legend and
            the child objects.
        */
        void run_draw_commands();

        /** Run one command on the parent figure

            @param command Gnuplot command, indented before sending
        */
        void run_command(const std::string &command);

        /** Add a comment to the parent figure commands

            @param command Comment text, sent as `# command`
        */
        void include_comment(const std::string &command);

        /** Check the type of axes

            @return Whether the first child object is a 3D plot
        */
        bool is_3d();

        /** Check whether the first child is a 3D map

            @return Whether the first child object is a 3D map
        */
        bool is_3d_map();

        /** Check whether the first child is a 2D plot

            @return Whether the first child is 2D, or the axes is empty
        */
        bool is_2d();

        /** Check whether the axes holds a polar plot

            @return Whether the first child object is a polar plot
        */
        bool is_polar();

        /** Copy the axes and add the copy to another figure

            @param parent Figure handle that receives the copy
            @return Handle to the new copy of the axes
        */
        axes_handle copy(figure_handle parent);

        /** Get the x and y limits of all child objects

            @return `{xmin, xmax, ymin, ymax}` of all child objects, or
            `{-10, 10, -10, 10}` when there are no children
        */
        std::array<double, 4> child_limits() const;

        /** Get the z limits of all the child objects

            @return Minimum and maximum z values of all child objects, or
            `{-10, 10}` when there are no children
        */
        std::array<double, 2> child_z_limits() const;

      public /* axes limits and axis ratios */:
        /** Set the x and y axis limits

            Switches both axes to manual limits.

            @param limits_x_y `{xmin, xmax, ymin, ymax}`
        */
        void axis(const std::array<double, 4> &limits_x_y);

        /** Show or hide the axes

            Hiding the axes also shows its title.

            @param v True to show the axes, false to hide it
        */
        void axis(bool v);

        /** Set the x, y, y2 and z axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void axis(keyword_automatic_type automatic);

        /** Set the x, y, y2 and z axis limits to manual

            @param manual Keyword tag `manual`
        */
        void axis(keyword_manual_type manual);

        /** Reverse the y axis

            @param ij Keyword tag `ij`
        */
        void axis(keyword_ij_type ij);

        /** Make one unit the same length on the x and y axes

            Changes the axis limits so the drawing looks proportional. Does
            nothing when the axes has no children.

            @param equal Keyword tag `equal`
        */
        void axis(keyword_equal_type equal);

        /** Make the axis limits tight around the child objects

            Sets the x and y limits to the child limits, and the z limits for
            a 3D plot that is not a 3D map. Does nothing when the axes has no
            children.

            @param tight Keyword tag `tight`
        */
        void axis(keyword_tight_type tight);

        /** Make the axes box square

            Shrinks the longer side of the axes so the width equals the
            height. The axes stays centered. The limits do not change, so one
            unit can have different lengths on x and y.

            @param square Keyword tag `square`
        */
        void axis(keyword_square_type square);

      public /* properties */:
        /** Get the axes position in the figure

            @return `{x, y, width, height}` as fractions of the figure size
        */
        const std::array<float, 4> &position() const;

        /** Set the axes position in the figure

            @param position `{x, y, width, height}` as fractions of the figure
            size
        */
        void position(const std::array<float, 4> &position);

        /** Get the azimuth view angle of the axes

            @return Azimuth in degrees; -37.5 by default
        */
        float azimuth() const;

        /** Set the azimuth view angle of the axes

            When this is the only axes in the figure and the figure is not
            quiet, the view is updated and the figure is redrawn immediately.

            @param azimuth Azimuth in degrees
        */
        void azimuth(float azimuth);

        /** Get the elevation view angle of the axes

            @return Elevation in degrees from -90 to 90; 30 by default
        */
        float elevation() const;

        /** Set the elevation view angle of the axes

            When this is the only axes in the figure and the figure is not
            quiet, the view is updated and the figure is redrawn immediately.

            @param elevation Elevation in degrees from -90 to 90
        */
        void elevation(float elevation);

        /** Get the azimuth and elevation view angles of the axes

            @return Azimuth and elevation in degrees
        */
        std::pair<float, float> view() const;

        /** Set the azimuth and elevation view angles of the axes

            When this is the only axes in the figure and the figure is not
            quiet, the view is updated and the figure is redrawn immediately.

            @param azimuth Azimuth in degrees
            @param elevation Elevation in degrees from -90 to 90
        */
        void view(float azimuth, float elevation);

        /** Add angles to the current view of the axes

            @param azimuth Angle added to the azimuth in degrees
            @param elevation Angle added to the elevation in degrees
        */
        void rotate(float azimuth, float elevation);

        /** Get the left edge of the axes as a fraction of the figure width

            @return Left edge of the axes from 0 to 1
        */
        const float &x_origin() const;

        /** Set the left edge of the axes as a fraction of the figure width

            @param x Left edge of the axes from 0 to 1
        */
        void x_origin(float x);

        /** Get the bottom edge of the axes as a fraction of the figure height

            @return Bottom edge of the axes from 0 to 1
        */
        const float &y_origin() const;

        /** Set the bottom edge of the axes as a fraction of the figure height

            @param y Bottom edge of the axes from 0 to 1
        */
        void y_origin(float y);

        /** Get the width of the axes as a fraction of the figure width

            @return Width of the axes from 0 to 1
        */
        const float &width() const;

        /** Set the width of the axes as a fraction of the figure width

            @param w Width of the axes from 0 to 1
        */
        void width(float w);

        /** Get the height of the axes as a fraction of the figure height

            @return Height of the axes from 0 to 1
        */
        const float &height() const;

        /** Set the height of the axes as a fraction of the figure height

            @param h Height of the axes from 0 to 1
        */
        void height(float h);

        /** Get the x axis

            @return Read-only reference to the x axis object
        */
        const class axis_type &x_axis() const;

        /** Get the x axis for modification

            @return Reference to the x axis object
        */
        class axis_type &x_axis();

        /** Get the x axis limits

            @return Minimum and maximum x values; the limits of the child
            objects when the axis is in automatic mode
        */
        std::array<double, 2> xlim() const;

        /** Set the x axis limits

            Switches the x axis to manual limits.

            @param lim Minimum and maximum x values
        */
        void xlim(const std::array<double, 2> &lim);

        /** Set the x axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void xlim(keyword_automatic_type automatic);

        /** Set the x axis limits to manual

            @param manual Keyword tag `manual`
        */
        void xlim(keyword_manual_type manual);

        /** Get the x axis label

            @return Text of the x axis label
        */
        const std::string &xlabel() const;

        /** Set the x axis label

            @param str Text of the label
        */
        void xlabel(std::string_view str);

        /** Get the x axis tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &xtickformat() const;

        /** Set the x axis tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void xtickformat(std::string_view str);

        /** Get the x axis tick values

            @return Positions along the x axis where ticks are drawn
        */
        const std::vector<double> &xticks() const;

        /** Set the x axis tick values

            @param ticks Positions along the x axis where ticks are drawn
        */
        void xticks(const std::vector<double> &ticks);

        /** Get the text of the x axis tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &xticklabels() const;

        /** Set the text of the x axis tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void xticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the x axis tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void xtickangle(double degrees);

        /** Get the rotation of the x axis tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double xtickangle();

        /** Get the top x axis

            @return Read-only reference to the top x axis object
        */
        const class axis_type &x2_axis() const;

        /** Get the top x axis for modification

            @return Reference to the top x axis object
        */
        class axis_type &x2_axis();

        /** Get the top x axis limits

            @return Minimum and maximum x values on the top x axis
        */
        std::array<double, 2> x2lim() const;

        /** Set the top x axis limits

            Switches the top x axis to manual limits.

            @param lim Minimum and maximum x values
        */
        void x2lim(const std::array<double, 2> &lim);

        /** Set the top x axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void x2lim(keyword_automatic_type automatic);

        /** Set the top x axis limits to manual

            @param manual Keyword tag `manual`
        */
        void x2lim(keyword_manual_type manual);

        /** Get the top x axis label

            @return Text of the top x axis label
        */
        const std::string &x2label() const;

        /** Set the top x axis label

            @param str Text of the label
        */
        void x2label(std::string_view str);

        /** Get the top x axis tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &x2tickformat() const;

        /** Set the top x axis tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void x2tickformat(std::string_view str);

        /** Get the top x axis tick values

            @return Positions along the top x axis where ticks are drawn
        */
        const std::vector<double> &x2ticks() const;

        /** Set the top x axis tick values

            @param ticks Positions where ticks are drawn on the top x axis
        */
        void x2ticks(const std::vector<double> &ticks);

        /** Get the text of the top x axis tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &x2ticklabels() const;

        /** Set the text of the top x axis tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void x2ticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the top x axis tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void x2tickangle(double degrees);

        /** Get the rotation of the top x axis tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double x2tickangle();

        /** Get the y axis

            @return Read-only reference to the y axis object
        */
        const class axis_type &y_axis() const;

        /** Get the y axis for modification

            @return Reference to the y axis object
        */
        class axis_type &y_axis();

        /** Get the y axis limits

            @return Minimum and maximum y values; the limits of the child
            objects when the axis is in automatic mode
        */
        std::array<double, 2> ylim() const;

        /** Set the y axis limits

            Switches the y axis to manual limits.

            @param lim Minimum and maximum y values
        */
        void ylim(const std::array<double, 2> &lim);

        /** Set the y axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void ylim(keyword_automatic_type automatic);

        /** Set the y axis limits to manual

            @param manual Keyword tag `manual`
        */
        void ylim(keyword_manual_type manual);

        /** Get the y axis label

            @return Text of the y axis label
        */
        const std::string &ylabel() const;

        /** Set the y axis label

            @param str Text of the label
        */
        void ylabel(std::string_view str);

        /** Get the y axis tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &ytickformat() const;

        /** Set the y axis tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void ytickformat(std::string_view str);

        /** Get the y axis tick values

            @return Positions along the y axis where ticks are drawn
        */
        const std::vector<double> &yticks() const;

        /** Set the y axis tick values

            @param ticks Positions along the y axis where ticks are drawn
        */
        void yticks(const std::vector<double> &ticks);

        /** Get the text of the y axis tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &yticklabels() const;

        /** Set the text of the y axis tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void yticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the y axis tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void ytickangle(double degrees);

        /** Get the rotation of the y axis tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double ytickangle();

        /** Get the right y axis

            @return Read-only reference to the right y axis object
        */
        const class axis_type &y2_axis() const;

        /** Get the right y axis for modification

            @return Reference to the right y axis object
        */
        class axis_type &y2_axis();

        /** Get the right y axis limits

            @return Minimum and maximum y values on the right y axis
        */
        std::array<double, 2> y2lim() const;

        /** Set the right y axis limits

            Switches the right y axis to manual limits.

            @param lim Minimum and maximum y values
        */
        void y2lim(const std::array<double, 2> &lim);

        /** Set the right y axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void y2lim(keyword_automatic_type automatic);

        /** Set the right y axis limits to manual

            @param manual Keyword tag `manual`
        */
        void y2lim(keyword_manual_type manual);

        /** Get the right y axis label

            @return Text of the right y axis label
        */
        const std::string &y2label() const;

        /** Set the right y axis label

            @param str Text of the label
        */
        void y2label(std::string_view str);

        /** Get the right y axis tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &y2tickformat() const;

        /** Set the right y axis tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void y2tickformat(std::string_view str);

        /** Get the right y axis tick values

            @return Positions along the right y axis where ticks are drawn
        */
        const std::vector<double> &y2ticks() const;

        /** Set the right y axis tick values

            @param ticks Positions where ticks are drawn on the right y axis
        */
        void y2ticks(const std::vector<double> &ticks);

        /** Get the text of the right y axis tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &y2ticklabels() const;

        /** Set the text of the right y axis tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void y2ticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the right y axis tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void y2tickangle(double degrees);

        /** Get the rotation of the right y axis tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double y2tickangle();

        /** Get the z axis

            @return Read-only reference to the z axis object
        */
        const class axis_type &z_axis() const;

        /** Get the z axis for modification

            @return Reference to the z axis object
        */
        class axis_type &z_axis();

        /** Get the z axis limits

            @return Minimum and maximum z values; the limits of the child
            objects when the axis is in automatic mode
        */
        std::array<double, 2> zlim() const;

        /** Set the z axis limits

            Switches the z axis to manual limits.

            @param lim Minimum and maximum z values
        */
        void zlim(const std::array<double, 2> &lim);

        /** Set the z axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void zlim(keyword_automatic_type automatic);

        /** Set the z axis limits to manual

            @param manual Keyword tag `manual`
        */
        void zlim(keyword_manual_type manual);

        /** Get the z axis label

            @return Text of the z axis label
        */
        const std::string &zlabel() const;

        /** Set the z axis label

            @param str Text of the label
        */
        void zlabel(std::string_view str);

        /** Get the z axis tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &ztickformat() const;

        /** Set the z axis tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void ztickformat(std::string_view str);

        /** Get the z axis tick values

            @return Positions along the z axis where ticks are drawn
        */
        const std::vector<double> &zticks() const;

        /** Set the z axis tick values

            @param ticks Positions along the z axis where ticks are drawn
        */
        void zticks(const std::vector<double> &ticks);

        /** Get the text of the z axis tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &zticklabels() const;

        /** Set the text of the z axis tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void zticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the z axis tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void ztickangle(double degrees);

        /** Get the rotation of the z axis tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double ztickangle();

        /** Get the colorbar axis

            @return Read-only reference to the colorbar axis object
        */
        const class axis_type &cb_axis() const;

        /** Get the colorbar axis for modification

            @return Reference to the colorbar axis object
        */
        class axis_type &cb_axis();

        /** Get the colorbar axis limits

            @return Minimum and maximum values shown by the colorbar
        */
        std::array<double, 2> cblim() const;

        /** Set the colorbar axis limits

            Switches the colorbar axis to manual limits.

            @param lim Minimum and maximum values shown by the colorbar
        */
        void cblim(const std::array<double, 2> &lim);

        /** Set the colorbar axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void cblim(keyword_automatic_type automatic);

        /** Set the colorbar axis limits to manual

            @param manual Keyword tag `manual`
        */
        void cblim(keyword_manual_type manual);

        /** Get the colorbar label

            @return Text of the colorbar label
        */
        const std::string &cblabel() const;

        /** Set the colorbar label

            @param str Text of the label
        */
        void cblabel(std::string_view str);

        /** Get the colorbar tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &cbtickformat() const;

        /** Set the colorbar tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void cbtickformat(std::string_view str);

        /** Get the colorbar tick values

            @return Values along the colorbar where ticks are drawn
        */
        const std::vector<double> &cbticks() const;

        /** Set the colorbar tick values

            @param ticks Values along the colorbar where ticks are drawn
        */
        void cbticks(const std::vector<double> &ticks);

        /** Get the text of the colorbar tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &cbticklabels() const;

        /** Set the text of the colorbar tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void cbticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the colorbar tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void cbtickangle(double degrees);

        /** Get the rotation of the colorbar tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double cbtickangle();

        /** Check whether the colorbar is vertical

            @return True for a vertical colorbar, false for horizontal
        */
        bool cb_vertical() const;

        /** Set whether the colorbar is vertical

            @param cb_vertical True for a vertical colorbar, false for
            horizontal
        */
        void cb_vertical(bool cb_vertical);

        /** Check whether the colorbar is inside the axes

            @return True when the colorbar is inside the axes; false by default
        */
        bool cb_inside() const;

        /** Set whether the colorbar is inside the axes

            When false and the colorbar is visible, the axes margins reserve
            space for the colorbar.

            @param cb_inside True when the colorbar is inside the axes
        */
        void cb_inside(bool cb_inside);

        /** Get the colorbar position relative to the axes

            @return `{x, y, width, height}` as fractions of the axes position,
            or all zeros for the automatic position
        */
        const std::array<float, 4> &cb_position() const;

        /** Set the colorbar position relative to the axes

            All zeros selects the automatic position. Otherwise the position
            is a fraction of the axes position, and the colorbar is vertical
            when its width is less than or equal to its height.

            @param cb_position `{x, y, width, height}` fractions of the axes
            position, or all zeros for the automatic position
        */
        void cb_position(const std::array<float, 4> &cb_position);

        /** Get the radial axis of a polar plot

            @return Read-only reference to the radial axis object
        */
        const class axis_type &r_axis() const;

        /** Get the radial axis of a polar plot for modification

            @return Reference to the radial axis object
        */
        class axis_type &r_axis();

        /** Get the radial axis limits

            @return Minimum and maximum radius values
        */
        std::array<double, 2> rlim() const;

        /** Set the radial axis limits

            Switches the radial axis to manual limits.

            @param lim Minimum and maximum radius values
        */
        void rlim(const std::array<double, 2> &lim);

        /** Set the radial axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void rlim(keyword_automatic_type automatic);

        /** Set the radial axis limits to manual

            @param manual Keyword tag `manual`
        */
        void rlim(keyword_manual_type manual);

        /** Get the radial axis label

            @return Text of the radial axis label
        */
        const std::string &rlabel() const;

        /** Set the radial axis label

            @param str Text of the label
        */
        void rlabel(std::string_view str);

        /** Get the radial axis tick label format

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &rtickformat() const;

        /** Set the radial axis tick label format

            @param str Gnuplot format string, or `auto`, `usd`, `degrees` or
            `percentage`
        */
        void rtickformat(std::string_view str);

        /** Get the radial axis tick values

            @return Radius values where ticks are drawn
        */
        const std::vector<double> &rticks() const;

        /** Set the radial axis tick values

            @param ticks Radius values where ticks are drawn
        */
        void rticks(const std::vector<double> &ticks);

        /** Get the text of the radial axis tick labels

            @return Text of each tick label
        */
        const std::vector<std::string> &rticklabels() const;

        /** Set the text of the radial axis tick labels

            An empty list also clears the tick values.

            @param labels Text of each tick label
        */
        void rticklabels(const std::vector<std::string> &labels);

        /** Set the rotation of the radial axis tick labels

            @param degrees Rotation in degrees; 0 means no rotation
        */
        void rtickangle(double degrees);

        /** Get the rotation of the radial axis tick labels

            @return Rotation in degrees; 0 means no rotation
        */
        double rtickangle();

        /** Get the angular axis of a polar plot

            @return Read-only reference to the angular axis object
        */
        const class axis_type &t_axis() const;

        /** Get the angular axis of a polar plot for modification

            @return Reference to the angular axis object
        */
        class axis_type &t_axis();

        /** Get the angular axis limits

            @return Minimum and maximum angle values
        */
        std::array<double, 2> tlim() const;

        /** Set the angular axis limits

            Switches the angular axis to manual limits.

            @param lim Minimum and maximum angle values
        */
        void tlim(const std::array<double, 2> &lim);

        /** Set the angular axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void tlim(keyword_automatic_type automatic);

        /** Set the angular axis limits to manual

            @param manual Keyword tag `manual`
        */
        void tlim(keyword_manual_type manual);

        /** Replace the angular axis

            @param t_axis Angular axis object to copy
        */
        void t_axis(const class axis_type &t_axis);

        /** Check whether the title is visible

            @return True when the title is drawn; false by default
        */
        bool title_visible() const;

        /** Set whether the title is visible

            Setting a non-empty title also makes the title visible.

            @param title_visible True to show the title
        */
        void title_visible(bool title_visible);

        /** Check whether the axes is visible

            @return True when the axes, its box and its ticks are drawn
        */
        bool visible() const;

        /** Show or hide the axes

            @param visible True to show the axes, false to hide it
        */
        void visible(bool visible);

        /** Set the x, y, y2 and z axis limits to automatic

            @param automatic Keyword tag `automatic`
        */
        void limits_mode(keyword_automatic_type automatic);

        /** Set the x, y, y2 and z axis limits to manual

            @param manual Keyword tag `manual`
        */
        void limits_mode(keyword_manual_type manual);

        /** Set whether the x, y, y2 and z limits are automatic

            @param automatic True for automatic limits, false for manual
        */
        void limits_mode_automatic(bool automatic);

        /** Check whether all limits are automatic

            @return True when the x, y, y2 and z limits are automatic
        */
        bool limits_mode_automatic() const;

        /** Set whether the x, y, y2 and z limits are manual

            @param automatic True for manual limits, false for automatic
        */
        void limits_mode_manual(bool automatic);

        /** Check whether all limits are manual

            @return True when the x, y, y2 and z limits are manual
        */
        bool limits_mode_manual() const;

        /** Get the title of the axes

            @return Text of the title
        */
        const std::string &title() const;

        /** Set the title of the axes

            The title is shown when the text is not empty. When this is the
            only axes in the figure and the figure is not quiet, the title is
            updated and the figure is redrawn immediately.

            @param title Text of the title
        */
        void title(std::string_view title);

        /** Check whether enhanced text in the title is enabled

            @return True when enhanced text markup is enabled; true by default
        */
        bool title_enhanced() const;

        /** Set whether enhanced text in the title is enabled

            When enabled, bold and italic weight from the title font weight
            are added to the gnuplot title markup.

            @param title_enhanced True to enable enhanced text
        */
        void title_enhanced(bool title_enhanced);

        /** Check whether the axes aspect ratio is automatic

            @return True when the axes fills its position; true by default
        */
        bool axes_aspect_ratio_auto() const;

        /** Set whether the axes aspect ratio is automatic

            @param axes_aspect_ratio_auto True for an automatic aspect ratio
        */
        void axes_aspect_ratio_auto(bool axes_aspect_ratio_auto);

        /** Get the axes aspect ratio

            @return Aspect ratio used when automatic aspect ratio is off; 1 by
            default
        */
        float axes_aspect_ratio() const;

        /** Set the axes aspect ratio

            Turns automatic aspect ratio off. A manual ratio sets the gnuplot
            size ratio in 2D and equal x, y and z scales in 3D.

            @param x Height-to-width ratio of the drawing area
        */
        void axes_aspect_ratio(float x);

        /** Get the font name

            @return Font name, or the parent figure font when none was set
        */
        const std::string &font() const;

        /** Set the font name

            @param font Font name
        */
        void font(std::string_view font);

        /** Get the font size

            @return Font size in points, or the parent figure font size when
            none was set
        */
        float font_size() const;

        /** Set the font size

            @param font_size Font size in points
        */
        void font_size(float font_size);

        /** Get the font weight

            @return Font weight string; "normal" by default
        */
        const std::string &font_weight() const;

        /** Set the font weight

            It is the style of the tick labels: "normal", "bold" or "italic".

            @param font_weight Font weight string
        */
        void font_weight(std::string_view font_weight);

        /** Get the multiplier of the title font size

            @return Multiplier applied to the font size to compute the title
            font size; 1.1 by default
        */
        float title_font_size_multiplier() const;

        /** Set the multiplier of the title font size

            @param title_font_size_multiplier Multiplier applied to the font
            size to compute the title font size
        */
        void title_font_size_multiplier(float title_font_size_multiplier);

        /** Get the title font weight

            @return Font weight string; "bold" by default
        */
        const std::string &title_font_weight() const;

        /** Set the title font weight

            "bold" and "italic" wrap the enhanced title text in markup.

            @param title_font_weight Font weight string
        */
        void title_font_weight(std::string_view title_font_weight);

        /** Get the title text color

            @return Color as `{alpha, red, green, blue}` from 0 to 1
        */
        const color_array &title_color() const;

        /** Set the title text color

            @param title_color Color as `{alpha, red, green, blue}` from 0 to
            1
        */
        void title_color(const color_array &title_color);

        /** Get the axes background color

            @return Color as `{alpha, red, green, blue}` from 0 to 1
        */
        const color_array &color() const;

        /** Set the axes background color

            @param color Color as `{alpha, red, green, blue}` from 0 to 1,
            where alpha 0 is opaque
        */
        void color(const color_array &color);

        /** Set the axes background color from red, green and blue values

            The color is opaque.

            @param color Red, green and blue values from 0 to 1
        */
        void color(const std::array<float, 3> &color);

        /** Set the axes background color from a color name or code

            @param c Color name, single character or hex string
        */
        void color(std::string_view c);

        /** Set the axes background color from a named color

            @param c Named color constant
        */
        void color(const enum color &c);

        /** Get the color order used for new plot objects

            @return Colors as `{alpha, red, green, blue}` from 0 to 1
        */
        const std::vector<color_array> &colororder() const;

        /** Set the color order used for new plot objects

            @param colororder Colors as `{alpha, red, green, blue}` from 0 to 1
        */
        void colororder(const std::vector<color_array> &colororder);

        /** Set the color order from colors of any type accepted by to_array

            @param order Colors converted to color arrays one by one
        */
        template <class T> void colororder(const std::vector<T> &order) {
            std::vector<color_array> cs;
            for (const auto &c : order) {
                cs.emplace_back(to_array(c));
            }
            colororder(cs);
        }

        /** Get the index of the next color in the color order

            @return Index in the color order; 0 by default
        */
        size_t colororder_index() const;

        /** Set the index of the next color in the color order

            @param colororder_index Index in the color order
        */
        void colororder_index(size_t colororder_index);

        /** Advance the color order index and wrap to 0 at the end */
        void bump_colororder_index();

        /** Give the current style of the line style order to a line

            A line that has a style of its own keeps it.

            @param spec Line specification to change
        */
        void apply_line_style_order(class line_spec &spec) const;

        /** Get the next color in the color order and advance the index

            @return Color as `{alpha, red, green, blue}` from 0 to 1
        */
        color_array get_color_and_bump();

        /** Get the color of the major grid lines

            @return Color as `{alpha, red, green, blue}` from 0 to 1
        */
        const color_array grid_color() const;

        /** Set the color of the major grid lines

            @param grid_color Color as `{alpha, red, green, blue}` from 0 to 1
        */
        void grid_color(const color_array &grid_color);

        /** Get the alpha of the major grid lines

            @return Alpha from 0 (opaque) to 1 (transparent)
        */
        float grid_alpha() const;

        /** Set the alpha of the major grid lines

            @param grid_alpha Alpha from 0 (opaque) to 1 (transparent)
        */
        void grid_alpha(float grid_alpha);

        /** Check whether plot handles are visible

            Functions that use the current axes, such as plot() and gca(),
            leave hidden axes alone.

            @return Whether plot handles are visible; true by default
        */
        bool handle_visibility() const;

        /** Set whether plot handles are visible

            Functions that use the current axes, such as plot() and gca(),
            leave hidden axes alone: they use the last axes that are not
            hidden, or new axes. Hidden axes are still drawn.

            @param handle_visibility Whether plot handles are visible
        */
        void handle_visibility(bool handle_visibility);

        /** Get the alpha of the minor grid lines

            @return Alpha from 0 (opaque) to 1 (transparent)
        */
        float minor_grid_alpha() const;

        /** Set the alpha of the minor grid lines

            @param minor_grid_alpha Alpha from 0 (opaque) to 1 (transparent)
        */
        void minor_grid_alpha(float minor_grid_alpha);

        /** Get the color of the minor grid lines

            @return Color as `{alpha, red, green, blue}` from 0 to 1
        */
        const color_array minor_grid_color() const;

        /** Set the color of the minor grid lines

            @param minor_grid_color Color as `{alpha, red, green, blue}` from 0
            to 1
        */
        void minor_grid_color(const color_array &minor_grid_color);

        /** Get the line style of the minor grid lines

            @return Line style of the minor grid; dashed `"--"` by default
        */
        line_spec minor_grid_line_style() const;

        /** Set the line style of the minor grid lines

            @param minor_grid_line_style Line style for the minor grid lines
        */
        void minor_grid_line_style(line_spec minor_grid_line_style);

        /** Check whether the x, y and z grids are enabled

            @return True when the x, y and z grids are all enabled
        */
        bool grid() const;

        /** Enable or disable the x, y and z grids

            Marks the x, y and z grids as user-defined, so automatic grid
            settings do not overwrite them.

            @param grid True to draw grid lines on the x, y and z axes
        */
        void grid(bool grid);

        /** Check whether the x, y and z minor grids are enabled

            @return True when the x, y and z minor grids are all enabled
        */
        bool minor_grid() const;

        /** Enable or disable minor grid lines on the x, y and z axes

            Marks the x, y and z grids as user-defined.

            @param minor_grid True to draw minor grid lines on x, y and z
        */
        void minor_grid(bool minor_grid);

        /** Check whether the x grid is enabled

            @return True when grid lines are drawn on the x axis
        */
        bool x_grid() const;

        /** Enable or disable grid lines on the x axis

            Marks the x grid as user-defined.

            @param x_grid True to draw grid lines on the x axis
        */
        void x_grid(bool x_grid);

        /** Check whether the x minor grid is enabled

            @return True when minor grid lines are drawn on the x axis
        */
        bool x_minor_grid() const;

        /** Enable or disable minor grid lines on the x axis

            Marks the x minor grid as user-defined.

            @param x_minor_grid True to draw minor grid lines on the x axis
        */
        void x_minor_grid(bool x_minor_grid);

        /** Check whether the y grid is enabled

            @return True when grid lines are drawn on the y axis
        */
        bool y_grid() const;

        /** Enable or disable grid lines on the y axis

            Marks the y grid as user-defined.

            @param y_grid True to draw grid lines on the y axis
        */
        void y_grid(bool y_grid);

        /** Check whether the y minor grid is enabled

            @return True when minor grid lines are drawn on the y axis
        */
        bool y_minor_grid() const;

        /** Enable or disable minor grid lines on the y axis

            Marks the y minor grid as user-defined.

            @param y_minor_grid True to draw minor grid lines on the y axis
        */
        void y_minor_grid(bool y_minor_grid);

        /** Check whether the z grid is enabled

            @return True when grid lines are drawn on the z axis
        */
        bool z_grid() const;

        /** Enable or disable grid lines on the z axis

            Marks the z grid as user-defined.

            @param z_grid True to draw grid lines on the z axis
        */
        void z_grid(bool z_grid);

        /** Check whether the z minor grid is enabled

            @return True when minor grid lines are drawn on the z axis
        */
        bool z_minor_grid() const;

        /** Enable or disable minor grid lines on the z axis

            Marks the z minor grid as user-defined.

            @param z_minor_grid True to draw minor grid lines on the z axis
        */
        void z_minor_grid(bool z_minor_grid);

        /** Check whether the radial grid is enabled

            @return True when polar grid lines are drawn on the radial axis
        */
        bool r_grid() const;

        /** Enable or disable polar grid lines on the radial axis

            Marks the radial grid as user-defined.

            @param r_grid True to draw polar grid lines
        */
        void r_grid(bool r_grid);

        /** Check whether the radial minor grid is enabled

            @return True when minor polar grid lines are drawn
        */
        bool r_minor_grid() const;

        /** Enable or disable minor polar grid lines

            Marks the radial minor grid as user-defined.

            @param r_minor_grid True to draw minor polar grid lines
        */
        void r_minor_grid(bool r_minor_grid);

        /** Get the line style of the major grid lines

            @return Line style of the grid; solid `"-"` by default
        */
        line_spec grid_line_style() const;

        /** Set the line style of the major grid lines

            @param grid_line_style Line style for the grid lines
        */
        void grid_line_style(line_spec grid_line_style);

        /** Get the line style order for child objects

            The styles are separated by "|", as in "-|--|:".

            @return Line style order string; `"-"` by default
        */
        const std::string &line_style_order() const;

        /** Set the line style order for child objects

            The styles are separated by "|", as in "-|--|:". A line without a
            color and a style of its own takes the current one. The next style
            comes after all the colors of colororder() were used, so set the
            order before the lines are plotted, with hold on.

            @param line_style_order Line style order string
        */
        void line_style_order(std::string_view line_style_order);

        /** Get the index in the line style order

            It is the zero-based position of the style of the next line.

            @return Index in the line style order; 0 by default
        */
        size_t line_style_order_index() const;

        /** Set the index in the line style order

            It is the zero-based position of the style of the next line. New
            plots start from 0 when hold is off.

            @param line_style_order_index Index in the line style order
        */
        void line_style_order_index(size_t line_style_order_index);

        /** Get the line width of the axes box and border

            @return Line width in gnuplot linewidth units; 0.5 by default
        */
        float line_width() const;

        /** Set the line width of the axes box and border

            @param line_width Line width in gnuplot linewidth units
        */
        void line_width(float line_width);

        /** Check whether the next plot replaces the existing objects

            @return True when the next object removes the existing children;
            true by default
        */
        bool next_plot_replace() const;

        /** Set whether the next plot replaces the existing objects

            @param next_plot_replace True to remove existing objects before
            adding the next object
        */
        void next_plot_replace(bool next_plot_replace);

        /** Check whether new plots keep the existing objects

            @return True when new objects are added to the existing children
        */
        bool hold() const;

        /** Keep or replace the existing objects on new plots

            @param v True to keep the existing objects, false to replace them
        */
        void hold(bool v);

        /** Get the plot objects in the axes

            @return Plot objects in the axes, in draw order
        */
        const std::vector<std::shared_ptr<axes_object>> &children() const;

        /** Replace the plot objects in the axes

            @param children Plot objects to draw in the axes
        */
        void
        children(const std::vector<std::shared_ptr<axes_object>> &children);

        /** Remove all plot objects and reset the axes state

            Removes the children and legend, resets the color order index,
            switches the x, y, y2 and z limits to automatic, unreverses the x
            and y axes and turns off the minor grid. Log scales show the
            minor grid again, unless grid(), minor_grid(), x_grid() or
            x_minor_grid() (or their y and z versions) chose the grid.
        */
        void clear();

        /** Get the legend of the axes

            @return Handle to the legend, or nullptr when there is no legend
        */
        const legend_handle &legend() const;

        /** Set the legend of the axes

            @param legend Handle to the legend
        */
        void legend(const legend_handle &legend);

        /** Set the legend text for each plot object

            Creates the legend when the axes has none.

            @param names Legend text, one for each object in the axes
        */
        void legend(const std::vector<std::string> &names);

        /** Check whether the box around the axes is drawn

            @return True when the box is drawn; true by default
        */
        bool box() const;

        /** Show or hide the box around the axes

            @param box True to draw the box around the axes
        */
        void box(bool box);

        /** Check whether the 3D box shows all borders

            @return True when the 3D box shows all borders; false by default
        */
        bool box_full() const;

        /** Set whether the 3D box shows all borders

            Enabling it also enables the box.

            @param box True to show all borders of the 3D box
        */
        void box_full(bool box);

        /** Get the colormap of the axes

            @return Palette colors as RGB or RGBA components from 0 to 1
        */
        const std::vector<std::vector<double>> &colormap() const;

        /** Set the colormap of the axes

            @param colormap Palette colors as RGB or RGBA components from 0 to 1
        */
        void colormap(const std::vector<std::vector<double>> &colormap);

        /** Interpolate the colormap at a value

            @param value Value in the range from min to max
            @param min Minimum value of the range
            @param max Maximum value of the range
            @return Color as `{alpha, red, green, blue}` from 0 to 1, where
            alpha 0 is opaque
        */
        color_array colormap_interpolation(double value, double min,
                                           double max);

        /** Get the maximum number of colors in the palette

            @return Maximum number of colors; 0 uses all colors in the
            colormap
        */
        size_t max_colors() const;

        /** Set the maximum number of colors in the palette

            When not 0, the palette colors are interpolated from the colormap
            and gnuplot is told to use at most this many colors.

            @param max_colors Maximum number of colors, or 0 for all colors
        */
        void max_colors(size_t max_colors);

        /** Check whether the colorbar is visible

            @return True when the colorbar is shown; false by default
        */
        bool color_box() const;

        /** Show or hide the colorbar

            @param color_box True to show the colorbar, false to hide it
        */
        void color_box(bool color_box);

        /** Get the range of the colorbar

            @return Minimum and maximum values shown by the colorbar
        */
        const std::pair<double, double> color_box_range() const;

        /** Set the range of the colorbar

            Switches the colorbar axis to manual limits.

            @param color_box_range Minimum and maximum values shown by the
            colorbar
        */
        void color_box_range(const std::pair<double, double> &color_box_range);

        /** Set the range of the colorbar to two values

            @param cb_min Minimum value shown by the colorbar
            @param cb_max Maximum value shown by the colorbar
        */
        void color_box_range(double cb_min, double cb_max);

        /** Check whether the colorbar uses a log scale

            @return True when the colorbar axis scale is log
        */
        bool color_box_log_scale() const;

        /** Set whether the colorbar uses a log scale

            With a log scale, each power of ten takes the same part of the
            colormap, and values that are zero or negative have no color.

            @param color_box_log_scale True for a log scale
        */
        void color_box_log_scale(bool color_box_log_scale);

        /** Check whether the grid is drawn in front of plot objects

            @return True when the grid is in front; false by default
        */
        bool grid_front() const;

        /** Set whether the grid is drawn in front of plot objects

            @param grid_front True to draw the grid in front
        */
        void grid_front(bool grid_front);

        /** Get the parent figure

            @return Read-only pointer to the parent figure
        */
        const class figure_type *parent() const;

        /** Get the parent figure for modification

            @return Pointer to the parent figure
        */
        class figure_type *parent();

        /** Set the parent figure

            @param parent Figure that contains the axes
        */
        void parent(class figure_type *parent);

      public /* create plots on the axes */:
        /** Create a line plot with the given x and y values

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle plot(const std::vector<double> &x,
                         const std::vector<double> &y,
                         std::string_view line_spec = "");

        /** Create a line plot with x = 1, 2, ..., n

            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle plot(const std::vector<double> &y,
                         std::string_view line_spec = "");

        /** Create many line plots at once, separated by a line spec

            First two parameters are always 1) x and y or 2) y and line spec.
            If the first two parameters are x and y, the third parameter might
            be:
                1a) the line spec or 1b) x2 for the next plot
            If the first two parameters are y and line spec, the third
            parameter might be:
                2a) x2 for the next plot or 2b) y for the next plot
            This overload is case 1a, where the line spec separates the plots.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot call
            @return Handles to the lines created by every plot call
        */
        template <class... Args>
        std::vector<line_handle>
        plot(const std::vector<double> &x, const std::vector<double> &y,
             std::string_view line_spec, Args &&...args) {
            std::vector<line_handle> result;
            std::vector<line_handle> result_a =
                vectorize(this->plot(x, y, line_spec));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<line_handle> result_b =
                vectorize(this->plot(std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create many line plots at once, separated by the next x values

            This overload is case 1b of the parameter pack rules: x, y and x2
            for the next plot. See the overload with a line spec for the full
            list of cases.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param x2 X values for the next plot
            @param args Remaining arguments for another plot call
            @return Handles to the lines created by every plot call
        */
        template <class... Args>
        std::vector<line_handle>
        plot(const std::vector<double> &x, const std::vector<double> &y,
             const std::vector<double> &x2, Args &&...args) {
            std::vector<line_handle> result;
            std::vector<line_handle> result_a = vectorize(this->plot(x, y));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<line_handle> result_b =
                vectorize(this->plot(x2, std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create many line plots at once, starting from y and a line spec

            This overload is case 2 of the parameter pack rules: the line spec
            after y separates the plots. See the overload with a line spec
            after x and y for the full list of cases.

            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot call
            @return Handles to the lines created by every plot call
        */
        template <class... Args>
        std::vector<line_handle> plot(const std::vector<double> &y,
                                      std::string_view line_spec,
                                      Args &&...args) {
            std::vector<line_handle> result;
            std::vector<line_handle> result_a =
                vectorize(this->plot(y, line_spec));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<line_handle> result_b =
                vectorize(this->plot(std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create one line plot for each row of Y at the given x values

            @param x Positions along the x axis
            @param Y One vector of y values per line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per row of Y
        */
        std::vector<line_handle> plot(const std::vector<double> &x,
                                      const std::vector<std::vector<double>> &Y,
                                      std::string_view line_spec = "");

        /** Create one line plot for each row of Y with automatic x values

            Each row uses x = 1, 2, ..., n.

            @param Y One vector of y values per line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per row of Y
        */
        std::vector<line_handle> plot(const std::vector<std::vector<double>> &Y,
                                      std::string_view line_spec = "");

        /** Plot lines representing a colormap

            Plots the red, green and blue components of the colormap as lines
            and adds a marker line so gnuplot loads the palette.

            @param colormap Palette colors as RGB components from 0 to 1
            @return Handles to the red, green and blue lines and the marker
            line
        */
        std::vector<line_handle>
        rgbplot(const std::vector<std::vector<double>> &colormap);

        /** Create a 3D line plot

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle plot3(const std::vector<double> &x,
                          const std::vector<double> &y,
                          const std::vector<double> &z,
                          std::string_view line_spec = "");

        /** Create one 3D line plot for each row of X and Y with the same z

            @param X X values, one row per line
            @param Y Y values, one row per line
            @param z Z values shared by every line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per pair of rows
        */
        std::vector<line_handle>
        plot3(const std::vector<std::vector<double>> &X,
              const std::vector<std::vector<double>> &Y,
              const std::vector<double> &z, std::string_view line_spec = "");

        /** Create one 3D line plot for each row of X, Y and Z

            @param X X values, one row per line
            @param Y Y values, one row per line
            @param Z Z values, one row per line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per triple of rows
        */
        std::vector<line_handle>
        plot3(const std::vector<std::vector<double>> &X,
              const std::vector<std::vector<double>> &Y,
              const std::vector<std::vector<double>> &Z,
              std::string_view line_spec = "");

        /** Create many 3D line plots at once, separated by a line spec

            The rules match the plot function:
                Case 1a: x, y, z, line_spec, next_x, ...
                Case 1b: x, y, z, next_x, ...
                Case 2:  z, line_spec, next_x, ...
            This overload is case 1a.

            @param x Positions along the x axis of the first plot
            @param y Positions along the y axis of the first plot
            @param z Positions along the z axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot3 call
            @return Handles to the lines created by every plot3 call
        */
        template <class... Args>
        std::vector<line_handle>
        plot3(const std::vector<double> &x, const std::vector<double> &y,
              const std::vector<double> &z, std::string_view line_spec,
              Args &&...args) {
            std::vector<line_handle> result;
            std::vector<line_handle> result_a =
                vectorize(this->plot3(x, y, z, line_spec));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<line_handle> result_b =
                vectorize(this->plot3(std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create many 3D line plots at once, separated by the next x values

            This overload is case 1b of the plot3 rules: x, y, z and x2 for
            the next plot. See the overload with a line spec for the full list
            of cases.

            @param x Positions along the x axis of the first plot
            @param y Positions along the y axis of the first plot
            @param z Positions along the z axis of the first plot
            @param x2 X values for the next plot
            @param args Remaining arguments for another plot3 call
            @return Handles to the lines created by every plot3 call
        */
        template <class... Args>
        std::vector<line_handle>
        plot3(const std::vector<double> &x, const std::vector<double> &y,
              const std::vector<double> &z, const std::vector<double> &x2,
              Args &&...args) {
            std::vector<line_handle> result;
            std::vector<line_handle> result_a = vectorize(this->plot3(x, y, z));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<line_handle> result_b =
                vectorize(this->plot3(x2, std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create a stairs line plot

            The curve changes x first and then y at each step.

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the stairs object
        */
        stair_handle stairs(const std::vector<double> &x,
                            const std::vector<double> &y,
                            std::string_view line_spec = "");

        /** Create a stairs line plot with x = 1, 2, ..., n

            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the stairs object
        */
        stair_handle stairs(const std::vector<double> &y,
                            std::string_view line_spec = "");

        /** Create one stairs plot for each row of Y at the given x values

            @param x Positions along the x axis, shared by all plots
            @param Y One vector of y values per plot
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the stairs objects, one per row of Y
        */
        std::vector<stair_handle>
        stairs(const std::vector<double> &x,
               const std::vector<std::vector<double>> &Y,
               std::string_view line_spec = "");

        /** Create one stairs plot for each row of X and Y

            @param X X values, one row per plot
            @param Y Y values, one row per plot
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the stairs objects, one per pair of rows
        */
        std::vector<stair_handle>
        stairs(const std::vector<std::vector<double>> &X,
               const std::vector<std::vector<double>> &Y,
               std::string_view line_spec = "");

        /** Create one stairs plot for each row of Y with automatic x values

            Each row uses x = 1, 2, ..., n.

            @param Y One vector of y values per plot
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the stairs objects, one per row of Y
        */
        std::vector<stair_handle>
        stairs(const std::vector<std::vector<double>> &Y,
               std::string_view line_spec = "");

        /** Create many stairs plots at once, separated by a line spec

            The logic is analogous to the plot function:
                Case 1a: x, y, line_spec, next_x
                Case 1b: x, y, next_x
                Case 2 : y, line_spec, next_x
            This overload is case 1a.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another stairs call
            @return Handles to the stairs plots from every call
        */
        template <class... Args>
        std::vector<stair_handle>
        stairs(const std::vector<double> &x, const std::vector<double> &y,
               std::string_view line_spec, Args &&...args) {
            std::vector<stair_handle> result;
            std::vector<stair_handle> result_a =
                vectorize(this->stairs(x, y, line_spec));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<stair_handle> result_b =
                vectorize(this->stairs(std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create many stairs plots at once, separated by the next x values

            This overload is case 1b of the stairs rules: x, y and x2 for the
            next plot. See the overload with a line spec for the full list of
            cases.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param x2 X values for the next plot
            @param args Remaining arguments for another stairs call
            @return Handles to the stairs plots from every call
        */
        template <class... Args>
        std::vector<stair_handle>
        stairs(const std::vector<double> &x, const std::vector<double> &y,
               const std::vector<double> &x2, Args &&...args) {
            std::vector<stair_handle> result;
            std::vector<stair_handle> result_a = vectorize(this->stairs(x, y));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<stair_handle> result_b =
                vectorize(this->stairs(x2, std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create many stairs plots at once, starting from y and a line spec

            This overload is case 2 of the stairs rules: the line spec after
            y separates the plots. See the overload with a line spec after x
            and y for the full list of cases.

            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another stairs call
            @return Handles to the stairs plots from every call
        */
        template <class... Args>
        std::vector<stair_handle> stairs(const std::vector<double> &y,
                                         std::string_view line_spec,
                                         Args &&...args) {
            std::vector<stair_handle> result;
            std::vector<stair_handle> result_a =
                vectorize(this->stairs(y, line_spec));
            bool p = this->next_plot_replace();
            this->next_plot_replace(false);
            std::vector<stair_handle> result_b =
                vectorize(this->stairs(std::forward<Args>(args)...));
            this->next_plot_replace(p);
            result.insert(result.end(), result_a.begin(), result_a.end());
            result.insert(result.end(), result_b.begin(), result_b.end());
            return result;
        }

        /** Create an error bar plot with the same error in both directions

            @param x Positions along the x axis
            @param y Values along the y axis
            @param error Error added and subtracted around each value
            @param type Direction of the error bars
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the error bar object
        */
        error_bar_handle
        errorbar(const std::vector<double> &x, const std::vector<double> &y,
                 const std::vector<double> &error,
                 error_bar::type type = error_bar::type::vertical,
                 std::string_view line_spec = "");

        /** Create an error bar plot with separate errors for each direction

            @param x Positions along the x axis
            @param y Values along the y axis
            @param y_neg_delta Error subtracted below each y value
            @param y_pos_delta Error added above each y value
            @param x_neg_delta Error subtracted left of each x value
            @param x_pos_delta Error added right of each x value
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the error bar object
        */
        error_bar_handle errorbar(const std::vector<double> &x,
                                  const std::vector<double> &y,
                                  const std::vector<double> &y_neg_delta,
                                  const std::vector<double> &y_pos_delta,
                                  const std::vector<double> &x_neg_delta,
                                  const std::vector<double> &x_pos_delta,
                                  std::string_view line_spec = "");

        /** Create an error bar plot with vertical error bars

            A string in place of the error bar type means the error bars are
            vertical.

            @param x Positions along the x axis
            @param y Values along the y axis
            @param y_error Error added and subtracted around each y value
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the error bar object
        */
        error_bar_handle errorbar(const std::vector<double> &x,
                                  const std::vector<double> &y,
                                  const std::vector<double> &y_error,
                                  std::string_view line_spec);

        /** Create one filled area plot for each row of Y at the given x

            @param x Positions along the x axis
            @param Y One vector of y values per area
            @param base_value Y value where each area starts
            @param stacked True to stack each area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handles to the areas, one per row of Y
        */
        std::vector<filled_area_handle>
        area(const std::vector<double> &x,
             const std::vector<std::vector<double>> &Y, double base_value = 0.,
             bool stacked = true, std::string_view line_spec = "k-");

        /** Create a filled area plot from x and y

            @param x Positions along the x axis
            @param y Values along the y axis
            @param base_value Y value where the area starts
            @param stacked True to stack the area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handle to the filled area object
        */
        filled_area_handle area(const std::vector<double> &x,
                                const std::vector<double> &y,
                                double base_value = 0., bool stacked = true,
                                std::string_view line_spec = "k-");

        /** Create one filled area plot for each row of Y with automatic x

            Each area uses x = 1, 2, ..., n.

            @param Y One vector of y values per area
            @param base_value Y value where each area starts
            @param stacked True to stack each area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handles to the areas, one per row of Y
        */
        std::vector<filled_area_handle>
        area(const std::vector<std::vector<double>> &Y, double base_value = 0.,
             bool stacked = true, std::string_view line_spec = "k-");

        /** Create one filled area plot for each row of Y without a base value

            @param Y One vector of y values per area
            @param stacked True to stack each area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handles to the areas, one per row of Y
        */
        std::vector<filled_area_handle>
        area(const std::vector<std::vector<double>> &Y, bool stacked,
             std::string_view line_spec = "k-");

        /** Create a filled area plot from y with automatic x = 1, 2, ..., n

            @param y Values along the y axis
            @param base_value Y value where the area starts
            @param stacked True to stack the area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handle to the filled area object
        */
        filled_area_handle area(const std::vector<double> &y,
                                double base_value = 0., bool stacked = true,
                                std::string_view line_spec = "k-");

        /** Create a line plot from a function equation string

            @param equation Function expression
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        string_function_handle fplot(std::string_view equation,
                                     std::string_view line_spec = "");

        /** Create line plots from a list of function equation strings

            @param equations Function expressions
            @param line_specs Line styles, one per expression; missing styles
            use the color order
            @return Handles to the function line objects
        */
        std::vector<string_function_handle>
        fplot(std::vector<std::string> equations,
              std::vector<std::string> line_specs = {});

        /** Create a line plot from a function over a range

            @param equation Function `y = f(x)`
            @param x_range Minimum and maximum x values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle fplot(function_line::function_type equation,
                                   const std::array<double, 2> &x_range = {-5,
                                                                           5},
                                   std::string_view line_spec = "");

        /** Create a line plot from a function over the range -5 to 5

            @param equation Function `y = f(x)`
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle fplot(function_line::function_type equation,
                                   std::string_view line_spec);

        /** Create a parametric line plot from two functions

            @param function_x Function `x = f(t)`
            @param function_y Function `y = g(t)`
            @param t_range Minimum and maximum t values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle fplot(function_line::function_type function_x,
                                   function_line::function_type function_y,
                                   const std::array<double, 2> &t_range = {-5,
                                                                           5},
                                   std::string_view line_spec = "");

        /** Create a line plot for each function in a list over a range

            @param equations Functions `y = f(x)`
            @param x_range Minimum and maximum x values shared by all
            functions
            @param line_specs Line styles, one per function; missing styles
            use the color order
            @return Handles to the function line objects
        */
        std::vector<function_line_handle>
        fplot(const std::vector<function_line::function_type> &equations,
              const std::array<double, 2> &x_range = {-5, 5},
              const std::vector<std::string> &line_specs = {});

        /** Create a line plot for each function in a list and a range vector

            @param equations Functions `y = f(x)`
            @param x_range Minimum and maximum x values as a vector of two
            values
            @param line_specs Line styles, one per function; missing styles
            use the color order
            @return Handles to the function line objects
        */
        std::vector<function_line_handle>
        fplot(const std::vector<function_line::function_type> &equations,
              const std::vector<double> &x_range,
              const std::vector<std::string> &line_specs = {});

        /** Function of two variables `z = f(x, y)` used for implicit plots */
        using implicit_function_type = std::function<double(double, double)>;

        /** Create a line plot of the zero contour of an implicit function

            The function is evaluated on a grid in the given interval and the
            first contour at level 0 is drawn. If there is no contour, a
            single point at (0, 0) is plotted.

            @param equation Function `f(x, y)` whose zero contour is drawn
            @param xy_interval Region `{xmin, xmax, ymin, ymax}`
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle
        fimplicit(implicit_function_type equation,
                  const std::array<double, 4> &xy_interval = {-5, 5, -5, 5},
                  std::string_view line_spec = "");

        /** Create a line plot of the zero contour over the range -5 to 5

            @param equation Function `f(x, y)` whose zero contour is drawn
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle fimplicit(implicit_function_type equation,
                              std::string_view line_spec);

        /** Create a 3D parametric line plot from three functions

            @param function_x Function `x = f(t)`
            @param function_y Function `y = g(t)`
            @param function_z Function `z = h(t)`
            @param t_range Minimum and maximum t values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle fplot3(function_line::function_type function_x,
                                    function_line::function_type function_y,
                                    function_line::function_type function_z,
                                    const std::array<double, 2> &t_range = {-5,
                                                                            5},
                                    std::string_view line_spec = "");

        /** Create a histogram with a binning and normalization algorithm

            @param data Values to count
            @param algorithm Algorithm that chooses the bin edges
            @param normalization_alg Normalization of the bin heights
            @return Handle to the histogram object
        */
        histogram_handle hist(const std::vector<double> &data,
                              histogram::binning_algorithm algorithm =
                                  histogram::binning_algorithm::automatic,
                              enum histogram::normalization normalization_alg =
                                  histogram::normalization::count);

        /** Create a histogram with a fixed number of bins

            If n_bins is 0, the number of bins is automatic.

            @param data Values to count
            @param n_bins Number of bins, or 0 for automatic number of bins
            @return Handle to the histogram object
        */
        histogram_handle hist(const std::vector<double> &data, size_t n_bins);

        /** Create a histogram with fixed bin edges

            @param data Values to count
            @param edges Bin edges from left to right
            @return Handle to the histogram object
        */
        histogram_handle hist(const std::vector<double> &data,
                              const std::vector<double> &edges);

        /** Create a histogram with automatic binning and a normalization

            @param data Values to count
            @param normalization_alg Normalization of the bin heights
            @return Handle to the histogram object
        */
        histogram_handle hist(const std::vector<double> &data,
                              enum histogram::normalization normalization_alg);

        /** Create a categorical histogram from strings

            Each unique string becomes one category at x = 1, 2, ..., n. The
            x ticks show the category names.

            @param data Category name for each value
            @param normalization_alg Normalization of the bin heights
            @return Handle to the histogram object
        */
        histogram_handle hist(const std::vector<std::string> &data,
                              enum histogram::normalization normalization_alg =
                                  histogram::normalization::count);

        /** Create a binned scatter plot with the given bin edges

            Counts the points in each pair of bins and draws them as points
            or a heatmap depending on the scatter style. The returned handle
            can point to a line or a matrix object.

            @param x Values along the x axis
            @param y Values along the y axis
            @param edges_x Bin edges along the x axis
            @param edges_y Bin edges along the y axis
            @param scatter_style How the count of each bin is shown
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        axes_object_handle binscatter(
            const std::vector<double> &x, const std::vector<double> &y,
            const std::vector<double> &edges_x,
            const std::vector<double> &edges_y,
            enum bin_scatter_style scatter_style = bin_scatter_style::automatic,
            enum histogram::normalization normalization_alg =
                histogram::normalization::count);

        /** Create a binned scatter plot with a binning algorithm

            The bin edges are calculated from the data with the algorithm.

            @param x Values along the x axis
            @param y Values along the y axis
            @param algorithm Algorithm that chooses the bin edges
            @param scatter_style How the count of each bin is shown
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        axes_object_handle binscatter(
            const std::vector<double> &x, const std::vector<double> &y,
            histogram::binning_algorithm algorithm =
                histogram::binning_algorithm::automatic,
            enum bin_scatter_style scatter_style = bin_scatter_style::automatic,
            enum histogram::normalization normalization_alg =
                histogram::normalization::count);

        /** Create a binned scatter plot with a given scatter style

            @param x Values along the x axis
            @param y Values along the y axis
            @param scatter_style How the count of each bin is shown
            @param algorithm Algorithm that chooses the bin edges
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        axes_object_handle
        binscatter(const std::vector<double> &x, const std::vector<double> &y,
                   enum bin_scatter_style scatter_style,
                   histogram::binning_algorithm algorithm =
                       histogram::binning_algorithm::automatic,
                   enum histogram::normalization normalization_alg =
                       histogram::normalization::count);

        /** Create a binned scatter plot with a given number of bins

            @param x Values along the x axis
            @param y Values along the y axis
            @param nbins_x Number of bins along the x axis
            @param nbins_y Number of bins along the y axis
            @param scatter_style How the count of each bin is shown
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        axes_object_handle binscatter(
            const std::vector<double> &x, const std::vector<double> &y,
            size_t nbins_x, size_t nbins_y,
            enum bin_scatter_style scatter_style = bin_scatter_style::automatic,
            enum histogram::normalization normalization_alg =
                histogram::normalization::count);

        /** Create a boxplot from one vector of values

            @param data Values shown as one box
            @return Handle to the box chart object
        */
        box_chart_handle boxplot(const std::vector<double> &data);

        /** Create a boxplot with one box for each row of a matrix

            The x ticks are set to 1, 2, ..., n for the n boxes.

            @param data One row of values per box
            @return Handle to the box chart object
        */
        box_chart_handle boxplot(const std::vector<std::vector<double>> &data);

        /** Create a boxplot with numeric groups

            @param data Values shown in the boxes
            @param groups Group index for each value
            @return Handle to the box chart object
        */
        box_chart_handle boxplot(const std::vector<double> &data,
                                 const std::vector<double> &groups);

        /** Create a boxplot with string groups

            Each unique string becomes one box at x = 1, 2, ..., n. The x
            ticks show the group names.

            @param y_data Values shown in the boxes
            @param groups Group name for each value
            @return Handle to the box chart object
        */
        box_chart_handle boxplot(const std::vector<double> &y_data,
                                 const std::vector<std::string> &groups);

        /** Create a bar plot at the given x positions

            @param x Position of each bar along the x axis
            @param y Height of each bar
            @return Handle to the bars object
        */
        bars_handle bar(const std::vector<double> &x,
                        const std::vector<double> &y);

        /** Create a bar plot with automatic x positions

            The bars are placed at x = 1, 2, ..., n.

            @param y Height of each bar
            @return Handle to the bars object
        */
        bars_handle bar(const std::vector<double> &y);

        /** Create a bar plot with several groups and automatic x positions

            Each row of Y is one bar group and each column is one bar
            position.

            @param Y Heights of the bars, one row per bar group
            @return Handle to the bars object
        */
        bars_handle bar(const std::vector<std::vector<double>> &Y);

        /** Create a bar plot with several groups at the given x positions

            Each row of Y is one bar group and each column is one bar
            position.

            @param x Position of each bar along the x axis, one per column of
            Y
            @param Y Heights of the bars, one row per bar group
            @return Handle to the bars object
        */
        bars_handle bar(const std::vector<double> &x,
                        const std::vector<std::vector<double>> &Y);

        /** Create a bar plot with automatic x and a custom bar width

            @param y Height of each bar
            @param width Bar width as a fraction of the spacing between bars,
            from 0 to 1
            @return Handle to the bars object
        */
        bars_handle bar(const std::vector<double> &y, double width);

        /** Create stacked bars with automatic x positions

            Each row of Y adds a group on top of the previous rows. Positive
            and negative values stack separately.

            @param Y Heights of the bars, one row per bar group
            @return Handles to the stacked bars objects, one per row of Y
        */
        std::vector<bars_handle>
        barstacked(const std::vector<std::vector<double>> &Y);

        /** Create stacked bars at the given x positions

            Each row of Y adds a group on top of the previous rows. Positive
            and negative values stack separately.

            @param x Position of each bar along the x axis, one per column of
            Y
            @param Y Heights of the bars, one row per bar group
            @return Handles to the stacked bars objects, one per row of Y
        */
        std::vector<bars_handle>
        barstacked(const std::vector<double> &x,
                   const std::vector<std::vector<double>> &Y);

        /** Create a candlestick chart with automatic x positions

            The candles are placed at x = 1, 2, ..., n. Their bodies go from the
            open to the close price, and their lines from the low to the high
            price.

            @param open First price of each period
            @param high Highest price of each period
            @param low Lowest price of each period
            @param close Last price of each period
            @return Handle to the candlesticks object
        */
        candlesticks_handle candle(const std::vector<double> &open,
                                   const std::vector<double> &high,
                                   const std::vector<double> &low,
                                   const std::vector<double> &close);

        /** Create a candlestick chart at the given x positions

            @param x Position of each candle along the x axis
            @param open First price of each period
            @param high Highest price of each period
            @param low Lowest price of each period
            @param close Last price of each period
            @return Handle to the candlesticks object
        */
        candlesticks_handle candle(const std::vector<double> &x,
                                   const std::vector<double> &open,
                                   const std::vector<double> &high,
                                   const std::vector<double> &low,
                                   const std::vector<double> &close);

        /** Create a heatmap from a matrix of values

            Reverses the y axis, shows the colorbar, sets one tick per row and
            column, uses the blues palette and draws minor grid lines between
            cells.

            @param m Matrix with one value per cell
            @return Handle to the matrix object
        */
        matrix_handle heatmap(const std::vector<std::vector<double>> &m);

        /** Create a pseudocolor plot from a matrix of values

            Colors the cells with the colormap and draws grid lines between
            them, with no colorbar and no cell labels.

            @param m Matrix with one value per cell
            @return Handle to the matrix object
        */
        matrix_handle pcolor(const std::vector<std::vector<double>> &m);

        /** Create a parallel coordinates plot with given line colors

            Each row of X is one vertical axis and each column is one
            observation. A line connects the values of each observation across
            the axes.

            @param X One row per parallel axis, with one value per observation
            @param colors Color values for each observation, mapped through
            the colormap
            @param line_spec Gnuplot line style
            @return Handle to the parallel lines object
        */
        parallel_lines_handle
        parallelplot(const std::vector<std::vector<double>> &X,
                     const std::vector<double> &colors,
                     std::string_view line_spec = "");

        /** Create a parallel coordinates plot with default line colors

            @param X One row per parallel axis, with one value per observation
            @param line_spec Gnuplot line style
            @return Handle to the parallel lines object
        */
        parallel_lines_handle
        parallelplot(const std::vector<std::vector<double>> &X,
                     std::string_view line_spec = "");

        /** Create a pie chart with exploded slices and labels

            @param x Size of each slice
            @param explode Offset factor for each slice; 1 moves the slice by
            0.1 of the radius; empty for no explosion, and missing values
            are 0
            @param labels Text after each slice; missing labels show the
            percentage of the slice
            @return Handle to the circles object
        */
        circles_handle pie(const std::vector<double> &x,
                           const std::vector<double> &explode = {},
                           const std::vector<std::string> &labels = {});

        /** Create a pie chart with slice labels and no exploded slices

            @param x Size of each slice
            @param labels Text after each slice; missing labels show the
            percentage of the slice
            @return Handle to the circles object
        */
        circles_handle pie(const std::vector<double> &x,
                           const std::vector<std::string> &labels);

        /** Create a pie chart with a list of slice labels in braces

            Without this function, two labels in braces, such as
            `{"x", "y"}`, are also read as a pair of iterators.

            @param x Size of each slice
            @param labels Text after each slice; missing labels show the
            percentage of the slice
            @return Handle to the circles object
        */
        template <class T,
                  class = std::enable_if_t<std::is_same_v<T, const char *>>>
        circles_handle pie(const std::vector<double> &x,
                           std::initializer_list<T> labels) {
            return pie(x,
                       std::vector<std::string>(labels.begin(), labels.end()));
        }

        /** Create a scatter plot from x and y values

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap; empty uses the line color
            @return Handle to the line object
        */
        line_handle scatter(const std::vector<double> &x,
                            const std::vector<double> &y,
                            const std::vector<double> &sizes = {},
                            const std::vector<double> &colors = {});

        /** Create a scatter plot with the same size for all points

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param sizes Marker size for all points; 0 uses the default size
            @param colors Color value for each point, mapped through the
            colormap; empty uses the line color
            @return Handle to the line object
        */
        line_handle scatter(const std::vector<double> &x,
                            const std::vector<double> &y, double sizes,
                            const std::vector<double> &colors = {});

        /** Create a 3D scatter plot from x, y and z values

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap; empty uses the line color
            @param line_spec Gnuplot line style; `"o"` by default
            @return Handle to the line object
        */
        line_handle scatter3(const std::vector<double> &x,
                             const std::vector<double> &y,
                             const std::vector<double> &z,
                             const std::vector<double> &sizes = {},
                             const std::vector<double> &colors = {},
                             std::string_view line_spec = "o");

        /** Create a 3D scatter plot with default sizes and colors

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param line_spec Gnuplot line style
            @return Handle to the line object
        */
        line_handle scatter3(const std::vector<double> &x,
                             const std::vector<double> &y,
                             const std::vector<double> &z,
                             std::string_view line_spec);

        /** Create a word cloud from words and sizes

            Each word is a label placed without overlap. The text size is
            proportional to its size value.

            @param words Words shown in the cloud
            @param sizes Size of each word, proportional to the text size
            @param custom_colors Color value for each word, mapped through the
            colormap; empty uses the word size
            @return Handle to the labels object
        */
        labels_handle wordcloud(const std::vector<std::string> &words,
                                const std::vector<double> &sizes,
                                const std::vector<double> &custom_colors = {});

        /** Create a word cloud with integer word sizes

            @param words Words shown in the cloud
            @param sizes Size of each word, proportional to the text size
            @param custom_colors Color value for each word, mapped through the
            colormap; empty uses the word size
            @return Handle to the labels object
        */
        labels_handle wordcloud(const std::vector<std::string> &words,
                                const std::vector<size_t> &sizes,
                                const std::vector<double> &custom_colors = {});

        /** Create a word cloud from a text

            Counts the words in the text and keeps the most frequent up to
            max_cloud_size words.

            @param text Text with the words to count
            @param black_list Words to ignore
            @param delimiters Characters that separate words
            @param max_cloud_size Maximum number of words in the cloud
            @param custom_colors Color value for each word, mapped through the
            colormap; empty uses the word count
            @return Handle to the labels object
        */
        labels_handle
        wordcloud(std::string_view text,
                  const std::vector<std::string> &black_list,
                  std::string_view delimiters = " ',\n\r\t\".!?:;",
                  size_t max_cloud_size = 100,
                  const std::vector<double> &custom_colors = {});

        /** Create a Pareto chart

            Shows the values as bars sorted from largest to smallest and their
            cumulative percentage as a line on the right y axis.

            @param y Values shown as bars
            @param names Label for each value; missing names use the original
            position
            @param p_threshold Fraction of the total cumulative sum where the
            bars stop
            @param item_threshold Maximum number of bars
            @return Pair of bars handle and cumulative line handle
        */
        std::pair<bars_handle, line_handle>
        pareto(const std::vector<double> &y,
               const std::vector<std::string> &names = {},
               double p_threshold = 0.95, size_t item_threshold = 10);

        /** Create a stem plot from x and y values

            Draws a marker at each point and a vertical line from the zero
            axis to the marker.

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        line_handle stem(const std::vector<double> &x,
                         const std::vector<double> &y,
                         std::string_view line_spec = "-o");

        /** Create a stem plot with x = 1, 2, ..., n

            @param y Values along the y axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        line_handle stem(const std::vector<double> &y,
                         std::string_view line_spec = "-o");

        /** Create one stem plot for each row of Y at the given x values

            @param x Positions along the x axis
            @param Y One vector of y values per stem plot
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handles to the line objects, one per row of Y
        */
        std::vector<line_handle> stem(const std::vector<double> &x,
                                      const std::vector<std::vector<double>> &Y,
                                      std::string_view line_spec = "-o");

        /** Create one stem plot for each row of Y with automatic x values

            Each row uses x = 1, 2, ..., n.

            @param Y One vector of y values per stem plot
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handles to the line objects, one per row of Y
        */
        std::vector<line_handle> stem(const std::vector<std::vector<double>> &Y,
                                      std::string_view line_spec = "-o");

        /** Create a 3D stem plot from x, y and z values

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        line_handle stem3(const std::vector<double> &x,
                          const std::vector<double> &y,
                          const std::vector<double> &z,
                          std::string_view line_spec = "-o");

        /** Create one 3D stem plot for each row of X and Y with the same z

            @param X X values, one row per stem plot
            @param Y Y values, one row per stem plot
            @param z Z values shared by every stem plot
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handles to the line objects, one per pair of rows
        */
        std::vector<line_handle>
        stem3(const std::vector<std::vector<double>> &X,
              const std::vector<std::vector<double>> &Y,
              const std::vector<double> &z, std::string_view line_spec = "-o");

        /** Create a 3D stem plot from z values

            Uses x = 1, 2, ..., n and y = 1 for all points.

            @param z Positions along the z axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        line_handle stem3(const std::vector<double> &z,
                          std::string_view line_spec = "-o");

        /** Create a 3D stem plot from a matrix of z values

            Each row uses x = 1, 2, ..., n and y equal to its row index from
            0.

            @param Z One row of z values per y value
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        line_handle stem3(const std::vector<std::vector<double>> &Z,
                          std::string_view line_spec = "-o");

        /** Create a bubble chart on a world map

            The bubble sizes are scaled so the largest has size 10.

            @param latitude Latitude of each bubble
            @param longitude Longitude of each bubble
            @param sizes Size of each bubble; empty uses the default size
            @param colors Color value for each bubble, mapped through the
            colormap
            @return Handle to the circles object
        */
        circles_handle geobubble(const std::vector<double> &latitude,
                                 const std::vector<double> &longitude,
                                 const std::vector<double> &sizes = {},
                                 const std::vector<double> &colors = {});

        /** Create a density plot on a world map

            Counts the weighted points in a 200 by 200 grid and shows each
            non-empty cell as a colored point.

            @param latitude Latitude of each point
            @param longitude Longitude of each point
            @param weights Weight of each point; missing weights count as 1
            @return Handle to the scatter line object
        */
        line_handle geodensityplot(const std::vector<double> &latitude,
                                   const std::vector<double> &longitude,
                                   const std::vector<double> &weights = {});

        /** Draw the world map on the axes

            Uses the existing map object when there is one. Sets geographic
            ticks and the Longitude and Latitude labels.

            @return Handle to the map line object
        */
        line_handle geoplot();

        /** Create a line plot on a world map

            Draws the world map first when the axes has none.

            @param latitude Latitude of each point
            @param longitude Longitude of each point
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle geoplot(const std::vector<double> &latitude,
                            const std::vector<double> &longitude,
                            std::string_view line_spec = "");

        /** Set the map limits and reload the map detail for that region

            Chooses a 10 m, 50 m or 110 m world map resolution according to
            the size of the region in pixels and keeps the map points that
            cross the new limits.

            @param latitude Minimum and maximum latitude
            @param longitude Minimum and maximum longitude
        */
        void geolimits(const std::array<double, 2> &latitude,
                       const std::array<double, 2> &longitude);

        /** Set the map limits from four values and reload the map detail

            @param latitude_min Minimum latitude
            @param latitude_max Maximum latitude
            @param longitude_min Minimum longitude
            @param longitude_max Maximum longitude
        */
        void geolimits(double latitude_min, double latitude_max,
                       double longitude_min, double longitude_max);

        /** Set the map limits from two vectors and reload the map detail

            Uses the first two values of each vector.

            @param latitude Minimum and maximum latitude as a vector of two
            values
            @param longitude Minimum and maximum longitude as a vector of two
            values
        */
        void geolimits(const std::vector<double> &latitude,
                       const std::vector<double> &longitude);

        /** Create a scatter plot on a world map

            Draws the world map first when the axes has none.

            @param latitude Latitude of each point
            @param longitude Longitude of each point
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap
            @return Handle to the scatter line object
        */
        line_handle geoscatter(const std::vector<double> &latitude,
                               const std::vector<double> &longitude,
                               const std::vector<double> &sizes = {},
                               const std::vector<double> &colors = {});

        /** Create a compass plot from vector components

            Draws one arrow from the origin for each (x, y) vector. The angle
            and length of each arrow are the angle and magnitude of the
            vector.

            @param x X component of each vector
            @param y Y component of each vector
            @param line_spec Gnuplot line style
            @return Handle to the vectors object
        */
        vectors_handle compass(const std::vector<double> &x,
                               const std::vector<double> &y,
                               std::string_view line_spec = "");

        /** Create a polar plot from a function equation string

            @param equation Function expression with the radius as a function
            of the angle
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the string function object
        */
        string_function_handle ezpolar(std::string_view equation,
                                       std::string_view line_spec = "");

        /** Create polar plots from a list of function equation strings

            @param equations Function expressions
            @param line_specs Line styles, one per expression
            @return Handles to the string function objects
        */
        std::vector<string_function_handle>
        ezpolar(std::vector<std::string> equations,
                std::vector<std::string> line_specs);

        /** Create a polar plot from a function over a range

            @param equation Function with the radius for each angle
            @param t_range Minimum and maximum angle values in radians
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle ezpolar(function_line::function_type equation,
                                     const std::array<double, 2> &t_range,
                                     std::string_view line_spec = "");

        /** Create a polar plot from a function over the range 0 to 2*pi

            @param equation Function with the radius for each angle
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle ezpolar(function_line::function_type equation,
                                     std::string_view line_spec = "");

        /** Create a polar plot from a function over a range vector

            @param equation Function with the radius for each angle
            @param x_range Minimum and maximum angle values in radians as a
            vector of two values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle ezpolar(function_line::function_type equation,
                                     std::vector<double> x_range,
                                     std::string_view line_spec = "");

        /** Create a polar plot from two functions over a range

            @param function_x Function for the x coordinate
            @param function_y Function for the y coordinate
            @param t_range Minimum and maximum parameter values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle ezpolar(function_line::function_type function_x,
                                     function_line::function_type function_y,
                                     const std::array<double, 2> &t_range,
                                     std::string_view line_spec = "");

        /** Create a polar plot from two functions over a range vector

            @param function_x Function for the x coordinate
            @param function_y Function for the y coordinate
            @param t_range Minimum and maximum parameter values as a vector of
            two values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the function line object
        */
        function_line_handle ezpolar(function_line::function_type function_x,
                                     function_line::function_type function_y,
                                     std::vector<double> t_range,
                                     std::string_view line_spec = "");

        /** Create polar plots for a list of functions over a range

            @param equations Functions with the radius for each angle
            @param x_range Minimum and maximum angle values in radians shared
            by all functions
            @param line_specs Line styles, one per function
            @return Handles to the function line objects
        */
        std::vector<function_line_handle>
        ezpolar(std::vector<function_line::function_type> equations,
                std::array<double, 2> x_range,
                std::vector<std::string> line_specs);

        /** Create polar plots for a list of functions over a range vector

            @param equations Functions with the radius for each angle
            @param x_range Minimum and maximum angle values in radians as a
            vector of two values
            @param line_specs Line styles, one per function
            @return Handles to the function line objects
        */
        std::vector<function_line_handle>
        ezpolar(std::vector<function_line::function_type> equations,
                std::vector<double> x_range,
                std::vector<std::string> line_specs);

        /** Create a polar histogram of angles

            @param theta Angles in radians; negative values are wrapped to
            0 to 2*pi
            @param nbins Number of angular bins
            @return Handle to the histogram object
        */
        histogram_handle polarhistogram(const std::vector<double> &theta,
                                        size_t nbins);

        /** Create a line plot in polar coordinates

            @param theta Angles in radians
            @param rho Radius at each angle
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle polarplot(const std::vector<double> &theta,
                              const std::vector<double> &rho,
                              std::string_view line_spec = "");

        /** Create a line plot in polar coordinates with automatic theta

            The angles are spaced evenly from 0 to 2*pi.

            @param rho Radius values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle polarplot(const std::vector<double> &rho,
                              std::string_view line_spec = "");

        /** Create a line plot in polar coordinates from complex numbers

            Uses the angle and magnitude of each complex number.

            @param z Complex values
            @param line_spec Gnuplot line style; `"*"` by default
            @return Handle to the line object
        */
        line_handle polarplot(const std::vector<std::complex<double>> &z,
                              std::string_view line_spec = "*");

        /** Create a scatter plot in polar coordinates

            @param theta Angles in radians
            @param rho Radius at each angle
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap
            @param line_spec Gnuplot line style; `"o"` by default
            @return Handle to the line object
        */
        line_handle
        polarscatter(const std::vector<double> &theta,
                     const std::vector<double> &rho,
                     const std::vector<double> &sizes = std::vector<double>{},
                     const std::vector<double> &colors = std::vector<double>{},
                     std::string_view line_spec = "o");

        /** Create a polar scatter plot with one marker size for all points

            @param theta Angles in radians
            @param rho Radius at each angle
            @param size Marker size for all points
            @param line_spec Gnuplot line style; `"o"` by default
            @return Handle to the line object
        */
        line_handle polarscatter(const std::vector<double> &theta,
                                 const std::vector<double> &rho, double size,
                                 std::string_view line_spec = "o");

        /** Create a polar scatter plot with default size and colors

            @param theta Angles in radians
            @param rho Radius at each angle
            @param line_spec Gnuplot line style
            @return Handle to the line object
        */
        line_handle polarscatter(const std::vector<double> &theta,
                                 const std::vector<double> &rho,
                                 std::string_view line_spec);

        /** Create a contour plot with the given level values

            Draws contour lines of Z on the grid (X, Y) and shows the
            colorbar.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param levels Values where contour lines are drawn; empty uses
            the number of levels
            @param line_spec Gnuplot line style; empty uses the colormap
            @param n_levels Number of levels when levels is empty; 0 for
            automatic
            @return Handle to the contours object
        */
        contours_handle contour(const std::vector<std::vector<double>> &X,
                                const std::vector<std::vector<double>> &Y,
                                const std::vector<std::vector<double>> &Z,
                                std::vector<double> levels,
                                std::string_view line_spec = "",
                                size_t n_levels = 0);

        /** Create a contour plot with a given number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param n_levels Number of levels; 0 for automatic number
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the contours object
        */
        contours_handle contour(const std::vector<std::vector<double>> &X,
                                const std::vector<std::vector<double>> &Y,
                                const std::vector<std::vector<double>> &Z,
                                size_t n_levels = 0,
                                std::string_view line_spec = "");

        /** Create a contour plot with automatic levels and number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the contours object
        */
        contours_handle contour(const std::vector<std::vector<double>> &X,
                                const std::vector<std::vector<double>> &Y,
                                const std::vector<std::vector<double>> &Z,
                                std::string_view line_spec);

        /** Create a filled contour plot with the given level values

            Colors the regions between contour lines and draws black contour
            lines.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param levels Values where contour lines are drawn; empty uses
            the number of levels
            @param line_spec Gnuplot line style
            @param n_levels Number of levels when levels is empty; 0 for
            automatic
            @return Handle to the contours object
        */
        contours_handle contourf(const std::vector<std::vector<double>> &X,
                                 const std::vector<std::vector<double>> &Y,
                                 const std::vector<std::vector<double>> &Z,
                                 std::vector<double> levels,
                                 std::string_view line_spec = "",
                                 size_t n_levels = 0);

        /** Create a filled contour plot with a given number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param n_levels Number of levels; 0 for automatic number
            @param line_spec Gnuplot line style
            @return Handle to the contours object
        */
        contours_handle contourf(const std::vector<std::vector<double>> &X,
                                 const std::vector<std::vector<double>> &Y,
                                 const std::vector<std::vector<double>> &Z,
                                 size_t n_levels = 0,
                                 std::string_view line_spec = "");

        /** Create a filled contour plot with automatic number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param line_spec Gnuplot line style
            @return Handle to the contours object
        */
        contours_handle contourf(const std::vector<std::vector<double>> &X,
                                 const std::vector<std::vector<double>> &Y,
                                 const std::vector<std::vector<double>> &Z,
                                 std::string_view line_spec);

        /** Function `z = f(x, y)` that evaluates the values of a contour plot
         */
        using fcontour_function_type = std::function<double(double, double)>;

        /** Create a contour plot of a function on a grid over a region

            @param fn Function `z = f(x, y)`
            @param xy_range Region `{xmin, xmax, ymin, ymax}`
            @param levels Values where contour lines are drawn; empty uses
            the number of levels
            @param line_spec Gnuplot line style; empty uses the colormap
            @param n_levels Number of levels when levels is empty; 0 for
            automatic
            @return Handle to the contours object
        */
        contours_handle fcontour(fcontour_function_type fn,
                                 const std::array<double, 4> &xy_range,
                                 std::vector<double> levels = {},
                                 std::string_view line_spec = "",
                                 size_t n_levels = 0);

        /** Create a contour plot of a function over -5 to 5 with a number
            of levels

            @param fn Function `z = f(x, y)`
            @param n_levels Number of levels; 9 by default
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the contours object
        */
        contours_handle fcontour(fcontour_function_type fn, size_t n_levels = 9,
                                 std::string_view line_spec = "");

        /** Create a contour plot of a function over -5 to 5 with 9 levels

            @param fn Function `z = f(x, y)`
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the contours object
        */
        contours_handle fcontour(fcontour_function_type fn,
                                 std::string_view line_spec);

        /** Create a feather plot from vector components

            Draws one vector from (0, 0) for each pair (u, v) and a line along
            the x axis.

            @param u X component of each vector
            @param v Y component of each vector
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle feather(const std::vector<double> &u,
                               const std::vector<double> &v,
                               std::string_view line_spec = "");

        /** Create a quiver plot with color values

            The vectors are scaled so the largest magnitude becomes scale
            times the smallest spacing between grid points. A scale of 0 keeps
            the vector components unchanged.

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver(const std::vector<double> &x,
                              const std::vector<double> &y,
                              const std::vector<double> &u,
                              const std::vector<double> &v,
                              const std::vector<double> &c, double scale = 1.0,
                              std::string_view line_spec = "");

        /** Create a quiver plot from matrices with color values

            The matrices are flattened before drawing.

            @param x X coordinate of each arrow origin, as a matrix
            @param y Y coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param c Color value for each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver(const std::vector<std::vector<double>> &x,
                              const std::vector<std::vector<double>> &y,
                              const std::vector<std::vector<double>> &u,
                              const std::vector<std::vector<double>> &v,
                              const std::vector<std::vector<double>> &c,
                              double scale = 1.0,
                              std::string_view line_spec = "");

        /** Create a quiver plot from matrices without color mapping

            @param x X coordinate of each arrow origin, as a matrix
            @param y Y coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver(const std::vector<std::vector<double>> &x,
                              const std::vector<std::vector<double>> &y,
                              const std::vector<std::vector<double>> &u,
                              const std::vector<std::vector<double>> &v,
                              double scale = 1.0,
                              std::string_view line_spec = "");

        /** Create a quiver plot without color mapping

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver(const std::vector<double> &x,
                              const std::vector<double> &y,
                              const std::vector<double> &u,
                              const std::vector<double> &v, double scale = 1.0,
                              std::string_view line_spec = "");

        /** Create a 3D quiver plot with color values

            The vectors are scaled so the largest magnitude becomes scale
            times the smallest spacing between grid points. A scale of 0 keeps
            the vector components unchanged.

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param z Z coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param w Z component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle
        quiver3(const std::vector<double> &x, const std::vector<double> &y,
                const std::vector<double> &z, const std::vector<double> &u,
                const std::vector<double> &v, const std::vector<double> &w,
                const std::vector<double> &c, double scale = 1.0,
                std::string_view line_spec = "");

        /** Create a 3D quiver plot from matrices with color values

            The matrices are flattened before drawing.

            @param x X coordinate of each arrow origin, as a matrix
            @param y Y coordinate of each arrow origin, as a matrix
            @param z Z coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param w Z component of each arrow, as a matrix
            @param c Color value for each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver3(const std::vector<std::vector<double>> &x,
                               const std::vector<std::vector<double>> &y,
                               const std::vector<std::vector<double>> &z,
                               const std::vector<std::vector<double>> &u,
                               const std::vector<std::vector<double>> &v,
                               const std::vector<std::vector<double>> &w,
                               const std::vector<std::vector<double>> &c,
                               double scale = 1.0,
                               std::string_view line_spec = "");

        /** Create a 3D quiver plot from matrices without color mapping

            @param x X coordinate of each arrow origin, as a matrix
            @param y Y coordinate of each arrow origin, as a matrix
            @param z Z coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param w Z component of each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver3(const std::vector<std::vector<double>> &x,
                               const std::vector<std::vector<double>> &y,
                               const std::vector<std::vector<double>> &z,
                               const std::vector<std::vector<double>> &u,
                               const std::vector<std::vector<double>> &v,
                               const std::vector<std::vector<double>> &w,
                               double scale = 1.0,
                               std::string_view line_spec = "");

        /** Create a 3D quiver plot with automatic x and y and color values

            Uses x = 1, 2, ..., p and y = 1, 2, ..., n for an n by p matrix.

            @param z Z coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param w Z component of each arrow, as a matrix
            @param c Color value for each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver3(const std::vector<std::vector<double>> &z,
                               const std::vector<std::vector<double>> &u,
                               const std::vector<std::vector<double>> &v,
                               const std::vector<std::vector<double>> &w,
                               const std::vector<std::vector<double>> &c,
                               double scale = 1.0,
                               std::string_view line_spec = "");

        /** Create a 3D quiver plot with automatic x and y and no colors

            @param z Z coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param w Z component of each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle quiver3(const std::vector<std::vector<double>> &z,
                               const std::vector<std::vector<double>> &u,
                               const std::vector<std::vector<double>> &v,
                               const std::vector<std::vector<double>> &w,
                               double scale = 1.0,
                               std::string_view line_spec = "");

        /** Create a 3D quiver plot without color mapping

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param z Z coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param w Z component of each arrow
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        vectors_handle
        quiver3(const std::vector<double> &x, const std::vector<double> &y,
                const std::vector<double> &z, const std::vector<double> &u,
                const std::vector<double> &v, const std::vector<double> &w,
                double scale = 1.0, std::string_view line_spec = "");

        /** Create a 3D fence plot

            Draws the mesh with fences along the z axis.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param c Color data for each grid point; empty uses one color
            @return Handle to the surface object
        */
        surface_handle fence(const std::vector<std::vector<double>> &X,
                             const std::vector<std::vector<double>> &Y,
                             const std::vector<std::vector<double>> &Z,
                             const std::vector<double> &c = {});

        /** Function `z = f(x, y)` used for mesh plots */
        // z = f(x,y)
        using fmesh_function_type = std::function<double(double, double)>;

        /** Create a mesh plot of a function on x and y ranges

            @param fn Function `z = f(x, y)`
            @param x_range Minimum and maximum x values
            @param y_range Minimum and maximum y values
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fmesh(fcontour_function_type fn,
                             const std::array<double, 2> &x_range,
                             const std::array<double, 2> &y_range,
                             double mesh_density = 40);

        /** Create a parametric mesh plot on u and v ranges

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param u_range Minimum and maximum u values
            @param v_range Minimum and maximum v values
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle
        fmesh(fcontour_function_type funx, fcontour_function_type funy,
              fcontour_function_type funz, const std::array<double, 2> &u_range,
              const std::array<double, 2> &v_range, double mesh_density = 40);

        /** Create a mesh plot of a function on four range values

            @param fn Function `z = f(x, y)`
            @param xy_range Region `{xmin, xmax, ymin, ymax}`
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fmesh(fcontour_function_type fn,
                             const std::array<double, 4> &xy_range,
                             double mesh_density = 40);

        /** Create a parametric mesh plot on four range values

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param uv_range Region `{umin, umax, vmin, vmax}`
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fmesh(fcontour_function_type funx,
                             fcontour_function_type funy,
                             fcontour_function_type funz,
                             const std::array<double, 4> &uv_range,
                             double mesh_density = 40);

        /** Create a mesh plot of a function over -5 to 5 in x and y

            @param fn Function `z = f(x, y)`
            @param xy_range Minimum and maximum value used for x and y
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fmesh(fcontour_function_type fn,
                             const std::array<double, 2> &xy_range = {-5, +5},
                             double mesh_density = 40);

        /** Create a parametric mesh plot over -5 to 5 in u and v

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param uv_range Minimum and maximum value used for u and v
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fmesh(fcontour_function_type funx,
                             fcontour_function_type funy,
                             fcontour_function_type funz,
                             const std::array<double, 2> &uv_range = {-5, +5},
                             double mesh_density = 40);

        /** Function `z = f(x, y)` used for surface plots */
        // z = f(x,y)
        using fsurf_function_type = std::function<double(double, double)>;

        /** Create a surface plot of a function on x and y ranges

            @param fn Function `z = f(x, y)`
            @param x_range Minimum and maximum x values
            @param y_range Minimum and maximum y values
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fsurf(fcontour_function_type fn,
                             const std::array<double, 2> &x_range,
                             const std::array<double, 2> &y_range,
                             std::string_view line_spec = "",
                             double mesh_density = 40);

        /** Create a parametric surface plot on u and v ranges

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param u_range Minimum and maximum u values
            @param v_range Minimum and maximum v values
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle
        fsurf(fcontour_function_type funx, fcontour_function_type funy,
              fcontour_function_type funz, const std::array<double, 2> &u_range,
              const std::array<double, 2> &v_range,
              std::string_view line_spec = "", double mesh_density = 40);

        /** Create a surface plot of a function on four range values

            @param fn Function `z = f(x, y)`
            @param xy_range Region `{xmin, xmax, ymin, ymax}`
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fsurf(fcontour_function_type fn,
                             const std::array<double, 4> &xy_range,
                             std::string_view line_spec = "",
                             double mesh_density = 40);

        /** Create a parametric surface plot on four range values

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param uv_range Region `{umin, umax, vmin, vmax}`
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fsurf(fcontour_function_type funx,
                             fcontour_function_type funy,
                             fcontour_function_type funz,
                             const std::array<double, 4> &uv_range,
                             std::string_view line_spec = "",
                             double mesh_density = 40);

        /** Create a surface plot of a function over -5 to 5 in x and y

            @param fn Function `z = f(x, y)`
            @param xy_range Minimum and maximum value used for x and y
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fsurf(fcontour_function_type fn,
                             const std::array<double, 2> &xy_range = {-5, +5},
                             std::string_view line_spec = "",
                             double mesh_density = 40);

        /** Create a parametric surface plot over -5 to 5 in u and v

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param uv_range Minimum and maximum value used for u and v
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fsurf(fcontour_function_type funx,
                             fcontour_function_type funy,
                             fcontour_function_type funz,
                             const std::array<double, 2> &uv_range = {-5, +5},
                             std::string_view line_spec = "",
                             double mesh_density = 40);

        /** Create a surface plot of a function from an initializer list

            Throws std::invalid_argument when the list does not have 2 or 4
            values.

            @param fn Function `z = f(x, y)`
            @param xy_range List of two or four range values
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        surface_handle fsurf(fcontour_function_type fn,
                             std::initializer_list<double> &xy_range,
                             std::string_view line_spec = "",
                             double mesh_density = 40) {
            if (xy_range.size() == 2) {
                return fsurf(fn, to_array<2>(xy_range), line_spec,
                             mesh_density);
            } else if (xy_range.size() == 4) {
                return fsurf(fn, to_array<4>(xy_range), line_spec,
                             mesh_density);
            }
            throw std::invalid_argument(
                "fsurf: xy_range needs to have size 2 or 4");
        }

        /** Create a parametric surface plot from an initializer list

            Throws std::invalid_argument when the list does not have 2 or 4
            values.

            @param funx Function for the x coordinate
            @param funy Function for the y coordinate
            @param funz Function for the z coordinate
            @param uv_range List of two or four range values
            @param line_spec Gnuplot line style; empty uses the colormap
            @param mesh_density Number of grid points in each direction; 40
            by default
            @return Handle to the surface object
        */
        inline surface_handle fsurf(fcontour_function_type funx,
                                    fcontour_function_type funy,
                                    fcontour_function_type funz,
                                    std::initializer_list<double> &uv_range,
                                    std::string_view line_spec = "",
                                    double mesh_density = 40) {
            if (uv_range.size() == 2) {
                return fsurf(funx, funy, funz, to_array<2>(uv_range), line_spec,
                             mesh_density);
            } else if (uv_range.size() == 4) {
                return fsurf(funx, funy, funz, to_array<4>(uv_range), line_spec,
                             mesh_density);
            }
            throw std::invalid_argument(
                "fsurf: uv_range needs to have size 2 or 4");
        }

        /** Create a mesh plot from a grid of x, y and z values

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the mesh
            from the z values
            @return Handle to the surface object
        */
        surface_handle mesh(const std::vector<std::vector<double>> &X,
                            const std::vector<std::vector<double>> &Y,
                            const std::vector<std::vector<double>> &Z,
                            const std::vector<std::vector<double>> &C = {});

        /** Create a mesh plot with a contour at the base

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the mesh
            from the z values
            @return Handle to the surface object
        */
        surface_handle meshc(const std::vector<std::vector<double>> &X,
                             const std::vector<std::vector<double>> &Y,
                             const std::vector<std::vector<double>> &Z,
                             const std::vector<std::vector<double>> &C = {});

        /** Create a mesh plot with a curtain down to the base

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the mesh
            from the z values
            @return Handle to the surface object
        */
        surface_handle meshz(const std::vector<std::vector<double>> &X,
                             const std::vector<std::vector<double>> &Y,
                             const std::vector<std::vector<double>> &Z,
                             const std::vector<std::vector<double>> &C = {});

        /** Create a ribbon plot from a grid of x, y and z values

            Draws one ribbon per column of the grid.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the ribbons
            from the color order
            @param width Ribbon width as a fraction of the x spacing; 0.75 by
            default
            @return Handle to the surface object
        */
        surface_handle ribbon(const std::vector<std::vector<double>> &X,
                              const std::vector<std::vector<double>> &Y,
                              const std::vector<std::vector<double>> &Z,
                              const std::vector<std::vector<double>> &C = {},
                              double width = 0.75);

        /** Create a surface plot from a grid of x, y and z values

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the surface
            from the z values
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the surface object
        */
        surface_handle surf(const std::vector<std::vector<double>> &X,
                            const std::vector<std::vector<double>> &Y,
                            const std::vector<std::vector<double>> &Z,
                            const std::vector<std::vector<double>> &C = {},
                            std::string_view line_spec = "");

        /** Create a surface plot with a contour at the base

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the surface
            from the z values
            @return Handle to the surface object
        */
        surface_handle surfc(const std::vector<std::vector<double>> &X,
                             const std::vector<std::vector<double>> &Y,
                             const std::vector<std::vector<double>> &Z,
                             const std::vector<std::vector<double>> &C = {});

        /** Create a waterfall plot from a grid of x, y and z values

            Draws one line per row of the grid, dropping to the base at the
            start and end of each row.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the lines
            from the z values
            @return Handle to the surface object
        */
        surface_handle
        waterfall(const std::vector<std::vector<double>> &X,
                  const std::vector<std::vector<double>> &Y,
                  const std::vector<std::vector<double>> &Z,
                  const std::vector<std::vector<double>> &C = {});

        /** Create an undirected network graph

            The weights do not change the picture. Use network::line_widths() or
            network::edge_labels() to show them.

            @param edges Pair of vertex indices for each edge
            @param weights Weight of each edge
            @param n_vertices Number of vertices, or 0 to use the highest
            vertex index in edges plus one
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the network object
        */
        network_handle
        graph(const std::vector<std::pair<size_t, size_t>> &edges,
              const std::vector<double> &weights = {}, size_t n_vertices = 0,
              std::string_view line_spec = "-o");

        /** Create an undirected network graph with a line style

            @param edges Pair of vertex indices for each edge
            @param line_spec Gnuplot line style
            @return Handle to the network object
        */
        network_handle
        graph(const std::vector<std::pair<size_t, size_t>> &edges,
              std::string_view line_spec);

        /** Show a grayscale image

            The axes has equal aspect, no box or labels, a reversed y axis
            and a colorbar range from 0 to 255.

            @param gray_scale_img One value from 0 to 255 per pixel
            @return Handle to the matrix object
        */
        matrix_handle
        imshow(const std::vector<std::vector<unsigned char>> &gray_scale_img);

        /** Show an image from red, green, blue and alpha channels

            @param r_channel Red value from 0 to 255 for each pixel
            @param g_channel Green value from 0 to 255 for each pixel
            @param b_channel Blue value from 0 to 255 for each pixel
            @param a_channel Alpha value from 0 to 255 for each pixel; empty
            for no transparency
            @return Handle to the matrix object
        */
        matrix_handle
        imshow(const std::vector<std::vector<unsigned char>> &r_channel,
               const std::vector<std::vector<unsigned char>> &g_channel,
               const std::vector<std::vector<unsigned char>> &b_channel,
               const std::vector<std::vector<unsigned char>> &a_channel = {});

        /** Show an image from a list of channel matrices

            @param img One matrix per channel: 1 for grayscale, 3 for RGB or 4
            for RGBA
            @return Handle to the matrix object, or nullptr for any other
            number of channels
        */
        matrix_handle
        imshow(const std::vector<std::vector<std::vector<unsigned char>>> &img);

        /** Show an image read from a file

            The file is decoded with `imread`, which needs a supported image
            library.

            @param filename Path of the image file
            @return Handle to the matrix object, or nullptr when the image
            does not have 1, 3 or 4 channels
        */
        matrix_handle imshow(const std::string &filename);

        /** Display a matrix of values as an image

            @param C Matrix with one value per pixel
            @param scaled_colorbar True to use the data range for the
            colorbar instead of 0 to 255
            @return Handle to the matrix object
        */
        matrix_handle image(const std::vector<std::vector<double>> &C,
                            bool scaled_colorbar = false);

        /** Display red, green and blue channels as an image

            @param r_channel Red value of each pixel
            @param g_channel Green value of each pixel
            @param b_channel Blue value of each pixel
            @param scaled_colorbar True to use the data range for the
            colorbar instead of 0 to 255
            @return Handle to the matrix object
        */
        matrix_handle image(const std::vector<std::vector<double>> &r_channel,
                            const std::vector<std::vector<double>> &g_channel,
                            const std::vector<std::vector<double>> &b_channel,
                            bool scaled_colorbar = false);

        /** Display a matrix of values as an image on a given region

            The image spans from x_min to x_max along the x axis and from
            y_min to y_max along the y axis.

            @param x_min Minimum x value of the image
            @param x_max Maximum x value of the image
            @param y_min Minimum y value of the image
            @param y_max Maximum y value of the image
            @param C Matrix with one value per pixel
            @param scaled_colorbar True to use the data range for the
            colorbar instead of 0 to 255
            @return Handle to the matrix object
        */
        matrix_handle image(double x_min, double x_max, double y_min,
                            double y_max,
                            const std::vector<std::vector<double>> &C,
                            bool scaled_colorbar = false);

        /** Show an image from a tuple of red, green and blue matrices

            @param img Tuple of red, green and blue channel matrices
            @return Handle to the matrix object
        */
        matrix_handle
        image(const std::tuple<std::vector<std::vector<double>>,
                               std::vector<std::vector<double>>,
                               std::vector<std::vector<double>>> &img);

        /** Annotate the plot with a text at each position

            @param x X coordinates of the texts
            @param y Y coordinates of the texts
            @param texts Text shown at each position
            @return Handle to the labels object
        */
        labels_handle text(const std::vector<double> &x,
                           const std::vector<double> &y,
                           const std::vector<std::string> &texts);

        /** Annotate the plot with a single text

            @param x X coordinate of the text
            @param y Y coordinate of the text
            @param str Text to show
            @return Handle to the labels object
        */
        labels_handle text(double x, double y, std::string_view str);

        /** Annotate the plot with the same text at many positions

            @param x X coordinates of the texts
            @param y Y coordinates of the texts
            @param str Text shown at every position
            @return Handle to the labels object
        */
        labels_handle text(const std::vector<double> &x,
                           const std::vector<double> &y, std::string_view str);

        /** Annotate the plot with an arrow between two points

            @param x1 X coordinate of the arrow start
            @param y1 Y coordinate of the arrow start
            @param x2 X coordinate of the arrow end
            @param y2 Y coordinate of the arrow end
            @return Handle to the vectors object
        */
        vectors_handle arrow(double x1, double y1, double x2, double y2);

        /** Annotate the plot with a single line between two points

            @param x1 X coordinate of the first point
            @param y1 Y coordinate of the first point
            @param x2 X coordinate of the second point
            @param y2 Y coordinate of the second point
            @return Handle to the line object
        */
        line_handle line(double x1, double y1, double x2, double y2);

        /** Annotate the plot with text and an arrow to a second point

            The text is right aligned when the arrow points to the right.

            @param x1 X coordinate of the text and arrow start
            @param y1 Y coordinate of the text and arrow start
            @param x2 X coordinate of the arrow end
            @param y2 Y coordinate of the arrow end
            @param str Text shown at the start of the arrow
            @return Pair of labels handle and vectors handle
        */
        std::pair<labels_handle, vectors_handle>
        textarrow(double x1, double y1, double x2, double y2,
                  std::string_view str);

        /** Annotate the plot with a rectangle

            @param x X coordinate of the lower left corner
            @param y Y coordinate of the lower left corner
            @param w Width of the rectangle
            @param h Height of the rectangle
            @param curvature Corner rounding as a fraction of half the
            smallest side; 0 for sharp corners
            @return Handle to the line object
        */
        line_handle rectangle(double x, double y, double w, double h,
                              double curvature = 0.);

        /** Annotate the plot with text in a box

            @param x X coordinate of the lower left corner of the box
            @param y Y coordinate of the lower left corner of the box
            @param w Width of the box
            @param h Height of the box
            @param str Text shown at the center of the box
            @return Pair of labels handle and rectangle line handle
        */
        std::pair<labels_handle, line_handle>
        textbox(double x, double y, double w, double h, std::string_view str);

        /** Annotate the plot with a filled polygon

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        line_handle fill(const std::vector<double> &x,
                         const std::vector<double> &y,
                         std::string_view line_spec = "");

        /** Annotate the plot with an ellipse inside a rectangle

            @param x X coordinate of the lower left corner
            @param y Y coordinate of the lower left corner
            @param w Width of the bounding rectangle
            @param h Height of the bounding rectangle
            @return Handle to the line object
        */
        line_handle ellipse(double x, double y, double w, double h);

      public /* create plots on the axes from ranges we can convert to
                std::vector<double> */
          :
        /** Create a line plot with the given x and y values

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle plot(const IterableValues<T1> &x,
                         const IterableValues<T2> &y,
                         std::string_view line_spec = "") {
            return plot(to_vector_1d(x), to_vector_1d(y), line_spec);
        }

        /** Create a line plot with x = 1, 2, ..., n

            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1>
        line_handle plot(const IterableValues<T1> &y,
                         std::string_view line_spec = "") {
            return plot(to_vector_1d(y), line_spec);
        }

        /** Create many line plots at once, separated by a line spec

            This overload is case 1a of the plot rules: x, y, line_spec,
            next_x.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot call
            @return Handles to the lines created by every plot call
        */
        template <class T1, class T2, class... Args>
        auto plot(const IterableValues<T1> &x, const IterableValues<T2> &y,
                  std::string_view line_spec, Args &&...args) {
            return plot(to_vector_1d(x), to_vector_1d(y), line_spec,
                        std::forward<Args>(args)...);
        }

        /** Create many line plots at once, separated by the next x values

            This overload is case 1b of the plot rules: x, y and x2 for the
            next plot.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param x2 X values for the next plot
            @param args Remaining arguments for another plot call
            @return Handles to the lines created by every plot call
        */
        template <class T1, class T2, class T3, class... Args>
        auto plot(const IterableValues<T1> &x, const IterableValues<T2> &y,
                  const IterableValues<T3> &x2, Args &&...args) {
            return plot(to_vector_1d(x), to_vector_1d(y), to_vector_1d(x2),
                        std::forward<Args>(args)...);
        }

        /** Create many line plots at once, starting from y and a line spec

            This overload is case 2 of the plot rules: the line spec after y
            separates the plots.

            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot call
            @return Handles to the lines created by every plot call
        */
        template <class T1, class... Args>
        auto plot(const IterableValues<T1> &y, std::string_view line_spec,
                  Args &&...args) {
            return plot(to_vector_1d(y), line_spec,
                        std::forward<Args>(args)...);
        }

        /** Create one line plot for each row of Y at the given x values

            @param x Positions along the x axis
            @param Y One vector of y values per line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per row of Y
        */
        template <class T1, class T2>
        std::vector<line_handle> plot(const IterableValues<T1> &x,
                                      const IterableIterables<T2> &Y,
                                      std::string_view line_spec = "") {
            return plot(to_vector_1d(x), to_vector_2d(Y), line_spec);
        }

        /** Create one line plot for each row of Y with automatic x values

            Each row uses x = 1, 2, ..., n.

            @param Y One vector of y values per line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per row of Y
        */
        template <class T1>
        std::vector<line_handle> plot(const IterableIterables<T1> &Y,
                                      std::string_view line_spec = "") {
            return plot(to_vector_2d(Y), line_spec);
        }

        /** Plot lines representing a colormap

            Plots the red, green and blue components of the colormap as lines
            and adds a marker line so gnuplot loads the palette.

            @param colormap Palette colors as RGB components from 0 to 1
            @return Handles to the red, green and blue lines and the marker
            line
        */
        template <class T1>
        std::vector<line_handle>
        rgbplot(const IterableIterables<T1> &colormap) {
            return rgbplot(to_vector_2d(colormap));
        }

        /** Create a 3D line plot

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1, class T2, class T3>
        line_handle
        plot3(const IterableValues<T1> &x, const IterableValues<T2> &y,
              const IterableValues<T3> &z, std::string_view line_spec = "") {
            return plot3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                         line_spec);
        }

        /** Create one 3D line plot for each row of X and Y with the same z

            @param X X values, one row per line
            @param Y Y values, one row per line
            @param z Z values shared by every line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per pair of rows
        */
        template <class T1, class T2, class T3>
        std::enable_if_t<is_iterable_value_v<T3>, std::vector<line_handle>>
        plot3(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
              const IterableValues<T3> &z, std::string_view line_spec = "") {
            return plot3(to_vector_2d(X), to_vector_2d(Y), to_vector_1d(z),
                         line_spec);
        }

        /** Create one 3D line plot for each row of X, Y and Z

            @param X X values, one row per line
            @param Y Y values, one row per line
            @param Z Z values, one row per line
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the lines, one per triple of rows
        */
        template <class T1, class T2, class T3>
        std::enable_if_t<is_iterable_iterable_v<T3>, std::vector<line_handle>>
        plot3(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
              const IterableIterables<T3> &Z, std::string_view line_spec = "") {
            return plot3(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                         line_spec);
        }

        /** Create many 3D line plots at once, separated by a line spec

            This overload is case 1a of the plot3 rules: x, y, z, line_spec,
            next_x.

            @param x Positions along the x axis of the first plot
            @param y Positions along the y axis of the first plot
            @param z Positions along the z axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot3 call
            @return Handles to the lines created by every plot3 call
        */
        template <class T1, class T2, class T3, class... Args>
        auto plot3(const IterableValues<T1> &x, const IterableValues<T2> &y,
                   const IterableValues<T3> &z, std::string_view line_spec,
                   Args &&...args) {
            return plot3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                         line_spec, std::forward<Args>(args)...);
        }

        /** Create many 3D line plots at once, separated by the next x values

            This overload is case 1b of the plot3 rules: x, y, z and x2 for
            the next plot.

            @param x Positions along the x axis of the first plot
            @param y Positions along the y axis of the first plot
            @param z Positions along the z axis of the first plot
            @param x2 X values for the next plot
            @param args Remaining arguments for another plot3 call
            @return Handles to the lines created by every plot3 call
        */
        template <class T1, class T2, class T3, class T4, class... Args>
        auto plot3(const IterableValues<T1> &x, const IterableValues<T2> &y,
                   const IterableValues<T3> &z, const IterableValues<T4> &x2,
                   Args &&...args) {
            return plot3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                         to_vector_1d(x2), std::forward<Args>(args)...);
        }

        /** Create many 3D line plots at once, starting from z and a line spec

            This overload is case 2 of the plot3 rules: z and line_spec for
            the first plot.

            @param z Positions along the z axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another plot3 call
            @return Handles to the lines created by every plot3 call
        */
        template <class T1, class... Args>
        auto plot3(const IterableValues<T1> &z, std::string_view line_spec,
                   Args &&...args) {
            return plot3(to_vector_1d(z), line_spec,
                         std::forward<Args>(args)...);
        }

        /** Create a stairs line plot

            The curve changes x first and then y at each step.

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the stairs object
        */
        template <class T1, class T2>
        stair_handle stairs(const IterableValues<T1> &x,
                            const IterableValues<T2> &y,
                            std::string_view line_spec = "") {
            return stairs(to_vector_1d(x), to_vector_1d(y), line_spec);
        }

        /** Create a stairs line plot with x = 1, 2, ..., n

            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the stairs object
        */
        template <class T1>
        stair_handle stairs(const IterableValues<T1> &y,
                            std::string_view line_spec = "") {
            return stairs(to_vector_1d(y), line_spec);
        }

        /** Create one stairs plot for each row of Y at the given x values

            @param x Positions along the x axis, shared by all plots
            @param Y One vector of y values per plot
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the stairs objects, one per row of Y
        */
        template <class T1, class T2>
        std::enable_if_t<is_iterable_value_v<T1>, std::vector<stair_handle>>
        stairs(const IterableValues<T1> &x, const IterableIterables<T2> &Y,
               std::string_view line_spec = "") {
            return stairs(to_vector_1d(x), to_vector_2d(Y), line_spec);
        }

        /** Create one stairs plot for each row of X and Y

            @param X X values, one row per plot
            @param Y Y values, one row per plot
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the stairs objects, one per pair of rows
        */
        template <class T1, class T2>
        std::enable_if_t<is_iterable_iterable_v<T1>, std::vector<stair_handle>>
        stairs(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
               std::string_view line_spec = "") {
            return stairs(to_vector_2d(X), to_vector_2d(Y), line_spec);
        }

        /** Create one stairs plot for each row of Y with automatic x values

            Each row uses x = 1, 2, ..., n.

            @param Y One vector of y values per plot
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handles to the stairs objects, one per row of Y
        */
        template <class T1>
        std::vector<stair_handle> stairs(const IterableIterables<T1> &Y,
                                         std::string_view line_spec = "") {
            return stairs(to_vector_2d(Y), line_spec);
        }

        /** Create many stairs plots at once, separated by a line spec

            This overload is case 1a of the stairs rules: x, y, line_spec,
            next_x.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another stairs call
            @return Handles to the stairs plots from every call
        */
        template <class T1, class T2, class... Args>
        auto stairs(const IterableValues<T1> &x, const IterableValues<T2> &y,
                    std::string_view line_spec, Args &&...args) {
            return stairs(to_vector_1d(x), to_vector_1d(y), line_spec,
                          std::forward<Args>(args)...);
        }

        /** Create many stairs plots at once, separated by the next x values

            This overload is case 1b of the stairs rules: x, y and x2 for the
            next plot.

            @param x Positions along the x axis of the first plot
            @param y Values along the y axis of the first plot
            @param x2 X values for the next plot
            @param args Remaining arguments for another stairs call
            @return Handles to the stairs plots from every call
        */
        template <class T1, class T2, class T3, class... Args>
        auto stairs(const IterableValues<T1> &x, const IterableValues<T2> &y,
                    const IterableValues<T3> &x2, Args &&...args) {
            return stairs(to_vector_1d(x), to_vector_1d(y), to_vector_1d(x2),
                          std::forward<Args>(args)...);
        }

        /** Create many stairs plots at once, starting from y and a line spec

            This overload is case 2 of the stairs rules: the line spec after
            y separates the plots.

            @param y Values along the y axis of the first plot
            @param line_spec Line style of the first plot
            @param args Remaining arguments for another stairs call
            @return Handles to the stairs plots from every call
        */
        template <class T1, class... Args>
        auto stairs(const IterableValues<T1> &y, std::string_view line_spec,
                    Args &&...args) {
            return stairs(to_vector_1d(y), line_spec,
                          std::forward<Args>(args)...);
        }

        /** Create an error bar plot with the same error in both directions

            @param x Positions along the x axis
            @param y Values along the y axis
            @param error Error added and subtracted around each value
            @param type Direction of the error bars
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the error bar object
        */
        template <class T1, class T2, class T3>
        error_bar_handle
        errorbar(const IterableValues<T1> &x, const IterableValues<T2> &y,
                 const IterableValues<T3> &error,
                 error_bar::type type = error_bar::type::vertical,
                 std::string_view line_spec = "") {
            return errorbar(to_vector_1d(x), to_vector_1d(y),
                            to_vector_1d(error), type, line_spec);
        }

        /** Create an error bar plot with separate errors for each direction

            @param x Positions along the x axis
            @param y Values along the y axis
            @param y_neg_delta Error subtracted below each y value
            @param y_pos_delta Error added above each y value
            @param x_neg_delta Error subtracted left of each x value
            @param x_pos_delta Error added right of each x value
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the error bar object
        */
        template <class T1, class T2, class T3, class T4, class T5, class T6>
        error_bar_handle errorbar(const IterableValues<T1> &x,
                                  const IterableValues<T2> &y,
                                  const IterableValues<T3> &y_neg_delta,
                                  const IterableValues<T4> &y_pos_delta,
                                  const IterableValues<T5> &x_neg_delta,
                                  const IterableValues<T6> &x_pos_delta,
                                  std::string_view line_spec = "") {
            return errorbar(
                to_vector_1d(x), to_vector_1d(y), to_vector_1d(y_neg_delta),
                to_vector_1d(y_pos_delta), to_vector_1d(x_neg_delta),
                to_vector_1d(x_pos_delta), line_spec);
        }

        /** Create an error bar plot with vertical error bars

            A string in place of the error bar type means the error bars are
            vertical.

            @param x Positions along the x axis
            @param y Values along the y axis
            @param y_error Error added and subtracted around each y value
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the error bar object
        */
        template <class T1, class T2, class T3>
        error_bar_handle errorbar(const IterableValues<T1> &x,
                                  const IterableValues<T2> &y,
                                  const IterableValues<T3> &y_error,
                                  std::string_view line_spec) {
            return errorbar(to_vector_1d(x), to_vector_1d(y),
                            to_vector_1d(y_error), line_spec);
        }

        /** Create one filled area plot for each row of Y at the given x

            @param x Positions along the x axis
            @param Y One vector of y values per area
            @param base_value Y value where each area starts
            @param stacked True to stack each area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handles to the areas, one per row of Y
        */
        template <class T1, class T2>
        std::vector<filled_area_handle>
        area(const IterableValues<T1> &x, const IterableIterables<T2> &Y,
             double base_value = 0., bool stacked = true,
             std::string_view line_spec = "k-") {
            return area(to_vector_1d(x), to_vector_2d(Y), base_value, stacked,
                        line_spec);
        }

        /** Create a filled area plot from x and y

            @param x Positions along the x axis
            @param y Values along the y axis
            @param base_value Y value where the area starts
            @param stacked True to stack the area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handle to the filled area object
        */
        template <class T1, class T2>
        filled_area_handle area(const IterableValues<T1> &x,
                                const IterableValues<T2> &y,
                                double base_value = 0., bool stacked = true,
                                std::string_view line_spec = "k-") {
            return area(to_vector_1d(x), to_vector_1d(y), base_value, stacked,
                        line_spec);
        }

        /** Create one filled area plot for each row of Y with automatic x

            Each area uses x = 1, 2, ..., n.

            @param Y One vector of y values per area
            @param base_value Y value where each area starts
            @param stacked True to stack each area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handles to the areas, one per row of Y
        */
        template <class T1>
        std::vector<filled_area_handle>
        area(const IterableIterables<T1> &Y, double base_value = 0.,
             bool stacked = true, std::string_view line_spec = "k-") {
            return area(to_vector_2d(Y), base_value, stacked, line_spec);
        }

        /** Create one filled area plot for each row of Y without a base value

            @param Y One vector of y values per area
            @param stacked True to stack each area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handles to the areas, one per row of Y
        */
        template <class T1>
        std::vector<filled_area_handle>
        area(const IterableIterables<T1> &Y, bool stacked,
             std::string_view line_spec = "k-") {
            return area(to_vector_2d(Y), stacked, line_spec);
        }

        /** Create a filled area plot from y with automatic x = 1, 2, ..., n

            @param y Values along the y axis
            @param base_value Y value where the area starts
            @param stacked True to stack the area on the previous one
            @param line_spec Gnuplot line style; `"k-"` by default
            @return Handle to the filled area object
        */
        template <class T1>
        filled_area_handle area(const IterableValues<T1> &y,
                                double base_value = 0., bool stacked = true,
                                std::string_view line_spec = "k-") {
            return area(to_vector_1d(y), base_value, stacked, line_spec);
        }

        /** Create a histogram with a binning and normalization algorithm

            @param data Values to count
            @param algorithm Algorithm that chooses the bin edges
            @param normalization_alg Normalization of the bin heights
            @return Handle to the histogram object
        */
        template <class T1>
        histogram_handle hist(const IterableValues<T1> &data,
                              histogram::binning_algorithm algorithm =
                                  histogram::binning_algorithm::automatic,
                              enum histogram::normalization normalization_alg =
                                  histogram::normalization::count) {
            return hist(to_vector_1d(data), algorithm, normalization_alg);
        }

        /** Create a histogram with a fixed number of bins

            If n_bins is 0, the number of bins is automatic.

            @param data Values to count
            @param n_bins Number of bins, or 0 for automatic number of bins
            @return Handle to the histogram object
        */
        template <class T1>
        histogram_handle hist(const IterableValues<T1> &data, size_t n_bins) {
            return hist(to_vector_1d(data), n_bins);
        }

        /** Create a histogram with fixed bin edges

            @param data Values to count
            @param edges Bin edges from left to right
            @return Handle to the histogram object
        */
        template <class T1, class T2>
        histogram_handle hist(const IterableValues<T1> &data,
                              const IterableValues<T2> &edges) {
            return hist(to_vector_1d(data), to_vector_1d(edges));
        }

        /** Create a histogram with automatic binning and a normalization

            @param data Values to count
            @param normalization_alg Normalization of the bin heights
            @return Handle to the histogram object
        */
        template <class T1>
        histogram_handle hist(const IterableValues<T1> &data,
                              enum histogram::normalization normalization_alg) {
            return hist(to_vector_1d(data), normalization_alg);
        }

        /** Create a binned scatter plot with the given bin edges

            Counts the points in each pair of bins and draws them as points
            or a heatmap depending on the scatter style. The returned handle
            can point to a line or a matrix object.

            @param x Values along the x axis
            @param y Values along the y axis
            @param edges_x Bin edges along the x axis
            @param edges_y Bin edges along the y axis
            @param scatter_style How the count of each bin is shown
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        template <class T1, class T2, class T3, class T4>
        axes_object_handle binscatter(
            const IterableValues<T1> &x, const IterableValues<T2> &y,
            const IterableValues<T3> &edges_x,
            const IterableValues<T4> &edges_y,
            enum bin_scatter_style scatter_style = bin_scatter_style::automatic,
            enum histogram::normalization normalization_alg =
                histogram::normalization::count) {
            return binscatter(to_vector_1d(x), to_vector_1d(y),
                              to_vector_1d(edges_x), to_vector_1d(edges_y),
                              scatter_style, normalization_alg);
        }

        /** Create a binned scatter plot with a binning algorithm

            The bin edges are calculated from the data with the algorithm.

            @param x Values along the x axis
            @param y Values along the y axis
            @param algorithm Algorithm that chooses the bin edges
            @param scatter_style How the count of each bin is shown
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        template <class T1, class T2>
        axes_object_handle binscatter(
            const IterableValues<T1> &x, const IterableValues<T2> &y,
            histogram::binning_algorithm algorithm =
                histogram::binning_algorithm::automatic,
            enum bin_scatter_style scatter_style = bin_scatter_style::automatic,
            enum histogram::normalization normalization_alg =
                histogram::normalization::count) {
            return binscatter(to_vector_1d(x), to_vector_1d(y), algorithm,
                              scatter_style, normalization_alg);
        }

        /** Create a binned scatter plot with a given scatter style

            @param x Values along the x axis
            @param y Values along the y axis
            @param scatter_style How the count of each bin is shown
            @param algorithm Algorithm that chooses the bin edges
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        template <class T1, class T2>
        axes_object_handle
        binscatter(const IterableValues<T1> &x, const IterableValues<T2> &y,
                   enum bin_scatter_style scatter_style,
                   histogram::binning_algorithm algorithm =
                       histogram::binning_algorithm::automatic,
                   enum histogram::normalization normalization_alg =
                       histogram::normalization::count) {
            return binscatter(to_vector_1d(x), to_vector_1d(y), scatter_style,
                              algorithm, normalization_alg);
        }

        /** Create a binned scatter plot with a given number of bins

            @param x Values along the x axis
            @param y Values along the y axis
            @param nbins_x Number of bins along the x axis
            @param nbins_y Number of bins along the y axis
            @param scatter_style How the count of each bin is shown
            @param normalization_alg Normalization of the bin counts
            @return Handle to the scatter or matrix object that shows the bins
        */
        template <class T1, class T2>
        axes_object_handle binscatter(
            const IterableValues<T1> &x, const IterableValues<T2> &y,
            size_t nbins_x, size_t nbins_y,
            enum bin_scatter_style scatter_style = bin_scatter_style::automatic,
            enum histogram::normalization normalization_alg =
                histogram::normalization::count) {
            return binscatter(to_vector_1d(x), to_vector_1d(y), nbins_x,
                              nbins_y, scatter_style, normalization_alg);
        }

        /** Create a boxplot from one vector of values

            @param data Values shown as one box
            @return Handle to the box chart object
        */
        template <class T1>
        std::enable_if_t<is_iterable_value_v<T1>, box_chart_handle>
        boxplot(const IterableValues<T1> &data) {
            return boxplot(to_vector_1d(data));
        }

        /** Create a boxplot with one box for each row of a matrix

            @param data One row of values per box
            @return Handle to the box chart object
        */
        template <class T1>
        std::enable_if_t<is_iterable_iterable_v<T1>, box_chart_handle>
        boxplot(const IterableIterables<T1> &data) {
            return boxplot(to_vector_2d(data));
        }

        /** Create a boxplot with numeric groups

            @param data Values shown in the boxes
            @param groups Group index for each value
            @return Handle to the box chart object
        */
        template <class T1, class T2>
        box_chart_handle boxplot(const IterableValues<T1> &data,
                                 const IterableValues<T2> &groups) {
            return boxplot(to_vector_1d(data), to_vector_1d(groups));
        }

        /** Create a boxplot with string groups

            Each unique string becomes one box at x = 1, 2, ..., n.

            @param y_data Values shown in the boxes
            @param groups Group name for each value
            @return Handle to the box chart object
        */
        template <class T1>
        box_chart_handle boxplot(const IterableValues<T1> &y_data,
                                 const std::vector<std::string> &groups) {
            return boxplot(to_vector_1d(y_data), groups);
        }

        /** Create a bar plot at the given x positions

            @param x Position of each bar along the x axis
            @param y Height of each bar
            @return Handle to the bars object
        */
        template <class T1, class T2>
        std::enable_if_t<is_iterable_value_v<T2>, bars_handle>
        bar(const IterableValues<T1> &x, const IterableValues<T2> &y) {
            return bar(to_vector_1d(x), to_vector_1d(y));
        }

        /** Create a bar plot with automatic x positions

            The bars are placed at x = 1, 2, ..., n.

            @param y Height of each bar
            @return Handle to the bars object
        */
        template <class T1>
        std::enable_if_t<is_iterable_value_v<T1>, bars_handle>
        bar(const IterableValues<T1> &y) {
            return bar(to_vector_1d(y));
        }

        /** Create a bar plot with several groups and automatic x positions

            Each row of Y is one bar group and each column is one bar
            position.

            @param Y Heights of the bars, one row per bar group
            @return Handle to the bars object
        */
        template <class T1>
        std::enable_if_t<is_iterable_iterable_v<T1>, bars_handle>
        bar(const IterableIterables<T1> &Y) {
            return bar(to_vector_2d(Y));
        }

        /** Create a bar plot with several groups at the given x positions

            Each row of Y is one bar group and each column is one bar
            position.

            @param x Position of each bar along the x axis, one per column of
            Y
            @param Y Heights of the bars, one row per bar group
            @return Handle to the bars object
        */
        template <class T1, class T2>
        std::enable_if_t<is_iterable_iterable_v<T2>, bars_handle>
        bar(const IterableValues<T1> &x, const IterableIterables<T2> &Y) {
            return bar(to_vector_1d(x), to_vector_2d(Y));
        }

        /** Create a bar plot with automatic x and a custom bar width

            @param y Height of each bar
            @param width Bar width as a fraction of the spacing between bars,
            from 0 to 1
            @return Handle to the bars object
        */
        template <class T1>
        bars_handle bar(const IterableValues<T1> &y, double width) {
            return bar(to_vector_1d(y), width);
        }

        /** Create stacked bars with automatic x positions

            Each row of Y adds a group on top of the previous rows. Positive
            and negative values stack separately.

            @param Y Heights of the bars, one row per bar group
            @return Handles to the stacked bars objects, one per row of Y
        */
        template <class T1>
        std::vector<bars_handle> barstacked(const IterableIterables<T1> &Y) {
            return barstacked(to_vector_2d(Y));
        }

        /** Create stacked bars at the given x positions

            Each row of Y adds a group on top of the previous rows. Positive
            and negative values stack separately.

            @param x Position of each bar along the x axis, one per column of
            Y
            @param Y Heights of the bars, one row per bar group
            @return Handles to the stacked bars objects, one per row of Y
        */
        template <class T1, class T2>
        std::vector<bars_handle> barstacked(const IterableValues<T1> &x,
                                            const IterableIterables<T2> &Y) {
            return barstacked(to_vector_1d(x), to_vector_2d(Y));
        }

        /** Create a candlestick chart with automatic x positions

            The candles are placed at x = 1, 2, ..., n. Their bodies go from the
            open to the close price, and their lines from the low to the high
            price.

            @param open First price of each period
            @param high Highest price of each period
            @param low Lowest price of each period
            @param close Last price of each period
            @return Handle to the candlesticks object
        */
        template <class T1, class T2, class T3, class T4>
        candlesticks_handle
        candle(const IterableValues<T1> &open, const IterableValues<T2> &high,
               const IterableValues<T3> &low, const IterableValues<T4> &close) {
            return candle(to_vector_1d(open), to_vector_1d(high),
                          to_vector_1d(low), to_vector_1d(close));
        }

        /** Create a candlestick chart at the given x positions

            @param x Position of each candle along the x axis
            @param open First price of each period
            @param high Highest price of each period
            @param low Lowest price of each period
            @param close Last price of each period
            @return Handle to the candlesticks object
        */
        template <class T1, class T2, class T3, class T4, class T5>
        candlesticks_handle
        candle(const IterableValues<T1> &x, const IterableValues<T2> &open,
               const IterableValues<T3> &high, const IterableValues<T4> &low,
               const IterableValues<T5> &close) {
            return candle(to_vector_1d(x), to_vector_1d(open),
                          to_vector_1d(high), to_vector_1d(low),
                          to_vector_1d(close));
        }

        /** Create a heatmap from a matrix of values

            Reverses the y axis, shows the colorbar, sets one tick per row and
            column, uses the blues palette and draws minor grid lines between
            cells.

            @param m Matrix with one value per cell
            @return Handle to the matrix object
        */
        template <class T1>
        matrix_handle heatmap(const IterableIterables<T1> &m) {
            return heatmap(to_vector_2d(m));
        }

        /** Create a pseudocolor plot from a matrix of values

            Colors the cells with the colormap and draws grid lines between
            them, with no colorbar and no cell labels.

            @param m Matrix with one value per cell
            @return Handle to the matrix object
        */
        template <class T1>
        matrix_handle pcolor(const IterableIterables<T1> &m) {
            return pcolor(to_vector_2d(m));
        }

        /** Create a parallel coordinates plot with given line colors

            Each row of X is one vertical axis and each column is one
            observation. A line connects the values of each observation across
            the axes.

            @param X One row per parallel axis, with one value per observation
            @param colors Color values for each observation, mapped through
            the colormap
            @param line_spec Gnuplot line style
            @return Handle to the parallel lines object
        */
        template <class T1, class T2>
        parallel_lines_handle parallelplot(const IterableIterables<T1> &X,
                                           const IterableValues<T2> &colors,
                                           std::string_view line_spec = "") {
            return parallelplot(to_vector_2d(X), to_vector_1d(colors),
                                line_spec);
        }

        /** Create a parallel coordinates plot with default line colors

            @param X One row per parallel axis, with one value per observation
            @param line_spec Gnuplot line style
            @return Handle to the parallel lines object
        */
        template <class T1>
        parallel_lines_handle parallelplot(const IterableIterables<T1> &X,
                                           std::string_view line_spec = "") {
            return parallelplot(to_vector_2d(X), line_spec);
        }

        // The default of T2 takes a list of numbers in braces, such as {0, 0},
        // and leaves a list of strings in braces to the labels
        /** Create a pie chart with exploded slices and labels

            @param x Size of each slice
            @param explode Offset factor for each slice; 1 moves the slice by
            0.1 of the radius; empty for no explosion, and missing values
            are 0
            @param labels Text after each slice; missing labels show the
            percentage of the slice
            @return Handle to the circles object
        */
        template <class T1, class T2 = std::initializer_list<double>>
        circles_handle pie(const IterableValues<T1> &x,
                           const IterableValues<T2> &explode = {},
                           const std::vector<std::string> &labels = {}) {
            return pie(to_vector_1d(x), to_vector_1d(explode), labels);
        }

        /** Create a pie chart with slice labels and no exploded slices

            @param x Size of each slice
            @param labels Text after each slice; missing labels show the
            percentage of the slice
            @return Handle to the circles object
        */
        template <class T1, class T2 = void>
        circles_handle pie(const IterableValues<T1> &x,
                           const std::vector<std::string> &labels) {
            return pie(to_vector_1d(x), labels);
        }

        /** Create a scatter plot from x and y values

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap; empty uses the line color
            @return Handle to the line object
        */
        template <class T1, class T2, class T3 = std::vector<double>,
                  class T4 = std::vector<double>>
        line_handle scatter(const IterableValues<T1> &x,
                            const IterableValues<T2> &y,
                            const IterableValues<T3> &sizes = {},
                            const IterableValues<T4> &colors = {}) {
            return scatter(to_vector_1d(x), to_vector_1d(y),
                           to_vector_1d(sizes), to_vector_1d(colors));
        }

        /** Create a scatter plot with the same size for all points

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param sizes Marker size for all points; 0 uses the default size
            @param colors Color value for each point, mapped through the
            colormap; empty uses the line color
            @return Handle to the line object
        */
        template <class T1, class T2, class T3 = std::vector<double>>
        line_handle scatter(const IterableValues<T1> &x,
                            const IterableValues<T2> &y, double sizes,
                            const IterableValues<T3> &colors = {}) {
            return scatter(to_vector_1d(x), to_vector_1d(y), sizes,
                           to_vector_1d(colors));
        }

        /** Create a 3D scatter plot from x, y and z values

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap; empty uses the line color
            @param line_spec Gnuplot line style; `"o"` by default
            @return Handle to the line object
        */
        template <class T1, class T2, class T3, class T4 = std::vector<double>,
                  class T5 = std::vector<double>>
        line_handle scatter3(const IterableValues<T1> &x,
                             const IterableValues<T2> &y,
                             const IterableValues<T3> &z,
                             const IterableValues<T4> &sizes = {},
                             const IterableValues<T5> &colors = {},
                             std::string_view line_spec = "o") {
            return scatter3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                            to_vector_1d(sizes), to_vector_1d(colors),
                            line_spec);
        }

        /** Create a 3D scatter plot with default sizes and colors

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param line_spec Gnuplot line style
            @return Handle to the line object
        */
        template <class T1, class T2, class T3>
        line_handle
        scatter3(const IterableValues<T1> &x, const IterableValues<T2> &y,
                 const IterableValues<T3> &z, std::string_view line_spec) {
            return scatter3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                            line_spec);
        }

        /** Create a word cloud from words and sizes

            Each word is a label placed without overlap. The text size is
            proportional to its size value.

            @param words Words shown in the cloud
            @param sizes Size of each word, proportional to the text size
            @param custom_colors Color value for each word, mapped through the
            colormap; empty uses the word size
            @return Handle to the labels object
        */
        template <class T1, class T2 = std::vector<double>>
        labels_handle wordcloud(const std::vector<std::string> &words,
                                const IterableValues<T1> &sizes,
                                const IterableValues<T2> &custom_colors = {}) {
            return wordcloud(words, to_vector_1d(sizes),
                             to_vector_1d(custom_colors));
        }

        /** Create a word cloud from a text

            Counts the words in the text and keeps the most frequent up to
            max_cloud_size words.

            @param text Text with the words to count
            @param black_list Words to ignore
            @param delimiters Characters that separate words
            @param max_cloud_size Maximum number of words in the cloud
            @param custom_colors Color value for each word, mapped through the
            colormap; empty uses the word count
            @return Handle to the labels object
        */
        template <class T1 = std::vector<double>, class T2 = void>
        labels_handle
        wordcloud(std::string_view text,
                  const std::vector<std::string> &black_list,
                  std::string_view delimiters = " ',\n\r\t\".!?:;",
                  size_t max_cloud_size = 100,
                  const IterableValues<T1> &custom_colors = {}) {
            return wordcloud(text, black_list, delimiters, max_cloud_size,
                             to_vector_1d(custom_colors));
        }

        /** Create a Pareto chart

            Shows the values as bars sorted from largest to smallest and their
            cumulative percentage as a line on the right y axis.

            @param y Values shown as bars
            @param names Label for each value; missing names use the original
            position
            @param p_threshold Fraction of the total cumulative sum where the
            bars stop
            @param item_threshold Maximum number of bars
            @return Pair of bars handle and cumulative line handle
        */
        template <class T1>
        std::pair<bars_handle, line_handle>
        pareto(const IterableValues<T1> &y,
               const std::vector<std::string> &names = {},
               double p_threshold = 0.95, size_t item_threshold = 10) {
            return pareto(to_vector_1d(y), names, p_threshold, item_threshold);
        }

        /** Create a stem plot from x and y values

            Draws a marker at each point and a vertical line from the zero
            axis to the marker.

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle stem(const IterableValues<T1> &x,
                         const IterableValues<T2> &y,
                         std::string_view line_spec = "-o") {
            return stem(to_vector_1d(x), to_vector_1d(y), line_spec);
        }

        /** Create a stem plot with x = 1, 2, ..., n

            @param y Values along the y axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        template <class T1>
        line_handle stem(const IterableValues<T1> &y,
                         std::string_view line_spec = "-o") {
            return stem(to_vector_1d(y), line_spec);
        }

        /** Create one stem plot for each row of Y at the given x values

            @param x Positions along the x axis
            @param Y One vector of y values per stem plot
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handles to the line objects, one per row of Y
        */
        template <class T1, class T2>
        std::vector<line_handle> stem(const IterableValues<T1> &x,
                                      const IterableIterables<T2> &Y,
                                      std::string_view line_spec = "-o") {
            return stem(to_vector_1d(x), to_vector_2d(Y), line_spec);
        }

        /** Create one stem plot for each row of Y with automatic x values

            Each row uses x = 1, 2, ..., n.

            @param Y One vector of y values per stem plot
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handles to the line objects, one per row of Y
        */
        template <class T1>
        std::vector<line_handle> stem(const IterableIterables<T1> &Y,
                                      std::string_view line_spec = "-o") {
            return stem(to_vector_2d(Y), line_spec);
        }

        /** Create a 3D stem plot from x, y and z values

            @param x Positions along the x axis
            @param y Positions along the y axis
            @param z Positions along the z axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        template <class T1, class T2, class T3>
        line_handle
        stem3(const IterableValues<T1> &x, const IterableValues<T2> &y,
              const IterableValues<T3> &z, std::string_view line_spec = "-o") {
            return stem3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                         line_spec);
        }

        /** Create one 3D stem plot for each row of X and Y with the same z

            @param X X values, one row per stem plot
            @param Y Y values, one row per stem plot
            @param z Z values shared by every stem plot
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handles to the line objects, one per pair of rows
        */
        template <class T1, class T2, class T3>
        std::vector<line_handle>
        stem3(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
              const IterableValues<T3> &z, std::string_view line_spec = "-o") {
            return stem3(to_vector_2d(X), to_vector_2d(Y), to_vector_1d(z),
                         line_spec);
        }

        /** Create a 3D stem plot from z values

            Uses x = 1, 2, ..., n and y = 1 for all points.

            @param z Positions along the z axis
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        template <class T1>
        line_handle stem3(const IterableValues<T1> &z,
                          std::string_view line_spec = "-o") {
            return stem3(to_vector_1d(z), line_spec);
        }

        /** Create a 3D stem plot from a matrix of z values

            Each row uses x = 1, 2, ..., n and y equal to its row index from
            0.

            @param Z One row of z values per y value
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the line object
        */
        template <class T1, class T2 = void>
        line_handle stem3(const IterableIterables<T1> &Z,
                          std::string_view line_spec = "-o") {
            return stem3(to_vector_2d(Z), line_spec);
        }

        /** Create a bubble chart on a world map

            The bubble sizes are scaled so the largest has size 10.

            @param latitude Latitude of each bubble
            @param longitude Longitude of each bubble
            @param sizes Size of each bubble; empty uses the default size
            @param colors Color value for each bubble, mapped through the
            colormap
            @return Handle to the circles object
        */
        template <class T1, class T2, class T3 = std::vector<double>,
                  class T4 = std::vector<double>>
        circles_handle geobubble(const IterableValues<T1> &latitude,
                                 const IterableValues<T2> &longitude,
                                 const IterableValues<T3> &sizes = {},
                                 const IterableValues<T4> &colors = {}) {
            return geobubble(to_vector_1d(latitude), to_vector_1d(longitude),
                             to_vector_1d(sizes), to_vector_1d(colors));
        }

        /** Create a density plot on a world map

            Counts the weighted points in a 200 by 200 grid and shows each
            non-empty cell as a colored point.

            @param latitude Latitude of each point
            @param longitude Longitude of each point
            @param weights Weight of each point; missing weights count as 1
            @return Handle to the scatter line object
        */
        template <class T1, class T2, class T3 = std::vector<double>>
        line_handle geodensityplot(const IterableValues<T1> &latitude,
                                   const IterableValues<T2> &longitude,
                                   const IterableValues<T3> &weights = {}) {
            return geodensityplot(to_vector_1d(latitude),
                                  to_vector_1d(longitude),
                                  to_vector_1d(weights));
        }

        /** Create a line plot on a world map

            Draws the world map first when the axes has none.

            @param latitude Latitude of each point
            @param longitude Longitude of each point
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle geoplot(const IterableValues<T1> &latitude,
                            const IterableValues<T2> &longitude,
                            std::string_view line_spec = "") {
            return geoplot(to_vector_1d(latitude), to_vector_1d(longitude),
                           line_spec);
        }

        /** Create a scatter plot on a world map

            Draws the world map first when the axes has none.

            @param latitude Latitude of each point
            @param longitude Longitude of each point
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap
            @return Handle to the scatter line object
        */
        template <class T1, class T2, class T3 = std::vector<double>,
                  class T4 = std::vector<double>>
        line_handle geoscatter(const IterableValues<T1> &latitude,
                               const IterableValues<T2> &longitude,
                               const IterableValues<T3> &sizes = {},
                               const IterableValues<T4> &colors = {}) {
            return geoscatter(to_vector_1d(latitude), to_vector_1d(longitude),
                              to_vector_1d(sizes), to_vector_1d(colors));
        }

        /** Create a compass plot from vector components

            Draws one arrow from the origin for each (x, y) vector.

            @param x X component of each vector
            @param y Y component of each vector
            @param line_spec Gnuplot line style
            @return Handle to the vectors object
        */
        template <class T1, class T2>
        vectors_handle compass(const IterableValues<T1> &x,
                               const IterableValues<T2> &y,
                               std::string_view line_spec = "") {
            return compass(to_vector_1d(x), to_vector_1d(y), line_spec);
        }

        /** Create a polar histogram of angles

            @param theta Angles in radians; negative values are wrapped to
            0 to 2*pi
            @param nbins Number of angular bins
            @return Handle to the histogram object
        */
        template <class T1>
        histogram_handle polarhistogram(const IterableValues<T1> &theta,
                                        size_t nbins) {
            return polarhistogram(to_vector_1d(theta), nbins);
        }

        /** Create a line plot in polar coordinates

            @param theta Angles in radians
            @param rho Radius at each angle
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle polarplot(const IterableValues<T1> &theta,
                              const IterableValues<T2> &rho,
                              std::string_view line_spec = "") {
            return polarplot(to_vector_1d(theta), to_vector_1d(rho), line_spec);
        }

        /** Create a line plot in polar coordinates with automatic theta

            The angles are spaced evenly from 0 to 2*pi.

            @param rho Radius values
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1>
        line_handle polarplot(const IterableValues<T1> &rho,
                              std::string_view line_spec = "") {
            return polarplot(to_vector_1d(rho), line_spec);
        }

        /** Create a scatter plot in polar coordinates

            @param theta Angles in radians
            @param rho Radius at each angle
            @param sizes Marker size for each point; empty uses the default
            size
            @param colors Color value for each point, mapped through the
            colormap
            @param line_spec Gnuplot line style; `"o"` by default
            @return Handle to the line object
        */
        template <class T1, class T2, class T3, class T4>
        line_handle
        polarscatter(const IterableValues<T1> &theta,
                     const IterableValues<T2> &rho,
                     const IterableValues<T3> &sizes = std::vector<double>{},
                     const IterableValues<T4> &colors = std::vector<double>{},
                     std::string_view line_spec = "o") {
            return polarscatter(to_vector_1d(theta), to_vector_1d(rho),
                                to_vector_1d(sizes), to_vector_1d(colors),
                                line_spec);
        }

        /** Create a polar scatter plot with one marker size for all points

            @param theta Angles in radians
            @param rho Radius at each angle
            @param size Marker size for all points
            @param line_spec Gnuplot line style; `"o"` by default
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle polarscatter(const IterableValues<T1> &theta,
                                 const IterableValues<T2> &rho, double size,
                                 std::string_view line_spec = "o") {
            return polarscatter(to_vector_1d(theta), to_vector_1d(rho), size,
                                line_spec);
        }

        /** Create a polar scatter plot with default size and colors

            @param theta Angles in radians
            @param rho Radius at each angle
            @param line_spec Gnuplot line style
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle polarscatter(const IterableValues<T1> &theta,
                                 const IterableValues<T2> &rho,
                                 std::string_view line_spec) {
            return polarscatter(to_vector_1d(theta), to_vector_1d(rho),
                                line_spec);
        }

        /** Create a polar scatter plot from ranges

            @param theta Angles in radians
            @param rho Radius at each angle
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle polarscatter(const IterableValues<T1> &theta,
                                 const IterableValues<T2> &rho) {
            return polarscatter(to_vector_1d(theta), to_vector_1d(rho));
        }

        /** Create a polar scatter plot from ranges, with marker sizes

            @param theta Angles in radians
            @param rho Radius at each angle
            @param sizes Marker size for each point
            @return Handle to the line object
        */
        template <class T1, class T2, class T3>
        line_handle polarscatter(const IterableValues<T1> &theta,
                                 const IterableValues<T2> &rho,
                                 const IterableValues<T3> &sizes) {
            return polarscatter(to_vector_1d(theta), to_vector_1d(rho),
                                to_vector_1d(sizes));
        }

        /** Create a contour plot with the given level values

            Draws contour lines of Z on the grid (X, Y) and shows the
            colorbar.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param levels Values where contour lines are drawn; empty uses
            the number of levels
            @param line_spec Gnuplot line style; empty uses the colormap
            @param n_levels Number of levels when levels is empty; 0 for
            automatic
            @return Handle to the contours object
        */
        template <class T1, class T2, class T3, class T4>
        contours_handle
        contour(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
                const IterableIterables<T3> &Z,
                const IterableValues<T4> &levels,
                std::string_view line_spec = "", size_t n_levels = 0) {
            return contour(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                           to_vector_1d(levels), line_spec, n_levels);
        }

        /** Create a contour plot with a given number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param n_levels Number of levels; 0 for automatic number
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the contours object
        */
        template <class T1, class T2, class T3>
        contours_handle
        contour(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
                const IterableIterables<T3> &Z, size_t n_levels = 0,
                std::string_view line_spec = "") {
            return contour(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                           n_levels, line_spec);
        }

        /** Create a contour plot with automatic levels and number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the contours object
        */
        template <class T1, class T2, class T3>
        contours_handle
        contour(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
                const IterableIterables<T3> &Z, std::string_view line_spec) {
            return contour(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                           line_spec);
        }

        /** Create a filled contour plot with the given level values

            Colors the regions between contour lines and draws black contour
            lines.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param levels Values where contour lines are drawn; empty uses
            the number of levels
            @param line_spec Gnuplot line style
            @param n_levels Number of levels when levels is empty; 0 for
            automatic
            @return Handle to the contours object
        */
        template <class T1, class T2, class T3, class T4>
        contours_handle
        contourf(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
                 const IterableIterables<T3> &Z,
                 const IterableValues<T4> &levels,
                 std::string_view line_spec = "", size_t n_levels = 0) {
            return contourf(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                            to_vector_1d(levels), line_spec, n_levels);
        }

        /** Create a filled contour plot with a given number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param n_levels Number of levels; 0 for automatic number
            @param line_spec Gnuplot line style
            @return Handle to the contours object
        */
        template <class T1, class T2, class T3>
        contours_handle
        contourf(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
                 const IterableIterables<T3> &Z, size_t n_levels = 0,
                 std::string_view line_spec = "") {
            return contourf(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                            n_levels, line_spec);
        }

        /** Create a filled contour plot with automatic number of levels

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Height at each grid point
            @param line_spec Gnuplot line style
            @return Handle to the contours object
        */
        template <class T1, class T2, class T3>
        contours_handle
        contourf(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
                 const IterableIterables<T3> &Z, std::string_view line_spec) {
            return contourf(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                            line_spec);
        }

        /** Create a contour plot of a function on a grid over a region

            @param fn Function `z = f(x, y)`
            @param xy_range Region `{xmin, xmax, ymin, ymax}`
            @param levels Values where contour lines are drawn; empty uses
            the number of levels
            @param line_spec Gnuplot line style; empty uses the colormap
            @param n_levels Number of levels when levels is empty; 0 for
            automatic
            @return Handle to the contours object
        */
        template <class T1>
        contours_handle fcontour(fcontour_function_type fn,
                                 const std::array<double, 4> &xy_range,
                                 IterableValues<T1> levels = {},
                                 std::string_view line_spec = "",
                                 size_t n_levels = 0) {
            return fcontour(fn, xy_range, to_vector_1d(levels), line_spec,
                            n_levels);
        }

        /** Create a feather plot from vector components

            Draws one vector from (0, 0) for each pair (u, v) and a line along
            the x axis.

            @param u X component of each vector
            @param v Y component of each vector
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2>
        vectors_handle feather(const IterableValues<T1> &u,
                               const IterableValues<T2> &v,
                               std::string_view line_spec = "") {
            return feather(to_vector_1d(u), to_vector_1d(v), line_spec);
        }

        /** Create a quiver plot without color mapping

            The vectors are scaled so the largest magnitude becomes scale
            times the smallest spacing between grid points.

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4>
        std::enable_if_t<is_iterable_value_v<T1> && is_iterable_value_v<T2> &&
                             is_iterable_value_v<T3> && is_iterable_value_v<T4>,
                         vectors_handle>
        quiver(const IterableValues<T1> &x, const IterableValues<T2> &y,
               const IterableValues<T3> &u, const IterableValues<T4> &v,
               double scale = 1.0, std::string_view line_spec = "") {
            return quiver(to_vector_1d(x), to_vector_1d(y), to_vector_1d(u),
                          to_vector_1d(v), scale, line_spec);
        }

        /** Create a quiver plot from matrices without color mapping

            The matrices are flattened before drawing.

            @param x X coordinate of each arrow origin, as a matrix
            @param y Y coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4>
        std::enable_if_t<
            is_iterable_iterable_v<T1> && is_iterable_iterable_v<T2> &&
                is_iterable_iterable_v<T3> && is_iterable_iterable_v<T4>,
            vectors_handle>
        quiver(const IterableIterables<T1> &x, const IterableIterables<T2> &y,
               const IterableIterables<T3> &u, const IterableIterables<T4> &v,
               double scale = 1.0, std::string_view line_spec = "") {
            return quiver(to_vector_2d(x), to_vector_2d(y), to_vector_2d(u),
                          to_vector_2d(v), scale, line_spec);
        }

        /** Create a 3D quiver plot without color mapping

            The vectors are scaled so the largest magnitude becomes scale
            times the smallest spacing between grid points.

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param z Z coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param w Z component of each arrow
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5, class T6>
        std::enable_if_t<is_iterable_value_v<T1> && is_iterable_value_v<T2> &&
                             is_iterable_value_v<T3> &&
                             is_iterable_value_v<T4> &&
                             is_iterable_value_v<T5> && is_iterable_value_v<T6>,
                         vectors_handle>
        quiver3(const IterableValues<T1> &x, const IterableValues<T2> &y,
                const IterableValues<T3> &z, const IterableValues<T4> &u,
                const IterableValues<T5> &v, const IterableValues<T6> &w,
                double scale = 1.0, std::string_view line_spec = "") {
            return quiver3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                           to_vector_1d(u), to_vector_1d(v), to_vector_1d(w),
                           scale, line_spec);
        }

        /** Create a 3D quiver plot from matrices without color mapping

            The matrices are flattened before drawing.

            @param x X coordinate of each arrow origin, as a matrix
            @param y Y coordinate of each arrow origin, as a matrix
            @param z Z coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param w Z component of each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5, class T6>
        std::enable_if_t<
            is_iterable_iterable_v<T1> && is_iterable_iterable_v<T2> &&
                is_iterable_iterable_v<T3> && is_iterable_iterable_v<T4> &&
                is_iterable_iterable_v<T5> && is_iterable_iterable_v<T6>,
            vectors_handle>
        quiver3(const IterableIterables<T1> &x, const IterableIterables<T2> &y,
                const IterableIterables<T3> &z, const IterableIterables<T4> &u,
                const IterableIterables<T5> &v, const IterableIterables<T6> &w,
                double scale = 1.0, std::string_view line_spec = "") {
            return quiver3(to_vector_2d(x), to_vector_2d(y), to_vector_2d(z),
                           to_vector_2d(u), to_vector_2d(v), to_vector_2d(w),
                           scale, line_spec);
        }

        /** Create a 3D quiver plot with automatic x and y values

            Uses x = 1, 2, ..., p and y = 1, 2, ..., n for an n by p matrix.

            @param z Z coordinate of each arrow origin, as a matrix
            @param u X component of each arrow, as a matrix
            @param v Y component of each arrow, as a matrix
            @param w Z component of each arrow, as a matrix
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4>
        vectors_handle
        quiver3(const IterableIterables<T1> &z, const IterableIterables<T2> &u,
                const IterableIterables<T3> &v, const IterableIterables<T4> &w,
                double scale = 1.0, std::string_view line_spec = "") {
            return quiver3(to_vector_2d(z), to_vector_2d(u), to_vector_2d(v),
                           to_vector_2d(w), scale, line_spec);
        }

        /** Create a quiver plot with color values

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5>
        std::enable_if_t<is_iterable_value_v<T1>, vectors_handle>
        quiver(const IterableValues<T1> &x, const IterableValues<T2> &y,
               const IterableValues<T3> &u, const IterableValues<T4> &v,
               const IterableValues<T5> &c, double scale = 1.0,
               std::string_view line_spec = "") {
            return quiver(to_vector_1d(x), to_vector_1d(y), to_vector_1d(u),
                          to_vector_1d(v), to_vector_1d(c), scale, line_spec);
        }

        /** Create a quiver plot from matrices with color values

            The matrices are flattened before drawing.

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5>
        std::enable_if_t<is_iterable_iterable_v<T1>, vectors_handle>
        quiver(const IterableIterables<T1> &x, const IterableIterables<T2> &y,
               const IterableIterables<T3> &u, const IterableIterables<T4> &v,
               const IterableIterables<T5> &c, double scale = 1.0,
               std::string_view line_spec = "") {
            return quiver(to_vector_2d(x), to_vector_2d(y), to_vector_2d(u),
                          to_vector_2d(v), to_vector_2d(c), scale, line_spec);
        }

        /** Create a 3D quiver plot with color values

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param z Z coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param w Z component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5, class T6,
                  class T7>
        std::enable_if_t<is_iterable_value_v<T1>, vectors_handle>
        quiver3(const IterableValues<T1> &x, const IterableValues<T2> &y,
                const IterableValues<T3> &z, const IterableValues<T4> &u,
                const IterableValues<T5> &v, const IterableValues<T6> &w,
                const IterableValues<T7> &c, double scale = 1.0,
                std::string_view line_spec = "") {
            return quiver3(to_vector_1d(x), to_vector_1d(y), to_vector_1d(z),
                           to_vector_1d(u), to_vector_1d(v), to_vector_1d(w),
                           to_vector_1d(c), scale, line_spec);
        }

        /** Create a 3D quiver plot from matrices with color values

            The matrices are flattened before drawing.

            @param x X coordinate of each arrow origin
            @param y Y coordinate of each arrow origin
            @param z Z coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param w Z component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5, class T6,
                  class T7>
        std::enable_if_t<is_iterable_iterable_v<T1>, vectors_handle>
        quiver3(const IterableIterables<T1> &x, const IterableIterables<T2> &y,
                const IterableIterables<T3> &z, const IterableIterables<T4> &u,
                const IterableIterables<T5> &v, const IterableIterables<T6> &w,
                const IterableIterables<T7> &c, double scale = 1.0,
                std::string_view line_spec = "") {
            return quiver3(to_vector_2d(x), to_vector_2d(y), to_vector_2d(z),
                           to_vector_2d(u), to_vector_2d(v), to_vector_2d(w),
                           to_vector_2d(c), scale, line_spec);
        }

        /** Create a 3D quiver plot with automatic x and y and color values

            Uses x = 1, 2, ..., p and y = 1, 2, ..., n for an n by p matrix.

            @param z Z coordinate of each arrow origin
            @param u X component of each arrow
            @param v Y component of each arrow
            @param w Z component of each arrow
            @param c Color value for each arrow, mapped through the colormap
            @param scale Scale factor for vector length; 1 by default
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the vectors object
        */
        template <class T1, class T2, class T3, class T4, class T5>
        std::enable_if_t<is_iterable_iterable_v<T1>, vectors_handle>
        quiver3(const IterableIterables<T1> &z, const IterableIterables<T2> &u,
                const IterableIterables<T3> &v, const IterableIterables<T4> &w,
                const IterableIterables<T5> &c, double scale = 1.0,
                std::string_view line_spec = "") {
            return quiver3(to_vector_2d(z), to_vector_2d(u), to_vector_2d(v),
                           to_vector_2d(w), to_vector_2d(c), scale, line_spec);
        }

        /** Create a 3D fence plot from grids of x, y and z values

            Draws the mesh with fences along the z axis.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param c Color data for each grid point; empty uses one color
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3, class T4 = std::vector<double>>
        surface_handle fence(const IterableIterables<T1> &X,
                             const IterableIterables<T2> &Y,
                             const IterableIterables<T3> &Z,
                             const IterableValues<T4> &c = {}) {
            return fence(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                         to_vector_1d(c));
        }

        /** Create a mesh plot from grids of x, y and z values

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the mesh
            from the z values
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle mesh(const IterableIterables<T1> &X,
                            const IterableIterables<T2> &Y,
                            const IterableIterables<T3> &Z,
                            const IterableIterables<T4> &C = {}) {
            return mesh(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                        to_vector_2d(C));
        }

        /** Create a mesh plot with a contour at the base

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the mesh
            from the z values
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle meshc(const IterableIterables<T1> &X,
                             const IterableIterables<T2> &Y,
                             const IterableIterables<T3> &Z,
                             const IterableIterables<T4> &C = {}) {
            return meshc(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                         to_vector_2d(C));
        }

        /** Create a mesh plot with a curtain down to the base

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the mesh
            from the z values
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle meshz(const IterableIterables<T1> &X,
                             const IterableIterables<T2> &Y,
                             const IterableIterables<T3> &Z,
                             const IterableIterables<T4> &C = {}) {
            return meshz(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                         to_vector_2d(C));
        }

        /** Create a ribbon plot from grids of x, y and z values

            Draws one ribbon per column of the grid.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the ribbons
            from the color order
            @param width Ribbon width as a fraction of the x spacing; 0.75 by
            default
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle
        ribbon(const IterableIterables<T1> &X, const IterableIterables<T2> &Y,
               const IterableIterables<T3> &Z,
               const IterableIterables<T4> &C = {}, double width = 0.75) {
            return ribbon(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                          to_vector_2d(C), width);
        }

        /** Create a surface plot from grids of x, y and z values

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the surface
            from the z values
            @param line_spec Gnuplot line style; empty uses the colormap
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle surf(const IterableIterables<T1> &X,
                            const IterableIterables<T2> &Y,
                            const IterableIterables<T3> &Z,
                            const IterableIterables<T4> &C = {},
                            std::string_view line_spec = "") {
            return surf(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                        to_vector_2d(C), line_spec);
        }

        /** Create a surface plot with a contour at the base

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the surface
            from the z values
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle surfc(const IterableIterables<T1> &X,
                             const IterableIterables<T2> &Y,
                             const IterableIterables<T3> &Z,
                             const IterableIterables<T4> &C = {}) {
            return surfc(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                         to_vector_2d(C));
        }

        /** Create a waterfall plot from grids of x, y and z values

            Draws one line per row of the grid, dropping to the base at the
            start and end of each row.

            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; empty colors the lines
            from the z values
            @return Handle to the surface object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<double>>>
        surface_handle waterfall(const IterableIterables<T1> &X,
                                 const IterableIterables<T2> &Y,
                                 const IterableIterables<T3> &Z,
                                 const IterableIterables<T4> &C = {}) {
            return waterfall(to_vector_2d(X), to_vector_2d(Y), to_vector_2d(Z),
                             to_vector_2d(C));
        }

        /** Create an undirected network graph

            The weights do not change the picture. Use network::line_widths() or
            network::edge_labels() to show them.

            @param edges Pair of vertex indices for each edge
            @param weights Weight of each edge
            @param n_vertices Number of vertices, or 0 to use the highest
            vertex index in edges plus one
            @param line_spec Gnuplot line style; `"-o"` by default
            @return Handle to the network object
        */
        template <class T1, class T2 = std::vector<double>>
        network_handle graph(const IterableValues<T1> &edges,
                             const IterableValues<T2> &weights = {},
                             size_t n_vertices = 0,
                             std::string_view line_spec = "-o") {
            return graph(std::vector<std::pair<size_t, size_t>>(
                             std::begin(edges), std::end(edges)),
                         to_vector_1d(weights), n_vertices, line_spec);
        }

        /** Create an undirected network graph with a line style

            @param edges Pair of vertex indices for each edge
            @param line_spec Gnuplot line style
            @return Handle to the network object
        */
        template <class T1>
        network_handle graph(const IterableValues<T1> &edges,
                             std::string_view line_spec) {
            return graph(std::vector<std::pair<size_t, size_t>>(
                             std::begin(edges), std::end(edges)),
                         line_spec);
        }

        /** Show a grayscale image

            @param gray_scale_img One value from 0 to 255 per pixel
            @return Handle to the matrix object
        */
        template <class T1>
        matrix_handle imshow(const IterableIterables<T1> &gray_scale_img) {
            return imshow(detail::to_image_channel(gray_scale_img));
        }

        /** Show an image from red, green, blue and alpha channels

            @param r_channel Red value from 0 to 255 for each pixel
            @param g_channel Green value from 0 to 255 for each pixel
            @param b_channel Blue value from 0 to 255 for each pixel
            @param a_channel Alpha value from 0 to 255 for each pixel; empty
            for no transparency
            @return Handle to the matrix object
        */
        template <class T1, class T2, class T3,
                  class T4 = std::vector<std::vector<unsigned char>>>
        matrix_handle imshow(const IterableIterables<T1> &r_channel,
                             const IterableIterables<T2> &g_channel,
                             const IterableIterables<T3> &b_channel,
                             const IterableIterables<T4> &a_channel =
                                 std::vector<std::vector<unsigned char>>{}) {
            return imshow(detail::to_image_channel(r_channel),
                          detail::to_image_channel(g_channel),
                          detail::to_image_channel(b_channel),
                          detail::to_image_channel(a_channel));
        }

        /** Show an image from a list of channel matrices

            @param img One matrix per channel: 1 for grayscale, 3 for RGB or 4
            for RGBA
            @return Handle to the matrix object, or nullptr for any other
            number of channels
        */
        template <class T1>
        matrix_handle imshow(const std::vector<IterableIterables<T1>> &img) {
            std::vector<std::vector<std::vector<unsigned char>>> v_img(
                img.size());
            for (size_t i = 0; i < img.size(); ++i) {
                v_img[i] = detail::to_image_channel(img[i]);
            }
            return imshow(v_img);
        }

        /** Display a matrix of values as an image

            @param C Matrix with one value per pixel
            @param scaled_colorbar True to use the data range for the
            colorbar instead of 0 to 255
            @return Handle to the matrix object
        */
        template <class T1>
        matrix_handle image(const IterableIterables<T1> &C,
                            bool scaled_colorbar = false) {
            return image(to_vector_2d(C), scaled_colorbar);
        }

        /** Display red, green and blue channels as an image

            @param r_channel Red value of each pixel
            @param g_channel Green value of each pixel
            @param b_channel Blue value of each pixel
            @param scaled_colorbar True to use the data range for the
            colorbar instead of 0 to 255
            @return Handle to the matrix object
        */
        template <class T1, class T2, class T3>
        matrix_handle image(const IterableIterables<T1> &r_channel,
                            const IterableIterables<T2> &g_channel,
                            const IterableIterables<T3> &b_channel,
                            bool scaled_colorbar = false) {
            return image(to_vector_2d(r_channel), to_vector_2d(g_channel),
                         to_vector_2d(b_channel), scaled_colorbar);
        }

        /** Display a matrix of values as an image on a given region

            The image spans from x_min to x_max along the x axis and from
            y_min to y_max along the y axis.

            @param x_min Minimum x value of the image
            @param x_max Maximum x value of the image
            @param y_min Minimum y value of the image
            @param y_max Maximum y value of the image
            @param C Matrix with one value per pixel
            @param scaled_colorbar True to use the data range for the
            colorbar instead of 0 to 255
            @return Handle to the matrix object
        */
        template <class T1>
        matrix_handle image(double x_min, double x_max, double y_min,
                            double y_max, const IterableIterables<T1> &C,
                            bool scaled_colorbar = false) {
            return image(x_min, x_max, y_min, y_max, to_vector_2d(C),
                         scaled_colorbar);
        }

        /** Show an image from a tuple of red, green and blue matrices

            @param img Tuple of red, green and blue channel matrices
            @return Handle to the matrix object
        */
        template <class T1, class T2, class T3>
        matrix_handle
        image(const std::tuple<IterableIterables<T1>, IterableIterables<T2>,
                               IterableIterables<T3>> &img) {
            std::tuple<std::vector<std::vector<double>>,
                       std::vector<std::vector<double>>,
                       std::vector<std::vector<double>>>
                t = std::make_tuple(to_vector_2d(std::get<0>(img)),
                                    to_vector_2d(std::get<1>(img)),
                                    to_vector_2d(std::get<2>(img)));
            return image(t);
        }

        /** Annotate the plot with a text at each position

            @param x X coordinates of the texts
            @param y Y coordinates of the texts
            @param texts Text shown at each position
            @return Handle to the labels object
        */
        template <class T1, class T2>
        labels_handle text(const IterableValues<T1> &x,
                           const IterableValues<T2> &y,
                           const std::vector<std::string> &texts) {
            return text(to_vector_1d(x), to_vector_1d(y), texts);
        }

        /** Annotate the plot with the same text at many positions

            @param x X coordinates of the texts
            @param y Y coordinates of the texts
            @param str Text shown at every position
            @return Handle to the labels object
        */
        template <class T1, class T2>
        labels_handle text(const IterableValues<T1> &x,
                           const IterableValues<T2> &y, std::string_view str) {
            return text(to_vector_1d(x), to_vector_1d(y), str);
        }

        /** Annotate the plot with a filled polygon from x and y values

            @param x Positions along the x axis
            @param y Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color order
            @return Handle to the line object
        */
        template <class T1, class T2>
        line_handle fill(const IterableValues<T1> &x,
                         const IterableValues<T2> &y,
                         std::string_view line_spec = "") {
            return fill(to_vector_1d(x), to_vector_1d(y), line_spec);
        }

      public /* template variants of plot functions above  */:
        /** Create a line plot with a log scale on both x and y axes

            Forwards all arguments to plot and switches both the x and y axes
            to a log scale.

            @param args Arguments for plot
            @return Same return value as plot
        */
        template <class... Args> auto loglog(Args &&...args) {
            auto h = this->plot(std::forward<Args>(args)...);
            this->x_axis().scale(axis_type::axis_scale::log);
            this->y_axis().scale(axis_type::axis_scale::log);
            return h;
        }

        /** Create a line plot with a log scale on the x axis

            Forwards all arguments to plot and switches the x axis to a log
            scale.

            @param args Arguments for plot
            @return Same return value as plot
        */
        template <class... Args> auto semilogx(Args &&...args) {
            auto h = this->plot(std::forward<Args>(args)...);
            this->x_axis().scale(axis_type::axis_scale::log);
            return h;
        }

        /** Create a line plot with a log scale on the y axis

            Forwards all arguments to plot and switches the y axis to a log
            scale.

            @param args Arguments for plot
            @return Same return value as plot
        */
        template <class... Args> auto semilogy(Args &&...args) {
            auto h = this->plot(std::forward<Args>(args)...);
            this->y_axis().scale(axis_type::axis_scale::log);
            return h;
        }

        /** Create a boxplot under the alternative name boxchart

            Forwards all arguments to boxplot.

            @param args Arguments for boxplot
            @return Handle to the box chart object
        */
        template <class T1 = void, class... Args>
        auto boxchart(Args &&...args) {
            return boxplot(std::forward<Args>(args)...);
        }

        /** Create a binned scatter plot, the same as binscatter

            Usually shows the bins as a heatmap.

            @param args Arguments for binscatter
            @return Handle to the scatter or matrix object that shows the bins
        */
        template <class... Args> auto hist2(Args &&...args) {
            return binscatter(std::forward<Args>(args)...);
        }

        /** Create a directed graph

            Forwards all arguments to graph and marks the network as
            directed.

            @param args Arguments for graph: edges, weights, number of
            vertices and line style
            @return Handle to the network object
        */
        template <class... Args> auto digraph(Args &&...args) {
            auto l = graph(std::forward<Args>(args)...);
            l->directed(true);
            return l;
        }

        /** Show array as image and scale the colorbar

            Forwards all arguments to image and sets scaled_colorbar to true,
            so the colorbar uses the range of the data.

            @param args Arguments for image
            @return Handle to the matrix object
        */
        template <class... Args> auto imagesc(Args &&...args) {
            return image(std::forward<Args>(args)..., true);
        }

        /** Create a filled polygon with the given line style

            Forwards all arguments to fill.

            @param args Arguments for fill: x positions, y values and an
            optional line style
            @return Handle to the filled line object
        */
        template <class... Args> auto polygon(Args &&...args) {
            return fill(std::forward<Args>(args)...);
        }

      public /* templates converting to vector<double> and
                vector<vector<double>> */
          :
      private /* run gnuplot commands */:
        void run_colormap_command();
        void run_position_margin_command();
        std::tuple<double, double, double, double, double, double>
        calculate_margins();
        // whether there is a title over a 3d box
        bool has_3d_title();
        // distance between the center and the top of the 3d box in the current
        // view, for a box with height 1 seen from the front
        double box_half_height() const;
        // the labels of a heatmap fit in the cells of the plot area
        friend class matrix;
        // width and height in pixels of the area where the objects are drawn
        std::array<double, 2> plot_area_size();
        // room below and above the axes for a font larger than the default
        std::array<double, 2> font_vertical_margins();
        // bottom and top of the axes, which the title of the figure and a
        // larger font move
        std::array<double, 2> vertical_range();
        // fraction of the figure between these axes and what is above them
        double room_above();
        // whether other axes are directly above these axes
        bool is_below(const axes_type &other) const;
        bool has_axes_above() const;
        // room that the title needs besides the room below the axes above
        double title_room_needed();
        // distance that the bottom and the top of the axes move for all the
        // rows of subplots to have room for the titles
        std::array<double, 2> title_row_shift() const;
        // room that the y label needs besides the room it has
        double y_label_margin(double available);
        // length of the longest tick number of the y axis
        size_t y_tick_characters() const;
        // whether a legend out of the axes is at their left or right
        bool legend_is_at_side() const;
        // limits with the same length for a unit in both axes
        void fit_equal_axes();
        // left, right, bottom and top room of a legend out of the axes
        std::array<double, 4> outside_legend_margins() const;
        void run_title_command();
        void run_title_room_commands();
        void run_box_command();
        void run_grid_command();
        void run_axes_command();
        void run_labels_command();
        void run_legend_command();
        void run_background_command();
        void run_plot_objects_command();
        void run_set_variables_command();
        void run_unset_variables_command();
        bool can_repeat_plot() const;
        void repeat_plot();
        bool is_map_view() const;
        // The figure forgets plot_command_ when it gets older than the subplot
        friend class figure_type;
        void run_empty_plot_command();

      private /* run draw commands */:
        void run_background_draw_commands();
        void run_title_draw_commands();
        void run_box_draw_commands();
        void run_grid_draw_commands();
        void run_axes_draw_commands();
        void run_labels_draw_commands();
        void run_legend_draw_commands();
        void run_plot_objects_draw_commands();

      public /* commands children objects can call to draw on the axes */:
        /*
         * These functions are intermediaries between the axes
         * and the backend because the axes need to clamp points
         * outside the axes and normalize the points to the axes
         * position on screen.
         */
        /** Draw a path on the backend with points clamped to the axes limits

            Clamps each point to the x and y limits, normalizes the points to
            the axes position on screen and sends the path to the backend.

            @param x X coordinates of the points
            @param y Y coordinates of the points
            @param color Color as `{alpha, red, green, blue}` from 0 to 1,
            where alpha 0 is opaque
        */
        void draw_path(const std::vector<double> &x,
                       const std::vector<double> &y,
                       const std::array<float, 4> &color);

      private /* members */:
        // axes
        class axis_type x_axis_{this, true};

        class axis_type x2_axis_{this, false};

        class axis_type y_axis_{this, true};

        class axis_type y2_axis_{this, false};

        class axis_type z_axis_{this, true};

        class axis_type r_axis_{this, false};

        class axis_type t_axis_{this, false};

        class axis_type cb_axis_{this, false};

        bool cb_vertical_{true};
        bool cb_inside_{false};
        std::array<float, 4> cb_position_{0., 0., 0., 0.};

        // {x, y, width, height}
        std::array<float, 4> position_{default_axes_position};

        // axis(equal): limits of the data, and the last limits it set
        std::optional<std::array<double, 4>> equal_axes_limits_{};
        std::array<std::array<double, 2>, 2> fitted_limits_{};

        // Range from 0 to 255 for the colors of an image
        void image_color_range();
        bool is_image_color_range_{false};
        std::array<float, 4> margin_{0.0, 0.0, 0.0, 0.0};

        // 3d view
        float azimuth_ = -37.5;
        float elevation_ = 30.;

        // set xrange, yrange and zrange according to this ratio
        float axes_aspect_ratio_{1};
        bool axes_aspect_ratio_auto_{true};

        // text
        std::optional<float> font_size_{};
        std::optional<std::string> font_{"Helvetica"};
        std::string font_weight_{"normal"};

        // title text
        std::string title_;
        bool title_visible_{false};
        bool title_enhanced_{true};
        float title_font_size_multiplier_{1.1f};
        std::string title_font_weight_{"bold"};
        color_array title_color_{0, 0, 0, 0};

        // colors for children object
        std::array<float, 4> color_{0, 1.0, 1.0, 1.0};
        std::array<float, 4> color_outside_{0, 0.97f, 0.97f, 0.97f};
        std::vector<std::array<float, 4>> colororder_{
            default_color(0), default_color(1), default_color(2),
            default_color(3), default_color(4), default_color(5),
            default_color(6)};
        size_t colororder_index_{0};
        std::vector<std::vector<double>> colormap_ = {palette::default_map()};
        size_t max_colors_{0}; // limit number of colors in the colormap

        // complete box around the axes
        bool box_{true};
        bool box_full_{false};
        std::array<float, 4> box_color_{.0, .0, .0, .0};

        // grid inside the axes
        line_spec grid_line_style_{"-"};
        line_spec minor_grid_line_style_{"--"};
        bool grid_front_{false};

        bool x_grid_{false};
        bool x_user_grid_{false};
        bool x_user_minor_grid_{false};
        bool x_minor_grid_{false};

        bool y_grid_{false};
        bool y_user_grid_{false};
        bool y_user_minor_grid_{false};
        bool y_minor_grid_{false};

        bool z_grid_{false};
        bool z_user_grid_{false};
        bool z_user_minor_grid_{false};
        bool z_minor_grid_{false};

        bool r_grid_{false};
        bool r_user_grid_{false};
        bool r_user_minor_grid_{false};
        bool r_minor_grid_{false};
        bool t_minor_grid_{false};

        // background
        bool visible_{true};
        bool handle_visibility_{true};
        float line_width_{0.5};

        // line styles for children objects that don't have
        // a color defined by the user
        std::string line_style_order_ = "-";
        size_t line_style_order_index_{0};

        // children objects
        std::vector<axes_object_handle> children_;
        bool next_plot_replace_ = true;

        // The settings that the plot functions changed, for the next plot to
        // undo them
        struct setting_fields;
        struct plot_settings;
        friend class axes_silencer;
        std::shared_ptr<plot_settings> plot_settings_;

        // The last plot command sent to a window. Its data is still in the
        // datablocks of gnuplot.
        std::string plot_command_;
        legend_handle legend_;

        // parent figure
        // we don't need a shared_ptr here because there is no
        // relationship of ownership
        class figure_type *parent_;
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_AXES_TYPE_H
