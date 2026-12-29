//
// Created by Alan Freitas on 04/08/20.
//

#ifndef MATPLOTPLUSPLUS_AXES_LIM_H
#define MATPLOTPLUSPLUS_AXES_LIM_H

#include <matplot/core/axes_type.h>

namespace matplot {
    /** Get the x axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> xlim() { return gca()->xlim(); }

    /** Set the x axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void xlim(const std::array<double, 2> &lim) { gca()->xlim(lim); }

    /** Set the x axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void xlim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->xlim(to_array<2>(lim));
        }
    }

    /** Set the x axis limits of given axes

        The arguments are the ones of axes_type::xlim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void xlim(axes_handle ax, Args&&... args) {
        ax->xlim(std::forward<Args>(args)...);
    }

    /** Set the x axis limits of the current axes

        The arguments are the ones of axes_type::xlim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void xlim(NotAxesHandle<T> x, Args&&... args) {
        gca()->xlim(x, std::forward<Args>(args)...);
    }

    /** Get the colorbar axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> cblim() { return gca()->cblim(); }

    /** Set the colorbar axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void cblim(const std::array<double, 2> &lim) { gca()->cblim(lim); }

    /** Set the colorbar axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void cblim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->cblim(to_array<2>(lim));
        }
    }

    /** Set the colorbar axis limits of given axes

        The arguments are the ones of axes_type::cblim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void cblim(axes_handle ax, Args&&... args) {
        ax->cblim(std::forward<Args>(args)...);
    }

    /** Set the colorbar axis limits of the current axes

        The arguments are the ones of axes_type::cblim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void cblim(NotAxesHandle<T> x, Args&&... args) {
        gca()->cblim(x, std::forward<Args>(args)...);
    }

    /** Get the colorbar axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> caxis() { return gca()->cblim(); }

    /** Set the colorbar axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void caxis(const std::array<double, 2> &lim) { gca()->cblim(lim); }

    /** Set the colorbar axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void caxis(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->cblim(to_array<2>(lim));
        }
    }

    /** Set the colorbar axis limits of given axes

        The arguments are the ones of axes_type::cblim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void caxis(axes_handle ax, Args&&... args) {
        ax->cblim(std::forward<Args>(args)...);
    }

    /** Set the colorbar axis limits of the current axes

        The arguments are the ones of axes_type::cblim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void caxis(NotAxesHandle<T> x, Args&&... args) {
        gca()->cblim(x, std::forward<Args>(args)...);
    }

    /** Get the top x axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> x2lim() { return gca()->x2lim(); }

    /** Set the top x axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void x2lim(const std::array<double, 2> &lim) { gca()->x2lim(lim); }

    /** Set the top x axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void x2lim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->x2lim(to_array<2>(lim));
        }
    }

    /** Set the top x axis limits of given axes

        The arguments are the ones of axes_type::x2lim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void x2lim(axes_handle ax, Args&&... args) {
        ax->x2lim(std::forward<Args>(args)...);
    }

    /** Set the top x axis limits of the current axes

        The arguments are the ones of axes_type::x2lim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void x2lim(NotAxesHandle<T> x, Args&&... args) {
        gca()->x2lim(x, std::forward<Args>(args)...);
    }

    /** Get the y axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> ylim() { return gca()->ylim(); }

    /** Set the y axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void ylim(const std::array<double, 2> &lim) { gca()->ylim(lim); }

    /** Set the y axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void ylim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->ylim(to_array<2>(lim));
        }
    }

    /** Set the y axis limits of given axes

        The arguments are the ones of axes_type::ylim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void ylim(axes_handle ax, Args&&... args) {
        ax->ylim(std::forward<Args>(args)...);
    }

    /** Set the y axis limits of the current axes

        The arguments are the ones of axes_type::ylim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void ylim(NotAxesHandle<T> x, Args&&... args) {
        gca()->ylim(x, std::forward<Args>(args)...);
    }

    /** Get the right y axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> y2lim() { return gca()->y2lim(); }

    /** Set the right y axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void y2lim(const std::array<double, 2> &lim) { gca()->y2lim(lim); }

    /** Set the right y axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void y2lim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->y2lim(to_array<2>(lim));
        }
    }

    /** Set the right y axis limits of given axes

        The arguments are the ones of axes_type::y2lim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void y2lim(axes_handle ax, Args&&... args) {
        ax->y2lim(std::forward<Args>(args)...);
    }

    /** Set the right y axis limits of the current axes

        The arguments are the ones of axes_type::y2lim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void y2lim(NotAxesHandle<T> x, Args&&... args) {
        gca()->y2lim(x, std::forward<Args>(args)...);
    }

    /** Get the z axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> zlim() { return gca()->zlim(); }

    /** Set the z axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void zlim(const std::array<double, 2> &lim) { gca()->zlim(lim); }

    /** Set the z axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void zlim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->zlim(to_array<2>(lim));
        }
    }

    /** Set the z axis limits of given axes

        The arguments are the ones of axes_type::zlim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void zlim(axes_handle ax, Args&&... args) {
        ax->zlim(std::forward<Args>(args)...);
    }

    /** Set the z axis limits of the current axes

        The arguments are the ones of axes_type::zlim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void zlim(NotAxesHandle<T> x, Args&&... args) {
        gca()->zlim(x, std::forward<Args>(args)...);
    }

    /** Get the radial axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> rlim() { return gca()->rlim(); }

    /** Set the radial axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void rlim(const std::array<double, 2> &lim) { gca()->rlim(lim); }

    /** Set the radial axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void rlim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->rlim(to_array<2>(lim));
        }
    }

    /** Set the radial axis limits of given axes

        The arguments are the ones of axes_type::rlim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void rlim(axes_handle ax, Args&&... args) {
        ax->rlim(std::forward<Args>(args)...);
    }

    /** Set the radial axis limits of the current axes

        The arguments are the ones of axes_type::rlim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void rlim(NotAxesHandle<T> x, Args&&... args) {
        gca()->rlim(x, std::forward<Args>(args)...);
    }

    /** Get the angular axis limits of the current axes

        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> tlim() { return gca()->tlim(); }

    /** Set the angular axis limits of the current axes

        @param lim Minimum and maximum of the axis
    */
    inline void tlim(const std::array<double, 2> &lim) { gca()->tlim(lim); }

