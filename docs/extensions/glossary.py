#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Links to the terms of docs/glossary.yml, and the page that lists them.

`[quiet mode][glossary]` is a link to the term in the page Glossary, with the
definition as its tooltip. The text can also be one of the other names of the
term or a plural with `s`, and capitals do not matter. An unknown term is an error.

This is a Markdown extension, listed in docs/mkdocs.yml. docs/build.py calls
`write_page`.
"""

import functools
from pathlib import Path

import yaml
from markdown.extensions import Extension
from markdown.inlinepatterns import REFERENCE_RE, ReferenceInlineProcessor
from zensical.extensions.context import ContextPreprocessor

from literature import escape
from reference_links import attributes

GLOSSARY = Path(__file__).resolve().parents[1] / "glossary.yml"
PAGE = "reference/glossary.md"


def anchor(term):
    return term.replace(" ", "-")


def terms():
    """Return the terms of the file."""
    return yaml.safe_load(GLOSSARY.read_text(encoding="utf-8"))


@functools.lru_cache(maxsize=1)
def names(modified):
    """Return the term of each name, read again when the file changes."""
    found = {}
    for term in terms():
        for name in [term["term"], *term.get("also", [])]:
            if name.casefold() in found:
                raise ValueError("docs/glossary.yml: %s is repeated" % name)
            found[name.casefold()] = term
    return found


class GlossaryLink(ReferenceInlineProcessor):
    """The links [text][glossary]."""

    def evalId(self, data, index, text):
        match = self.RE_LINK.match(data, pos=index)
        if not match or (match[1] or "").casefold() != "glossary":
            return None, index, False
        return match[1], match.end(0), True

    def handleMatch(self, m, data):
        text, index, handled = self.getText(data, m.end(0))
        if handled:
            _, end, handled = self.evalId(data, index, text)
        if not handled:
            return None, None, None
        page = ContextPreprocessor.from_markdown(self.md).page.path
        known = names(GLOSSARY.stat().st_mtime_ns)
        name = " ".join(text.split()).casefold()
        term = known.get(name) or known.get(name.removesuffix("s"))
        if not term:
            raise ValueError("%s: \"%s\" is not in docs/glossary.yml" % (page, text))
        link = self.makeTag("", None, text)
        link.attrib.update(attributes("%s#%s" % (PAGE, anchor(term["term"])), page))
        link.set("title", term["definition"])
        return link, m.start(0), end


def write_page(docs_dir):
    """Write the page Glossary in the directory of the pages."""
    names(GLOSSARY.stat().st_mtime_ns)
    lines = ["# Glossary", ""]
    for term in sorted(terms(), key=lambda term: term["term"].casefold()):
        name = term["term"]
        lines += ["## %s { #%s }" % (escape(name[0].upper() + name[1:]), anchor(name)), "",
                  escape(term["definition"]), ""]
        if term.get("also"):
            lines += ["Also called: %s." % escape(", ".join(term["also"])), ""]
    (docs_dir / PAGE).write_text("\n".join(lines), encoding="utf-8")


class Glossary(Extension):
    def extendMarkdown(self, md):
        # Before the links to [text][id] of Markdown, which have priority 170
        md.inlinePatterns.register(GlossaryLink(REFERENCE_RE, md), "glossary", 176)


def makeExtension(**kwargs):
    return Glossary(**kwargs)
