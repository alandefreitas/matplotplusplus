# Naming and Layout

The names in the library code, and the files they live in. A convention that the whole code follows is the rule. If the code and the rule disagree, follow the code around you, and say so in the pull request.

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
