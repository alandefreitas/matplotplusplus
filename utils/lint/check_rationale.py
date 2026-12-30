#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check the pages of design rationale in docs/src/reference/design-rationale.

Each page has three parts, in this order, none of them empty: the decision and
its reasons, in free sections, then `## For contributors` and `## For users`,
which ends the page. What was studied before the decision goes to
docs/src/reference/research. The last two parts have a snippet section,
`contributors` and `users`, which:

- holds all the text of its part, so only the heading is outside its marks;
- has no relative link, because other pages include it;
- is included by at least one page of the Contributor Guide or of the User Guide.

The part for contributors also has a line `**Checked by:**` that says what checks
the rule. Every page is linked by the index.md of its folder. HTML comments,
other than the marks, do not count.

It compares whole files, so `lint.py` runs it only when the change touched a
page.

    python3 -I utils/lint/check_rationale.py
"""

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import changed_lines
import check_markdown_links
import sarif

RULE = "rationale"
PAGES = "docs/src/"
FOLDER = PAGES + "reference/design-rationale/"
INDEX = FOLDER + "index.md"
# Each part after the decision and its reasons: its heading, its section, and the guide that includes it
PARTS = (
    ("For contributors", "contributors", PAGES + "contributor/"),
    ("For users", "users", PAGES + "user/"),
)

HEADING = re.compile(r"^(#{1,6})\s+(.*?)\s*(?:\{[^}]*\})?\s*#*$")
MARK = re.compile(r"-+8<-+\s+\[(start|end):([\w-]+)\]")
CHECKED_BY = re.compile(r"^\*\*Checked by:\*\*\s*\S")
# A comment that is only a mark of a snippet section
MARK_COMMENT = re.compile(r"<!--\s*" + MARK.pattern + r"\s*-->")


def prose(text):
    """Return the lines of a page, and whether each one is in a code block.

    Each item is `(line, is_code)`. Comments other than the marks are blanked,
    keeping the line count.
    """
    def blank(match):
        comment = match.group(0)
        return comment if MARK_COMMENT.fullmatch(comment) else "\n" * comment.count("\n")

    text = check_markdown_links.COMMENT.sub(blank, text)
    return list(check_markdown_links.code_lines(text.split("\n")))


def has_text(lines):
    """Return whether the lines have more than headings and comments."""
    text = check_markdown_links.COMMENT.sub("", "\n".join(line for line, _ in lines))
    return any(line.strip() and not HEADING.match(line) for line in text.split("\n"))


def page_errors(text):
    """Return `(line number, message)` for each error inside a page of design rationale."""
    lines = prose(text)
    errors = []
    headings = [(number, match.group(2)) for number, (line, code) in enumerate(lines)
                for match in [HEADING.match(line)] if match and not code and match.group(1) == "##"]
    titles = [title for _, title in headings]
    wanted = [title for title, _, _ in PARTS]
    for title in wanted:
        if titles.count(title) != 1:
            errors.append((1, "needs exactly one `## %s`" % title))
    if errors:
        return errors
    if titles[-len(wanted):] != wanted:
        return [(headings[0][0] + 1,
                 "the decision and its reasons come first, then `## %s`, then `## %s`, which ends the page" % tuple(wanted))]

    starts = [number for number, title in headings if title in wanted]
    if not has_text(lines[:starts[0]]):
        errors.append((1, "the decision and its reasons, before `## %s`, are empty" % wanted[0]))
    ends = starts[1:] + [len(lines)]
    for (title, name, _), start, end in zip(PARTS, starts, ends):
        marks = {}
        for number in range(start, end):
            line, code = lines[number]
            match = MARK.search(line)
            if match and not code and match.group(2) == name:
                marks.setdefault(match.group(1), []).append(number)
        if len(marks.get("start", [])) != 1 or len(marks.get("end", [])) != 1 \
                or marks["start"][0] > marks["end"][0]:
            errors.append((start + 1, "`## %s` needs one [start:%s] and one [end:%s] mark" % (title, name, name)))
            continue
        first, last = marks["start"][0] + 1, marks["end"][0]
        for number in [*range(start + 1, first), *range(last, end)]:
            if check_markdown_links.COMMENT.sub("", lines[number][0]).strip():
                errors.append((number + 1, "text of `## %s` outside its marks, which no page includes" % title))
                break
        shared = lines[first:last]
        checked = [line for line, code in shared if not code and line.startswith("**Checked by:**")]
        if name == "contributors":
            if not any(CHECKED_BY.match(line) for line in checked):
                errors.append((start + 1, "`## %s` needs a line `**Checked by:**` that says what checks "
                                          "the rule" % title))
        if not has_text([item for item in shared if item[0] not in checked]):
            errors.append((start + 1, "`## %s` is empty" % title))
        section = "\n".join(line for line, _ in shared)
        for number, target, is_snippet in check_markdown_links.targets(section):
            if not is_snippet and not check_markdown_links.EXTERNAL.match(target):
                errors.append((first + number, "relative link in `## %s`, which breaks in the pages that "
                                               "include it: %s" % (title, target)))
    return errors


def included(text):
    """Yield the `(file, section)` of each snippet of a page, leaving code blocks out."""
    for written, (line, code) in zip(text.split("\n"), prose(text)):
        # pymdownx takes only a line with nothing else, so not one that had a comment
        match = not code and line == written and check_markdown_links.SNIPPET.match(line)
        if match and not line[match.end():].strip():
            name, _, section = match.group(1).partition(":")
            yield name, section


def main(argv=None):
    default_repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", type=Path, default=default_repo,
                        help="repository root (default: the script's repo)")
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the violations to FILE as SARIF")
    args = parser.parse_args(argv)

    out = changed_lines.git(args.repo, "ls-files", "-z", "--cached", "--others",
                            "--exclude-standard", "--", PAGES) or ""
    pages = {path: (args.repo / path).read_text(encoding="utf-8")
             for path in sorted(out.split("\0"))
             if path.endswith(".md") and (args.repo / path).exists()}
    entries = [path for path in pages if path.startswith(FOLDER) and path != INDEX]
    listed = {target.split("#")[0] for _, target, _ in check_markdown_links.targets(pages.get(INDEX, ""))}
    snippets = {path: set(included(text)) for path, text in pages.items()}

    log = sarif.Log("check_rationale", [RULE])

    def report(uri, line, message):
        print("%s: %s:%d: %s" % (RULE, uri, line, message))
        log.add(RULE, message, uri=uri, start_line=line)

    for entry in entries:
        for line, message in page_errors(pages[entry]):
            report(entry, line, message)
        for _, name, guide in PARTS:
            if not any((entry, name) in found for path, found in snippets.items() if path.startswith(guide)):
                report(entry, 1, "no page in %s includes the section `%s`" % (guide, name))
        if entry[len(FOLDER):] not in listed:
            report(entry, 1, "%s does not link to this page" % INDEX)

    if args.sarif:
        log.write(args.sarif)
    if log.results:
        return 1
    print("%s: ok (%d pages)" % (RULE, len(entries)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
