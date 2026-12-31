#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

# Recipes for contributors. `just preset=release build` picks another preset, and so
# does MATPLOTPP_PRESET. The default one builds the tests. On Windows, `bootstrap` writes
# it, because it knows the image libraries that the script built.

set windows-shell := ["powershell.exe", "-NoLogo", "-Command"]

default_preset := if os_family() == "windows" { "debug-windows-msvc" } else { "debug" }
preset := env_var_or_default("MATPLOTPP_PRESET", default_preset)
python := if os_family() == "windows" { "python" } else { "python3" }
# `configure` runs again only when you ask, or the preset would undo your options
prepare := if path_exists("build" / preset / "CMakeCache.txt") == "true" { "cmake -E true" } else { "cmake --preset " + preset }
venv := if os_family() == "windows" { ".venv\\Scripts\\python" } else { ".venv/bin/python" }

# List the recipes
default:
    @just --list

# Install the dependencies and write the presets, once
bootstrap *args:
    {{python}} bootstrap.py --skip-build --build-type Debug --tests {{args}}

# Configure the build, with more options of CMake if you give them
configure *args:
    cmake --preset {{preset}} {{args}}

# Build, or build one target with --target
build *args:
    @{{prepare}}
    cmake --build --preset {{preset}} --parallel 4 {{args}}

# Build and run the tests, or only some with -R
test *args: build
    ctest --preset {{preset}} {{args}}

# Install the dependencies, then build and install the library (see --help)
install *args:
    {{python}} bootstrap.py {{args}}

# Build the website, or open a preview with --serve
docs *args:
    {{python}} -m venv .venv
    {{venv}} -m pip install --quiet --disable-pip-version-check -r docs/requirements.txt
    {{venv}} docs/build.py {{args}}

# Run the linters on your changes, or on the whole tree with --all
lint *args:
    {{python}} -I utils/lint/lint.py {{args}}
