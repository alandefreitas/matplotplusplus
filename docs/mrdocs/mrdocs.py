#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""The release of MrDocs that this project uses."""

import hashlib
import os
import platform
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import zipfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
CONFIG = REPO / "docs" / "mrdocs.yml"
# The templates and rules in docs/mrdocs are written for this release. Update them together.
VERSION = "2026.11.10"
URL = "https://github.com/cppalliance/mrdocs/releases/download/" + VERSION
# The file for each system, and its SHA-256
FILES = {
    "Darwin": ("MrDocs-%s-Darwin.tar.xz" % VERSION,
               "43531f3071be4291c54e8fe0658fd9daafd2079c75584c4af76854d1df28a4b5"),
    "Linux": ("MrDocs-%s-Linux.tar.xz" % VERSION,
              "c7e24b9986ec27740582a01b8ca6f86efcda105d0eaedb5faf10d9acf563ef14"),
    "Windows": ("MrDocs-%s-win64.zip" % VERSION,
                "e1d4e2c492dfbc871cefbb2d6cf29768738c90ff6a95618662f6ed091119266b"),
}


def _release(program):
    """Return the release of a MrDocs program, or "" when it does not say it."""
    output = subprocess.run([program, "--version"], capture_output=True, text=True).stdout
    release = re.search(r"^Release: (.*)$", output, re.MULTILINE)
    return release[1].strip() if release else ""


def _download(directory):
    """Download the release into `directory`, after checking its SHA-256."""
    if platform.system() not in FILES:
        sys.exit("MrDocs has no download for %s; set MRDOCS to the program" % platform.system())
    name, digest = FILES[platform.system()]
    print("Downloading %s" % name, flush=True)
    directory.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=directory.parent) as temp:
        archive = Path(temp) / name
        with urllib.request.urlopen("%s/%s" % (URL, name)) as source, archive.open("wb") as target:
            shutil.copyfileobj(source, target)
        if hashlib.sha256(archive.read_bytes()).hexdigest() != digest:
            sys.exit("%s does not have the expected SHA-256" % name)
        files = Path(temp) / "files"
        if name.endswith(".zip"):
            with zipfile.ZipFile(str(archive)) as opened:
                opened.extractall(str(files))
        else:
            with tarfile.open(str(archive)) as opened:
                # The filter of the paths of the archive is only known to the
                # Python versions that have it
                if hasattr(tarfile, "data_filter"):
                    opened.extractall(str(files), filter="data")
                else:
                    opened.extractall(str(files))
        files.rename(directory)


def find():
    """Return the path of the MrDocs program, and download it when it is missing.

    The environment variable MRDOCS can name a copy that is already installed.
    """
    program = os.environ.get("MRDOCS") or shutil.which("mrdocs")
    if program and _release(program) == VERSION:
        return program
    if os.environ.get("MRDOCS"):
        sys.exit("%s is not MrDocs %s, which this project uses" % (program, VERSION))
    directory = REPO / "build" / "mrdocs" / VERSION
    if not directory.exists():
        _download(directory)
    name = "mrdocs.exe" if platform.system() == "Windows" else "mrdocs"
    return str(next(directory.glob("**/bin/" + name)))
