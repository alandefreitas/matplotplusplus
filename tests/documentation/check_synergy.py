#!/usr/bin/env python3
# The linter of docs/src/contributor/how-to/new-linter.md
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#

"""Check that no page of the documentation uses the word synergy.

Code blocks and inline code are not text, so the word is allowed there.
By default it judges only the lines the change touched, and `--all` judges
every page.

    python3 -I tests/documentation/check_synergy.py --all
"""

import argparse
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "utils" / "lint"))

import changed_lines
import check_prose
import markdown_pages
import sarif

RULE = "synergy"


# --8<-- [start:rule]
WORD = re.compile(r"\bsynerg(y|ies|istic)\b", re.IGNORECASE)


def findings(text):
    """Yield `(line, end, sentence)` for each sentence of a page with the word."""
    for block, _ in markdown_pages.parse(text).walk():
        for sentence in block.text.sentences if block.text else ():
            if WORD.search(sentence.plain):
                yield sentence.line, sentence.end, sentence.text
# --8<-- [end:rule]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    changed_lines.add_arguments(parser)
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the findings to FILE as SARIF")
    args = parser.parse_args(argv)
    # --8<-- [start:change]
    try:
        change = changed_lines.from_args(args, REPO)
    except changed_lines.NoBase as error:
        print("%s: %s; use --base REF or --all" % (RULE, error))
        return 1
    # The pages that check_prose reads, without the generated ones
    pages = [p for p in check_prose.checked_files(REPO) if p.endswith(".md")]
    if change is not None:
        pages = [p for p in pages if p in set(change.files())]

    log = sarif.Log("check_synergy", [RULE])
    for page in pages:
        for line, end, sentence in findings((REPO / page).read_text(encoding="utf-8")):
            if change is None or change.lines(page).intersection(range(line, end + 1)):
                print("%s: %s:%d: %s" % (RULE, page, line, sentence))
                log.add(RULE, "a sentence uses the word synergy", uri=page, start_line=line)
    # --8<-- [end:change]
    if args.sarif:
        log.write(args.sarif)
    print("%s: %s (%d files)" % (RULE, "failed" if log.results else "ok", len(pages)))
    return 1 if log.results else 0


if __name__ == "__main__":
    sys.exit(main())
