#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""CMakeUserPresets.json: the preset of this run, merged with the ones already there."""

import hashlib
import json
from pathlib import Path

from . import core, recipes
from .core import ROOT, Failure, say

FILE = ROOT / "CMakeUserPresets.json"
# Field of a preset that keeps the hash of the text the script wrote
VENDOR = "matplotplusplus/bootstrap"
KINDS = ("configurePresets", "buildPresets", "testPresets")


def name_of(build_type, family):
    return "%s-%s-%s" % (build_type.lower(), core.SYSTEM, family)


def portable(path):
    """Return `path` with forward slashes, relative to the source directory when inside it."""
    path = Path(path)
    try:
        return "${sourceDir}/" + path.relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def make(name, build_type, tools, libraries, install, tests):
    """Return the presets of this run, by kind."""
    variables = {
        "CMAKE_BUILD_TYPE": build_type,
        # The library is installed, and a project cannot link a sanitized one
        "MATPLOTPP_BUILD_WITH_SANITIZERS": "OFF",
        # Empty for the libraries of the system, which replaces an older value
        "MATPLOTPP_IMAGE_LIBRARIES_DIR": portable(libraries) if libraries else "",
    }
    if tools.compiler:
        variables.update(tools.compiler.variables(portable))
    if tests:
        variables["MATPLOTPP_BUILD_TESTS"] = "ON"
    variables.update(recipes.ignored(tools.compiler))
    configure = {
        "name": name,
        "displayName": name,
        "description": "Written by bootstrap.py",
        "inherits": "dist",
        "installDir": portable(install),
        "cacheVariables": variables,
    }
    if tools.ninja:
        configure["generator"] = "Ninja"
        variables["CMAKE_MAKE_PROGRAM"] = portable(tools.ninja)
    if tools.environment:
        configure["environment"] = tools.environment
    build = {"name": name, "configurePreset": name, "configuration": build_type}
    test = {"name": name, "configurePreset": name, "configuration": build_type,
            "output": {"outputOnFailure": True}}
    return {"configurePresets": configure, "buildPresets": build, "testPresets": test}


def hash_of(preset):
    content = {key: value for key, value in preset.items() if key != "vendor"}
    return hashlib.sha256(json.dumps(content, sort_keys=True).encode()).hexdigest()


def merge(document, presets):
    """Put `presets` into `document`, and return the messages about presets that were kept."""
    messages = []
    for kind in KINDS:
        new = dict(presets[kind])
        new["vendor"] = {VENDOR: {"hash": hash_of(new)}}
        entries = document.setdefault(kind, [])
        names = [entry.get("name") for entry in entries]
        if new["name"] not in names:
            entries.append(new)
            continue
        index = names.index(new["name"])
        old = entries[index]
        written = old.get("vendor", {}).get(VENDOR, {}).get("hash")
        if written != hash_of(old) and hash_of(old) != hash_of(new):
            number = 1
            while "%s-saved-%d" % (new["name"], number) in names:
                number += 1
            saved = dict(old, name="%s-saved-%d" % (new["name"], number))
            saved.pop("vendor", None)
            if "displayName" in saved:
                saved["displayName"] = saved["name"]
            entries.append(saved)
            messages.append("The entry %s of %s had changes of yours. They are kept in the entry %s."
                            % (new["name"], kind, saved["name"]))
        entries[index] = new
    return messages


def write(presets, dry_run):
    core.title("Presets")
    document = {"version": 3, "cmakeMinimumRequired": {"major": 3, "minor": 21, "patch": 0}}
    if FILE.exists():
        try:
            document = json.loads(FILE.read_text(encoding="utf-8-sig"))
            if not isinstance(document, dict):
                raise ValueError("the file does not hold an object")
        except (OSError, ValueError) as error:
            raise Failure("Presets", "cannot read %s: %s" % (FILE, error),
                          "fix the file, or move it away, and run the script again")
        document["version"] = max(3, document.get("version", 3))
    messages = merge(document, presets)
    name = presets["configurePresets"]["name"]
    if dry_run:
        say("The preset %s of %s would be:" % (name, FILE),
            json.dumps(presets["configurePresets"], indent=2))
    else:
        try:
            FILE.write_text(json.dumps(document, indent=2) + "\n", encoding="utf-8")
        except OSError as error:
            raise Failure("Presets", "cannot write %s: %s" % (FILE, error),
                          "make the file writable and run the script again")
        say("The preset %s is in %s." % (name, FILE))
    if messages:
        say(*messages)
