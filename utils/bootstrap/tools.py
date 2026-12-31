#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Compilers, Visual Studio, CMake, Ninja, Gnuplot and the package managers."""

import os
import re
import shlex
import shutil
from pathlib import Path

from . import core
from .core import ARCH, SYSTEM, Failure, say

STEP = "Check the tools"
CMAKE_MINIMUM = (3, 21)

MANAGERS = {"linux": ["apt-get", "dnf", "pacman"], "macos": ["brew"], "windows": ["winget"]}

PACKAGES = {
    "apt-get": {"compiler": ["build-essential"], "make": ["make"], "cmake": ["cmake"],
                "gnuplot": ["gnuplot"]},
    "dnf": {"compiler": ["gcc-c++", "make"], "make": ["make"], "cmake": ["cmake"],
            "gnuplot": ["gnuplot"]},
    "pacman": {"compiler": ["base-devel"], "make": ["make"], "cmake": ["cmake"],
               "gnuplot": ["gnuplot"]},
    "brew": {"cmake": ["cmake"], "gnuplot": ["gnuplot"]},
    "winget": {"compiler": ["Microsoft.VisualStudio.2022.BuildTools"], "cmake": ["Kitware.CMake"],
               "gnuplot": ["gnuplot.gnuplot"]},
}

VS_WORKLOAD = "--wait --passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
if ARCH == "arm64":
    VS_WORKLOAD += " --add Microsoft.VisualStudio.Component.VC.Tools.ARM64"

# First words of CXX or CC that run the compiler, which is the second word
LAUNCHERS = ("ccache", "sccache", "distcc", "icecc", "env")


class Compiler:
    def __init__(self, family, cxx, cc, launcher=None, c_launcher=None, flags=(), c_flags=()):
        self.family, self.cxx, self.cc = family, cxx, cc
        self.launcher, self.c_launcher = launcher, c_launcher
        self.flags, self.c_flags = list(flags), list(c_flags)

    def variables(self, path=str):
        """Return the CMake variables of the compiler, with `path` applied to the programs."""
        variables = {}
        for language, compiler, launcher, flags in (("C", self.cc, self.c_launcher, self.c_flags),
                                                    ("CXX", self.cxx, self.launcher, self.flags)):
            if compiler:
                variables["CMAKE_%s_COMPILER" % language] = path(compiler)
            if launcher:
                variables["CMAKE_%s_COMPILER_LAUNCHER" % language] = path(launcher)
            if flags:
                # CFLAGS and CXXFLAGS, which this variable would hide, come first
                environment = os.environ.get("CFLAGS" if language == "C" else "CXXFLAGS", "")
                quoted = ['"%s"' % flag if " " in flag else flag for flag in flags]
                variables["CMAKE_%s_FLAGS" % language] = " ".join(environment.split() + quoted)
        return variables


def program_files():
    return [Path(os.environ[name]) for name in ("ProgramFiles", "ProgramFiles(x86)")
            if os.environ.get(name)]


#
# Visual Studio
#

def find_visual_studio():
    """Return the directory of the newest Visual Studio with the C++ tools, or None."""
    component = "Microsoft.VisualStudio.Component.VC.Tools." + ("ARM64" if ARCH == "arm64" else "x86.x64")
    for root in program_files():
        vswhere = root / "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
        if vswhere.exists():
            status, output = core.output_of([str(vswhere), "-latest", "-products", "*", "-requires",
                                             component, "-property", "installationPath", "-utf8"],
                                            encoding="utf-8")
            lines = output.strip().splitlines()
            if status == 0 and lines:
                return Path(lines[0].strip())
    return None


def parse_environment(output):
    """Return the variables of the output of the `set` command of cmd."""
    variables = {}
    for line in output.splitlines():
        name, equals, value = line.partition("=")
        if equals and name:
            variables[name.upper()] = value
    return variables


def unique(entries):
    """Return a list of directories of Windows without empty and repeated entries."""
    found = {}
    for entry in entries.split(";"):
        if entry:
            found.setdefault(entry.lower(), entry)
    return list(found.values())


def changes_of(before, after, studio):
    """Return the variables a preset needs so that it works outside a developer prompt."""
    changes = {name: ";".join(unique(after[name])) for name in ("INCLUDE", "LIB", "LIBPATH")
               if after.get(name)}
    old = {entry.lower() for entry in unique(before.get("PATH", ""))}
    studio = str(studio).lower()
    # In a developer prompt, the directories of the toolchain are in the PATH already
    added = [entry for entry in unique(after.get("PATH", ""))
             if entry.lower() not in old or entry.lower().startswith(studio)
             or "\\windows kits\\" in entry.lower()]
    if added:
        changes["PATH"] = ";".join(added) + ";$penv{PATH}"
    return changes


