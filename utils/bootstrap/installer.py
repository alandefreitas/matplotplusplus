#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""The steps of a run, in order."""

import json
import os
import shutil
import sys
from pathlib import Path

from . import core, presets, recipes, tools
from .core import ROOT, SYSTEM, Failure, say


def system_prefix():
    if SYSTEM == "windows":
        return Path(os.environ.get("ProgramFiles", "C:/Program Files")) / "Matplot++"
    return Path("/usr/local")


def user_prefix():
    if SYSTEM == "windows":
        local = os.environ.get("LOCALAPPDATA") or str(Path.home() / "AppData" / "Local")
        return Path(local) / "Programs" / "Matplot++"
    return Path.home() / ".local"


def check_prefix(options):
    """Fail before the build when the directory of --prefix cannot be used."""
    prefix = Path(options.prefix).expanduser().resolve()
    if core.writable(prefix):
        return
    blocked = any(path.exists() and not path.is_dir() for path in (prefix, *prefix.parents))
    # With a terminal, sudo can install into a protected directory
    if blocked or SYSTEM == "windows" or options.yes or not core.interactive():
        raise Failure("Install directory", "cannot write into %s" % prefix,
                      "give a directory you can write to with --prefix" +
                      (", or use a terminal opened as administrator" if SYSTEM == "windows" else ""))


def pick_prefix(options, name):
    """Return the install directory."""
    if options.prefix:
        return Path(options.prefix).expanduser().resolve()
    local = ROOT / "install" / name
    if options.skip_build:
        return local
    system = system_prefix()
    can_write = core.writable(system)
    if options.yes:
        return system if can_write else user_prefix()
    if not core.interactive():
        say("There is no terminal to ask, so the install directory is in the project: %s" % local)
        return local
    core.title("Install directory")
    if SYSTEM == "windows" and not can_write:
        say("%s needs a terminal opened as administrator, so the library goes into %s."
            % (system, user_prefix()))
        return user_prefix()
    say("CMake finds a library in %s with no other setting%s." %
        (system, "" if can_write else ", and installing there asks for your sudo password"),
        "The other choice is %s, inside the project." % local)
    return system if core.confirm("Install into %s?" % system) else local


def prepare(build, compiler):
    """Delete the configuration of `build` when it was made with another compiler."""
    if not compiler:
        return
    record = build / "bootstrap-compiler.json"
    text = json.dumps(compiler.variables(), sort_keys=True)
    if record.exists() and record.read_text() != text:
        say("The compiler of %s changed, so it is configured again from the start." % build)
        core.forget_configuration(build)
    build.mkdir(parents=True, exist_ok=True)
    record.write_text(text)


def install(cmake, build, build_type, prefix, options):
    core.title("Install")
    command = [cmake, "--install", str(build), "--config", build_type, "--prefix", str(prefix)]
    if SYSTEM != "windows" and not core.writable(prefix):
        command = tools.as_root(command)
        if command[0] == "sudo":
            say("%s is protected, so the install command runs with sudo. The build does not." % prefix)
    core.run(command, "Install", "run this command yourself, as a user who can write into %s" % prefix,
             options.dry_run)


def report(prefix, options):
    core.title("Next step")
    say(("Nothing was run. The library would be installed into %s." if options.dry_run else
         "Matplot++ is installed in %s.") % prefix,
        "In your project: find_package(matplot REQUIRED), then link to Matplot++::matplot.",
        "%s#usage" % core.PAGE)
    defaults = [system_prefix()] + ([] if SYSTEM == "windows" else [Path("/usr")])
    if prefix not in defaults:
        say("CMake does not look in this directory by itself. Set matplot_ROOT for your project:")
        if SYSTEM == "windows":
            say('  [Environment]::SetEnvironmentVariable("matplot_ROOT", "%s", "User")'
                % prefix.as_posix())
        else:
            say('  export matplot_ROOT="%s"' % prefix)


def steps(options):
    data = recipes.load()
    if options.prefix:
        check_prefix(options)

    found = tools.check(options, data)
    family = found.compiler.family if found.compiler else \
        {"windows": "msvc", "macos": "clang", "linux": "gcc"}[SYSTEM]
    name = presets.name_of(options.build_type, family)
    prefix = pick_prefix(options, name)

    libraries = recipes.image_libraries(data, found, name, options.build_type, options.dry_run)
    presets.write(presets.make(name, options.build_type, found, libraries, prefix, options.tests),
                  options.dry_run)

    cmake = found.cmake
    build = ROOT / "build" / name
    if not options.dry_run:
        prepare(build, found.compiler)
    if options.skip_build:
        core.title("Next step")
        say("The dependencies and the preset are ready. To configure and build:",
            "  " + core.text_of([cmake, "--preset", name]),
            "  " + core.text_of([cmake, "--build", "--preset", name]))
    else:
        advice = ("read the first error above. If the directory %s comes from an older attempt, "
                  "delete it and run the script again" % build)
        core.title("Configure")
        core.run([cmake, "--preset", name], "Configure", advice, options.dry_run)
        core.title("Build")
        core.run([cmake, "--build", "--preset", name, "--parallel", core.jobs()], "Build", advice,
                 options.dry_run)
        if options.tests:
            core.title("Tests")
            ctest = str(Path(cmake).with_name("ctest" + core.EXE))
            core.run([ctest, "--preset", name], "Tests", "read the failed tests above",
                     options.dry_run)
        install(cmake, build, options.build_type, prefix, options)
        report(prefix, options)

    if core.THIRD_PARTY in Path(cmake).parents:
        say("", "The CMake of this run is %s." % cmake)
    if not (found.gnuplot or options.dry_run):
        say("", "Warning: Gnuplot is missing. The library needs it to draw: see the tab "
                "Gnuplot of %s#dependencies" % core.PAGE)
    elif found.gnuplot and SYSTEM == "windows" and not shutil.which("gnuplot"):
        say("", "Add the directory of Gnuplot to the PATH: " + os.path.dirname(found.gnuplot))


def main(argv=None):
    options = core.parse_options(argv)
    # The output of a compiler can have characters that a redirected output cannot
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(errors="replace")
    try:
        steps(options)
    except Failure as failure:
        say(str(failure))
        return 1
    except OSError as error:
        say(str(Failure("File system", str(error), "fix the file or directory above and run the "
                                                    "script again")))
        return 1
    except KeyboardInterrupt:
        say("", "Interrupted.")
        return 130
    return 0
