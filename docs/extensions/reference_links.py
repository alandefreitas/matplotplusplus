#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Links from the pages of the website to the API reference, by C++ name.

In a page, [`line_handle`][matplot::line_handle] is a link to the page of
matplot::line_handle. The addresses come from the tagfile that MrDocs writes
with the reference. An unknown name is an error.

This is a Markdown extension, listed in docs/mkdocs.yml.
"""

import functools
import posixpath
import xml.etree.ElementTree as ElementTree
from pathlib import Path

from markdown.extensions import Extension
from markdown.inlinepatterns import REFERENCE_RE, ReferenceInlineProcessor
from zensical.extensions.context import ContextPreprocessor

REFERENCE = Path(__file__).resolve().parents[1] / "src" / "reference"


@functools.lru_cache(maxsize=None)
def addresses():
    """Return the page of each C++ name, relative to docs/src."""
    pages = {}
    for compound in ElementTree.parse(REFERENCE / "reference.tag.xml").getroot():
        name = compound.findtext("name")
        pages[name] = "reference/" + compound.findtext("filename")
        for member in compound.findall("member"):
            pages.setdefault("%s::%s" % (name, member.findtext("name")),
                             "reference/" + member.findtext("anchorfile"))
    return pages


class ReferenceLink(ReferenceInlineProcessor):
    """The links [text][name] where the name starts with `matplot::`."""

    def evalId(self, data, index, text):
        match = self.RE_LINK.match(data, pos=index)
        if not match or not match[1].startswith("matplot::"):
            return None, index, False
        return match[1], match.end(0), True

    def handleMatch(self, m, data):
        text, index, handled = self.getText(data, m.end(0))
        if handled:
            name, end, handled = self.evalId(data, index, text)
        if not handled:
            return None, None, None
        page = ContextPreprocessor.from_markdown(self.md).page.path
        if name not in addresses():
            raise ValueError("%s: %s is not in the API reference" % (page, name))
        address = posixpath.relpath(addresses()[name], posixpath.dirname(page) or ".")
        return self.makeTag(address, None, text), m.start(0), end


class ReferenceLinks(Extension):
    def extendMarkdown(self, md):
        # Before the links to [text][id] of Markdown, which have priority 170
        md.inlinePatterns.register(ReferenceLink(REFERENCE_RE, md), "reference_links", 175)


def makeExtension(**kwargs):
    return ReferenceLinks(**kwargs)