# The changes of each Visual Studio already loaded
LOADED = {}


def load_vcvars(studio):
    """Add the environment of vcvarsall.bat to this process, once, and return the changes."""
    if studio in LOADED:
        return LOADED[studio]
    script = studio / "VC" / "Auxiliary" / "Build" / "vcvarsall.bat"
    architecture = "arm64" if ARCH == "arm64" else "x64"
    # A string, because cmd does not follow the quoting rules of list2cmdline.
    # With /u, `set` writes UTF-16, so that no accent is lost
    command = 'cmd /u /d /s /c "call "%s" %s >nul && set"' % (script, architecture)
    before = {name.upper(): value for name, value in os.environ.items()}
    status, output = core.output_of(command, encoding="utf-16-le")
    after = parse_environment(output)
    if status != 0 or "INCLUDE" not in after:
        raise Failure(STEP, "cannot load the environment of Visual Studio",
                      "repair Visual Studio with its installer, or run the script in its developer "
                      "prompt", command, output.splitlines()[-core.TAIL:])
    os.environ.update({name: value for name, value in after.items() if before.get(name) != value})
    LOADED[studio] = changes_of(before, after, studio)
    return LOADED[studio]


#
# Compiler
#

def program_of(name, option):
    path = shutil.which(name)
    if not path:
        raise Failure(STEP, "the compiler %r of %s does not exist" % (name, option),
                      "give the name or the path of an installed compiler, or leave %s out" % option)
    return os.path.abspath(path)


def resolve(value, option):
    """Return (compiler, launcher, flags) of a value such as `ccache g++ -m32`."""
    try:
        words = [value] if os.path.exists(value) else \
            [word.strip('"') for word in shlex.split(value, posix=SYSTEM != "windows")]
    except ValueError as error:
        raise Failure(STEP, "cannot read %r of %s: %s" % (value, option, error),
                      "fix the quotes of %s" % option)
    launcher = None
    if len(words) > 1 and Path(words[0]).stem.lower() in LAUNCHERS:
        launcher, words = program_of(words[0], option), words[1:]
        if words[0].startswith("-") or "=" in words[0]:
            raise Failure(STEP, "there is no compiler after the launcher in %r of %s" % (value, option),
                          "give the compiler right after the launcher, as in `ccache g++`")
    return program_of(words[0], option), launcher, words[1:]


def family_of(cxx):
    name = os.path.basename(cxx).lower()
    if name in ("cl", "cl.exe"):
        return "msvc"
    status, output = core.output_of([cxx, "--version"])
    if status != 0:
        raise Failure(STEP, "the C++ compiler %s does not run" % cxx,
                      "pick another compiler with --cxx", [cxx, "--version"], output.splitlines()[-5:])
    if name.startswith("clang-cl"):
        return "clang-cl"
    return "clang" if "clang" in output.lower() else "gcc"


def sibling_c_compiler(cxx):
    """Return the C compiler next to a C++ compiler, such as gcc-13 for g++-13."""
    path = Path(cxx)
    for old, new in (("clang++", "clang"), ("g++", "gcc"), ("c++", "cc")):
        if old in path.name:
            candidate = path.with_name(path.name.replace(old, new))
            return str(candidate) if candidate.exists() else None
    return cxx if path.name.lower() in ("cl.exe", "clang-cl.exe") else None


def macos_developer_tools():
    # /usr/bin/c++ exists without the developer tools and only offers to install them
    status, _ = core.output_of(["xcode-select", "-p"])
    return status == 0


def in_strawberry(path):
    """Whether `path` is inside the compiler directory of Strawberry Perl."""
    return "/strawberry/c/" in path.replace("\\", "/").lower() + "/"


