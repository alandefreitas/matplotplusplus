# Codebase Layout

## Layout

The top level of the repository holds these directories:

<!-- layout-allow-list -->

| Directory | Role |
| --- | --- |
| `src/` | The library sources |
| `include/` | The public headers |
| `external/` | The dependencies we bundle, and in `licenses/` the notices of the code of others |
| `tests/` | The tests |
| `examples/` | The examples: `gallery/` by plot category, and other topics, such as `backends/` |
| `docs/` | The documentation |
| `tools/` | Files for users, such as the CMake modules we install |
| `utils/` | Files for contributors, never installed |

This is the [Pitchfork](https://joholl.github.io/pitchfork-website) layout, except that files for users go in `tools/` rather than `extras/`, and files for contributors go in `utils/` rather than `tools/`.

## Files

The top level also holds these files:

<!-- layout-allow-files -->

| File | Role |
| --- | --- |
| `CMakeLists.txt` | The root build |
| `CMakePresets.json` | The CMake presets |
| `Matplot++Config.cmake.in` | The template of the CMake package config |
| `LICENSE` | The license |
| `README.md` | The readme |
| `bootstrap.py` | The script that installs the dependencies and the library, with its code in `utils/bootstrap/` |
| `justfile` | The recipes of [just](https://just.systems) for contributors |

Tools need these entries at the top level too:

<!-- layout-tolerated -->

| Entry | Role |
| --- | --- |
| `.github/` | Workflows and issue templates |
| `.clang-format` | The formatting rules |
| `.gitignore` | The ignored files |

## Checking the layout

CI fails on a change that adds any other entry at the top level, unless git ignores it. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```

With `--all`, it checks the whole repository.

To allow a new entry, add it to the lists in `utils/lint/check_layout.py` and to the tables on this page.
