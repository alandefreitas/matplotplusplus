//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_CHARTOBJECT_H
#define MATPLOTPLUSPLUS_CHARTOBJECT_H

#include <memory>
#include <vector>
#include <string>
#include <matplot/detail/config.h>

namespace matplot {
    class axes_type;
    /** Shared pointer to an axes

        Plot functions return an axes_handle to refer to an axes, and
        handles can be passed to functions that need an axes.

        @note An axes is one subplot. The name comes from Matlab.
    */
    using axes_handle = std::shared_ptr<class axes_type>;

    /** Abstract class for the objects we put in the xlim

        @note Each object is drawn in an axes, which is one subplot. The name
        comes from Matlab.
    */
    class MATPLOT_EXPORTS axes_object {
      public:
        /** Category of axes where an object is drawn

            The category tells the axes whether to use plot or splot and
            how to draw the axes around the object. Objects that draw in
            another category override axes_category().
        */
        enum class axes_category {
            /** 2D plot with x and y axes */
            two_dimensional,
            /** 3D plot with x, y and z axes */
            three_dimensional,
            /** 3D surface drawn as a map, viewed from the top */
            three_dimensional_map,
            /** Polar plot with angle and radius axes */
            polar
        };

      public:
        explicit axes_object(class axes_type *parent);

        explicit axes_object(axes_handle parent);

        virtual ~axes_object() = default;

      public:
        /** Get the maximum x value of the object

            Objects with data override this function to report the right
            edge of their data. The axes uses it for automatic x limits.
            This implementation returns 10.

            @return Maximum x value
        */
        virtual double xmax();

        /** Get the minimum x value of the object

            Objects with data override this function to report the left
            edge of their data. The axes uses it for automatic x limits.
            This implementation returns -10.

            @return Minimum x value
        */
        virtual double xmin();

        /** Get the maximum y value of the object

            Objects with data override this function to report the top
            edge of their data. The axes uses it for automatic y limits.
            This implementation returns 10.

            @return Maximum y value
        */
        virtual double ymax();

        /** Get the minimum y value of the object

            Objects with data override this function to report the bottom
            edge of their data. The axes uses it for automatic y limits.
            This implementation returns -10.

            @return Minimum y value
        */
        virtual double ymin();

        /** Get the maximum z value of the object

            Objects with data override this function to report the top
            edge of their data. The axes uses it for automatic z limits
            in 3D axes. This implementation returns 10.

            @return Maximum z value
        */
        virtual double zmax();

        /** Get the minimum z value of the object

            Objects with data override this function to report the bottom
            edge of their data. The axes uses it for automatic z limits
            in 3D axes. This implementation returns -10.

            @return Minimum z value
        */
        virtual double zmin();

        /** Get the category of axes where the object is drawn

            The axes uses the category to choose between plot and splot
            and how to draw its axes. This implementation returns
            two_dimensional.

            @return Category of the axes
        */
        virtual axes_category axes_category();

        /** Check whether the object uses the colormap of the axes

            If any object in the axes returns true, the axes sends its
            colormap to the backend before plotting. This implementation
            returns true.

            @return True if the object needs the colormap
        */
        virtual bool requires_colormap();

        /** Get the tag of the object

            The tag identifies the role of the object in the axes.
            geoplot() sets the tag "map" on the world map line and
            geolimits() looks for the line with this tag. The default tag
            is "axes_object".

            @return Tag of the object
        */
        virtual std::string tag();

        /** Set the tag of the object

            The figure is not redrawn.

            @param tag_name New tag of the object
        */
        virtual void tag(std::string_view tag_name);

        /** Check whether the object is visible

            The axes leaves a hidden object out of the plot. Its legend entry
            stays. Objects that can be hidden override this function. This
            implementation returns true.

            @return True if the object is drawn
        */
        virtual bool visible() const;

        /** Check whether the object is drawn in 3D

            @return True when the category is three_dimensional or
            three_dimensional_map
        */
        bool is_3d();

        /** Check whether the object is drawn as a 3D map

            @return True when the category is three_dimensional_map
        */
        bool is_3d_map();

        /** Check whether the object is drawn in 2D

            @return True when the category is two_dimensional
        */
        bool is_2d();

