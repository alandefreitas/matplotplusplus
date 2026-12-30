#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

# Recipes for contributors. MATPLOTPP_PRESET picks the preset of CMakePresets.json
# to configure, build and test. The default is debug because it builds the tests. `install`
# always uses dist.

set windows-shell := ["powershell.exe", "-NoLogo", "-Command"]

preset := env_var_or_default("MATPLOTPP_PRESET", "debug")
python := if os_family() == "windows" { "python" } else { "python3" }

# List the recipes
default:
    @just --list

# Configure the build
configure:
    cmake --preset {{preset}}

# Build
build: configure
    cmake --build --preset {{preset}} --parallel 4

# Build and run the tests (debug and release presets)
test: build
    ctest --preset {{preset}}

# Install the dependencies, then build and install the library in Release
install:
    {{python}} bootstrap.py --preset dist

# Build the website
docs:
    {{python}} docs/build.py

# Run the linters
lint:
    {{python}} -I utils/lint/lint.py
