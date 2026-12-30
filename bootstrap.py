#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Find the dependencies of Matplot++, install the missing ones, then build and install it."""

import argparse, glob, json, os, re, shlex, shutil, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
PAGE = "https://alandefreitas.github.io/matplotplusplus/user/getting-started/installation/"
WINDOWS, MACOS = sys.platform == "win32", sys.platform == "darwin"
MANAGER, COLUMN = ("winget", 4) if WINDOWS else ("brew", 3) if MACOS else ("apt-get", 2)
PROGRAM_FILES = [os.environ.get(name, "") for name in ("ProgramFiles", "ProgramFiles(x86)")]

# Name, the program or file that shows it is installed, and its package for apt, brew and winget
REQUIRED = [
    ("C++ compiler", None, "build-essential", None, "Microsoft.VisualStudio.Community"),
    ("CMake", "cmake", "cmake", "cmake", "Kitware.CMake"),
    ("Gnuplot", "gnuplot", "gnuplot", "gnuplot", "gnuplot.gnuplot"),
]
OPTIONAL = [
    ("JPEG", "include/jpeglib.h", "libjpeg-dev", "jpeg-turbo", None),
    ("TIFF", "include/tiffio.h", "libtiff-dev", "libtiff", None),
    ("ZLIB", "include/zlib.h", "zlib1g-dev", None, None),
    ("PNG", "include/png.h", "libpng-dev", "libpng", None),
    ("LAPACK", "lib/liblapack.so", "liblapack-dev", None, None),
    ("BLAS", "lib/libblas.so", "libblas-dev", None, None),
    ("FFTW", "include/fftw3.h", "libfftw3-dev", "fftw", None),
]


def find_compiler():
    if WINDOWS:
        found = [path for root in PROGRAM_FILES for path in glob.glob(root + "/Microsoft Visual Studio/*/*/VC/Tools/MSVC/*")]
        return found[-1] if found else shutil.which("cl")
    if os.environ.get("CXX", "").strip():
        name = shlex.split(os.environ["CXX"])[0]
        return shutil.which(name) or sys.exit("CXX names %s, which is not found." % name)
    # macOS has a /usr/bin/c++ that only works after the developer tools are installed
    tools = glob.glob("/Library/Developer/CommandLineTools/usr/bin/clang++") + glob.glob("/Applications/Xcode*.app")
    for name in ("c++", "g++", "clang++"):
        path = shutil.which(name)
        if path and (tools or not (MACOS and path == "/usr/bin/" + name)):
            return path
    return None


def find(dependency):
    name, files, _, brew, _ = dependency
    if name == "C++ compiler":
        return find_compiler()
    if "/" not in files:
        return shutil.which(files)
    if MACOS and brew is None:
        return "part of macOS"
    roots = os.environ.get("CMAKE_PREFIX_PATH", "").split(os.pathsep) + ["/usr", "/usr/local"]
    if MACOS:
        roots += ["/opt/homebrew", "/opt/homebrew/opt/" + brew, "/usr/local/opt/" + brew]
    directory, file = files.split("/")
    patterns = ["%s/%s/%s" % (root, sub, file) for root in roots if root for sub in (directory, directory + "/*", directory + "64")]
    return next((path for pattern in patterns for path in glob.glob(pattern)), None)


def check(title, dependencies):
    print(title)
    found = [(dependency, find(dependency)) for dependency in dependencies]
    print(*["  %-13s %s" % (dependency[0], path or "missing") for dependency, path in found], sep="\n")
    return [dependency for dependency, path in found if not path]


def text_of(command):
    return subprocess.list2cmdline(command) if WINDOWS else shlex.join(command)


def run(command, dry_run):
    print("$ " + text_of(command), flush=True)
    if dry_run:
        return True
    try:
        return subprocess.run(command, cwd=ROOT).returncode == 0
    except OSError as error:
        print(error)
        return False