        /** Check whether the object is drawn in polar coordinates

            @return True when the category is polar
        */
        bool is_polar();

      public /* for the backend */:
        /** Draw the object on the parent figure

            Derived classes override this function to draw their data with
            the drawing functions of the backend of the parent figure. The
            axes calls it for each child when the backend does not consume
            gnuplot commands. This implementation does nothing.
        */
        virtual void run_draw_commands();

      public /* for gnuplot backend only */:
        /** Create the gnuplot commands to set variables for the object

            The axes runs these commands before the plot command. Objects
            can use this to set gnuplot variables that their plot command
            needs. This implementation returns an empty string.

            @return Gnuplot commands to run before the plot command
        */
        virtual std::string set_variables_string();

        /** Create the gnuplot command to plot the object

            The axes joins the strings of all objects into one plot or
            splot command, separated by commas. The object can use '-' to
            read the inline data from data_string().

            @return Gnuplot plot command for one or more elements
        */
        virtual std::string plot_string() = 0;

        // https://stackoverflow.com/questions/60617211/how-to-put-a-rectangle-in-the-key-with-same-hue-as-a-shaded-area-in-gnuplot/60624922#60624922
        /** Create a gnuplot key entry for the object

            The entry is a box with the legend text as its title, which
            gnuplot draws in the legend as the sample of the object.

            @param legend Legend text of the entry
            @return Gnuplot keyentry command with boxes and the title
        */
        virtual std::string legend_string(std::string_view legend);

        /** Create the gnuplot key entry of the object from a list of titles

            When the object has a display name, the entry uses the display
            name and the iterators do not change. Otherwise, the entry uses
            the title at legends_begin and advances legends_begin by one.
            Objects that need more than one legend entry can override this
            function.

            @param legends_begin Iterator to the next unused title
            @param legends_end Iterator past the last title
            @return Gnuplot keyentry command for the object, or an empty
            string when there is no display name and no title left
        */
        virtual std::string
        legend_string(std::vector<std::string>::iterator &legends_begin,
                      std::vector<std::string>::iterator &legends_end);

        /** Create the gnuplot inline data for the object

            The returned string has one block for each '-' element of
            plot_string(), in the same order. A block is a set of data lines
            followed by a line that starts with "e", after any spaces. The
            axes sends each block before the plot command, in a named
            datablock, and puts that name in the place of the '-', "-", or
            empty name of the element. When the number of blocks and elements
            differ, or lines follow the last "e" line, the axes changes
            nothing and sends the string after the plot command, as inline
            data. This implementation returns an empty string.

            @return Inline data for the '-' elements of the object
        */
        virtual std::string data_string();

        /** Create the gnuplot commands to unset variables for the object

            The axes runs these commands after the plot command and any
            inline data. This implementation returns an empty string.

            @return Gnuplot commands to run after the plot command
        */
        virtual std::string unset_variables_string();

      public:
        /** Get the parent axes of the object as a read-only pointer

            @return Pointer to the axes where the object is drawn
        */
        const class axes_type *parent() const;

        /** Get a reference to the parent axes pointer of the object

            The reference can be used to read or change the parent axes.

            @return Reference to the pointer to the axes where the object is
            drawn
        */
        class axes_type *&parent();

        /** Set the parent axes of the object

            The figure is not redrawn.

            @param parent Axes where the object will be drawn
        */
        void parent(class axes_type *&parent);

        /** Redraw the figure of the parent axes

            The figure is drawn now unless it is in quiet mode.
        */
        void touch();

        /** Get the display name of the object

            When the display name is not empty, the legend uses it instead
            of the titles in the legend object.

            @return Display name of the object, empty when it has none
        */
        const std::string &display_name() const;

        /** Set the display name of the object

            The legend uses the display name for this object instead of a
            title in the legend object. An empty name makes the legend use
            the titles again. The figure is redrawn unless it is in quiet
            mode.

            @param display_name New display name of the object, or an empty
            string to use the legend titles
        */
        void display_name(std::string_view display_name);

      protected:
        std::string tag_{"axes_object"};
        std::string display_name_{""};
        class axes_type *parent_;
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_CHARTOBJECT_H
