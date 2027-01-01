#ifndef MATPLOTPLUSPLUS_BACKEND_ENVIRONMENT_H
#define MATPLOTPLUSPLUS_BACKEND_ENVIRONMENT_H

#include <cstdlib>
#include <string>

namespace matplot::detail {
    /// Value of an environment variable, or an empty text when it is not set
    inline std::string environment_variable(const char *name) {
#if defined(_MSC_VER)
        char *value = nullptr;
        size_t size = 0;
        if (_dupenv_s(&value, &size, name) != 0 || value == nullptr) {
            return {};
        }
        std::string result = value;
        std::free(value);
        return result;
#else
        const char *value = std::getenv(name);
        return value != nullptr ? value : std::string{};
#endif
    }
} // namespace matplot::detail

#endif // MATPLOTPLUSPLUS_BACKEND_ENVIRONMENT_H