    /** Set the angular axis limits of the current axes

        A list with fewer than two values changes nothing.

        @param lim Minimum and maximum of the axis
    */
    inline void tlim(std::initializer_list<double> lim) {
        if (lim.size() >= 2) {
            gca()->tlim(to_array<2>(lim));
        }
    }

    /** Set the angular axis limits of given axes

        The arguments are the ones of axes_type::tlim, such as `manual`.

        @param ax Axes to change
        @param args Limits, `automatic` or `manual`
    */
    template <class T, class... Args> void tlim(axes_handle ax, Args&&... args) {
        ax->tlim(std::forward<Args>(args)...);
    }

    /** Set the angular axis limits of the current axes

        The arguments are the ones of axes_type::tlim, such as `manual`.

        @param x Limits, `automatic` or `manual`
        @param args Other arguments, if any
    */
    template <class T, class... Args>
    void tlim(NotAxesHandle<T> x, Args&&... args) {
        gca()->tlim(x, std::forward<Args>(args)...);
    }

    /** Get the x axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> xlim(axes_handle ax) {
        return ax->xlim();
    }

    /** Set the x axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void xlim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->xlim(lim);
    }

    /** Get the top x axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> x2lim(axes_handle ax) {
        return ax->x2lim();
    }

    /** Set the top x axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void x2lim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->x2lim(lim);
    }

    /** Get the y axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> ylim(axes_handle ax) {
        return ax->ylim();
    }

    /** Set the y axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void ylim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->ylim(lim);
    }

    /** Get the right y axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> y2lim(axes_handle ax) {
        return ax->y2lim();
    }

    /** Set the right y axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void y2lim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->y2lim(lim);
    }

    /** Get the z axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> zlim(axes_handle ax) {
        return ax->zlim();
    }

    /** Set the z axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void zlim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->zlim(lim);
    }

    /** Get the radial axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> rlim(axes_handle ax) {
        return ax->rlim();
    }

    /** Set the radial axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void rlim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->rlim(lim);
    }

    /** Get the angular axis limits of given axes

        @param ax Axes to read
        @return Minimum and maximum of the axis
    */
    inline std::array<double, 2> tlim(axes_handle ax) {
        return ax->tlim();
    }

    /** Set the angular axis limits of given axes

        @param ax Axes to change
        @param lim Minimum and maximum of the axis
    */
    inline void tlim(axes_handle ax, const std::array<double, 2> &lim) {
        ax->tlim(lim);
    }
} // namespace matplot

#endif // MATPLOTPLUSPLUS_AXES_LIM_H
