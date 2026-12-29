#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Citations of the entries of docs/literature.bib, and the page that lists them.

`[@hunter2007]` shows as (Hunter, 2007), and `[@hunter2007; @barrett2005]` cites
two. Each is a link to the entry in the page Literature, with the whole citation
as its tooltip. An unknown key is an error.

This is a Markdown extension, listed in docs/mkdocs.yml. docs/build.py calls
`write_page`.
"""

import functools
import re
import xml.etree.ElementTree as ElementTree

from markdown.extensions import Extension
from markdown.inlinepatterns import InlineProcessor
from zensical.extensions.context import ContextPreprocessor

import bibliography
from reference_links import attributes

PAGE = "reference/literature.md"


@functools.lru_cache(maxsize=1)
def entries(modified):
    """Return the entries, read again when the file changes."""
    return bibliography.read()


class Citation(InlineProcessor):
    def handleMatch(self, m, data):
        page = ContextPreprocessor.from_markdown(self.md).page.path
        known = entries(bibliography.BIBLIOGRAPHY.stat().st_mtime_ns)
        keys = bibliography.cited_keys(m[1])
        if keys is None:
            raise ValueError("%s: [%s] is not a citation; write [@a; @b]" % (page, m[1]))
        citation = ElementTree.Element("span", {"class": "citation"})
        citation.text = "("
        for key in keys:
            if key not in known:
                raise ValueError("%s: @%s is not in docs/literature.bib" % (page, key))
            entry = known[key]
            link = ElementTree.SubElement(citation, "a", attributes("%s#%s" % (PAGE, entry.key), page))
            link.set("title", bibliography.full(entry))
            link.text = bibliography.label(entry)
            link.tail = "; "
        link.tail = ")"
        return citation, m.start(0), m.end(0)


def escape(value):
    """Return plain text as Markdown that shows it."""
    value = value.replace("&", "&amp;").replace("<", "&lt;")
    return re.sub(r"([\\`*_\[\]$])", r"\\\1", value)


def write_page(docs_dir):
    """Write the page Literature in the directory of the pages."""
    def link(label, address):
        return "[%s](%s)" % (label, address)

    def order(entry):
        return bibliography.label(entry).casefold()

    lines = ["# Literature", "", "These are some references we used for this work:", ""]
    for entry in sorted(bibliography.read().values(), key=order):
        lines.append('* <span id="%s"></span>%s' % (entry.key, bibliography.full(entry, escape, link)))
        lines.append("")
    (docs_dir / PAGE).write_text("\n".join(lines), encoding="utf-8")


class Citations(Extension):
    def extendMarkdown(self, md):
        # Before the links of Markdown, and after code in backticks
        md.inlinePatterns.register(Citation(bibliography.CITATION, md), "citations", 177)


def makeExtension(**kwargs):
    return Citations(**kwargs)