def install(missing, question, args):
    """Ask, then run the commands that install `missing`."""
    has_manager = shutil.which(MANAGER) is not None
    commands, packages, left_out = [], [], []
    for dependency in missing:
        if MACOS and dependency[0] == "C++ compiler":
            commands.append(["xcode-select", "--install"])
        elif has_manager and dependency[COLUMN]:
            packages.append(dependency[COLUMN])
        else:
            left_out.append(dependency[0])
    if packages and WINDOWS:
        workload = "--wait --add Microsoft.VisualStudio.Workload.NativeDesktop --includeRecommended --passive"
        for package in packages:
            override = ["--override", workload] if "VisualStudio" in package else []
            commands.append(["winget", "install", "-e", "--id", package] + override)
    elif packages and MACOS:
        commands.append(["brew", "install"] + packages)
    elif packages:
        sudo = [] if os.geteuid() == 0 else ["sudo"]
        commands += [sudo + ["apt-get", "update"], sudo + ["apt-get", "install", "-y"] + packages]
    if left_out:
        print("This script cannot install %s. See %s" % (", ".join(left_out), PAGE))
        if MACOS and not has_manager:
            print("Homebrew is at https://brew.sh")
    if not commands:
        return
    if not (args.yes or args.dry_run):
        print("To install what is missing:", *map(text_of, commands), sep="\n  ")
        try:
            answer = input(question + " [y/N] ")
        except EOFError:
            answer = ""
        if answer.strip().lower() not in ("y", "yes"):
            return
    for command in commands:
        if not run(command, args.dry_run):
            print("This command failed. See " + PAGE)
    if WINDOWS:
        print("Open a new terminal to use what winget installed. Gnuplot has to be in the PATH: %s#gnuplot-526" % PAGE)
        for root in PROGRAM_FILES:
            if os.path.exists(os.path.join(root, "gnuplot", "bin", "gnuplot.exe")):
                print("Add this directory to the PATH: " + os.path.join(root, "gnuplot", "bin"))


def main():
    presets = json.loads((ROOT / "CMakePresets.json").read_text())
    configurations = {preset["name"]: preset["configuration"] for preset in presets["buildPresets"]}
    default_prefix = PROGRAM_FILES[0] + "/Matplot++" if WINDOWS else "/usr/local"
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--preset", choices=list(configurations), help="default: MATPLOTPP_PRESET, or dist")
    parser.add_argument("--prefix", default=default_prefix, help="directory to install into (default: %(default)s)")
    parser.add_argument("--yes", action="store_true", help="install the missing dependencies without asking")
    parser.add_argument("--dry-run", action="store_true", help="print the commands and run none")
    args = parser.parse_args()
    preset = args.preset or os.environ.get("MATPLOTPP_PRESET") or "dist"
    if preset not in configurations:
        parser.error("MATPLOTPP_PRESET is %r; the presets are %s" % (preset, ", ".join(configurations)))

    missing = check("Dependencies:", REQUIRED)
    optional = check("Optional libraries:", OPTIONAL)
    if missing:
        install(missing, "Install the missing dependencies?", args)
    if optional:
        install(optional, "Install the missing optional libraries?", args)

    if not args.dry_run:
        still = [dependency[0] for dependency in missing + optional if not find(dependency)]
        if still:
            print("Still missing: %s. See %s" % (", ".join(still), PAGE))
        # The others are not needed to build
        if {"C++ compiler", "CMake"} & set(still):
            print("If you have just installed it, open a new terminal and run this script again.")
            return 1
        output = subprocess.run(["cmake", "--version"], capture_output=True, text=True).stdout
        version = re.search(r"(\d+)\.(\d+)", output)
        if not version or (int(version[1]), int(version[2])) < (3, 21):
            print("The presets need CMake 3.21 or later: https://cmake.org/download/ or " + PAGE)
            return 1

    prefix = Path(args.prefix).expanduser().resolve()
    directory = str(ROOT / "build" / preset)
    configure = ["cmake", "--preset", preset, "-DCMAKE_INSTALL_PREFIX=" + prefix.as_posix()]
    build = ["cmake", "--build", "--preset", preset, "--parallel", str(os.cpu_count() or 4)]
    if not (run(configure, args.dry_run) and run(build, args.dry_run)):
        print("The build failed. See " + PAGE)
        return 1
    command = ["cmake", "--install", directory, "--config", configurations[preset]]
    allowed = WINDOWS or os.access(next(path for path in (prefix, *prefix.parents) if os.path.exists(path)), os.W_OK)
    if not allowed or not run(command, args.dry_run):
        problem = "The installation failed. If you may not write" if allowed else "You may not write"
        print("%s into %s, so run this as administrator:" % (problem, prefix))
        if WINDOWS:
            print('  cmake --install "%s" --config %s' % (directory, configurations[preset]))
        else:
            print("  sudo " + text_of(command))
        print("See " + PAGE)
        return 0 if args.dry_run else 1
    print("If your project does not find the library, set matplot_ROOT to %s" % prefix)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