def find_compiler(options):
    """Return (compiler or None, environment a preset needs)."""
    cxx_value = options.cxx or os.environ.get("CXX", "").strip()
    cc_value = options.cc or os.environ.get("CC", "").strip()
    environment = {}
    if SYSTEM == "windows":
        studio = find_visual_studio()
        if studio:
            environment = load_vcvars(studio)
    cc, c_launcher, c_flags = \
        resolve(cc_value, "--cc" if options.cc else "CC") if cc_value else (None, None, [])
    launcher, flags = None, []
    if cxx_value:
        cxx, launcher, flags = resolve(cxx_value, "--cxx" if options.cxx else "CXX")
    else:
        names = ["cl", "g++", "clang++"] if SYSTEM == "windows" else ["c++", "g++", "clang++"]
        # The g++ that comes with Strawberry Perl is not there to build libraries
        path = os.pathsep.join(entry for entry in os.environ.get("PATH", "").split(os.pathsep)
                               if not in_strawberry(entry))
        cxx = next(filter(None, (shutil.which(name, path=path) for name in names)), None)
        if cxx and SYSTEM == "macos" and cxx.startswith("/usr/bin/") and not macos_developer_tools():
            cxx = None
    if not cxx:
        return None, environment
    if not cc:
        # The C compiler next to the C++ one gets its launcher and its flags
        cc = sibling_c_compiler(cxx)
        c_launcher = launcher
        c_flags = [flag for flag in flags if not flag.startswith(("-std=", "-stdlib="))]
    compiler = Compiler(family_of(cxx), cxx, cc, launcher, c_launcher, flags, c_flags)
    return compiler, environment


#
# CMake, Ninja and Gnuplot
#

def cmake_version(cmake):
    status, output = core.output_of([cmake, "--version"])
    match = re.search(r"version (\d+)\.(\d+)", output)
    return (int(match[1]), int(match[2])) if status == 0 and match else None


def release_of(recipes, name):
    return recipes["tools"][name]["releases"].get("%s-%s" % (SYSTEM, ARCH))


def downloaded(recipes, name, fetch):
    """Return the program of the official release of `name`, downloading it when `fetch` is set."""
    release = release_of(recipes, name)
    if not release:
        raise Failure(STEP, "there is no official %s release for %s %s" % (name, SYSTEM, ARCH),
                      "install %s yourself and run the script again" % name)
    directory = core.THIRD_PARTY / "tools" / ("%s-%s" % (name, recipes["tools"][name]["version"]))
    program = directory / release["program"]
    if fetch and not (directory / core.EXTRACTED).exists():
        archive = core.download(release["url"], release["sha256"], STEP)
        core.extract(archive, directory, STEP)
        program.chmod(0o755)
    return str(program)


def find_cmake(recipes):
    """Return the path of a CMake new enough, or None."""
    candidates = [shutil.which("cmake")]
    if SYSTEM == "windows":
        candidates += [str(root / "CMake" / "bin" / "cmake.exe") for root in program_files()]
    release = release_of(recipes, "cmake")
    if release:
        directory = core.THIRD_PARTY / "tools" / ("cmake-" + recipes["tools"]["cmake"]["version"])
        # Only an extraction that is complete
        if (directory / core.EXTRACTED).exists():
            candidates.append(downloaded(recipes, "cmake", False))
    for cmake in filter(None, candidates):
        if os.path.exists(cmake):
            version = cmake_version(cmake)
            if version and version >= CMAKE_MINIMUM:
                return cmake
    return None


def find_gnuplot():
    found = shutil.which("gnuplot")
    if not found and SYSTEM == "windows":
        paths = [root / "gnuplot" / "bin" / "gnuplot.exe" for root in program_files()]
        found = next((str(path) for path in paths if path.exists()), None)
    return found


#
# Package managers
#

def find_manager():
    own = MANAGERS[SYSTEM]
    others = [name for names in MANAGERS.values() for name in names if name not in own]
    return next((name for name in own + others if shutil.which(name)), None)


def as_root(command):
    """Return `command` with sudo when the user is not root."""
    if not hasattr(os, "geteuid") or os.geteuid() == 0:
        return command
    # With no terminal, sudo must fail rather than wait for a password
    return ["sudo"] + ([] if core.interactive() else ["-n"]) + command


def install_commands(manager, missing):
    """Return (commands with the tools of each, tools no command installs)."""
    commands = []
    packages = {tool: PACKAGES.get(manager, {}).get(tool) for tool in missing}
    if SYSTEM == "macos" and "compiler" in missing:
        commands.append((["xcode-select", "--install"], ["compiler"]))
        packages.pop("compiler")
    left = [tool for tool, names in packages.items() if not names]
    packages = {tool: names for tool, names in packages.items() if names}
    if not packages:
        return commands, left
    if manager == "winget":
        for tool, names in packages.items():
            override = ["--override", VS_WORKLOAD] if tool == "compiler" else []
            commands.append((["winget", "install", "-e", "--id", names[0],
                              "--accept-source-agreements", "--accept-package-agreements"] + override,
                             [tool]))
        return commands, left
    if manager == "apt-get":
        commands.append((as_root(["apt-get", "update"]), []))
    prefix = {"apt-get": ["apt-get", "install", "-y"], "dnf": ["dnf", "install", "-y"],
              "pacman": ["pacman", "-Syu", "--needed", "--noconfirm"], "brew": ["brew", "install"]}[manager]
    # Gnuplot on its own, because the build does not stop for it
    groups = [[tool for tool in packages if tool != "gnuplot"],
              [tool for tool in packages if tool == "gnuplot"]]
    for group in filter(None, groups):
        command = prefix + list(dict.fromkeys(name for tool in group for name in packages[tool]))
        commands.append((command if manager == "brew" else as_root(command), group))
    return commands, left


