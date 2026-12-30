#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check that the C++ in the guides is included from files that are compiled.

A fenced `cpp`, `c++` or `cxx` block in a page of `PAGES` can only hold
includes of files, such as `--8<-- "tests/documentation/file.cpp:name"`. A
block that is not meant to compile says why in the line right before its fence:
`<!-- not tested: <reason> -->`.

By default it judges the blocks the change touched (see `changed_lines.py`),
so a page that only moved has no new blocks. `--all` judges every block.

    python3 -I utils/lint/check_snippets.py
    python3 -I utils/lint/check_snippets.py --all
"""

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import changed_lines
import sarif
from check_markdown_links import CODE_SPAN

RULE = "code-in-the-pages"

# The guides, and the pages whose sections they include
PAGES = ("docs/src/user/", "docs/src/contributor/", "docs/src/reference/design-rationale/",
         "docs/src/reference/research/")
LANGUAGES = ("cpp", "c++", "cxx")

# A fence can be in a list, a tab, an admonition or a quote
FENCE = re.compile(r"^([ \t>]*)(`{3,}|~{3,})(.*)$")
LANGUAGE = re.compile(r"^\s*(?:\{.*?(?<=[{\s])\.)?([^\s{}]+)")
# What `pymdownx.snippets` expands: `--8<-- "file"`, or `--8<--` alone around a
# list of files, with nothing but indentation before it
INCLUDE = re.compile(r"""^[ \t]*-+8<-+([ \t]+(["']).+\2)?\r?$""")
MARKER = re.compile(r"^[\s>]*<!--\s*not tested\b\s*:?(.*?)-->\s*$")


def language(info):
    """Return the language of a fence: the word after the backticks, or the first class in `{ }`."""
    word = LANGUAGE.match(info)
    return word.group(1).lower() if word else ""


def closing(lines, start, prefix, fence):
    """Return the index of the line that closes a fence, or None if it has none.

    The closing line has the indentation of the opening one, the same character
    at least as many times, and nothing after it. A line indented less than the
    fence ends the search.
    """
    for index in range(start, len(lines)):
        end = FENCE.match(lines[index])
        if end and end.group(1) == prefix and end.group(2).startswith(fence) and not end.group(3).strip():
            return index
        if lines[index].strip(" \t\r>") and not lines[index].startswith(prefix):
            break
    return None


def blocks(text):
    """Yield `(first, last, language, body)` for each fenced block of a page.

    `first` and `last` are the lines of the fences.
    """
    lines = changed_lines.split_lines(text)
    number = 0
    comment = False
    while number < len(lines):
        line = lines[number]
        number += 1
        mark = None if comment else FENCE.match(line)
        end = None
        if mark and not (mark.group(2)[0] == "`" and "`" in mark.group(3)):
            end = closing(lines, number, mark.group(1), mark.group(2))
        if end is None:
            # A fence inside a comment is not on the page
            for token in re.findall(r"<!--|-->", CODE_SPAN.sub("", line)):
                comment = token == "<!--"
            continue
        yield number, end + 1, language(mark.group(3)), lines[number:end]
        number = end + 1


def by_hand(body):
    """Return whether a block has code that is not an include."""
    in_list = False
    for line in body:
        include = INCLUDE.match(line)
        if include:
            if not include.group(1):
                in_list = not in_list
        elif not in_list and line.strip():
            return True
    return False


def is_touched(lines, first, last, touched, removed):
    """Return whether the change touched a block or the line right before it.

    A blank line before the fence counts only after a comment, so that a
    paragraph added above a block does not touch it. Removed text above the
    fence counts only when it ends with the comment of the block.
    """
    above = first - 1
    if above > 1 and not lines[above - 1].strip() and "<!--" not in lines[above - 2]:
        above = first
    if not touched.isdisjoint(range(above, last + 1)) or any(first <= line < last for line in removed):
        return True
    gone = [line for line in removed.get(first - 1, []) if line.strip()]
    return bool(gone and MARKER.match(gone[-1]))


def findings(page, text, touched, removed):
    """Yield `(line, message)` for each bad block of `page`.

    `touched` holds the lines the change added or modified, None for all of
    them, and `removed` is what `Change.removed` returns.
    """
    lines = changed_lines.split_lines(text)
    for first, last, name, body in blocks(text):
        if name not in LANGUAGES or not by_hand(body):
            continue
        marker = MARKER.match(lines[first - 2]) if first > 1 else None
        if touched is not None and not is_touched(lines, first, last, touched, removed):
            continue
        if not marker:
            yield first, ("%s:%d: C++ written by hand; include it from tests/documentation, or write "
                          "<!-- not tested: <reason> --> in the line before the block" % (page, first))
        elif not marker.group(1).strip():
            yield first - 1, "%s:%d: `not tested` needs a reason" % (page, first - 1)


def main(argv=None):
    default_repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", type=Path, default=default_repo,
                        help="repository root (default: the script's repo)")
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the violations to FILE as SARIF")
    changed_lines.add_arguments(parser)
    args = parser.parse_args(argv)
    try:
        change = changed_lines.from_args(args, args.repo)
    except changed_lines.NoBase as error:
        print("%s: %s; use --base REF or --all" % (RULE, error))
        return 1

    if change is None:
        candidates = [path.relative_to(args.repo).as_posix()
                      for folder in PAGES for path in (args.repo / folder).rglob("*.md")]
    else:
        candidates = change.files()
    pages = sorted(path for path in candidates if path.startswith(PAGES) and path.endswith(".md"))
    log = sarif.Log("check_snippets", [RULE])
    for page in pages:
        text = (args.repo / page).read_text(encoding="utf-8")
        touched = None if change is None else change.lines(page)
        removed = {} if change is None else change.removed(page)
        for number, message in findings(page, text, touched, removed):
            print("%s: %s" % (RULE, message))
            log.add(RULE, message, uri=page, start_line=number)
    if args.sarif:
        log.write(args.sarif)
    if log.results:
        return 1
    print("%s: ok (%d files)" % (RULE, len(pages)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
