# C++ Conventions

The rules of the library code. The names, the files, the header guards and the includes are in [Naming and Layout](naming-and-layout.md).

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
