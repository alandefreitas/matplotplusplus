//
// Created by Alan Freitas on 26/08/20.
//

#ifndef MATPLOTPLUSPLUS_BACKEND_REGISTRY_H
#define MATPLOTPLUSPLUS_BACKEND_REGISTRY_H

#include <matplot/backend/backend_interface.h>
#include <matplot/backend/default_backend.h>
#include <matplot/backend/gnuplot.h>
#include <matplot/backend/headless_gnuplot.h>
#include <matplot/backend/noop.h>
#include <matplot/detail/config.h>
#include <memory>
#include <type_traits>
#include <utility>

namespace matplot {
    /** Create a backend of the given type as a shared backend interface

        The backend is constructed from the forwarded arguments. The program
        does not compile when BACKEND_TYPE does not derive from
        backend::backend_interface.

        @tparam BACKEND_TYPE Type of the backend, derived from
        backend::backend_interface
        @tparam Args Types of the arguments for the backend constructor
        @param args Arguments forwarded to the backend constructor
        @return Shared pointer to the new backend as a backend_interface
    */
    template <class BACKEND_TYPE, class... Args>
    std::shared_ptr<backend::backend_interface> create_backend(Args &&...args) {
        static_assert(
            std::is_base_of_v<backend::backend_interface, BACKEND_TYPE>,
            "A backend derives from matplot::backend::backend_interface");
        return std::make_shared<BACKEND_TYPE>(std::forward<Args>(args)...);
    }

    /** Create the backend that the environment chooses

        backend::default_backend routes to this backend. The first rule that
        applies chooses it:

        - The environment variable MATPLOT_BACKEND has its name: "gnuplot",
          "headless_gnuplot" or "noop". Throws std::invalid_argument for any
          other value.
        - The environment variable GNUTERM has a gnuplot terminal: the backend
          is backend::gnuplot, which uses that terminal.
        - The program runs in a CI job, from the variables CI, TF_BUILD,
          JENKINS_URL or TEAMCITY_VERSION: the backend is
          backend::headless_gnuplot, because nobody sees a window there.
        - The backend is backend::gnuplot.

        @return Shared pointer to the backend as a backend_interface
    */
    MATPLOT_EXPORTS
    std::shared_ptr<backend::backend_interface> create_default_backend();
} // namespace matplot

#endif // MATPLOTPLUSPLUS_BACKEND_REGISTRY_H
