//
// Created by Alan Freitas on 04/08/20.
//

#ifndef MATPLOTPLUSPLUS_FIGURE_REGISTRY_H
#define MATPLOTPLUSPLUS_FIGURE_REGISTRY_H

#include <matplot/detail/config.h>
#include <matplot/core/figure_type.h>

namespace matplot {
    /** Shared pointer to a figure window

        The figure functions return a figure_handle, and
        figure(figure_handle) makes it the current figure. Copies of
        the handle refer to the same figure. The figure registry keeps
        a reference to each figure it creates, so the figure stays
        alive until the program ends.
    */
    using figure_handle = std::shared_ptr<figure_type>;

    /** Create a new figure without a backend

        The figure gets the lowest figure number not used in the
        registry and becomes the current figure. The figure creates a
        default backend in draw(), show() or save(), unless backend() set
        one before. Until then, it keeps its position and size.

        @param quiet_mode True for quiet mode, where changes do not
        redraw the figure until draw or show is called; false for
        reactive mode, where each change redraws the figure
        @return Handle to the new figure
    */
    MATPLOT_EXPORTS
    figure_handle figure_no_backend(bool quiet_mode);

    /** Create a new figure with a backend and the given quiet mode

        The backend is constructed with create_backend<BACKEND>() and
        attached to the figure. The new figure becomes the current
        figure.

        @tparam BACKEND Type of the backend, derived from
        backend::backend_interface (default backend::gnuplot)
        @param quiet_mode True for quiet mode, where changes do not
        redraw the figure until draw or show is called; false for
        reactive mode, where each change redraws the figure
        @return Handle to the new figure
    */
    template <class BACKEND = backend::gnuplot>
    figure_handle figure(bool quiet_mode) {
        std::shared_ptr<backend::backend_interface> b =
            create_backend<BACKEND>();
        figure_handle f = figure_no_backend(quiet_mode);
        f->backend(b);
        return f;
    }

    /** Create a new figure in reactive mode with a backend

        The figure has quiet mode set to false. The backend is
        constructed with create_backend<BACKEND>().

        @tparam BACKEND Type of the backend, derived from
        backend::backend_interface (default backend::gnuplot)
        @return Handle to the new figure
    */
    template <class BACKEND = backend::gnuplot> figure_handle figure() {
        /** Take default mode from backend? */
        return figure<BACKEND>(false);
    }

    /** Set the current figure from a figure handle

        The current figure is the figure returned by gcf() and the
        figure used by the free-standing functions without a figure
        argument.

        @param h Handle to the figure to make current
        @return Handle to the figure, which is h
    */
    MATPLOT_EXPORTS
    figure_handle figure(figure_handle h);

    /** Set the current figure from a pointer to a figure

        When the figure already has a handle, such as the parent of the current
        axes, that handle becomes the current one. Any other pointer is wrapped
        in a new figure_handle, which takes ownership of the figure, so it must
        come from `new`.

        @param h Pointer to the figure to make current
        @return Handle to the figure
    */
    MATPLOT_EXPORTS
    figure_handle figure(class figure_type *h);

    /** Get the current figure

        When there is no current figure, a new figure with the default
        gnuplot backend is created in reactive mode and returned.

        @return Handle to the current figure
    */
    MATPLOT_EXPORTS
    figure_handle gcf();

    /** Get the current figure and set its quiet mode

        When there is no current figure, a new figure with the default
        gnuplot backend is created first.

        @param quiet True for quiet mode, where changes do not redraw
        the figure until draw or show is called; false for reactive
        mode, where each change redraws the figure
        @return Handle to the current figure
    */
    MATPLOT_EXPORTS
    figure_handle gcf(bool quiet);

} // namespace matplot

#endif // MATPLOTPLUSPLUS_FIGURE_REGISTRY_H
