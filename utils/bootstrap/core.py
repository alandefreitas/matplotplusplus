#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Options, prompts, processes, downloads and the platform."""

import argparse
import collections
import hashlib
import http.client
import locale
import os
import platform
import shlex
import shutil
import subprocess
import sys
import tarfile
import time
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
THIRD_PARTY = ROOT / "build" / "third-party"
PAGE = "https://alandefreitas.github.io/matplotplusplus/user/getting-started/installation/"

SYSTEM = "windows" if sys.platform == "win32" else "macos" if sys.platform == "darwin" else "linux"
MACHINE = platform.machine().lower()
# Other machines keep their name, and no official release matches it
ARCH = {"x86_64": "x86_64", "amd64": "x86_64", "arm64": "arm64", "aarch64": "arm64"}.get(MACHINE, MACHINE)
EXE = ".exe" if SYSTEM == "windows" else ""

# File of an extracted archive that is complete
EXTRACTED = ".extracted"
# Lines of output a failure repeats
TAIL = 25


class Failure(Exception):
    """The one message that ends a run that failed."""

    def __init__(self, step, problem, advice, command=None, output=()):
        super().__init__(problem)
        self.step, self.advice = step, advice
        self.command, self.output = command, list(output)

    def __str__(self):
        return self.text("bootstrap failed")

    def text(self, heading):
        lines = ["", heading, "  Step:    " + self.step, "  Problem: " + self.args[0]]
        if self.command:
            lines.append("  Command: " + text_of(self.command))
        if self.output:
            lines.append("  Last lines of the output:")
            lines += ["    " + line for line in self.output]
        lines.append("  Next:    " + self.advice)
        return "\n".join(lines)


def parse_options(argv=None):
    parser = argparse.ArgumentParser(
        prog="bootstrap.py",
        description="Install the dependencies of Matplot++, then build and install the library. "
                    "The script checks the tools and installs the missing ones, gets the image "
                    "libraries, writes CMakeUserPresets.json, configures, builds and installs.",
        epilog="Downloads go to build/third-party. The variables CC, CXX, CMAKE_PREFIX_PATH and "
               "CMAKE_BUILD_PARALLEL_LEVEL are honored.")
    parser.add_argument("--yes", action="store_true",
                        help="ask nothing: install the missing tools with the package manager, and the "
                             "library into the system directory, or into a user directory when the "
                             "system one is not writable")
    parser.add_argument("--dry-run", action="store_true",
                        help="print the commands and the preset, and change nothing")
    parser.add_argument("--build-type", default="Release",
                        choices=["Debug", "Release", "RelWithDebInfo", "MinSizeRel"],
                        help="CMake build type (default: %(default)s)")
    parser.add_argument("--prefix", metavar="DIR",
                        help="install directory (default: a question, with the system directory as "
                             "the default answer)")
    parser.add_argument("--cc", metavar="COMPILER",
                        help="C compiler (default: CC, or the one next to the C++ compiler)")
    parser.add_argument("--cxx", metavar="COMPILER",
                        help="C++ compiler (default: CXX, Visual Studio on Windows, or c++)")
    parser.add_argument("--skip-build", action="store_true",
                        help="stop after the dependencies and the preset, for contributors")
    parser.add_argument("--tests", action="store_true",
                        help="also build and run the tests")
    return parser.parse_args(argv)


def interactive():
    return sys.stdin is not None and sys.stdin.isatty()


def confirm(text):
    """Ask a yes or no question whose default answer is yes."""
    try:
        answer = input(text + " [Y/n] ")
    except EOFError:
        return False
    return answer.strip().lower() in ("", "y", "yes")


def say(*lines):
    print(*lines, sep="\n", flush=True)


def title(text):
    say("", "== " + text)


def text_of(command):
    """Return the text of a command, given as a list or as the line that cmd gets."""
    if isinstance(command, str):
        return command
    command = [str(part) for part in command]
    if SYSTEM == "windows":
        return subprocess.list2cmdline(command)
    return " ".join(shlex.quote(part) for part in command)


def output_of(command, encoding=None):
    """Return (exit status, output) of a quiet command; the status is None when it cannot run.

    With `encoding`, the output is only the standard one, decoded with it, and
    the error output follows when the command fails.
    """
    try:
        done = subprocess.run(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE if encoding else subprocess.STDOUT)
    except OSError as error:
        return None, str(error)
    default = locale.getpreferredencoding(False)
    output = done.stdout.decode(encoding or default, "replace")
    if done.returncode and done.stderr:
        output += done.stderr.decode(default, "replace")
    return done.returncode, output.replace("\r\n", "\n")


