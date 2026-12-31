# Installation

## Download

=== "Release"

    Download **Source code (zip)** or **Source code (tar.gz)** from the [latest release](https://github.com/alandefreitas/matplotplusplus/releases/latest), extract it, and open a terminal in the extracted directory.

=== "Git"

    ```bash
    git clone https://github.com/alandefreitas/matplotplusplus/
    cd matplotplusplus
    ```

    If you do not have Git, [install it](https://git-scm.com/downloads) or download the release instead.

## Bootstrap Script

=== "Ubuntu"

    ```bash
    python3 bootstrap.py
    ```

=== "macOS"

    ```bash
    python3 bootstrap.py
    ```

=== "Windows"

    ```powershell
    python bootstrap.py
    ```

The script gets the missing tools and libraries, asking before it installs a tool, then builds and installs Matplot++. It needs [Python](https://www.python.org/downloads/) 3.8 or later.

!!! note

    After the script, you do not need the manual steps. At its end, the script says if Gnuplot needs one more step. Continue with [Usage](#usage).

## Manual Installation

### Dependencies

=== "C++17"

    Compiler of the library and of your program, with C++17 support.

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

        Install [Visual Studio](https://visualstudio.microsoft.com) with the **Desktop development with C++** workload, or only its Build Tools:

        ```powershell
        winget install -e --id Microsoft.VisualStudio.2022.BuildTools --override "--wait --passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
        ```

=== "CMake"

    Build system of the library: version 3.15 or later, and 3.21 or later for the presets. Check yours with `cmake --version`.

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

        ```powershell
        winget install -e --id Kitware.CMake
        ```

        Then open a new terminal.

        Or download the latest version from [cmake.org](https://cmake.org/download/).

=== "Gnuplot"

    Program that draws the figures, required at runtime: version 5.2.6 or later.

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

        ```powershell
        winget install -e --id gnuplot.gnuplot
        ```

        Then add the directory of Gnuplot to the `PATH`, and open a new terminal:

        ```powershell
        [Environment]::SetEnvironmentVariable("Path", [Environment]::GetEnvironmentVariable("Path", "User") + ";C:\Program Files\gnuplot\bin", "User")
        ```

        Or download Gnuplot from [www.gnuplot.info](http://www.gnuplot.info) and install it.

        * **PATH**: in the installer of the download, mark the option "Add application directory to your PATH environment variable".
        * **Terminal**: if the Matplot++ examples don't display without console errors and gnuplot running, try to re-install Gnuplot with the wxt terminal.

=== "Image Files"

    Libraries that `imread`, `imwrite`, and `imshow` of a file use for `.jpg`, `.png`, and `.tif` images. The build requires all four.

    | Library | Used for       | Windows download                                    |
    |---------|----------------|-----------------------------------------------------|
    | JPEG    | `.jpg` images  | [libjpeg-turbo](https://libjpeg-turbo.org)          |
    | TIFF    | `.tif` images  | [LibTIFF](https://libtiff.gitlab.io/libtiff/)       |
    | ZLIB    | Needed for PNG | [zlib](https://zlib.net)                            |
    | PNG     | `.png` images  | [libpng](http://www.libpng.org/pub/png/libpng.html) |

    === "Ubuntu"

        ```bash
        sudo apt update
        sudo apt install libjpeg-dev libtiff-dev zlib1g-dev libpng-dev
        ```

    === "macOS"

        ```bash
        brew install jpeg-turbo libtiff libpng
        ```

        ZLIB is part of macOS.

    === "Windows"

        The [Bootstrap Script](#bootstrap-script) is the way to get the four libraries on Windows: it downloads and builds them. The downloads of zlib and libpng in the table are source code.

        The other way is a build without them. This command takes the place of the first command of [Build](#build):

        ```powershell
        cmake --preset dist -D MATPLOTPP_WITH_IMAGE_FILES=OFF
        ```

        If you have the four libraries already, list their directories in `CMAKE_PREFIX_PATH`, separated by `;`. CMake needs it to build Matplot++ and also to build your project.

        ```powershell
        [Environment]::SetEnvironmentVariable("CMAKE_PREFIX_PATH", "C:/path/to/jpeg;C:/path/to/tiff;C:/path/to/zlib;C:/path/to/png;" + [Environment]::GetEnvironmentVariable("CMAKE_PREFIX_PATH", "User"), "User")
        ```

        Then open a new terminal.

    **Without image files**: the option `-D MATPLOTPP_WITH_IMAGE_FILES=OFF`, in the command that configures the build, leaves the four libraries out. Then `imread`, `imwrite`, and `imshow` of a file need the program [ImageMagick](https://imagemagick.org) for `.jpg`, `.png`, and `.tif` files. Without it, `imread` returns an empty image and `imwrite` throws an exception. `.bmp` files work without it, and Gnuplot still writes the files of [`save`](../figures/figure-files.md).

=== "Optional"

    Libraries for CImg functions that Matplot++ does not call. The build uses the ones it finds, as listed in [`external/cimg/CMakeLists.txt`](https://github.com/alandefreitas/matplotplusplus/blob/master/external/cimg/CMakeLists.txt).

    === "Ubuntu"

        ```bash
        sudo apt update
        sudo apt install liblapack-dev libblas-dev libfftw3-dev
        ```

    === "macOS"

        ```bash
        brew install fftw
        ```

        LAPACK and BLAS are part of macOS.

    === "Windows"

        There is no single command. Download [LAPACK](https://www.netlib.org/lapack/), which includes BLAS, and [FFTW](https://www.fftw.org/install/windows.html).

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

### Build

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

### Install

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

#### Separate Folder

A folder that only has Matplot++ is easier to manage, and needs no administrator:

```bash
cmake --install build/dist --prefix $HOME/matplot
```

Then set [`matplot_ROOT`](#usage) to that folder. To update Matplot++, delete the folder and install again. To uninstall it, delete the folder.

### Uninstall

If Matplot++ has a [separate folder](#separate-folder), delete that folder. Otherwise, the build directory has the list of the installed files. Keep it, and use it to remove them:

=== "Ubuntu"

    ```bash
    sudo cmake --build build/dist --target uninstall
    ```

=== "macOS"

    ```bash
    sudo cmake --build build/dist --target uninstall
    ```

=== "Windows"

    ```bash
    cmake --build build/dist --target uninstall
    ```

    Run it in a terminal opened as administrator.

Without the build directory, install the same version again and then uninstall it.

!!! warning

    Use this target with caution. It deletes every path in the list of that build directory, even if another version or another package has replaced the file since. For instance, if you install one version, then a newer one from another build directory, and then uninstall the first, the files of the newer one are deleted.

    CMake [does not provide this target by default](https://gitlab.kitware.com/cmake/community/-/wikis/FAQ#can-i-do-make-uninstall-with-cmake), so that it does not remove useful files from the system. Projects that add one, such as [the CMake modules of KDE](https://api.kde.org/ecm/module/ECMUninstallTarget.html), give the same warning.

## Usage

In your project, find the package and link to the target `Matplot++::matplot`:

```cmake title="CMakeLists.txt"
--8<-- "tests/integration/CMakeLists.txt:project"
```

```cpp title="main.cpp"
--8<-- "tests/integration/main.cpp:program"
```

If the library is not in the default directory of your system, set the variable `matplot_ROOT` to that directory:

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

## Star

If you like this project, give it a star.

=== "Command Line"

    With the [GitHub CLI](https://cli.github.com) signed in, run:

    ```bash
    gh api --method PUT /user/starred/alandefreitas/matplotplusplus
    ```

=== "Website"

    Open the [repository](https://github.com/alandefreitas/matplotplusplus), sign in, and click **Star** at the top of the page.

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-chart-line: **You want a plot on your screen**

    Build a [first program](basic-usage.md#program) with the library you just installed.

- :material-image-search: **You want to see the results first**

    Pick a picture in the [demos](demos.md) or the [gallery](../../gallery/index.md), and copy its code.

- :material-swap-horizontal: **You come from Matplotlib or Matlab**

    Compare the [same calls side by side](migration-notes.md#coming-from-matplotlib-or-matlab).

- :material-briefcase-search: **You have a problem in your field**

    Follow a search for [portfolios](../advanced-scenarios/finance.md), a [robot filter](../advanced-scenarios/robotics.md), or a [study with many runs](../advanced-scenarios/scientific-research.md).

</div>

</div>
