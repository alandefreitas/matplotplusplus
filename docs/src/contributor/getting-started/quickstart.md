# Quickstart

A checkout that builds and passes the tests, ready for your change. To only use the library in your project, see [Installation](../../user/getting-started/installation.md) instead.

## Tools

| Tool | Version | Installed by `bootstrap.py` |
| --- | --- | --- |
| [Git](https://git-scm.com/downloads) | Any | No |
| [Python](https://www.python.org/downloads/) | 3.8 or later, and 3.11 or later for the website | No |
| [C++ compiler](../../user/getting-started/installation.md#dependencies) | C++17 | Yes |
| [CMake](../../user/getting-started/installation.md#dependencies) | 3.21 or later | Yes |
| [Gnuplot](../../user/getting-started/installation.md#dependencies) | 5.2.6 or later | Yes |

To install one of the last three by hand, open its tab in [Dependencies](../../user/getting-started/installation.md#dependencies) of the Installation page: **C++17**, **CMake** or **Gnuplot**.

The [Developer Workflow](../developer-workflow.md) also needs these, which the script does not install:

| Tool | Step | Ubuntu | macOS | Windows |
| --- | --- | --- | --- | --- |
| [GitHub CLI](https://cli.github.com) | Fork and pull request | `sudo apt install gh` | `brew install gh` | `winget install -e --id GitHub.cli` |
| `clang-format`, with `git clang-format` | Formatting | `sudo apt install clang-format` | `brew install clang-format` | `winget install -e --id LLVM.LLVM` |
| `venv` of Python | Website | `sudo apt install python3-venv` | Part of Python | Part of Python |

`brew` comes from [Homebrew](https://brew.sh). On Windows, add `C:\Program Files\LLVM\bin` to the `PATH` after the installation of LLVM.

## Source

Fork the repository and clone your fork, after `gh auth login`:

```bash
gh repo fork alandefreitas/matplotplusplus --clone
cd matplotplusplus
gh repo set-default alandefreitas/matplotplusplus
```

With a clone that you already have, see [Setup](../developer-workflow.md#setup) instead.

## Dependencies

The [Bootstrap Script](../../reference/utilities/bootstrap.md) checks the tools and installs the missing ones. With `--skip-build`, it stops before the build.

=== "Ubuntu"

    ```bash
    sudo apt update
    sudo apt install libjpeg-dev libtiff-dev zlib1g-dev libpng-dev
    python3 bootstrap.py --skip-build
    ```

=== "macOS"

    ```bash
    brew install jpeg-turbo libtiff libpng
    python3 bootstrap.py --skip-build
    ```

=== "Windows"

    ```bash
    python bootstrap.py --skip-build --build-type Debug --tests
    ```

    The script writes the preset `debug-windows-msvc`, which knows the image libraries it built. With another compiler, the name of the preset ends with its name.

At its end, the script prints the commands to configure and build, with the full path of its CMake. If `cmake` is missing, or older than 3.21, open a new terminal or use that path.

## Build

=== "Ubuntu"

    ```bash
    cmake --preset debug
    cmake --build --preset debug --parallel 4
    ```

=== "macOS"

    ```bash
    cmake --preset debug
    cmake --build --preset debug --parallel 4
    ```

=== "Windows"

    ```bash
    cmake --preset debug-windows-msvc
    cmake --build --preset debug-windows-msvc --parallel 4
    ```

!!! tip "Smaller Build"

    The `debug` preset also builds every example. To leave them out, add `-D MATPLOTPP_BUILD_EXAMPLES=OFF` to the command that configures the build.

## Tests

=== "Ubuntu"

    ```bash
    ctest --preset debug
    ```

=== "macOS"

    ```bash
    ctest --preset debug
    ```

=== "Windows"

    ```bash
    ctest --preset debug-windows-msvc
    ```

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-source-pull: **You have a change in mind**

    Follow the [Developer Workflow](../developer-workflow.md) from a branch to a pull request.

- :material-lightbulb-on: **You are looking for something to do**

    Pick one of the [types of contribution](contribution-types.md).

- :material-file-search: **You do not know which file to change**

    Find its directory in the [Codebase Layout](../codebase-layout/index.md).

- :material-tools: **Your editor or build needs setup**

    Set up the editor and the build options in [Environment](environment.md).

</div>

</div>