def install_missing(missing, options):
    """Install the missing tools with the package manager, after one question."""
    commands, left = install_commands(find_manager(), missing)
    if "gnuplot" in left and SYSTEM == "macos":
        say("Gnuplot comes from Homebrew. Install Homebrew from https://brew.sh, then run "
            "`brew install gnuplot`.")
    if not commands:
        return
    say("Missing tools: %s. These commands install them:" % ", ".join(missing),
        *["  " + core.text_of(command) for command, _ in commands])
    if not (options.yes or options.dry_run):
        if not core.interactive():
            raise Failure(STEP, "missing: %s. There is no terminal to ask before installing them"
                          % ", ".join(missing),
                          "run the script with --yes, or run the commands above and then the script")
        if not core.confirm("Run them?"):
            return
    for command, installed in commands:
        try:
            core.run(command, STEP, "install %s yourself: %s" % (", ".join(installed) or "the tools",
                                                                 core.PAGE), options.dry_run)
        except Failure as failure:
            # The tools are checked again afterwards, so the run goes on
            say(failure.text("Warning: this command failed, and the run goes on"), "")
    if ["xcode-select", "--install"] in [command for command, _ in commands] and not options.dry_run:
        raise Failure(STEP, "the developer tools of macOS are installed by their own window",
                      "finish the installation in that window, then run the script again")


#
# All tools
#

class Tools:
    def __init__(self):
        self.compiler = None
        self.environment = {}
        self.cmake = None
        self.ninja = None
        self.gnuplot = None


def report(tools):
    compiler = tools.compiler
    say("  C++ compiler  " + ("%s (%s)" % (compiler.cxx, compiler.family) if compiler else "missing"),
        "  CMake         " + (tools.cmake or "missing, or older than %d.%d" % CMAKE_MINIMUM),
        "  Gnuplot       " + (tools.gnuplot or "missing"))


def check(options, recipes):
    """Find the tools, install or download the missing ones, and return them."""
    core.title("Tools")
    tools = Tools()

    def look():
        tools.compiler, tools.environment = find_compiler(options)
        tools.cmake = find_cmake(recipes)
        tools.gnuplot = find_gnuplot()

    def missing():
        names = []
        if not tools.compiler:
            names.append("compiler")
        elif SYSTEM != "windows" and not (shutil.which("make") or shutil.which("ninja")):
            names.append("make")
        # A CMake that is too old is replaced by a download, not by the package manager
        if not tools.cmake and not shutil.which("cmake"):
            names.append("cmake")
        if not tools.gnuplot:
            names.append("gnuplot")
        return names

    look()
    report(tools)
    wanted = missing()
    # CMake alone can be downloaded, so it needs no system package and no question
    if wanted and (wanted != ["cmake"] or core.interactive() or options.yes or options.dry_run):
        install_missing(wanted, options)
        if not options.dry_run:
            look()

    if not tools.compiler and not options.dry_run:
        raise Failure(STEP, "there is no C++ compiler",
                      "install one, open a new terminal and run the script again: %s#dependencies" % core.PAGE)
    if not tools.cmake:
        condition = ("If there is still no CMake %d.%d or later" if options.dry_run else
                     "There is no CMake %d.%d or later") % CMAKE_MINIMUM
        say(condition + ": the official release goes into build/third-party.")
        tools.cmake = downloaded(recipes, "cmake", not options.dry_run)
    if SYSTEM == "windows" or not (shutil.which("make") or options.dry_run):
        tools.ninja = shutil.which("ninja")
        if not tools.ninja:
            say("Ninja is missing: the official release goes into build/third-party.")
            tools.ninja = downloaded(recipes, "ninja", not options.dry_run)
    if tools.gnuplot and SYSTEM == "windows":
        os.environ["PATH"] += os.pathsep + os.path.dirname(tools.gnuplot)
    return tools
