#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check that every page of the website is in the menu.

The menu is the `nav` list in docs/mkdocs.yml. A page that is left out on purpose
goes in the `not_in_nav` list of the same file. The build does not report a page
that is in neither list, and readers have no way to find it. The build already
fails when the menu names a page that does not exist.

It compares whole files, so `lint.py` runs it only when the change touched a page
or docs/mkdocs.yml.

    python3 -I utils/lint/check_menu.py
"""

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import changed_lines
import sarif

RULE = "menu"
CONFIG = "docs/mkdocs.yml"
PAGES = "docs/src/"

KEY = re.compile(r"^(\w+):")
# `- Title: page.md` or `- page.md` in the menu
MENU_PAGE = re.compile(r"^\s*-\s+(?:.*:\s+)?[\"']?([^\s\"']+\.md)[\"']?\s*$")
# `/page.md` in the list of pages left out
LEFT_OUT_PAGE = re.compile(r"^\s+/?(\S+\.md)\s*$")


def listed_pages(config):
    """Return the pages in the `nav` and `not_in_nav` lists of the text `config`."""
    patterns = {"nav": MENU_PAGE, "not_in_nav": LEFT_OUT_PAGE}
    pages = set()
    pattern = None
    for line in config.splitlines():
        key = KEY.match(line)
        if key:
            pattern = patterns.get(key.group(1))
        match = pattern and pattern.match(line)
        if match:
            pages.add(match.group(1))
    return pages


def main(argv=None):
    default_repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", type=Path, default=default_repo,
                        help="repository root (default: the script's repo)")
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the violations to FILE as SARIF")
    args = parser.parse_args(argv)

    listed = listed_pages((args.repo / CONFIG).read_text(encoding="utf-8"))
    out = changed_lines.git(args.repo, "ls-files", "-z", "--cached", "--others",
                            "--exclude-standard", "--", PAGES) or ""
    pages = sorted({path for path in out.split("\0")
                    if path.endswith(".md") and (args.repo / path).exists()})
    log = sarif.Log("check_menu", [RULE])
    for page in pages:
        if page[len(PAGES):] not in listed:
            message = "%s is not in the menu; add it to `nav` in %s, or to `not_in_nav` to leave it out" \
                      % (page, CONFIG)
            print("%s: %s" % (RULE, message))
            log.add(RULE, message, uri=page, start_line=1)
    if args.sarif:
        log.write(args.sarif)
    if log.results:
        return 1
    print("%s: ok (%d pages)" % (RULE, len(pages)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