def run(command, step, advice, dry_run=False):
    """Print and run a command, showing its output, and raise Failure when it fails."""
    command = [str(part) for part in command]
    say("$ " + text_of(command))
    if dry_run:
        return
    tail = collections.deque(maxlen=TAIL)
    try:
        process = subprocess.Popen(command, cwd=str(ROOT), stdin=subprocess.DEVNULL,
                                   stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                   universal_newlines=True, errors="replace")
    except OSError as error:
        raise Failure(step, str(error), advice, command)
    with process:
        for line in process.stdout:
            sys.stdout.write(line)
            sys.stdout.flush()
            tail.append(line.rstrip())
    if process.returncode:
        raise Failure(step, "the command ended with status %d" % process.returncode, advice,
                      command, tail)


def jobs():
    return os.environ.get("CMAKE_BUILD_PARALLEL_LEVEL") or str(os.cpu_count() or 4)


def writable(directory):
    """Whether files can be created in `directory`, or in the first parent that exists."""
    existing = next((path for path in (directory, *directory.parents) if path.exists()), None)
    if existing is None or not existing.is_dir():
        return False
    if SYSTEM != "windows":
        return os.access(str(existing), os.W_OK | os.X_OK)
    # os.access does not see the protection of Program Files
    probe = existing / (".matplot-write-%d" % os.getpid())
    try:
        probe.touch()
        probe.unlink()
    except OSError:
        return False
    return True


def sha256_of(path):
    digest = hashlib.sha256()
    with open(str(path), "rb") as file:
        for block in iter(lambda: file.read(1 << 20), b""):
            digest.update(block)
    return digest.hexdigest()


def download(url, sha256, step):
    """Return the file of `url` in build/third-party/downloads, with its checksum verified."""
    target = THIRD_PARTY / "downloads" / url.rsplit("/", 1)[1]
    if target.exists() and sha256_of(target) == sha256:
        return target
    say("Downloading " + url)
    target.parent.mkdir(parents=True, exist_ok=True)
    partial = target.with_name(target.name + ".part")
    advice = ("check the network connection and the proxy variables, or put the file at %s and "
              "run the script again" % target)
    try:
        with urllib.request.urlopen(url, timeout=60) as response, open(str(partial), "wb") as file:
            shutil.copyfileobj(response, file)
    except (OSError, http.client.HTTPException) as error:
        # The Python of python.org on macOS has no certificates until they are installed
        curl = shutil.which("curl")
        command = [curl, "-fsSL", "--connect-timeout", "30", "-o", str(partial), url]
        status, output = output_of(command) if curl else (None, "")
        if status != 0:
            raise Failure(step, "cannot download %s: %s" % (url, error), advice,
                          command if curl else None, output.splitlines()[-TAIL:])
    actual = sha256_of(partial)
    if actual != sha256:
        partial.unlink()
        raise Failure(step, "wrong checksum for %s\n           expected %s\n           received %s"
                      % (url, sha256, actual),
                      "run the script again. If the checksum stays wrong, the file at this address "
                      "changed: do not use it, and report it")
    partial.replace(target)
    return target


def extract(archive, destination, step):
    """Extract `archive`, whose checksum is verified, into `destination`, once.

    The directory gets its name only when it is complete.
    """
    if (destination / EXTRACTED).exists():
        return
    partial = destination.with_name(destination.name + ".partial")
    try:
        if partial.exists():
            shutil.rmtree(str(partial))
        partial.mkdir(parents=True)
        if archive.name.endswith(".zip"):
            with zipfile.ZipFile(str(archive)) as file:
                file.extractall(str(partial))
        else:
            with tarfile.open(str(archive)) as file:
                if hasattr(tarfile, "data_filter"):
                    file.extractall(str(partial), filter="data")
                else:
                    file.extractall(str(partial))
        (partial / EXTRACTED).touch()
        if destination.exists():
            shutil.rmtree(str(destination))
        rename(partial, destination)
    except (OSError, tarfile.TarError, zipfile.BadZipFile) as error:
        raise Failure(step, "cannot extract %s into %s: %s" % (archive, destination, error),
                      "free some disk space, or delete the directory and run the script again")


def rename(source, destination):
    """Rename a directory, trying again while an antivirus of Windows reads its files."""
    for attempt in range(5):
        try:
            source.rename(destination)
            return
        except PermissionError:
            if attempt == 4:
                raise
            time.sleep(attempt + 1)


def forget_configuration(build):
    """Delete the configuration of the build directory `build`, as `cmake --fresh` does."""
    cache = build / "CMakeCache.txt"
    if cache.exists():
        cache.unlink()
    if (build / "CMakeFiles").exists():
        shutil.rmtree(str(build / "CMakeFiles"))
