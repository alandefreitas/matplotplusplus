//
// Created by Alan Freitas on 26/08/20.
//

#ifndef MATPLOTPLUSPLUS_BACKEND_REGISTRY_H
#define MATPLOTPLUSPLUS_BACKEND_REGISTRY_H

#include <matplot/detail/config.h>
#include <matplot/backend/backend_interface.h>
#include <matplot/backend/gnuplot.h>
#include <stdexcept>

namespace matplot {
    /** Create a backend of the given type as a shared backend interface

        The backend is constructed from the forwarded arguments. Throws
        std::invalid_argument when BACKEND_TYPE does not derive from
        backend::backend_interface.

        @tparam BACKEND_TYPE Type of the backend, derived from
        backend::backend_interface
        @tparam Args Types of the arguments for the backend constructor
        @param args Arguments forwarded to the backend constructor
        @return Shared pointer to the new backend as a backend_interface
    */
    template <class BACKEND_TYPE, class ... Args>
    std::shared_ptr<backend::backend_interface> create_backend(Args&&... args) {
        if constexpr (std::is_base_of_v<backend::backend_interface,
                                        BACKEND_TYPE>) {
            std::shared_ptr<BACKEND_TYPE> dp = std::make_shared<BACKEND_TYPE>(std::forward<Args>(args)...);
            std::shared_ptr<backend::backend_interface> bp =
                std::dynamic_pointer_cast<backend::backend_interface>(dp);
            return bp;
        } else {
            throw std::invalid_argument(
                std::string("The class ") + typeid(BACKEND_TYPE).name() +
                " does not derive from backend::backend_interface");
        }
    }

    /** Create the default backend, which is a gnuplot backend

        @return Shared pointer to the default backend as a
        backend_interface
    */
    MATPLOT_EXPORTS
    std::shared_ptr<backend::backend_interface> create_default_backend();
} // namespace matplot

#endif // MATPLOTPLUSPLUS_BACKEND_REGISTRY_H
