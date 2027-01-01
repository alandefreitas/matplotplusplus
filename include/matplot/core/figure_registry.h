//
// Created by Alan Freitas on 04/08/20.
//

#ifndef MATPLOTPLUSPLUS_FIGURE_REGISTRY_H
#define MATPLOTPLUSPLUS_FIGURE_REGISTRY_H

#include <matplot/core/figure_type.h>
#include <matplot/detail/config.h>

namespace matplot {
    /** Shared pointer to a figure window

        The figure functions return a figure_handle, and
        figure(figure_handle) makes it the current figure. Copies of
        the handle refer to the same figure. The figure registry keeps
        a reference to each figure it creates, so the figure stays
        alive until close() or until the program ends.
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
        backend::backend_interface (default backend::default_backend, which
        routes to the backend that the environment chooses)
        @param quiet_mode True for quiet mode, where changes do not
        redraw the figure until draw or show is called; false for
        reactive mode, where each change redraws the figure
        @return Handle to the new figure
    */
    template <class BACKEND = backend::default_backend>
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
        backend::backend_interface (default backend::default_backend, which
        routes to the backend that the environment chooses)
        @return Handle to the new figure
    */
    template <class BACKEND = backend::default_backend> figure_handle figure() {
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

    /** Close the current figure

        It does the same as close(gcf()), but it does not create a figure
        when there is none.
    */
    MATPLOT_EXPORTS
    void close();

    /** Close a figure

        The window closes, and the figure is no longer kept until the program
        ends. The function waits for the backend, so the files of save() are
        complete when it returns. If this was the current figure, the figure
        with the highest number becomes the current one.

        Close the figures you do not need in a program that creates many of
        them, because each one keeps a gnuplot process open.

        A handle to the figure is still valid. If you draw the figure again,
        it opens a new window.

        @code
        auto f = figure(true);
        f->current_axes()->plot({1, 3, 2});
        f->save("plot.svg");
        close(f);
        @endcode

        @param h Handle to the figure to close
    */
    MATPLOT_EXPORTS
    void close(figure_handle h);

} // namespace matplot

#endif // MATPLOTPLUSPLUS_FIGURE_REGISTRY_H
