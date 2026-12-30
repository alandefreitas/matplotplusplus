# Bootstrap Script

`bootstrap.py`, in the root of the repository, does the steps of the [Installation](installation.md) page for you. It needs Python 3 and [CMake](installation.md#cmake-315) 3.21 or later. On a system with an older CMake, such as Ubuntu 20.04, install a newer one from [cmake.org](https://cmake.org/download/), or follow the commands for an older CMake in [Build](installation.md#build).

It:

1. Looks for a C++ compiler, CMake, Gnuplot and the [optional libraries](installation.md#optional-dependencies), and says which are missing.
2. Installs the missing ones with `apt` (Ubuntu), `brew` (macOS) or `winget` (Windows). It shows the commands and asks before it runs them. The optional libraries are a separate question. When it cannot install something, it gives you the link to the Installation page.
3. Configures, builds and installs the library with the `dist` preset, into `/usr/local`, or `Program Files\Matplot++` on Windows.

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

If you may not write into the install directory, as with `/usr/local` on Ubuntu, the script builds the library, installs nothing, and prints the `sudo` command that installs it. On Windows, or when only some folders inside the install directory are protected, the installation stops at the first file it cannot write, and the script prints the command to run as administrator. Files copied before that stay there, and that command completes them.

On Windows, open a new terminal after `winget` installs something. Gnuplot also has to be in the `PATH`, as in [Gnuplot](installation.md#gnuplot-526).

## Options

| Option            | What it does                                                        |
|-------------------|---------------------------------------------------------------------|
| `--preset NAME`   | Uses another preset of `CMakePresets.json`: `debug`, `release`, `dist` |
| `--prefix DIR`    | Installs into `DIR`                                                 |
| `--yes`           | Installs the missing dependencies, optional ones too, without asking |
| `--dry-run`       | Prints the commands and runs none                                   |

The environment variable `MATPLOTPP_PRESET` changes the default preset. `--preset` comes before it. On Ubuntu and macOS, the variable `CXX` picks another compiler. It counts for the first configuration of a build directory, `build/dist` for instance. Visual Studio ignores it.

If you use `--prefix`, set `matplot_ROOT` to the same directory, as in [Install](installation.md#install).

## Where to Go Next

* [Basic Usage](basic-usage.md): draw your first plot from your own project.
