# Installation

## Download

```bash
git clone https://github.com/alandefreitas/matplotplusplus/
cd matplotplusplus
```

On Windows, download Git from [https://git-scm.com/download/win](https://git-scm.com/download/win) and install it. You can also get the source archive from the [release section](https://github.com/alandefreitas/matplotplusplus/releases).

## Dependencies

### C++17

Make sure your C++ compiler supports C++17:

=== "Ubuntu"

    ```bash
    g++ --version
    ```

    The output should be something like:

    ```console
    g++-8 (Ubuntu 8.4.0-1ubuntu1~18.04) 8.4.0
    ```

=== "macOS"

    ```bash
    clang --version
    ```

    The output should be something like:

    ```console
    Apple clang version 11.0.0 (clang-1100.0.33.8)
    ```

=== "Windows"

    Visit the [Visual Studio](https://visualstudio.microsoft.com) website.

??? note "Update your compiler"

    === "Ubuntu"

        ```bash
        # install GCC-8
        sudo apt update
        sudo apt install gcc-8
        sudo apt install g++-8
        ```

        To update to any other version, like GCC-9 or GCC-10:

        ```bash
        sudo apt install build-essential
        sudo add-apt-repository ppa:ubuntu-toolchain-r/test
        sudo apt-get update
        sudo apt install g++-10
        ```

        Once you installed a newer version of GCC, you can link it to `update-alternatives`. For instance, if you have GCC-7 and GCC-10, you can link them with:

        ```bash
        sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-7 7
        sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-7 7
        sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-10 10
        sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-10 10
        ```

        You can now use `update-alternatives` to set your default `gcc` and `g++` to a more recent version:

        ```bash
        sudo update-alternatives --config g++
        sudo update-alternatives --config gcc
        ```

    === "macOS"

        ```bash
        # download clang
        curl --output clang.tar.xz -L https://github.com/llvm/llvm-project/releases/download/llvmorg-11.0.0/clang+llvm-11.0.0-x86_64-apple-darwin.tar.xz
        mkdir clang
        tar -xvJf clang.tar.xz -C clang

        # copy files to /usr/local
        sudo cp -R clang/clang+llvm-11.0.0-x86_64-apple-darwin/* /usr/local/

        # update default compiler
        export CXX=/usr/local/bin/clang++
        ```

    === "Windows"

        Get the most recent version from the [Visual Studio](https://visualstudio.microsoft.com) website.

### CMake 3.15+

Check your CMake version is at least 3.15:

```bash
cmake --version
```

??? note "Install or update CMake"

    === "Ubuntu"

        ```bash
        sudo apt upgrade cmake
        ```

        Alternatively, download the most recent version from [cmake.org](https://cmake.org/).

    === "macOS"

        ```bash
        brew upgrade cmake
        ```

        If this command fails because you don't have [Homebrew](https://brew.sh) on your computer, you can install it with

        ```bash
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/master/install.sh)"
        ```

        or you can follow the instructions in [https://brew.sh](https://brew.sh).

        Alternatively, download the most recent version from [cmake.org](https://cmake.org/).

    === "Windows"

        Download the most recent version from [cmake.org](https://cmake.org/).

### Gnuplot 5.2.6+

Install Gnuplot 5.2.6+ (required at runtime):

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

The build script will also look for these *optional* dependencies for manipulating images: JPEG, TIFF, ZLIB, PNG, LAPACK, BLAS, FFTW and OpenCV. You can see them in [`external/cimg/CMakeLists.txt`](https://github.com/alandefreitas/matplotplusplus/blob/master/external/cimg/CMakeLists.txt).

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
        sudo apt-get install libglfw3-dev
        ```

    === "macOS"

        Download GLFW3 from [https://www.glfw.org](https://www.glfw.org).

    === "Windows"

        Download GLFW3 from [https://www.glfw.org](https://www.glfw.org).

## Build

=== "CMake presets"

    If you have CMake 3.21 or greater, you can use a build preset. The presets use the `Unix Makefiles` generator, so with Visual Studio use the CMake commands.

    Use the `system` preset to install the package system-wide:

    ```bash
    cmake --preset=system
    cmake --build --preset=system
    ```

    Or use the `local` preset to install it in `$HOME/.local`, which does not require `sudo`:

    ```bash
    cmake --preset=local
    cmake --build --preset=local
    ```

=== "CMake commands"

    ```bash
    cmake -B build -DCMAKE_BUILD_TYPE=Release -DMATPLOTPP_BUILD_EXAMPLES=OFF -DMATPLOTPP_BUILD_TESTS=OFF
    cmake --build build --parallel 2 --config Release
    ```

    Replace `--parallel 2` with `--parallel <number of cores in your machine>`.

    To build what the presets build, add `-DMATPLOTPP_BUILD_SHARED_LIBS=ON -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON` to the first command. To install in `$HOME/.local`, also add `-DCMAKE_INSTALL_PREFIX="$HOME/.local"`.

    Without the two `=OFF` options, the build includes the examples, in the `build/examples` directory.

??? note "Set the C++ compiler"

    If your C++ compiler that supports C++17 is not your default compiler, make sure you provide CMake with the compiler location with the `-DCMAKE_C_COMPILER` and `-DCMAKE_CXX_COMPILER` options. For instance, add them to the command that configures the build:

    ```bash
    -DCMAKE_C_COMPILER=/usr/bin/gcc-8 -DCMAKE_CXX_COMPILER=/usr/bin/g++-8
    ```

## Install

=== "CMake presets"

    With the `system` preset:

    ```bash
    sudo cmake --install build/system
    ```

    With the `local` preset:

    ```bash
    cmake --install build/local
    ```

=== "CMake commands"

    === "Ubuntu and macOS"

        ```bash
        sudo cmake --install build
        ```

    === "Windows"

        ```bash
        cmake --install build
        ```

        Run it in a terminal opened as administrator, because it installs into `C:/Program Files`.

    Leave out `sudo` if you configured the build with `-DCMAKE_INSTALL_PREFIX="$HOME/.local"`.

## Use It in Your Project

If you have the library installed on your system, you can call `find_package()` from your CMake build script and link the library to the targets you want:

```cmake title="CMakeLists.txt"
--8<-- "tests/integration/CMakeLists.txt:project"
```

```cpp title="main.cpp"
--8<-- "tests/integration/main.cpp:program"
```

In larger projects, look for Matplot++ with `find_package` to avoid [ODR errors](https://en.wikipedia.org/wiki/One_Definition_Rule).

CMake should be able to locate the `Matplot++Config.cmake` script automatically if you installed the library under `/usr/local/` (Linux / macOS). If you installed it in `$HOME/.local`, set the `CMAKE_PREFIX_PATH` environment variable. This can be set in `/etc/profile` or your shell config. This will not affect discovery of packages installed system-wide.

```bash
export CMAKE_PREFIX_PATH="$HOME/.local"
```

??? note "Finding packages on Windows and in other directories"

    By default, the library is likely to be in `/usr/local/` (Linux / macOS) or `C:/Program Files/` (Windows).

    Unfortunately, CMake does not have a single default directory for packages on Windows like `/usr/local/lib`. If CMake cannot find Matplot++ on Windows or if you installed the library outside the default directory on Linux/macOS, there are a few [options](https://stackoverflow.com/questions/21314893/what-is-the-default-search-path-for-find-package-in-windows-using-cmake):

    * **Environment Variables**: The most reliable way to set this default directory is through environment variables. You can create an environment variable `MATPLOTPP_DIR` and then add `$ENV{MATPLOTPP_DIR}` to the `HINTS` section of the `find_package` command. This tends to be more convenient than requiring the path on the command line every time. Starting with version 3.12, CMake now implicitly considers the `<PackageName>_ROOT` environment variable a HINT for every `find_package` call.
    * **Package Registry**: CMake offers the [Package Registry](https://cmake.org/cmake/help/v3.5/manual/cmake-packages.7.html#package-registry) as an alternative mechanism for finding package locations. CMake maintains a list of package information in the Windows registry under `HKEY_CURRENT_USER\Software\Kitware\CMake\Packages\`.
    * **Append CMAKE_PREFIX_PATH**: You can append more directories to [`CMAKE_PREFIX_PATH`](https://cmake.org/cmake/help/latest/variable/CMAKE_PREFIX_PATH.html) with something like `list(APPEND CMAKE_PREFIX_PATH "C:\\Program Files\\Matplot++")`. `CMAKE_PREFIX_PATH` is a list of installation directories for the `find_package()` command to search.
    * **Set the DIR variable directly**: Directly set the `Matplot++_DIR` variable with something like `set(Matplot++_DIR "C:\\Program Files\\Matplot++\\lib\\cmake\\Matplot++")`. This might be good enough for small local projects but it is hard-coding the directory in your build script. When your library gets out of your local environment, you need to choose one of the other options above (better) or make this variable an option and require the user to provide the directory on the command line every time (worse).
