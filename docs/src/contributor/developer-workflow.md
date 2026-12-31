# Developer Workflow

The bootstrap script leaves your checkout ready to build and test, and the `justfile` has the commands.

## Basic Commands

These commands of [just](https://just.systems/man/en/packages.html) cover most use cases:

```bash
just bootstrap        # once: dependencies and presets
just build            # build the library, the tests and the examples
just test             # build, then run the tests
just lint             # the checks on your changed lines
just docs             # build the website
```

## Bootstrap

`just bootstrap` looks for the compiler, CMake, Gnuplot and the image libraries, installs the missing ones, and writes a CMake preset. It runs:

```bash
python3 bootstrap.py --skip-build --build-type Debug --tests
```

On Windows, the program is `python`. The page of the [Bootstrap Script](../reference/utilities/bootstrap.md) covers all the options.

## Justfile

To see all the commands in one place:

```bash
just --list
```

To see what a recipe runs, ask for a dry run:

```text
$ just --dry-run configure
cmake --preset debug
```

## Building

`just build` configures the build when its directory is missing. To configure and build:

```bash
just configure
just build
```

The default preset is `debug`, and on Windows the `debug-windows-msvc` that bootstrap writes. To use another one:

```bash
just preset=release build
```

To build one target, or to leave out the examples, which take most of the time and 15 GB of the disk:

```bash
just build --target matplot_reactive_test
just configure -D MATPLOTPP_BUILD_EXAMPLES=OFF
just build
```

## Linting

`just lint` runs every check of the [Project Invariants](project-invariants/index.md) that needs no build. Each one judges what changed since the merge base with `upstream`, and `--all` judges the whole tree:

```bash
just lint --all
```

## Tests

To run all the tests, or only one:

```bash
just test
just test -R reactive
```

## Documentation

`just docs` generates the API reference and writes the website under `docs/site`. For a preview that follows your changes:

```bash
just docs --serve
```

It needs Python 3.11 or later. [Website](documentation/website.md) has the rest.
