# Codebase Layout

## Top-Level Directories { #layout }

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

* **No `README.md`**: these directories, `include/matplot/` and `src/matplot/` have none. This page describes them.
* **Inner C++ projects**: one such as `utils/generate_examples`, or one in `libs/`, has at its top only directories and files of these tables and a `CMakeLists.txt`, with no `README.md`.

## Top-Level Files

The top level also holds these files:

<!-- layout-allow-files -->

| File | Role |
| --- | --- |
| `AGENTS.md` | Links for AI agents to the pages of this guide |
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

## Sources

| Directory in `src/matplot/` | Content |
| --- | --- |
| `core/` | Figures, subplots, axis objects, legends, line specs and the figure registry |
| `axes_objects/` | One file for each plot object |
| `backend/` | The backend interface, the Gnuplot backend and the OpenGL backends |
| `freestanding/` | Free functions, such as the ones for the current subplot |
| `util/` | Helpers: colors, contour lines, processes and world maps |

`src/CMakeLists.txt` builds the library, and `src/opengl.cmake` the OpenGL backend.

## Public Headers

| Entry in `include/matplot/` | Content |
| --- | --- |
| `matplot.h` | The header that programs include |
| `core/`, `axes_objects/`, `backend/`, `freestanding/`, `util/` | The headers of the sources with the same names |
| `detail/` | Configuration that is not part of the API |

## Tests

| Directory in `tests/` | Content |
| --- | --- |
| `core/` | Figures, drawing modes and ranges |
| `util/` | Utility functions, such as images and iota |
| `axes_objects/` | The commands and vertices of plot objects |
| `layouts/` | The layouts of graphs |
| `documentation/` | The [C++ of the pages](project-invariants/code-in-the-pages.md) |
| `integration/` | A project that uses the installed library |
| `fetch_content/` | A project that adds the library with `FetchContent` |

## Examples

| Entry in `examples/` | Content |
| --- | --- |
| `gallery/` | One program for each page of the gallery, by plot category |
| `scenarios/` | The programs of the [Common Scenarios](../user/common-scenarios/benchmarks.md) and the [Advanced Scenarios](../user/advanced-scenarios/finance.md) of the User Guide |
| `backends/` | The programs of the OpenGL backends |
| `utilities/` | Programs of utility functions |
| `run_example.cmake` | The script that runs an example as a test |

## Contributor Utilities

| Directory in `utils/` | Content |
| --- | --- |
| `bootstrap/` | The code of `bootstrap.py` |
| `cmake/` | CMake functions and find modules of this build |
| `generate_examples/` | The program that makes the pictures of the gallery |
| `lint/` | The linters |
| `record_gif.py` | The script that records the animated pictures of the scenarios |

## Documentation

| Entry in `docs/` | Content |
| --- | --- |
| `src/` | The pages: `user/`, `contributor/`, `reference/` and `gallery/`, with images, scripts and styles |
| `mkdocs.yml` | The settings and the menu of the website |
| `build.py`, `release_notes.py`, `contributors.py`, `downloads.py` | The build of the website |
| `mrdocs.yml`, `mrdocs/` | The settings and scripts of the API reference |
| `extensions/`, `overrides/` | Our Markdown extensions and changes to the theme |
| `tagfiles/` | The names of cppreference, for links |
| `glossary.yml`, `literature.bib`, `contributors.yml` | The terms, the references and the names of the contributors |
| `requirements.txt` | The Python packages of the website |

The section of each kind of page is in [Organization](documentation/organization.md).

## Layout Check

CI fails on a change that adds any other entry at the top level, unless git ignores it. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```

With `--all`, it checks the whole repository.

To allow a new entry, add it to the lists in `utils/lint/check_layout.py` and to the tables on this page.
