#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check that every example of the gallery has a page in the gallery.

The examples are the .cpp files in examples/gallery/. The page of an example is
the Markdown file in docs/src/gallery/ that includes its code with `--8<--`. An
example that is not for the gallery goes in another directory of examples/. The
check of the links already fails when a page includes a file that does not exist.

It compares whole files, so `lint.py` runs it only when the change touched an
example or a page of the gallery.

    python3 -I utils/lint/check_gallery.py
"""

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import changed_lines
import sarif

RULE = "gallery"
EXAMPLES = "examples/gallery/"
PAGES = "docs/src/gallery/"

# `--8<-- "examples/gallery/line_plot/plot/plot_1.cpp"`
INCLUDE = re.compile(r"^\s*--8<--\s+[\"']([^\"']+)[\"']", re.MULTILINE)


def files(repo, directory, suffix):
    """Return the files in `directory` that end in `suffix` and that git does not ignore."""
    out = changed_lines.git(repo, "ls-files", "-z", "--cached", "--others",
                            "--exclude-standard", "--", directory) or ""
    return sorted({path for path in out.split("\0")
                   if path.endswith(suffix) and (repo / path).exists()})


def main(argv=None):
    default_repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", type=Path, default=default_repo,
                        help="repository root (default: the script's repo)")
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the violations to FILE as SARIF")
    args = parser.parse_args(argv)

    shown = set()
    for page in files(args.repo, PAGES, ".md"):
        shown.update(INCLUDE.findall((args.repo / page).read_text(encoding="utf-8")))
    examples = files(args.repo, EXAMPLES, ".cpp")
    log = sarif.Log("check_gallery", [RULE])
    for example in examples:
        if example not in shown:
            message = "%s has no page in %s; add one, or move the example out of %s if it is " \
                      "not for the gallery" % (example, PAGES, EXAMPLES)
            print("%s: %s" % (RULE, message))
            log.add(RULE, message, uri=example, start_line=1)
    if args.sarif:
        log.write(args.sarif)
    if log.results:
        return 1
    print("%s: ok (%d examples)" % (RULE, len(examples)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
