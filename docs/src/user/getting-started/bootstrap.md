# Bootstrap Script

`bootstrap.py`, in the root of the repository, does the steps of the [Installation](installation.md) page for you. It needs Python 3.8 or later.

It:

1. Looks for a C++ compiler, CMake 3.21 or later and Gnuplot.
2. Installs the missing ones with `apt`, `dnf`, `pacman`, `brew` or `winget`. It lists the commands and asks once before it runs them. When there is no CMake that is new enough, it downloads the official release into `build/third-party`.
3. Uses the JPEG, TIFF, ZLIB and PNG libraries of your system when CMake finds all four. Otherwise it downloads their official releases and builds them inside `build/third-party`, with no administrator rights.
4. Writes a preset such as `release-macos-clang` into `CMakeUserPresets.json`.
5. Configures, builds and installs the library with that preset.

## Run

[Download](installation.md#download) the library, open a terminal in its directory, and run:

=== "Ubuntu"

    ```bash
    python3 bootstrap.py
    ```

=== "macOS"

    ```bash
    python3 bootstrap.py
    ```

=== "Windows"

    ```bash
    python bootstrap.py
    ```

To see the commands without running any of them:

```bash
python3 bootstrap.py --dry-run
```

The script asks for the install directory:

* **The system directory**, the default: `/usr/local`, or `Program Files\Matplot++` on Windows. On Windows it needs a terminal opened as administrator, and without one the script installs into your user directory.
* **The project**: `install/<preset>`.

The build does not run with `sudo`. The package manager does, when tools are missing, and so does the install command when the system directory is protected, as `/usr/local` usually is on Ubuntu.

If the library is not in the system directory, set `matplot_ROOT` to its directory, as in [Install](installation.md#install). On Windows, Gnuplot also has to be in the `PATH`, as in [Gnuplot](installation.md#gnuplot-526).

## Options

| Option              | Effect                                                                  |
|---------------------|-------------------------------------------------------------------------|
| `--yes`             | Asks nothing. Installs into the system directory if you may write there, and into a user directory otherwise |
| `--dry-run`         | Prints the commands and the preset, and changes nothing                 |
| `--build-type TYPE` | `Release` (default), `Debug`, `RelWithDebInfo` or `MinSizeRel`          |
| `--prefix DIR`      | Installs into `DIR`                                                     |
| `--cc`, `--cxx`     | Pick the compilers, as the variables `CC` and `CXX` do                  |
| `--skip-build`      | Stops after the dependencies and the preset                             |
| `--tests`           | Also builds and runs the tests                                          |

## Where to Go Next

* [Basic Usage](basic-usage.md): draw your first plot from your own project.
