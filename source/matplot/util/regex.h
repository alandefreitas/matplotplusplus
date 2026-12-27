//
// <regex> without GCC's false positives
//

#ifndef MATPLOTPLUSPLUS_REGEX_H
#define MATPLOTPLUSPLUS_REGEX_H

// GCC reports -Wmaybe-uninitialized inside libstdc++'s <regex> in optimized
// builds with AddressSanitizer
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif
#include <regex>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif

#endif // MATPLOTPLUSPLUS_REGEX_H
