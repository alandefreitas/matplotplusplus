# `utils/`

`utils/` holds the scripts and the tools of the contributors and of CI. Nothing here installs, so a file that is installed with the library belongs in `tools/`.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| A file that is installed with the library | [`tools/`](tools.md) |
| The code of `bootstrap.py` | `utils/bootstrap/`. The script at the root only starts it |

## Contents

| Entry in `utils/` | Content |
| --- | --- |
| `lint/` | The guards, the `lint.py` that runs them, and `changed_lines.py`, which finds what a branch changed |
| `cmake/` | The functions of our build, the modules that find GLAD and the filesystem library, and the script of the target `uninstall` |
| `bootstrap/` | The dependencies that `bootstrap.py` builds, in `recipes.json`, and the code that installs them |
| `generate_examples/` | The program that runs the examples and writes their pictures and thumbnails |
| `record_gif.py` | The script that records the figure of a program as an animated GIF |

## Build Integration

No `utils/CMakeLists.txt` exists. The root build includes `utils/cmake/functions/ensure_build_type.cmake`, then `utils/cmake/functions.cmake`, and adds `utils/generate_examples` when `MATPLOTPP_BUILD_TESTS` is on.

* `utils/cmake/functions.cmake` includes one file for each group: the project flags, the sanitizers, the target options and the link of an external library. A new function goes in the file of its group, and a new group needs its `include` line there. A new find module in `utils/cmake/` needs no edit: the root build adds the directory to `CMAKE_MODULE_PATH`.
* `utils/generate_examples/` is a C++ project of the repository, and `utils/lint/check_layout.py` names it in `CPP_PROJECTS`, so it obeys the layout at the root. Its `CMakeLists.txt` builds `generate_examples` from the files it lists, so a second source needs a line there.
* A new linter in `utils/lint/` needs the file, a `Guard` in the `GUARDS` list of `lint.py`, its line in the list at the top of that file, its id in `RULE_PAGES` of `sarif.py`, and a section in the page of its area in [Project Invariants](../project-invariants/index.md). [New Linter](../how-to/new-linter.md) has the steps, with an example.
* A Python script needs no build. `python3 -I utils/lint/lint.py` runs the guards from the root, and `python3 utils/record_gif.py <program> <file.gif>` records a figure.

!!! guard "Guard"

    `utils/lint/check_layout.py` checks `utils/generate_examples/` against the layout at the root and fails on a `README.md` at the top of `utils/`. Job `lint` runs the guards on the lines a branch changed.
