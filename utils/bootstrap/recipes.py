#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""The image libraries: the ones of the system, or static builds from their releases.

The versions, addresses and checksums are in recipes.json.
"""

import hashlib
import json
import shutil
import tempfile
from pathlib import Path

from . import core
from .core import SYSTEM, Failure, say
from .tools import in_strawberry

RECIPES = Path(__file__).resolve().parent / "recipes.json"
PACKAGES = ["JPEG", "TIFF", "ZLIB", "PNG"]
# The CMakeLists.txt of the root installs the libraries of a directory that has this file
MARKER = "matplot-image-libraries.txt"


def load():
    return json.loads(RECIPES.read_text(encoding="utf-8"))


def ignored(compiler):
    """Return the variables that hide the libraries of Strawberry Perl on Windows.

    They are of another compiler. With its own compiler, nothing is hidden,
    because CMake would not find the programs next to it.
    """
    if SYSTEM != "windows" or (compiler and in_strawberry(compiler.cxx)):
        return {}
    # CMake 3.21 and 3.22 only know CMAKE_IGNORE_PATH, which takes each directory
    return {
        "CMAKE_IGNORE_PREFIX_PATH": "C:/Strawberry/c",
        "CMAKE_IGNORE_PATH": "C:/Strawberry/c/include;C:/Strawberry/c/lib",
    }


def cmake_arguments(tools):
    """Return the arguments every configuration of this run shares."""
    arguments = []
    if tools.ninja:
        arguments += ["-G", "Ninja", "-DCMAKE_MAKE_PROGRAM=" + Path(tools.ninja).as_posix()]
    variables = tools.compiler.variables(lambda path: Path(path).as_posix())
    variables.update(ignored(tools.compiler))
    return arguments + ["-D%s=%s" % item for item in variables.items()]


def missing_in_system(tools):
    """Return the image libraries that CMake does not find on this system."""
    lines = ["cmake_minimum_required(VERSION 3.21)", "project(probe C CXX)", 'set(found "")']
    for package in PACKAGES:
        lines += ["find_package(%s QUIET)" % package,
                  "if(%s_FOUND)" % package, "  string(APPEND found %s\\n)" % package, "endif()"]
    lines.append('file(WRITE "${CMAKE_BINARY_DIR}/found.txt" "${found}")')
    with tempfile.TemporaryDirectory(prefix="matplot-probe-") as directory:
        source = Path(directory)
        (source / "CMakeLists.txt").write_text("\n".join(lines) + "\n")
        command = [tools.cmake, "-S", str(source), "-B", str(source / "build")] + cmake_arguments(tools)
        status, output = core.output_of(command)
        if status != 0:
            raise Failure("Image libraries", "CMake cannot use the compiler",
                          "install a working C and C++ compiler, or pick them with --cc and --cxx",
                          command, output.splitlines()[-core.TAIL:])
        found = (source / "build" / "found.txt").read_text().split()
    return [package for package in PACKAGES if package not in found]


def stamp_of(recipe, tools, build_type):
    """Return the text that changes when a library has to be built again."""
    status, version = core.output_of([tools.compiler.cxx, "--version"])
    value = [recipe, tools.compiler.variables(), version if status == 0 else "", build_type]
    return hashlib.sha256(json.dumps(value, sort_keys=True).encode()).hexdigest()


def build_library(recipe, tools, name, build_type, dry_run):
    install = core.THIRD_PARTY / "install" / name
    stamp = install / ("%s.stamp" % recipe["name"])
    if not dry_run and stamp.exists() and stamp.read_text() == stamp_of(recipe, tools, build_type):
        say("  %s %s: built in an earlier run" % (recipe["name"], recipe["version"]))
        return
    step = "Build %s %s" % (recipe["name"], recipe["version"])
    say("  %s %s from %s" % (recipe["name"], recipe["version"], recipe["url"]))
    source = core.THIRD_PARTY / "source" / recipe["name"] / recipe["version"]
    build = core.THIRD_PARTY / "build" / name / recipe["name"]
    if not dry_run:
        archive = core.download(recipe["url"], recipe["sha256"], step)
        core.extract(archive, source, step)
        core.forget_configuration(build)
    configure = [tools.cmake, "-S", source / recipe["directory"], "-B", build] + cmake_arguments(tools)
    configure += ["-DCMAKE_BUILD_TYPE=" + build_type,
                  "-DCMAKE_INSTALL_PREFIX=" + install.as_posix(),
                  "-DCMAKE_PREFIX_PATH=" + install.as_posix(),
                  "-DCMAKE_INSTALL_LIBDIR=lib",
                  "-DCMAKE_FIND_FRAMEWORK=LAST",
                  "-DCMAKE_POSITION_INDEPENDENT_CODE=ON",
                  "--no-warn-unused-cli"]
    configure += ["-D%s=%s" % item for item in recipe["options"].items()]
    advice = ("read the output above. After fixing the problem, run the script again, or install "
              "the development packages of JPEG, TIFF, ZLIB and PNG")
    core.run(configure, step, advice, dry_run)
    core.run([tools.cmake, "--build", build, "--config", build_type, "--parallel", core.jobs()],
             step, advice, dry_run)
    core.run([tools.cmake, "--install", build, "--config", build_type], step, advice, dry_run)
    if dry_run:
        return
    # Names that every find module of CMake knows
    for built, alias in recipe.get("windows_aliases", {}).items():
        if (install / "lib" / built).exists():
            shutil.copyfile(str(install / "lib" / built), str(install / "lib" / alias))
    stamp.write_text(stamp_of(recipe, tools, build_type))


def image_libraries(recipes, tools, name, build_type, dry_run):
    """Return the directory of the libraries built from source, or None to use the system ones."""
    core.title("Image libraries")
    if dry_run and not (tools.compiler and Path(tools.cmake).exists()):
        say("The compiler and CMake are needed to look for them. The system ones are used when "
            "CMake finds all of %s, and these are built otherwise:" % ", ".join(PACKAGES))
        say(*["  %s %s from %s" % (item["name"], item["version"], item["url"])
              for item in recipes["libraries"]])
        return None
    missing = missing_in_system(tools)
    if not missing:
        say("CMake finds JPEG, TIFF, ZLIB and PNG on this system.")
        return None
    install = core.THIRD_PARTY / "install" / name
    say("CMake does not find %s, so the four libraries are built from source into %s."
        % (", ".join(missing), install))
    if not dry_run:
        install.mkdir(parents=True, exist_ok=True)
        (install / MARKER).write_text("Built by bootstrap.py\n")
    for recipe in recipes["libraries"]:
        build_library(recipe, tools, name, build_type, dry_run)
    return install
