# Bootstrap Script

`bootstrap.py`, in the root of the repository, does the steps of the [Installation](../../user/getting-started/installation.md) page for you. It needs Python 3.8 or later, and its code is in [`utils/bootstrap`](https://github.com/alandefreitas/matplotplusplus/tree/master/utils/bootstrap).

## Steps

1. **Tools**: looks for a C++ compiler, CMake 3.21 or later and Gnuplot.
2. **Missing tools**: installs them with `apt`, `dnf`, `pacman`, `brew` or `winget`, and with `xcode-select` for the compiler of macOS. It lists the commands and asks once before it runs them. On macOS, Gnuplot needs [Homebrew](https://brew.sh).
3. **CMake and Ninja**: downloads the official releases into `build/third-party`, CMake if there is none that is new enough, and Ninja if it is missing on Windows or on a system without `make`.
4. **Image libraries**: uses the JPEG, TIFF, ZLIB and PNG libraries of your system if CMake finds all four. Otherwise it downloads their official releases and builds them inside `build/third-party`, with no administrator rights.
5. **Preset**: writes a preset such as `release-macos-clang` into `CMakeUserPresets.json`.
6. **Library**: configures, builds and installs the library with that preset.

## Commands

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

To see the commands without running any of them:

```bash
python3 bootstrap.py --dry-run
```

## Install Directory

The script asks for the install directory. The default answer is the system directory.

| Directory             | Path                                                          | Case                                                     |
|-----------------------|---------------------------------------------------------------|----------------------------------------------------------|
| **System directory**  | `/usr/local`, or `Program Files\Matplot++` on Windows         | Default answer of the question, and `--yes`              |
| **Project directory** | `install/<preset>`, inside the repository                     | Other answer, or no terminal to ask and no `--yes`       |
| **User directory**    | `~/.local`, or `%LOCALAPPDATA%\Programs\Matplot++` on Windows | No question: a protected system directory, with `--yes` or on Windows in a terminal |

* **Windows**: the system directory needs a terminal opened as administrator. Without one, the script installs into your user directory.
* **`sudo`**: the build does not run with it. The package manager does, if tools are missing, and so does the install command if the system directory is protected, as `/usr/local` usually is on Ubuntu.

If the library is not in the system directory, set `matplot_ROOT` to its directory, as in [Usage](../../user/getting-started/installation.md#usage). On Windows, Gnuplot also has to be in the `PATH`, as in [Dependencies](../../user/getting-started/installation.md#dependencies).

## Options

| Option              | Effect                                                                  |
|---------------------|-------------------------------------------------------------------------|
| `-h`, `--help`      | Prints the options and exits                                            |
| `--yes`             | Asks nothing: installs the missing tools with the package manager, and the library into the system directory, or into a user directory if you cannot write into the system one |
| `--dry-run`         | Prints the commands and the preset, and changes nothing                 |
| `--build-type TYPE` | `Release` (default), `Debug`, `RelWithDebInfo` or `MinSizeRel`          |
| `--prefix DIR`      | Installs into `DIR`, with no question                                   |
| `--cc COMPILER`     | C compiler. The default is `CC`, or the one next to the C++ compiler    |
| `--cxx COMPILER`    | C++ compiler. The default is `CXX`, Visual Studio on Windows, or `c++`  |
| `--skip-build`      | Stops after the dependencies and the preset, for contributors           |
| `--tests`           | Also builds and runs the tests                                          |

A compiler can come with a launcher and flags, as in `--cxx "ccache g++"`.

## Environment Variables

| Variable                     | Effect                                                              |
|------------------------------|---------------------------------------------------------------------|
| `CC`, `CXX`                  | Compilers, if `--cc` and `--cxx` are not given                      |
| `CMAKE_PREFIX_PATH`          | Directories where CMake also looks for libraries                    |
| `CMAKE_BUILD_PARALLEL_LEVEL` | Number of parallel build jobs. The default is one for each processor |

## Files

| Path                           | Content                                                                 |
|--------------------------------|-------------------------------------------------------------------------|
| `CMakeUserPresets.json`        | Configure, build and test presets named `<build type>-<system>-<compiler>` |
| `build/<preset>/`              | Build of the library                                                    |
| `build/third-party/downloads/` | Downloaded archives                                                     |
| `build/third-party/tools/`     | Downloaded CMake and Ninja                                              |
| `build/third-party/source/`    | Sources of the image libraries                                          |
| `build/third-party/build/`     | Builds of the image libraries                                           |
| `build/third-party/install/`   | Built image libraries, one directory for each preset                    |
| Install directory              | Matplot++, and the image libraries if the script built them |

The presets that are already in `CMakeUserPresets.json` are kept. If you changed a preset of the script, the next run keeps your version under the name `<preset>-saved-1`.

## Errors

A run that fails ends with one report:

```text
bootstrap failed
  Step:    Check the tools
  Problem: the compiler 'nope' of --cxx does not exist
  Next:    give the name or the path of an installed compiler, or leave --cxx out
```

The **Next** line has the fix. A failed command also shows the command and the last lines of its output.

### Python

| Message                                | Fix                                                |
|----------------------------------------|----------------------------------------------------|
| `Python 3.8 or later is required`      | Install a newer Python and run the script with it  |

### Tools

| Message                                   | Fix                                                                     |
|-------------------------------------------|-------------------------------------------------------------------------|
| `there is no C++ compiler`                | Install one, open a new terminal and run the script again               |
| `the compiler ... does not exist`         | Give the name or the path of an installed compiler                      |
| `cannot read ... of CXX`                  | Fix the quotes of the variable or option in the message                 |
| `there is no compiler after the launcher` | Give the compiler right after the launcher, as in `ccache g++`          |
| `the C++ compiler ... does not run`       | Pick another compiler with `--cxx`                                      |
| `cannot load the environment of Visual Studio` | Repair Visual Studio with its installer, or run the script in its developer prompt |
| `There is no terminal to ask before installing them` | Run the script with `--yes`, or run the listed commands and then the script |
| `the developer tools of macOS are installed by their own window` | Finish the installation in that window, then run the script again |
| `there is no official ... release for`    | Install CMake or Ninja yourself and run the script again                |

A package manager command that fails only prints a warning, and the run goes on to check the tools again.

### Downloads

| Message              | Fix                                                                                   |
|----------------------|---------------------------------------------------------------------------------------|
| `cannot download`    | Check the network and the proxy variables, or put the file at the path in the message |
| `wrong checksum for` | Run the script again. If it stays wrong, do not use the file, and report it           |
| `cannot extract`     | Free some disk space, or delete the directory in the message                          |

### Libraries and Build

| Step or message                    | Fix                                                                             |
|------------------------------------|---------------------------------------------------------------------------------|
| `CMake cannot use the compiler`    | Install a working C and C++ compiler, or pick them with `--cc` and `--cxx`      |
| Step `Build` of an image library   | Fix the problem in the output, or install the development packages of JPEG, TIFF, ZLIB and PNG |
| `cannot read ...CMakeUserPresets.json` | Fix the file, or move it away                                               |
| `cannot write ...CMakeUserPresets.json` | Make the file writable                                                     |
| Step `Configure` or `Build`        | Read the first error. If `build/<preset>` comes from an older attempt, delete it |
| Step `Tests`                       | Read the failed tests                                                           |

### Install

| Message or step     | Fix                                                                                          |
|---------------------|----------------------------------------------------------------------------------------------|
| `cannot write into` | Give a directory you can write into with `--prefix`, or on Windows use an administrator terminal |
| Step `Install`      | Run the printed command yourself, as a user who can write into the directory                 |
| Step `File system`  | Fix the file or directory in the message                                                     |

### Warnings

| Message                                  | Fix                                                                  |
|------------------------------------------|----------------------------------------------------------------------|
| `Gnuplot is missing`                     | Install Gnuplot, as in the tab **Gnuplot** of [Dependencies](../../user/getting-started/installation.md#dependencies) |
| `Gnuplot comes from Homebrew`            | Install [Homebrew](https://brew.sh), then run `brew install gnuplot` |
| `Add the directory of Gnuplot to the PATH` | Add the printed directory to the `PATH`                            |
