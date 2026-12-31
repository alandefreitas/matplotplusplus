# Build

The promises of the build to the programs that use the library, and to the people who build it.

## Package Names { #installed-package }

A project that installs Matplot++ finds it by either name, so the projects that use the old name, `Matplot++`, keep working. The installer writes `matplot-config.cmake` and `Matplot++Config.cmake`, and the project of `tests/integration` uses `matplot`:

```cmake
find_package(matplot REQUIRED)

add_executable(myprogram main.cpp)
target_link_libraries(myprogram PRIVATE Matplot++::matplot)
```

CI builds that project against the installation in every `build` entry except the sanitized ones, and one step of the `build` job uses a copy of it with `find_package(Matplot++)` and the `Matplot++_ROOT` variable.

!!! guard "Guard"

    The `build` job links a program against the installed package, so a missing or broken package config fails the job. The step `Check the package name Matplot++` configures the same project under the other name, in one Apple Clang entry, and builds nothing.

## FetchContent Support { #fetch-content }

A project that adds the library with `FetchContent` builds it from the sources, without an installation. The documentation does not offer this way to use the library, and the project of `tests/fetch_content` keeps it working:

```cmake
FetchContent_Declare(matplotplusplus SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../..)
FetchContent_MakeAvailable(matplotplusplus)

add_executable(myprogram ../integration/main.cpp)
target_link_libraries(myprogram PRIVATE matplot)
```

!!! guard "Guard"

    The step `CMake FetchContent` of the `build` job configures and builds that project, in the main GCC and MSVC entries. It builds the library again, which is why the other entries skip it.

## No Warning With Pedantic Warnings { #pedantic-warnings }

The library compiles with the pedantic warnings of its compilers as errors, so a new warning is fixed with the change that brings it. Every entry of the `build` job configures with the option:

```text
-D MATPLOTPP_BUILD_WITH_PEDANTIC_WARNINGS=ON
```

The option adds `-Wall -Wextra -pedantic -Werror` to the targets with GCC, Clang, Apple Clang and MinGW, and `/W4 /WX` with MSVC and clang-cl, from `utils/cmake/functions/target_options.cmake`. It reaches the library, the tests and the examples, and not a dependency in `external/`.

!!! guard "Guard"

    The `build` job, on those compilers. In a shared MSVC build the option only disables the warnings 4251 and 2220, so there a warning does not fail the build, and a warning in a target that the option does not reach, such as `matplot_opengl`, does not fail it either.

## A Working `bootstrap.py` { #bootstrap }

The script of the root installs the dependencies, with the compiler if it is missing, and then the library, on a machine that has only Python 3.8 or later.

CI runs it on the three systems, then builds a project with what it installed:

```bash
python3 bootstrap.py --yes --prefix /path/to/matplotplusplus/.local
cmake -S tests/integration -B build/integration -D CMAKE_BUILD_TYPE=Release -D matplot_ROOT=/path/to/matplotplusplus/.local
cmake --build build/integration --config Release --parallel 4
ctest --test-dir build/integration -C Release --output-on-failure
```

!!! guard "Guard"

    The `bootstrap` job, on Ubuntu, macOS and Windows. On Windows it also builds the image libraries from source, because the runner has no package for them. The job does not check the other options of the script, such as `--build-type` and `--skip-build`.

## Tests That Pass { #tests }

The tests of the library pass, because a change that breaks one is a change that breaks a promise of the library.

```bash
cmake --build --preset debug --parallel 4
ctest --preset debug
```

!!! guard "Guard"

    `ctest`, in the GCC coverage entry of the `build` job, which compiles and runs the tests, `documentation_*` included, and the examples as tests. CI turns `BUILD_TESTING` off in every other entry, so those entries do not compile the tests at all. The [Developer Workflow](../developer-workflow.md#tests) has the commands for your machine.

## Options the CI Checks { #options }

The builds of users set these options, so a new name or a new default breaks them. The matrix of the `build` job configures the options CI depends on:

| Option | Default | In CI |
| --- | --- | --- |
| `MATPLOTPP_BUILD_WITH_PEDANTIC_WARNINGS` | `ON` in a debug build | `ON` in every entry |
| `MATPLOTPP_BUILD_TESTS` | `ON` in the master project with `BUILD_TESTING` | `ON` in the coverage entry, `OFF` in the others |
| `MATPLOTPP_BUILD_EXAMPLES` | `OFF` | `ON`, and `OFF` in the sanitized and 32-bit entries |
| `MATPLOTPP_WITH_IMAGE_FILES` | `ON` | `OFF` on Windows, which has no package for the image libraries |
| `MATPLOTPP_BUILD_SHARED_LIBS` | `BUILD_SHARED_LIBS` | `ON` through `BUILD_SHARED_LIBS` in the shared and coverage entries |

CI never builds the OpenGL backend. A change to `backend/`, `axes_objects/` or the drawing code is also built on your computer with `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND`:

```bash
just configure -D MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND=ON
just build
```

!!! guard "Guard"

    The `build` job configures and builds each entry with these options. The main GCC and Apple Clang entries add `-D CMAKE_REQUIRE_FIND_PACKAGE_<package>=ON` for JPEG, TIFF, ZLIB, PNG, LAPACK, BLAS and FFTW, so the configuration fails when one of them is not found. Nothing checks the help text or the default of an option that CI does not set.

## A Complete Source Package { #source-package }

The source package of CPack holds every file the build needs, so a package built from it produces the same library as the checkout. `CPACK_SOURCE_IGNORE_FILES` in `CMakeLists.txt` lists the files that stay out. Each entry is a regular expression on the whole path. The entries for the directories of a build and of an editor are anchored to the root of the repository, so a name such as `out` does not also match `layout.cpp`.

```bash
cmake --build <build directory> --target package_source
```

!!! guard "Guard"

    No tool checks this rule. CPack is included when `MATPLOTPP_BUILD_INSTALLER` and `MATPLOTPP_BUILD_PACKAGE` are `ON`, which is the default of a top-level build, and the package is built by hand with the command above.
