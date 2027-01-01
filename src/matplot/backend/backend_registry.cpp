//
// Created by Alan Freitas on 26/08/20.
//

#include <matplot/backend/backend_registry.h>

#include "environment.h"
#include <stdexcept>

namespace matplot {
    // Whether this program runs in a job of a CI service
    static bool runs_in_ci() {
        // Most services set CI, and the others are Azure, Jenkins and TeamCity
        for (const char *name :
             {"CI", "TF_BUILD", "JENKINS_URL", "TEAMCITY_VERSION"}) {
            const std::string value = detail::environment_variable(name);
            if (!value.empty() && value != "false" && value != "0") {
                return true;
            }
        }
        return false;
    }

    std::shared_ptr<backend::backend_interface> create_default_backend() {
        const std::string name =
            detail::environment_variable("MATPLOT_BACKEND");
        if (name == "gnuplot") {
            return create_backend<backend::gnuplot>();
        }
        if (name == "headless_gnuplot") {
            return create_backend<backend::headless_gnuplot>();
        }
        if (name == "noop") {
            return create_backend<backend::noop>();
        }
        if (!name.empty()) {
            throw std::invalid_argument(
                "There is no backend \"" + name +
                "\", from the environment variable MATPLOT_BACKEND. Use "
                "gnuplot, headless_gnuplot or noop.");
        }
        const bool has_terminal =
            !detail::environment_variable("GNUTERM").empty();
        if (!has_terminal && runs_in_ci()) {
            return create_backend<backend::headless_gnuplot>();
        }
        return create_backend<backend::gnuplot>();
    }
} // namespace matplot
