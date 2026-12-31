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
sys.path[:0] = [str(DOCS), str(DOCS / "mrdocs"), str(DOCS / "extensions")]

import mrdocs
import release_notes

SOURCE = DOCS / "src"
REFERENCE = SOURCE / "reference"
# What MrDocs writes there. Other pages of the folder stay.
GENERATED = ["index.md", "matplot.md", "matplot", "reference.tag.xml"]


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
        # Pages of names that are no longer in the headers
        for path in [REFERENCE / name for name in GENERATED]:
            if path.is_dir():
                shutil.rmtree(path)
            else:
                path.unlink(missing_ok=True)
        subprocess.run([program, "--config=%s" % mrdocs.CONFIG, "--log-level=warn"], check=True)

    print("== Literature, glossary, release notes and contributors", flush=True)
    # They need Zensical, which was checked above. contributors needs the YAML
    # that comes with it
    import contributors
    import glossary
    import literature
    REFERENCE.mkdir(exist_ok=True)
    for module in (literature, glossary, release_notes, contributors):
        module.write_page(SOURCE)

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
