# `external/`

`external/` holds the code of others that we ship in the repository: one directory for each dependency, with a `CMakeLists.txt` we wrote. A dependency the build finds on the machine or downloads does not belong here.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| A dependency the build finds on the machine | The `CMakeLists.txt` of the library that uses it: `external/cimg/CMakeLists.txt` for the image libraries, `src/opengl.cmake` for OpenGL |
| A dependency the build downloads | `src/opengl.cmake`, with `FetchContent`, for glad and glfw. `bootstrap.py` puts what it downloads and builds in `build/third-party/`, which git ignores |
| The notice of code of others that we copied into our own files | `external/licenses/` |

## Contents

| Entry in `external/` | Content |
| --- | --- |
| `cimg/` | CImg, the header-only image library, and the CMake that finds the libraries of the formats it reads |
| `nodesoup/` | The graph layout of the network plots, with the sources of its authors |
| `licenses/` | The notices of code of others that we copied into our own files, such as the contour lines of Matplotlib and the Find modules |

A bundled library keeps the layout of its authors, such as `include/` and `src/` in `nodesoup/`, and it carries a `CMakeLists.txt` of its own. The code of the authors stays as it is, and our options go in the `CMakeLists.txt` beside it.

## Build Integration

`external/CMakeLists.txt` adds the two directories with `add_subdirectory`, and `matplot` links both as PRIVATE.

* `external/nodesoup/CMakeLists.txt` builds the `nodesoup` static library from the sources it lists, or finds a system nodesoup when `MATPLOTPP_WITH_SYSTEM_NODESOUP` is on. Our options go beside the code, such as `_USE_MATH_DEFINES` on MSVC and the position-independent code of a shared build.
* `external/cimg/CMakeLists.txt` defines the `cimg` interface target, because CImg is one header that our sources compile. It finds JPEG, TIFF, ZLIB and PNG, which the image files need, and LAPACK, BLAS, FFTW and OpenCV, which it uses when the machine has them, and it turns them on with the `cimg_use_*` definitions that CImg reads. `MATPLOTPP_WITH_IMAGE_FILES=OFF` builds without the image formats. `MATPLOTPP_WITH_SYSTEM_CIMG` uses the CImg of the machine instead.
* A new dependency gets its directory, its `CMakeLists.txt` and an `add_subdirectory` line in `external/CMakeLists.txt`. Its install rule, with `EXPORT Matplot++Targets`, runs only for a static build of this repository as the top-level project, and it installs the library into `lib/Matplot++`.
* The installer copies `external/licenses/` into `lib/cmake/Matplot++` when `MATPLOTPP_BUILD_INSTALLER` is on. A `Find*.cmake` of `tools/cmake/` follows only for a package that CImg found, because the program of a user that links a static `matplot` looks for that package on its own machine.

!!! guard "Guard"

    No tool checks the content of a bundled library. `utils/lint/check_layout.py` refuses a `README.md` at the top of `external/` and leaves the rest of the directory to its authors.
