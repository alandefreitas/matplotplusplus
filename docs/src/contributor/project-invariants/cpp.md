# C++ Conventions

The rules of the library code: its design, its names and its files. If the code and a rule disagree, follow the code around you, and say so in the pull request.

## Design Goals { #design-goals }

--8<-- "docs/src/reference/design-rationale/design-goals.md:contributors"

[The full design rationale](../../reference/design-rationale/design-goals.md)

## A Native C++ Library { #native-cpp-library }

--8<-- "docs/src/reference/design-rationale/native-cpp-library.md:contributors"

[The full design rationale](../../reference/design-rationale/native-cpp-library.md)

## Functions and Objects { #functions-and-objects }

--8<-- "docs/src/reference/design-rationale/functions-and-objects.md:contributors"

[The full design rationale](../../reference/design-rationale/functions-and-objects.md)

## Reactive Figures { #reactive-figures }

--8<-- "docs/src/reference/design-rationale/reactive-figures.md:contributors"

[The full design rationale](../../reference/design-rationale/reactive-figures.md)

## Any Range as Data { #any-range-as-data }

--8<-- "docs/src/reference/design-rationale/any-range-as-data.md:contributors"

[The full design rationale](../../reference/design-rationale/any-range-as-data.md)

## Method Chaining { #method-chaining }

--8<-- "docs/src/reference/design-rationale/method-chaining.md:contributors"

[The full design rationale](../../reference/design-rationale/method-chaining.md)

## A Separate Backend Interface { #backend-interface }

--8<-- "docs/src/reference/design-rationale/backend-interface.md:contributors"

[The full design rationale](../../reference/design-rationale/backend-interface.md)

## Gnuplot by Default { #gnuplot-by-default }

--8<-- "docs/src/reference/design-rationale/gnuplot-by-default.md:contributors"

[The full design rationale](../../reference/design-rationale/gnuplot-by-default.md)

## The C++17 Standard { #standard }

The library is written in C++17, and a project that includes its headers compiles them with at least that standard. `src/CMakeLists.txt` declares it for the users of the headers:

```cmake
target_compile_features(matplot_headers INTERFACE cxx_std_17)
```

The code uses what the standard brings, such as `std::string_view`, `if constexpr` and `std::optional`, in place of an older way to do the same thing.

!!! guard "Guard"

    The `cpp-matrix` job of `.github/workflows/ci.yml` lists the `build` entries with `standards: '>=17'`, so the lowest standard any entry builds with is C++17. CI never tries a standard below it.

## Exceptions { #exceptions }

The library reports a problem with a type of the standard library, so a program catches `std::exception` and needs no type of ours. Each type keeps its meaning:

<!-- not tested: two lines from the library code -->
```cpp
// An argument the library cannot accept.
throw std::invalid_argument("Shapes of x and z do not match");

// A state the library cannot serve.
throw std::logic_error("legend::location: could not find the legend location");
```

`std::invalid_argument` is for an argument the library cannot accept, such as data of two different shapes. `std::logic_error` is for a state or a function a backend does not have. `std::runtime_error` is for a failure of a system library, and it appears only in the OpenGL backends today. `std::system_error` is for a file or a process.

!!! guard "Guard"

    No tool checks this rule, and the code is not strict on it: `axes_objects/contours.cpp` reports levels that do not increase with a `std::logic_error`. The option `MATPLOTPP_BUILD_WITH_EXCEPTIONS` is `ON` by default, and adds `/EHsc` on MSVC.

## Names of Types and Functions { #naming }

A name of the library is lowercase, with an underscore between words, as in `axes_type`, `figure_type` and `line_spec`. A function also carries the name of Matplotlib or Matlab where there is a comparable concept, as a convenience for the users who come from them: `plot`, `bar` and `colormap`. The internal structure does not have to be the same.

Three groups of names keep another spelling, and a new name in one of them follows its group:

* the code of `util/contourc.h`, which comes from Matplotlib: the types `QuadContourGenerator`, `ContourLine`, `ParentCache`, `QuadEdge`, `Contour` and `XY`, and the enumerations `Edge`, `BoundaryOrInterior`, `Dir` and `HoleOrNot`;
* the aliases of `util/concepts.h`, which stand for a concept and take a capital, as `Arithmetic`, `IterableValues` and `NotAxesHandle`;
* the grid of a contour plot or a surface, named `X_data`, `Y_data` and `Z_data` in `axes_objects/contours.h` and `axes_objects/surface.h`.

!!! guard "Guard"

    No tool checks this rule. A new name appears in the diff of your pull request, and the review is where the rule holds.

## Names of Files { #file-names }

The name of a file is `snake_case`, with the extension `.h` for a header and `.cpp` for a source, as in `axes_type.h`, `line_spec.cpp` and `world_map_10m.cpp`.

!!! guard "Guard"

    No tool checks this rule.

## Header Guards { #header-guards }

A header has a guard, so two files can include it without a second definition. The guard is `MATPLOTPLUSPLUS_`, the name of the file in upper case, and `_H`, as `MATPLOTPLUSPLUS_LINE_H` in `line.h`. Two headers also name their directory, `backend/gnuplot.h` as `MATPLOTPLUSPLUS_BACKEND_GNUPLOT_H` and `axes_objects/internal.h` as `MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H`.

Two guards keep an older name: `core/axes_object.h` uses `MATPLOTPLUSPLUS_CHARTOBJECT_H`, and `detail/config.h` uses `MATPLOT_DETAIL_CONFIG_H`, the only one without the prefix. A new header takes a guard of its own name.

!!! guard "Guard"

    No tool checks the guard: a header with any name passes CI. An include of a header whose guard is repeated fails at compile time, which is later than the review.

## Include Style { #includes }

A public header is included with angle brackets and its path from `include/`, as `<matplot/core/axes_type.h>`, which is where the installer puts it. A header that is not part of the API is included with a quoted relative path, as `"internal.h"` in `src/matplot/axes_objects/`.

The includes of a block are sorted, which is the `SortIncludes` of `.clang-format`. The blocks have no fixed order: `core/axes_type.cpp` gives the standard headers a block of their own, and `axes_objects/surface.cpp` sorts them together with the headers of the project.

!!! guard "Guard"

    No tool checks the spelling of an include. `git clang-format` sorts the block of a line your branch changed, and the compiler fails on an include that does not resolve.

## Header and Source Pairs { #header-source }

The declaration of a type or a function is in a header of `include/matplot/`, and the definition is in the source of the same name under `src/matplot/`, in the same subdirectory, as `axes_objects/line.h` and `axes_objects/line.cpp`. A reader who has one file finds the other, and the two trees have the same shape.

A header with only templates or inline functions has no source, as `util/concepts.h`, `util/type_traits.h` and `freestanding/plot.h`. A source that holds the data of a header of another name is the other exception: `util/world_cities.cpp` and the three `util/world_map_*.cpp` define the tables of `util/geodata.h`.

!!! guard "Guard"

    No tool checks this rule. [Codebase Layout](../codebase-layout/index.md) shows the shape of the two trees.
