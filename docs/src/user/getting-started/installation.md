# Installation

The [Bootstrap Script](bootstrap.md) does the steps of this page for you.

## Download

=== "Release"

    Download **Source code (zip)** or **Source code (tar.gz)** from the [latest release](https://github.com/alandefreitas/matplotplusplus/releases/latest), extract it, and open a terminal in the extracted directory.

=== "Git"

    ```bash
    git clone https://github.com/alandefreitas/matplotplusplus/
    cd matplotplusplus
    ```

    If you do not have Git, [install it](https://git-scm.com/downloads) or download the release instead.

## Dependencies

### C++17

Matplot++ needs a compiler with C++17 support. Install the current compiler of your system:

=== "Ubuntu"

    ```bash
    sudo apt update
    sudo apt install build-essential
    ```

=== "macOS"

    ```bash
    xcode-select --install
    ```

=== "Windows"

    Install [Visual Studio](https://visualstudio.microsoft.com) with the **Desktop development with C++** workload.

### CMake 3.15+

Check your version with `cmake --version`. The presets need CMake 3.21 or later.

=== "Ubuntu"

    ```bash
    sudo apt update
    sudo apt install cmake
    ```

    Or download the latest version from [cmake.org](https://cmake.org/download/).

=== "macOS"

    ```bash
    brew install cmake
    ```

    `brew` comes from [Homebrew](https://brew.sh).

=== "Windows"

    Download the latest version from [cmake.org](https://cmake.org/download/).

### Gnuplot 5.2.6+

Gnuplot is required at runtime.

=== "Ubuntu"

    ```bash
    sudo apt update
    sudo apt install gnuplot
    ```

    Or download the latest version from [www.gnuplot.info](http://www.gnuplot.info).

=== "macOS"

    ```bash
    brew install gnuplot
    ```

    Or download the latest version from [www.gnuplot.info](http://www.gnuplot.info).

=== "Windows"

    Download Gnuplot from [www.gnuplot.info](http://www.gnuplot.info) and install it.

    If you're using the Gnuplot installer, make sure you mark the option "Add application directory to your PATH environment variable".

    If the Matplot++ examples don't display without console errors and gnuplot running, try to re-install Gnuplot with the wxt terminal.

### Optional Dependencies

The build also looks for these libraries, which `imread`, `imwrite`, and `imshow` of a file use to read and write images. None of them is required, and Gnuplot writes the files of [`save`](../figures/save-a-figure.md) without them. You can see them in [`external/cimg/CMakeLists.txt`](https://github.com/alandefreitas/matplotplusplus/blob/master/external/cimg/CMakeLists.txt).

| Library      | Used for                                        | Ubuntu                        | macOS         | Windows                                             |
|--------------|-------------------------------------------------|-------------------------------|---------------|-----------------------------------------------------|
| JPEG         | `.jpg` images                                   | `libjpeg-dev`                 | `jpeg-turbo`  | [libjpeg-turbo](https://libjpeg-turbo.org)          |
| TIFF         | `.tif` images                                   | `libtiff-dev`                 | `libtiff`     | [LibTIFF](https://libtiff.gitlab.io/libtiff/)       |
| ZLIB         | Needed for PNG                                  | `zlib1g-dev`                  | Part of macOS | [zlib](https://zlib.net)                            |
| PNG          | `.png` images                                   | `libpng-dev`                  | `libpng`      | [libpng](http://www.libpng.org/pub/png/libpng.html) |
| LAPACK, BLAS | CImg functions that Matplot++ does not call     | `liblapack-dev` `libblas-dev` | Part of macOS | [LAPACK](https://www.netlib.org/lapack/)            |
| FFTW         | CImg functions that Matplot++ does not call     | `libfftw3-dev`                | `fftw`        | [FFTW](https://www.fftw.org/install/windows.html)   |

To install all of them:

=== "Ubuntu"

    ```bash
    sudo apt update
    sudo apt install libjpeg-dev libtiff-dev zlib1g-dev libpng-dev liblapack-dev libblas-dev libfftw3-dev
    ```

=== "macOS"

    ```bash
    brew install jpeg-turbo libtiff libpng fftw
    ```

=== "Windows"

    There is no single command. Use the links in the table. For the image formats, set the environment variable `CMAKE_PREFIX_PATH` to the directories of the libraries, separated by `;`. CMake needs it to build Matplot++ and also to build your project.

??? note "System versions of the bundled libraries"

    There are two dependencies in [`external`](https://github.com/alandefreitas/matplotplusplus/blob/master/external). These dependencies are bundled, so you don't have to worry about them:

    * olvb/nodesoup
    * dtschump/CImg

    You can define `MATPLOTPP_WITH_SYSTEM_NODESOUP=ON` or `MATPLOTPP_WITH_SYSTEM_CIMG=ON` in the CMake command line to use a system-provided version of these dependencies.

??? note "OpenGL backend"

    There's an extra target `matplot_opengl` with the experimental [OpenGL backend](../backends.md). You need to define `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND=ON` in the CMake command line to build that target. In that case, the build script will also look for these extra dependencies:

    * OpenGL
    * GLAD
    * GLFW3

    If GLAD or GLFW3 are not found, the build script will download them. In any case, you can install GLFW3 with:

    === "Ubuntu"

        ```bash
        sudo apt install libglfw3-dev
        ```

    === "macOS"

        ```bash
        brew install glfw
        ```

    === "Windows"

        Download GLFW3 from [https://www.glfw.org](https://www.glfw.org).

## Build

=== "CMake 3.21+"

    ```bash
    cmake --preset dist
    cmake --build --preset dist --parallel 4
    ```

=== "Older CMake"

    ```bash
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel 4 --config Release
    ```

The `debug` and `release` presets also build the tests and examples, for contributors.

??? note "Set the C++ compiler"

    If your C++17 compiler is not the default one, add its name to the command that configures the build. For instance:

    ```bash
    cmake --preset dist -DCMAKE_CXX_COMPILER=g++
    ```

## Install

=== "Ubuntu"

    ```bash
    sudo cmake --install build/dist
    ```

=== "macOS"

    ```bash
    sudo cmake --install build/dist
    ```

=== "Windows"

    ```bash
    cmake --install build/dist
    ```

    Run it in a terminal opened as administrator, because it installs into a `Program Files` directory.

If you built without presets, replace `build/dist` with `build`.

Only if you installed the library outside the default directory, set the variable `matplot_ROOT` to that directory:

=== "Ubuntu"

    ```bash title="~/.bashrc"
    export matplot_ROOT="/path/to/matplot"
    ```

=== "macOS"

    ```bash title="~/.zshrc"
    export matplot_ROOT="/path/to/matplot"
    ```

=== "Windows"

    ```powershell title="PowerShell"
    [Environment]::SetEnvironmentVariable("matplot_ROOT", "C:/path/to/matplot", "User")
    ```

Then open a new terminal.

## Usage

In your project, find the package and link to the target `Matplot++::matplot`:

```cmake title="CMakeLists.txt"
--8<-- "tests/integration/CMakeLists.txt:project"
```

```cpp title="main.cpp"
--8<-- "tests/integration/main.cpp:program"
```

## Where to Go Next

* [Basic Usage](basic-usage.md): build this program, add to it, and save the plot.
* [Demos](demos.md): see what else you can draw.

## Give It a Star

If you like this project, give it a star.

=== "Command Line"

    With the [GitHub CLI](https://cli.github.com) signed in, run:

    ```bash
    gh api --method PUT /user/starred/alandefreitas/matplotplusplus
    ```

=== "Website"

    Open the [repository](https://github.com/alandefreitas/matplotplusplus), sign in, and click **Star** at the top of the page.
