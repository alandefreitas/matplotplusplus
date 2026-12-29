#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check the references of docs/literature.bib against the citations of the pages.

Every entry is cited by at least one page, with `[@key]`, and no key is repeated.
An entry that no page cites on purpose says why in an `uncited` field. A citation
of a key that is not in the file is also an error, as in the build of the website.
Citations in code and in HTML comments do not count.

It compares whole files, so `lint.py` runs it only when the change touched a page
or docs/literature.bib.

    python3 -I utils/lint/check_literature.py
"""

import argparse
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1] / "docs" / "extensions"))

import bibliography
import changed_lines
import check_markdown_links
import sarif

RULE = "literature"
BIBLIOGRAPHY = "docs/literature.bib"
PAGES = "docs/src/"


def citations(text):
    """Yield `(line, keys, citation)` for each citation of a page, leaving code and comments out.

    `keys` is None when the citation is not well written.
    """
    text = check_markdown_links.COMMENT.sub(lambda match: "\n" * match.group(0).count("\n"), text)
    lines = ["" if code else check_markdown_links.CODE_SPAN.sub("", line)
             for line, code in check_markdown_links.code_lines(text.split("\n"))]
    text = "\n".join(lines)
    for match in re.finditer(bibliography.CITATION, text):
        line = text.count("\n", 0, match.start()) + 1
        yield line, bibliography.cited_keys(match.group(1)), match.group(0)


def main(argv=None):
    default_repo = HERE.parents[1]
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", type=Path, default=default_repo,
                        help="repository root (default: the script's repo)")
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the violations to FILE as SARIF")
    args = parser.parse_args(argv)

    log = sarif.Log("check_literature", [RULE])

    def report(uri, line, message):
        print("%s: %s:%d: %s" % (RULE, uri, line, message))
        log.add(RULE, message, uri=uri, start_line=line)

    entries = {}
    try:
        parsed = bibliography.parse((args.repo / BIBLIOGRAPHY).read_text(encoding="utf-8"))
    except ValueError as error:
        report(BIBLIOGRAPHY, 1, str(error))
        parsed = []
    for entry in parsed:
        if entry.key in entries:
            report(BIBLIOGRAPHY, entry.line, "the key %s is repeated" % entry.key)
        entries[entry.key] = entry

    out = changed_lines.git(args.repo, "ls-files", "-z", "--cached", "--others",
                            "--exclude-standard", "--", PAGES) or ""
    cited = set()
    for page in sorted(path for path in out.split("\0") if path.endswith(".md")):
        if not (args.repo / page).exists():
            continue
        for line, keys, citation in citations((args.repo / page).read_text(encoding="utf-8")):
            if keys is None:
                report(page, line, "%s is not a citation; write [@a; @b]" % citation)
            for key in keys or []:
                cited.add(key)
                if parsed and key not in entries:
                    report(page, line, "@%s is not in %s" % (key, BIBLIOGRAPHY))

    for key, entry in entries.items():
        if key not in cited and "uncited" not in entry:
            report(BIBLIOGRAPHY, entry.line,
                   "no page cites %s; cite it with [@%s], or remove it" % (key, key))
        if key in cited and "uncited" in entry:
            report(BIBLIOGRAPHY, entry.line, "%s is cited; remove its `uncited` field" % key)

    if args.sarif:
        log.write(args.sarif)
    if log.results:
        return 1
    print("%s: ok (%d entries)" % (RULE, len(entries)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
