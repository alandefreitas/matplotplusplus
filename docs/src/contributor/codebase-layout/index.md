# Codebase Layout

The top level of the repository holds the entries on this page and nothing else, and each directory has a page of its own with its rules. This is the [Pitchfork](https://joholl.github.io/pitchfork-website) layout, except that files for users go in `tools/` rather than `extras/`, and files for contributors go in `utils/` rather than `tools/`.

## Top-Level Directories { #layout }

<!-- layout-allow-list -->

| Directory | Role |
| --- | --- |
| [`src/`](src.md) | The library sources |
| [`include/`](include.md) | The public headers |
| [`external/`](external.md) | The dependencies we bundle, with `licenses/` for the notices of code of others that we copied into our files |
| [`tests/`](tests.md) | The tests |
| [`examples/`](examples.md) | The examples: `gallery/` by plot category, and other topics, such as `backends/` |
| [`docs/`](docs.md) | The documentation |
| [`tools/`](tools.md) | Files for users, such as the CMake modules we install |
| [`utils/`](utils.md) | Files for contributors, never installed |

None of the directories on this page has a `README.md` at its top, and neither do `include/matplot/` and `src/matplot/`, because the page of the directory states its rules. A C++ project of the repository, such as `utils/generate_examples` or one in `libs/`, holds at its top only the directories and files of the tables on this page and a `CMakeLists.txt`, and it has no `README.md` either. The same rule applies again to a `libs/` inside a project, at any depth.

A new entry joins the lists in `utils/lint/check_layout.py` and the tables here in the same commit.

!!! guard "Guard"

    `utils/lint/check_layout.py`, the `layout` guard of `lint.py`, fails on any other top-level entry, on a table on this page that disagrees with its lists, on an allowed directory without its page or a page without its directory, on a `README.md` in one of these directories, and on an entry that a C++ project of the repository does not allow at its top.

    The guard judges only what your branch changed, so a problem that was already in `master` does not fail your change. [Project Invariants](../project-invariants/index.md) has the command that runs the guards, and `--all` judges the whole tree.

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

## Tolerated Entries

Tools need these entries at the top level too:

<!-- layout-tolerated -->

| Entry | Role |
| --- | --- |
| `.github/` | Workflows and issue templates |
| `.clang-format` | The formatting rules |
| `.gitignore` | The ignored files |

Files that git ignores are tolerated as well, such as the build directories and the editor settings.

## Entries That Are Not Allowed

A top-level entry that the tables above do not list fails the check. Each of these common ones has another place:

| Entry | Right place |
| --- | --- |
| `cmake/` | The modules of our own build go in `utils/cmake/`. The ones that find the libraries of a program that links Matplot++ are in `tools/cmake/`. |
| `scripts/` | A contributor script goes in `utils/`: `utils/bootstrap/`, `utils/generate_examples/`, `utils/lint/` or `utils/record_gif.py`. |
| `extras/` | A program or a file for users of the library goes in `tools/`, and one for contributors goes in `utils/`. |
| `third_party/` | A dependency we bundle goes in `external/`. `bootstrap.py` downloads and builds the image libraries in `build/third-party/`, which git ignores. |
