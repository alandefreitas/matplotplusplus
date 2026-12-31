#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check the text of the documentation.

It reads the pages of docs/src, the glossary, and the titles of the menu in
docs/mkdocs.yml, and reports these rules:

- `question-word`: a heading, sentence, list item, table cell, or fragment after
  a colon that starts with one of `QUESTION_WORDS`. "when" is an error in a title
  or a fragment, and only a warning at the start of a full sentence.
- `question`: a question mark that ends a sentence, a title, or a part of one.
- `verb-title`: a title of level 1 to 3, or of the menu, that starts with a verb.
- `wall-of-text`: more than `MAX_PARAGRAPHS` paragraphs in a row, or a paragraph
  of more than `MAX_WORDS` words.
- `parentheses-title`: a heading with a plain word in parentheses.

A full sentence ends with a period, a colon, or an exclamation mark, or is in a
paragraph. A list item or table cell without one is a fragment, and so is what
follows a colon, or a bold text or link that starts a list item.

No line can be silenced. An exception is a new narrow rule in this file, for a
case that really came up.

The pages come from `markdown_pages.py`, which says how to read them. To add a rule,
write a function that takes a `markdown_pages.Page` and yields `Finding`, add it to
`RULES`, and add its id to `RULE_IDS` and to `sarif.RULE_PAGES`.

By default it judges only what the change touched (see `changed_lines.py`), and
`--all` judges every page. Warnings never fail the run.

    python3 -I utils/lint/check_prose.py
    python3 -I utils/lint/check_prose.py --all
