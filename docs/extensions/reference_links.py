#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Links from the pages of the website to the API reference and to cppreference, by C++ name.

A name in backticks becomes a link when it is in one of the tagfiles:

    `plot`, `plot(x, y)`, `matplot::plot`   the page of matplot::plot
    `line` object, `line` class             the page of the type, and not of the function
    `vector<double>`, `std::vector`         the page of cppreference, in a new tab
    `<vector>`, `double`

Names of the C++ standard library need the `std::` or template arguments, and names
of members need the class, as in `histogram::normalization`. `plot`{ .no-link } is
not a link.

[any text][matplot::line_handle] is a link with another text. There, an unknown
name is an error.

This is a Markdown extension, listed in docs/mkdocs.yml.
"""

import functools
import html
import posixpath
import re
import xml.etree.ElementTree as ElementTree
from pathlib import Path

from markdown.extensions import Extension
from markdown.inlinepatterns import REFERENCE_RE, ReferenceInlineProcessor
from markdown.treeprocessors import Treeprocessor
from markdown.util import HTML_PLACEHOLDER_RE
from zensical.extensions.context import ContextPreprocessor

DOCS = Path(__file__).resolve().parents[1]
# Each tagfile, and what goes before its addresses
TAGFILES = [
    # From MrDocs, which writes it with the reference
    (DOCS / "src" / "reference" / "reference.tag.xml", "reference/"),
    (DOCS / "tagfiles" / "cppreference-doxygen-web.tag.xml", "https://en.cppreference.com/"),
]
# In our pages, `color` is the function of the objects, and not this enumeration
NOT_LINKED = {"matplot::color"}
# Types that our pages call by the name of the function that creates them. Only
# `axes()` and "the `axes` function" are the function.
OBJECTS = {"matplot::axes": "matplot::axes_type", "matplot::figure": "matplot::figure_type"}
# Pages of cppreference about the language, which the tagfile does not have
LANGUAGE = dict.fromkeys(["bool", "char", "double", "float", "int"], "language/types")
LANGUAGE["constexpr"] = "language/constexpr"
# A name, and maybe template arguments and the arguments of a call
CODE = re.compile(r"(?P<name>[A-Za-z_]\w*(?:::\w+)*)(?P<template><.*>)?(?P<call>\((?:(?!\)\.).)*\))?;?")
HEADER = re.compile(r"<\w+>")
# What comes after the name of a type
OBJECT = re.compile(r"\s+(object|class)")
# What comes after the name of a function
FUNCTION = re.compile(r"\s+function")
# Links do not go inside these elements
SKIPPED = {"a", "pre", "label", "summary", "h1", "h2", "h3", "h4", "h5", "h6"}


@functools.lru_cache(maxsize=None)
def addresses():
    """Return the addresses of each C++ name. Those of our pages are relative to docs/src.

    When a type and a function have the same name, the type is the first address and
    the function is the last one.
    """
    pages = {name: ["https://en.cppreference.com/cpp/" + page] for name, page in LANGUAGE.items()}
    for tagfile, base in TAGFILES:
        for compound in ElementTree.parse(tagfile).getroot():
            name = compound.findtext("name")
            if compound.get("kind") == "file":
                name = "<%s>" % name
            if compound.findtext("filename"):
                pages.setdefault(name, []).append(base + compound.findtext("filename"))
            for member in compound.findall("member"):
                if member.findtext("anchorfile"):
                    pages.setdefault("%s::%s" % (name, member.findtext("name")),
                                     [base + member.findtext("anchorfile")])
    return pages


def address_of(code, after):
    """Return the address of the name that the code is about, or None.

    `after` is the text after the code.
    """
    if HEADER.fullmatch(code):
        return addresses().get(code, [None])[0]
    match = CODE.fullmatch(code)
    if not match:
        return None
    names = ["matplot::" + match["name"], match["name"]]
    if match["template"]:
        names.append("std::" + match["name"])
    for name in names:
        if name in NOT_LINKED:
            continue
        is_type = not match["call"] and not FUNCTION.match(after) and (
            "::" in match["name"] or name in OBJECTS or OBJECT.match(after))
        if is_type:
            name = OBJECTS.get(name, name)
        if name in addresses():
            return addresses()[name][0 if is_type else -1]
        # The values of an enumeration are in the page of the enumeration
        parent = name.rpartition("::")[0]
        if parent not in ("", "matplot", "std") and parent in addresses():
            return addresses()[parent][0]
    return None


def attributes(address, page):
    """Return the attributes of the link from a page to an address."""
    if address.startswith("https:"):
        return {"href": address, "target": "_blank", "rel": "noopener"}
    return {"href": posixpath.relpath(address, posixpath.dirname(page) or ".")}


class ReferenceLink(ReferenceInlineProcessor):
    """The links [text][name] where the name starts with `matplot::` or `std::`."""

    def evalId(self, data, index, text):
        match = self.RE_LINK.match(data, pos=index)
        if not match or not match[1].startswith(("matplot::", "std::")):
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
            raise ValueError("%s: %s is not in the API reference or in cppreference" % (page, name))
        link = self.makeTag("", None, text)
        link.attrib.update(attributes(addresses()[name][0], page))
        return link, m.start(0), end


class CodeLinks(Treeprocessor):
    """The links from names in backticks."""

    def run(self, root):
        self.page = ContextPreprocessor.from_markdown(self.md).page.path
        self.visit(root)

    def visit(self, parent):
        for position, element in enumerate(parent):
            if element.tag in SKIPPED:
                continue
            if element.tag != "code":
                self.visit(element)
                continue
            classes = element.get("class", "").split()
            address = None
            if "no-link" not in classes:
                address = address_of(self.text(element), element.tail or "")
            if address:
                link = ElementTree.Element("a", attributes(address, self.page))
                link.tail, element.tail = element.tail, None
                link.append(element)
                parent[position] = link

    def text(self, element):
        """Return the code, which Markdown may keep apart from the element."""
        text = element.text or ""
        kept = HTML_PLACEHOLDER_RE.fullmatch(text)
        if kept:
            text = self.md.htmlStash.rawHtmlBlocks[int(kept[1])]
        return html.unescape(text) if isinstance(text, str) else ""


class ReferenceLinks(Extension):
    def extendMarkdown(self, md):
        # Before the links to [text][id] of Markdown, which have priority 170
        md.inlinePatterns.register(ReferenceLink(REFERENCE_RE, md), "reference_links", 175)
        # After the { .no-link } of attr_list, which has priority 8
        md.treeprocessors.register(CodeLinks(md), "code_links", 7.8)


def makeExtension(**kwargs):
    return ReferenceLinks(**kwargs)
