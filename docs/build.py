#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Build the website, with the API reference, into docs/site.

    python3 docs/build.py
    python3 docs/build.py --serve
    python3 docs/build.py --serve --keep-reference

It needs CMake, a C++ compiler and `pip install -r docs/requirements.txt`.
"""

import argparse
import importlib.util
import os
import shutil
import subprocess
import sys
from pathlib import Path

DOCS = Path(__file__).resolve().parent
sys.path.insert(0, str(DOCS / "mrdocs"))

import mrdocs

REFERENCE = DOCS / "src" / "reference"


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--serve", action="store_true",
                        help="open a preview at http://localhost:8000 that follows your changes to the pages")
    parser.add_argument("--keep-reference", action="store_true",
                        help="use the API reference of the last run, which is faster when no header changed")
    args = parser.parse_args()

    if importlib.util.find_spec("zensical") is None:
        sys.exit("Zensical not found; run: pip install -r docs/requirements.txt")

    if not (args.keep_reference and (REFERENCE / "index.md").exists()):
        print("== API reference", flush=True)
        program = mrdocs.find()
        if REFERENCE.exists():
            # Pages of names that are no longer in the headers
            shutil.rmtree(REFERENCE)
        subprocess.run([program, "--config=%s" % mrdocs.CONFIG, "--log-level=warn"], check=True)

    print("== Website", flush=True)
    # Where docs/mkdocs.yml finds our Markdown extensions
    paths = [str(DOCS / "extensions"), os.environ.get("PYTHONPATH", "")]
    environment = dict(os.environ, PYTHONPATH=os.pathsep.join(filter(None, paths)))
    command = ["serve"] if args.serve else ["build", "--strict", "--clean"]
    return subprocess.run([sys.executable, "-m", "zensical", *command, "--config-file", str(DOCS / "mkdocs.yml")],
                          env=environment).returncode


if __name__ == "__main__":
    try:
        sys.exit(main())
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)
    except KeyboardInterrupt:
        sys.exit(130)
