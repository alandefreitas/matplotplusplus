# Environment

The presets, recipes, options and tools of the repository. The first build is in the [Quickstart](quickstart.md).

## CMake Presets

`CMakePresets.json` has three presets. Each one builds in `build/<preset>`.

| Preset | Build type | Tests and examples | `ctest --preset` |
| --- | --- | --- | --- |
| `debug` | Debug | Yes | Yes |
| `release` | Release | Yes | Yes |
| `dist` | Release | No | No |

```bash
cmake --preset release
cmake --build --preset release --parallel 4
ctest --preset release
```

`CMakeUserPresets.json` holds your own presets, and the ones that `bootstrap.py` writes. Git ignores it.

On Windows, only the preset of `bootstrap.py` knows the image libraries it built. Use it in place of `debug`, as in the [Quickstart](quickstart.md#dependencies). With `--build-type Release`, the script writes the release one.

## Recipes

The `justfile` has the same commands as recipes of [just](https://just.systems):

| Recipe | Effect |
| --- | --- |
| `just configure` | Configures the build |
| `just build` | Configures and builds |
| `just test` | Builds and runs the tests |
| `just lint` | Runs the [linters](../project-invariants/index.md) |
| `just docs` | Builds the [website](../documentation/website.md), with its requirements installed |
| `just install` | Runs `bootstrap.py` to install the library |

The recipes `configure`, `build` and `test` use the `debug` preset. The variable `MATPLOTPP_PRESET` picks another one:

=== "Ubuntu"

    ```bash
    MATPLOTPP_PRESET=release just test
    ```

=== "macOS"

    ```bash
    MATPLOTPP_PRESET=release just test
    ```

=== "Windows"

    ```powershell
    $env:MATPLOTPP_PRESET="debug-windows-msvc"; just test
    ```

## CMake Options

| Option | In `debug` | Effect |
| --- | --- | --- |
| `MATPLOTPP_BUILD_WITH_PEDANTIC_WARNINGS` | `ON` | Many warnings, all of them errors, as in CI |
| `MATPLOTPP_BUILD_WITH_SANITIZERS` | `ON` | Address, leak and undefined behavior sanitizers, where GCC or Clang has them |
| `MATPLOTPP_BUILD_TESTS` | `ON` | The tests |
| `MATPLOTPP_BUILD_EXAMPLES` | `ON` | The examples |
| `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND` | `OFF` | The [OpenGL backend](../../user/backends.md) |
| `MATPLOT_TRACE_GNUPLOT_COMMANDS` | `OFF` | A trace of the commands sent to Gnuplot |

To change one, add it to the command that configures the build:

```bash
cmake --preset debug -D MATPLOTPP_BUILD_WITH_SANITIZERS=OFF
```

## OpenGL Backend

CI does not build it. A change to `backend/`, `axes_objects/` or the drawing code is also built with it:

```bash
cmake --preset debug -D MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND=ON
cmake --build --preset debug --parallel 4
```

| Need | Reason |
| --- | --- |
| OpenGL | On Ubuntu, `sudo apt install libgl1-mesa-dev` |
| GLFW | Downloaded and built if missing. On Ubuntu, `sudo apt install libglfw3-dev`, and on macOS, `brew install glfw` |
| Git, Python and a network | The build downloads GLAD, and Python makes its sources |

On Windows, use the preset of `bootstrap.py` in both commands.

## Formatting

The rules of [clang-format](https://clang.llvm.org/docs/ClangFormat.html) are in `.clang-format`. The [Developer Workflow](../developer-workflow.md#formatting) has the command that formats only your lines.

## Editors

Editors with CMake preset support, such as CLion, Visual Studio, and VS Code with the CMake Tools extension, read `CMakePresets.json`. Pick the `debug` preset, or on Windows the one of `bootstrap.py`.
