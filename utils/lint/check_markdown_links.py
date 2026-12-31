#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check that the links in Markdown files point to files that exist.

A link is valid when its target exists relative to the Markdown file or to one
of `LINK_DIRS`. A target that starts with `/` is relative to the repository. The
check covers inline links and images, link definitions, and the `src` and `href`
of HTML tags. It also covers the files the pages include with `--8<-- "file"`,
which are relative to one of `SNIPPET_DIRS`.

The targets are compared with the files git knows, so a link to an ignored file
fails, and so does one with the wrong case, even on macOS and Windows. Web
addresses and the `#section` of a link are not checked, and links inside code
are not links.

By default it judges every link of the Markdown files the change touched (see
`changed_lines.py`). `--all` judges every Markdown file. A file that was not
touched can also break, when the change moves or removes the target of one of its
links, and only `--all` finds that.

    python3 -I utils/lint/check_markdown_links.py
    python3 -I utils/lint/check_markdown_links.py --all
"""

import argparse
import posixpath
import re
import sys
from pathlib import Path
from urllib.parse import unquote

sys.path.insert(0, str(Path(__file__).resolve().parent))

import changed_lines
import sarif

RULE = "markdown-links"

# The directories a link can be relative to, besides the one of its file
LINK_DIRS = ()

# The directories an included file can be relative to. "" is the repository,
# where the documentation is built.
SNIPPET_DIRS = ("",)

# Pages that docs/build.py writes, which git ignores
GENERATED = {"docs/src/reference/" + name for name in
             ("index.md", "literature.md", "glossary.md", "release-notes.md", "contributors.md")}

FENCE = re.compile(r"^[\s>]*(`{3,}|~{3,})(.*)$")
CODE_SPAN = re.compile(r"(?<!`)(`+)(?!`)(.+?)(?<!`)\1(?!`)")
COMMENT = re.compile(r"<!--.*?-->", re.DOTALL)
LINKS = (
    re.compile(r"\]\(\s*(?:<([^>]*)>|([^\s()]*(?:\([^\s()]*\)[^\s()]*)*))"),
    re.compile(r"^ {0,3}\[[^\]^][^\]]*\]:\s*(?:<([^>]*)>|(\S+))"),
    re.compile(r"<[^>]*?\b(?:src|href)\s*=\s*(?:\"([^\"]*)\"|'([^']*)')"),
)
SNIPPET = re.compile(r"^\s*-+8<-+\s+[\"']([^\"']+)[\"']")
EXTERNAL = re.compile(r"^(?:[A-Za-z][A-Za-z0-9+.-]*:|//)")


def repository_paths(repo):
    """Return the files git knows that exist on disk, and their directories."""
    out = changed_lines.git(repo, "ls-files", "-z", "--cached", "--others", "--exclude-standard") or ""
    files = {path for path in out.split("\0") if path and (repo / path).exists()}
    paths = {""}
    for path in files:
        while path:
            paths.add(path)
            path = posixpath.dirname(path)
    return files, paths


def code_lines(lines):
    """Yield `(line, is_code)` for each line, where the fences of a code block are code."""
    fence = None
    for line in lines:
        mark = FENCE.match(line)
        if fence:
            if mark and mark.group(1).startswith(fence) and not mark.group(2).strip():
                fence = None
            yield line, True
        elif mark and not (mark.group(1)[0] == "`" and "`" in mark.group(2)):
            fence = mark.group(1)
            yield line, True
        else:
            yield line, False


def targets(text):
    """Yield `(line, target, is_snippet)` for each link and included file of a page."""
    text = COMMENT.sub(lambda match: "\n" * match.group(0).count("\n"), text)
    for number, (line, code) in enumerate(code_lines(changed_lines.split_lines(text)), 1):
        snippet = SNIPPET.match(line)
        if snippet:
            yield number, snippet.group(1), True
            continue
        if code:
            continue
        line = CODE_SPAN.sub("", line)
        for pattern in LINKS:
            for match in pattern.finditer(line):
                yield number, match.group(1) or match.group(2) or "", False


def exists(target, directories, paths):
    """Return whether `target` is one of `paths`, relative to one of `directories`."""
    if target.startswith("/"):
        directories = ("",)
        target = target.lstrip("/")
    for directory in directories:
        path = posixpath.normpath(posixpath.join(directory, target))
        if ("" if path == "." else path) in paths:
            return True
    return False


def broken_links(page, text, paths):
    """Return `(line, message)` for each link of `page` with no target."""
    found = []
    for number, target, is_snippet in targets(text):
        if EXTERNAL.match(target):
            continue
        if is_snippet:
            # A snippet can end with the lines or the section to include
            name = re.sub(r"(?::[\w-]*){1,2}$", "", target)
            valid = exists(name, SNIPPET_DIRS, paths)
        else:
            name = unquote(re.split(r"[?#]", target, maxsplit=1)[0])
            valid = not name or exists(name, (posixpath.dirname(page),) + tuple(LINK_DIRS), paths)
        if not valid:
            kind = "included file" if is_snippet else "link"
            found.append((number, "%s:%d: %s to a file that does not exist: %s" % (page, number, kind, target)))
    return found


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

    files, paths = repository_paths(args.repo)
    paths |= GENERATED
    candidates = files if change is None else change.files()
    pages = sorted(path for path in candidates if path.lower().endswith(".md"))
    log = sarif.Log("check_markdown_links", [RULE])
    for page in pages:
        text = (args.repo / page).read_text(encoding="utf-8")
        for number, message in broken_links(page, text, paths):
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
