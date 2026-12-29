#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Read docs/literature.bib and format its entries.

The file is BibTeX, but only the part of it we use, so that a mistake is an error
and not a lost field: entries `@type{key, field = {value}, ...}` and lines of
comments that start with `%`. A field that is not in `FIELDS` is an error, and
so is a LaTeX escape other than `\\&`. Names in `author` are `Family, Given`, joined with
`and`, the last of which can be `others`. A name in braces is kept whole.

It also has the rule of a citation in a page. It needs only the standard library,
because the linter reads it too.
"""

import re
from pathlib import Path

BIBLIOGRAPHY = Path(__file__).resolve().parents[1] / "literature.bib"

SPACE = re.compile(r"(?:\s|^%[^\n]*)*", re.MULTILINE)
ENTRY = re.compile(r"@(\w+)\s*\{\s*([\w:.-]+)\s*,")
FIELD = re.compile(r"\s*(\w+)\s*=\s*")
FIELDS = {"author", "title", "year", "booktitle", "journal", "howpublished", "volume", "number",
          "pages", "publisher", "doi", "url", "urlprefix", "uncited"}
# Not `[@name](address)`, which is a link
CITATION = r"\[(@[^\[\]]*)\](?!\()"
CITED_KEY = re.compile(r"\s*@([\w:.-]+)\s*")
# Titles of these types are between quotes
QUOTED = {"article", "inproceedings", "misc"}


class Entry(dict):
    """The fields of one entry, with its `key`, `type` and `line` in the file."""

    def __init__(self, key, kind, line):
        super().__init__()
        self.key, self.type, self.line = key, kind, line


def braced(text, start):
    """Return the position after the brace that closes the one at `start`."""
    depth = 0
    for position in range(start, len(text)):
        depth += {"{": 1, "}": -1}.get(text[position], 0)
        if not depth:
            return position + 1
    raise ValueError("a brace is not closed")


def cited_keys(inside):
    """Return the keys of what `CITATION` matched, or None when it is not a citation."""
    keys = [CITED_KEY.fullmatch(part) for part in inside.split(";")]
    return [key[1] for key in keys] if all(keys) else None


def parse(text):
    """Return the entries of the text of a .bib file, in order."""
    entries = []
    position = SPACE.match(text).end()
    while position < len(text):
        line = text.count("\n", 0, position) + 1
        try:
            match = ENTRY.match(text, position)
            if not match:
                raise ValueError("expected `@type{key,`")
            entry = Entry(match[2], match[1].lower(), line)
            position = match.end()
            while True:
                field = FIELD.match(text, position)
                if not field:
                    break
                start = field.end()
                if text[start:start + 1] != "{":
                    raise ValueError("the value of %s is not in braces" % field[1])
                position = braced(text, start)
                if field[1] not in FIELDS:
                    raise ValueError("unknown field %s" % field[1])
                if field[1] in entry:
                    raise ValueError("%s is repeated" % field[1])
                value = " ".join(text[start + 1:position - 1].split())
                if "\\" in value.replace("\\&", ""):
                    raise ValueError("%s has a LaTeX escape; write the character itself" % field[1])
                entry[field[1]] = value
                comma = re.compile(r"\s*,").match(text, position)
                if not comma:
                    break
                position = comma.end()
            end = re.compile(r"\s*\}").match(text, position)
            if not end:
                raise ValueError("expected a field or `}`")
            missing = [name for name in ("author", "title", "year") if name not in entry]
            if missing:
                raise ValueError("no %s" % ", ".join(missing))
        except ValueError as error:
            raise ValueError("literature.bib, entry at line %d: %s" % (line, error)) from None
        entries.append(entry)
        position = SPACE.match(text, end.end()).end()
    return entries


def read(path=BIBLIOGRAPHY):
    """Return the entries of the file, by key. A repeated key is an error."""
    entries = {}
    for entry in parse(Path(path).read_text(encoding="utf-8")):
        if entry.key in entries:
            raise ValueError("literature.bib:%d: the key %s is repeated" % (entry.line, entry.key))
        entries[entry.key] = entry
    return entries


def plain(value):
    """Return a value without the syntax of BibTeX."""
    return value.replace("{", "").replace("}", "").replace("\\&", "&")


def names(entry):
    """Return `(family, given)` for each author, and whether there are others."""
    value = entry["author"]
    parts = []
    start = position = 0
    while position < len(value):
        if value[position] == "{":
            position = braced(value, position)
            continue
        if value.startswith(" and ", position):
            parts.append(value[start:position])
            position += 5
            start = position
            continue
        position += 1
    parts.append(value[start:])
    others = parts[-1] == "others"
    found = []
    for part in parts[:len(parts) - others]:
        whole = part.startswith("{") and braced(part, 0) == len(part)
        family, _, given = (part, "", "") if whole else part.partition(", ")
        found.append((plain(family), plain(given)))
    return found, others


def label(entry):
    """Return the short citation, such as `Hunter, 2007`."""
    authors, others = names(entry)
    if others or len(authors) > 2:
        who = authors[0][0] + " et al."
    else:
        who = " & ".join(family for family, _ in authors)
    return "%s, %s" % (who, plain(entry["year"]))


def full(entry, text=lambda value: value, link=lambda label, address: label):
    """Return the whole citation.

    `text` escapes a value and `link` returns a link; by default both give plain text.
    """
    authors, others = names(entry)
    who = ", ".join(" ".join(filter(None, name)) for name in authors) + (", et al." if others else "")

    def value(name):
        return text(plain(entry[name]))

    def sentence(words):
        return words if words.endswith((".", "?", "!")) else words + "."

    title = sentence(value("title"))
    if entry.type in QUOTED:
        title = '"%s"' % title
    parts = ["%s (%s)." % (text(who), value("year")), title]

    venue = []
    if "booktitle" in entry:
        venue.append("In " + value("booktitle"))
    if "journal" in entry:
        venue.append(value("journal"))
    if "howpublished" in entry:
        venue.append(value("howpublished"))
    number = "(%s)" % value("number") if "number" in entry else ""
    if "volume" in entry:
        venue.append(("" if "journal" in entry else "volume ") + value("volume") + number)
    elif number:
        venue.append(number)
    if "pages" in entry:
        pages = value("pages").replace("--", "-")
        if "journal" not in entry:
            pages = ("pp. " if "-" in pages else "p. ") + pages
        venue.append(pages)
    if venue:
        parts.append(sentence(", ".join(venue)))
    if "publisher" in entry:
        parts.append(sentence(value("publisher")))
    if "doi" in entry:
        doi = entry["doi"]
        parts.append("doi:%s." % link(text(doi), "https://doi.org/" + doi))
    if "url" in entry:
        url = entry["url"]
        # Some references say "Available:" where the others say "URL:"
        parts.append("%s: %s." % (plain(entry.get("urlprefix", "URL")), link(text(url), url)))
    return " ".join(parts)