"""

import argparse
import re
import sys
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))

import changed_lines
import markdown_pages
import sarif

RULE_IDS = ("question-word", "question", "verb-title", "wall-of-text", "parentheses-title")

PAGES = "docs/src/"
GLOSSARY = "docs/glossary.yml"
MENU = "docs/mkdocs.yml"

# The paths that are not checked, each with its reason. The titles of the menu below `EXCLUDED_MENU` are skipped too.
EXCLUDED = (
    ("docs/src/gallery/", "the gallery is not edited"),
    ("docs/src/reference/matplot/", "MrDocs generates the API reference from the headers"),
    ("docs/src/reference/matplot.md", "MrDocs generates the API reference from the headers"),
    ("docs/src/reference/index.md", "MrDocs generates the API reference from the headers"),
    ("docs/src/reference/literature.md", "docs/build.py generates it from docs/literature.bib"),
    ("docs/src/reference/glossary.md", "docs/build.py generates it from docs/glossary.yml, which is checked"),
    ("docs/src/reference/release-notes.md", "docs/build.py generates it from the releases"),
    ("docs/src/reference/contributors.md", "docs/build.py generates it from the contributors on GitHub"),
)
EXCLUDED_MENU = "Gallery"

QUESTION_WORDS = ("what", "how", "why", "which", "who", "whose", "where")
# The name of a section of the Contributor Guide, chosen by the owner: allowed as a whole title, cell or link
SECTION_NAMES = ("How To",)
START = r"^[\s\"'\u201c\u2018(\[]*(?:\d+\.\s+)?"
QUESTION_WORD = re.compile(START + r"(%s|when)(?:['\u2019](?:s|re|d|ll|ve))?(?![\w'\u2019-])"
                           % "|".join(QUESTION_WORDS), re.IGNORECASE)
COLON = re.compile(r":\s+")
QUESTION = re.compile(r"(?<![\s\"'(])\?[\"'\u201d\u2019)\]]*(?=$|[\s:,;])")
FULL_STOP = re.compile(r"[.!:?][\"'\u201d\u2019)\]]*$")

# A title that starts with one of these, followed by any word but "of", starts with a verb
VERBS = ("add", "adding", "arrange", "ask", "change", "choose", "cite", "clear", "combine", "compare", "control",
         "create", "draw", "fill", "get", "give", "go", "keep", "make", "move", "pass", "pick", "propose", "put",
         "remove", "report", "save", "set", "show", "use", "watch", "write", "zoom")
# These are often nouns ("Plot Types", "Color Order"), so the next word must be one of `AFTER_VERB`
NOUN_VERBS = ("plot", "color", "name", "work", "open", "build", "run", "limit", "plan", "search", "start", "span",
              "print")
# These are nouns too ("Style Guide"), so the next word can also be a plural ("Style Lines")
PLURAL_VERBS = ("style", "place")
AFTER_VERB = ("a", "an", "the", "your", "our", "its", "their", "this", "that", "these", "those", "it", "them", "with",
              "in", "on", "to", "up", "inside", "more", "several", "all", "each", "one", "for", "again", "how", "when")

# The limits of `wall-of-text`
MAX_PARAGRAPHS = 2
MAX_WORDS = 80

PARENTHESES = re.compile(r"(?<![\w\x00])\(([^()]*)\)")


class Finding(NamedTuple):
    """One finding. It counts when a line from `line` to `end` changed."""
    rule: str
    line: int
    end: int
    message: str
    level: str = "error"


def quote(text, limit=70):
    """Return `text` in quotes, cut at `limit` characters."""
    return '"%s"' % (text if len(text) <= limit else text[:limit].rstrip() + "...")


def titles(page):
    """Yield `(kind, level, sentence)` for the headings and box titles of a page."""
    for block, _ in page.walk():
        if block.text is None:
            continue
        if block.kind in ("heading", "front-matter"):
            for sentence in block.text.sentences:
                yield "heading", block.level or 1, sentence
        elif block.kind == "box":
            for sentence in block.text.sentences:
                yield "box", None, sentence


def texts(page):
    """Yield `(kind, sentence, lead)` for every sentence of a page.

    `kind` is "title", "text", "cell", "item" or "alt", and `lead` is where the
    text after the bold text or link of a list item starts, or None.
    """
    for _, _, sentence in titles(page):
        yield "title", sentence, None
    for block, parents in page.walk():
        if block.text is None:
            continue
        for sentence in block.text.alts:
            yield "alt", sentence, None
        if block.kind in ("heading", "front-matter", "box"):
            continue
        parent = parents[-1] if parents else None
        in_item = parent is not None and parent.kind == "item" and parent.children[0] is block
        kind = "cell" if block.kind in ("cell", "term") else "item" if in_item else "text"
        for sentence in block.text.sentences:
            yield kind, sentence, sentence.lead if in_item else None


def question_words(page):
    """The rule `question-word`."""
    for kind, sentence, lead in texts(page):
        plain = sentence.plain
        if plain in SECTION_NAMES:
            continue
        fragment = kind == "title" or (kind in ("cell", "item") and not FULL_STOP.search(plain))
        starts = [(0, fragment)]
        starts += [(match.end(), True) for match in COLON.finditer(plain)]
        if lead is not None:
            after = re.compile(r"[\s:.,;\-\u2013]*").match(plain, lead).end()
            starts.append((after, True))
        seen = set()
        for start, is_fragment in starts:
            match = QUESTION_WORD.match(plain[start:])
            if not match or start + match.start(1) in seen:
                continue
            seen.add(start + match.start(1))
            word = match.group(1)
            level = "warning" if word.lower() == "when" and not is_fragment else "error"
            place = "a title" if kind == "title" else "a fragment" if is_fragment else "a sentence"
            yield Finding("question-word", sentence.line, sentence.end,
                          '%s starts with "%s": %s' % (place, word.lower(), quote(sentence.text)), level)


def questions(page):
    """The rule `question`."""
    for _, sentence, _ in texts(page):
        if QUESTION.search(sentence.plain):
            yield Finding("question", sentence.line, sentence.end, "a question: %s" % quote(sentence.text))


def verb_of(title):
    """Return the verb that `title` starts with, or None."""
    words = re.match(r"[\s\"'(\[]*([A-Za-z]+) +([^\s,;:]+)", title)
    if not words:
        return None
    verb, after = words.group(1).lower(), words.group(2).lower()
    if after == "of":
        return None
    follows = after in AFTER_VERB
    plural = after.endswith("s") and not after.endswith("ss") and len(after) > 3
    if verb in VERBS or (verb in NOUN_VERBS and follows) or (verb in PLURAL_VERBS and (follows or plural)):
        return words.group(1)
    return None


def verb_title(sentence):
    """Yield the finding of `verb-title` for one title."""
    verb = verb_of(sentence.plain)
    if verb:
        yield Finding("verb-title", sentence.line, sentence.end,
                      'a title starts with the verb "%s", use a noun: %s' % (verb, quote(sentence.text)))


def verb_titles(page):
    """The rule `verb-title`."""
    for kind, level, sentence in titles(page):
        if kind == "heading" and level <= 3:
            yield from verb_title(sentence)


def parentheses_title(sentence):
    """Yield the finding of `parentheses-title` for one title."""
    for match in PARENTHESES.finditer(sentence.plain):
        # A plain word has lowercase letters, so "CSV", "3D" and code are not one
        words = [w for w in re.split(r"[\s,/]+", match.group(1)) if re.fullmatch(r"[A-Za-z][a-z-]+", w)]
        if words:
            yield Finding("parentheses-title", sentence.line, sentence.end,
                          "a title has words in parentheses: %s" % quote(sentence.text))
            return


def parentheses_titles(page):
    """The rule `parentheses-title`."""
    for kind, _, sentence in titles(page):
        if kind == "heading":
            yield from parentheses_title(sentence)


def walls(page):
    """The rule `wall-of-text`."""
    for blocks in page.containers():
        run = []
        for block in blocks + [None]:
            # A rule, or a tag with nothing to see, does not give the text a shape
            if block is not None and (block.kind in ("comment", "footnote", "rule")
                                      or (block.kind == "html" and not block.children)):
                continue
            if block is not None and block.kind == "paragraph":
                run.append(block)
                continue
            if len(run) > MAX_PARAGRAPHS:
                yield Finding("wall-of-text", run[0].line, run[-1].end,
                              "%d paragraphs in a row from line %d, at most %d without a list, table, picture, "
                              "code, box or heading" % (len(run), run[0].line, MAX_PARAGRAPHS))
            run = []
    for block, _ in page.walk():
        if block.kind == "paragraph" and block.text.words() > MAX_WORDS:
            yield Finding("wall-of-text", block.line, block.end,
                          "a paragraph of %d words, at most %d" % (block.text.words(), MAX_WORDS))


RULES = (question_words, questions, verb_titles, walls, parentheses_titles)


def page_findings(text):
    """Return the findings of a Markdown page."""
    page = markdown_pages.parse(text)
    return [finding for rule in RULES for finding in rule(page)]


def _title_findings(page):
    """Return the findings of a page that only has titles."""
    return [finding for rule in (question_words, questions, verb_titles, parentheses_titles)
            for finding in rule(page)]


def _title(text, line):
    """Return a `Page` with `text` as its only heading, on the line `line`."""
    inline = markdown_pages.Inline(text, line)
    return markdown_pages.Page([markdown_pages.Block("heading", line, line, inline, level=2)])


def glossary_findings(text):
    """Return the findings of the terms and definitions of the glossary."""
    findings = []
    lines = text.split("\n")
    for number, line in enumerate(lines, 1):
        term = re.match(r"^- term:\s*(.+?)\s*$", line)
        if term:
            findings += _title_findings(_title(term.group(1).strip("\"'"), number))
        definition = re.match(r"^  definition:\s*(.*?)\s*$", line)
        if definition:
            value = definition.group(1)
            # After ">" or "|" the text starts on the next line. The empty first part keeps its number.
            parts = ["" if re.fullmatch(r"[>|][+-]?", value) else value.strip("\"'")]
            for following in lines[number:]:
                if following.strip() and not following.startswith("   "):
                    break
                parts.append(following.strip().rstrip("\"'"))
            while len(parts) > 1 and not parts[-1]:
                parts.pop()
            page = markdown_pages.Page([markdown_pages.Block("paragraph", number, number + len(parts) - 1,
                                                             markdown_pages.Inline("\n".join(parts), number))])
            findings += [finding for rule in RULES for finding in rule(page)]
    return findings


def menu_findings(text):
    """Return the findings of the titles of the menu."""
    findings = []
    inside = False
    excluded = None
    for number, line in enumerate(text.split("\n"), 1):
        if re.match(r"^\S", line) and not line.startswith("#"):
            inside = line.startswith("nav:")
            continue
        entry = inside and re.match(r"^( *)- +(\"[^\"]*\"|'[^']*'|[^\"'\s#].*?):(?=\s|$)", line)
        if not entry:
            continue
        indent, title = len(entry.group(1)), entry.group(2).strip("\"'")
        if excluded is not None and indent > excluded:
            continue
        excluded = indent if title == EXCLUDED_MENU else None
        findings += _title_findings(_title(title, number))
    return findings


def checked_files(repo):
    """Return the repo-relative paths that are checked."""
    out = changed_lines.git(repo, "ls-files", "-z", "--cached", "--others", "--exclude-standard",
                            "--", PAGES, GLOSSARY, MENU) or ""
    excluded = [name for name, _ in EXCLUDED]
    return sorted(path for path in out.split("\0")
                  if path and (repo / path).is_file()
                  and (path in (GLOSSARY, MENU) or (path.startswith(PAGES) and path.endswith(".md")))
                  and not any(path == name or (name.endswith("/") and path.startswith(name)) for name in excluded))


def main(argv=None):
    default_repo = Path(__file__).resolve().parents[2]
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    changed_lines.add_arguments(parser)
    parser.add_argument("--repo", type=Path, default=default_repo,
                        help="repository root (default: the script's repo)")
    parser.add_argument("--sarif", metavar="FILE",
                        help="also write the findings to FILE as SARIF")
    args = parser.parse_args(argv)
    try:
        change = changed_lines.from_args(args, args.repo)
    except changed_lines.NoBase as error:
        print("prose: %s; use --base REF or --all" % error)
        return 1

    log = sarif.Log("check_prose", RULE_IDS)
    paths = checked_files(args.repo)
    if change is not None:
        changed = set(change.files())
        paths = [path for path in paths if path in changed]
    counts = {"error": 0, "warning": 0}
    for path in paths:
        read = glossary_findings if path == GLOSSARY else menu_findings if path == MENU else page_findings
        findings = read((args.repo / path).read_text(encoding="utf-8"))
        if change is not None:
            touched = change.lines(path)
            # Taking a list away can join paragraphs, so removed lines count for a run of them
            removed = set(change.removed(path))
            findings = [f for f in findings
                        if touched.intersection(range(f.line, f.end + 1))
                        or (f.rule == "wall-of-text" and removed.intersection(range(f.line, f.end)))]
        for finding in sorted(findings, key=lambda f: (f.line, f.rule)):
            counts[finding.level] += 1
            prefix = "warning: " if finding.level == "warning" else ""
            print("%s: %s:%d: %s%s" % (finding.rule, path, finding.line, prefix, finding.message))
            log.add(finding.rule, finding.message, level=finding.level, uri=path, start_line=finding.line)

    if args.sarif:
        log.write(args.sarif)
    print("prose: %s (%d files, %d errors, %d warnings)"
          % ("failed" if counts["error"] else "ok", len(paths), counts["error"], counts["warning"]))
    return 1 if counts["error"] else 0


if __name__ == "__main__":
    sys.exit(main())
