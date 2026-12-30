#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Parse a Markdown page of the website into sections, blocks and sentences.

It reads the Markdown the website uses (Python-Markdown with the extensions of
`docs/mkdocs.yml`), with the standard library only. It is not a full Markdown
parser: it has what the rules of `check_prose.py` need.

    page = markdown_pages.parse(text)

`page.blocks` is the tree of blocks in the order of the page. Each `Block` has a
`kind`, its first and last 1-based line (`line`, `end`), its `children` and, when
it has text, an `Inline` in `text`. The kinds:

- `front-matter`, with the page title in `text` when it has one
- `heading`, with `level` and `text`
- `paragraph`, `footnote`, each with `text`
- `html`, whose `cell` children are the texts between its block tags. After a
  tag with `markdown`, the lines are read as Markdown
- `term` with `text`, and `definition` with the blocks of a definition list
- `list` of `item` blocks. The text of an item is its first child, a
  `paragraph`, and what is nested comes after it
- `table` of `cell` blocks
- `quote`, and `box` for `!!!`, `???` and `===`, with its title in `text`
- `image` (a paragraph of pictures, with at most a short caption), `code`, `diagram`, `math`,
  `include` (`--8<--`), `comment`, `rule`

A construct that is not understood, or not closed, is read as text.

`page.walk()` yields `(block, parents)` for every block of the tree, and
`page.containers()` each list of sibling blocks: the page, the content of a box,
a quote or a list item. `page.sections` is the tree of `Section`, one for each
heading, with its `level`, `title`, `line`, its own `blocks` and `subsections`.

An `Inline` has the `sentences` of a block and the `alts` of its pictures, also
split into sentences. A `Sentence` has:

- `text`: the sentence as a reader sees it, without the addresses of links,
  emphasis marks, attribute lists, footnote marks and HTML tags. Inline code
  stays, in backticks, and citations show as they are written
- `plain`: the same, where inline code and citations are the character `CODE`,
  so that a rule cannot mistake code for words
- `line`, `end`: the lines it is on
- `lead`: the position in `plain` where the text after a leading bold text or
  link starts, or None

To write a rule, add to `check_prose.py` a function that takes the `Page` and
yields `Finding`, and add it to `RULES`. `titles(page)` there gives headings and
box titles. A rule on the shape of the page uses `page.containers()` or
`page.sections`. A rule on words uses the sentences of `page.walk()`.
"""

import re

CODE = "\x00"
# Behind each `CODE`, while a block is parsed, a private character says what it stands for
_FIRST = 0xE000
_OPEN = "\x01"
_CLOSE = "\x02"

FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})\s*([^`]*)$")
HEADING = re.compile(r"^ {0,3}(#{1,6})(?!#)\s*(.*?)\s*$")
SETEXT = re.compile(r"^ {0,3}(=+|-+)\s*$")
BOX = re.compile(r"^ {0,3}(!!!|\?\?\?\+?|===[!+]*)\s+(.*)$")
ITEM = re.compile(r"^( {0,3})([-*+]|\d{1,9}[.)])(\s+)(.*)$")
RULE_LINE = re.compile(r"^ {0,3}([-*_])(?:\s*\1){2,}\s*$")
QUOTE = re.compile(r"^ {0,3}>\s?")
_BLOCK_TAGS = ("address|article|aside|caption|center|dd|details|div|dl|dt|figcaption|figure|footer|h[1-6]|header|hr|"
               "iframe|li|main|nav|ol|p|picture|section|source|summary|table|tbody|td|tfoot|th|thead|tr|ul|video|svg")
HTML_START = re.compile(r"^ {0,3}</?(?:%s|br|img|pre|script|style)\b" % _BLOCK_TAGS, re.IGNORECASE)
# A tag that ends the text before it
BLOCK_TAG = re.compile(r"</?(?:%s)\b[^<>]*>" % _BLOCK_TAGS, re.IGNORECASE)
# A line that only opens a tag whose content is Markdown
MARKDOWN_TAG = re.compile(r"^ *<[A-Za-z][^<>]*\smarkdown(?=[\s=>/])[^<>]*>\s*$")
# Tags whose content is code
CODE_TAG = re.compile(r"^ {0,3}<(pre|script|style)\b", re.IGNORECASE)
INCLUDE = re.compile(r"^\s*-+8<-+")
FOOTNOTE = re.compile(r"^ {0,3}\[\^[^\]]+\]:\s*(.*)$")
# A link definition or an abbreviation, which show nothing
DEFINITION = re.compile(r"^ {0,3}(?:\*\[[^\]]*\]:.*|\[[^\]^@][^\]]*\]:\s*(?:<[^<>]*>|\S+)"
                        r"(?:\s+(?:\"[^\"]*\"|'[^']*'|\([^()]*\)))?\s*)$")
# An item of a definition list, after its term
DEFINITION_ITEM = re.compile(r"^ {0,3}:[ ]{1,3}(\S.*)$")
TABLE_DELIMITER = re.compile(r"^\s*\|?\s*:?-+:?\s*(?:\|\s*:?-+:?\s*)*\|?\s*$")

# A paragraph with pictures and at most this many words is a picture with its caption
CAPTION_WORDS = 8

# A period after one of these does not end a sentence
ABBREVIATIONS = ("e.g.", "i.e.", "vs.", "cf.", "al.", "approx.", "Fig.", "Eq.", "Sec.", "Dr.", "Mr.", "St.")


class Sentence:
    def __init__(self, text, plain, line, end, lead=None):
        self.text = text
        self.plain = plain
        self.line = line
        self.end = end
        self.lead = lead


class Inline:
    """The text of a block: its sentences and the alternative texts of its pictures."""

    def __init__(self, raw, line):
        self.line = line
        self.images = 0
        self.sentences = []
        self.alts = []
        self._parse(raw)

    def words(self):
        """Return the number of words of the sentences."""
        return sum(len(re.findall(r"(?:\w|\x00)[^\s]*", s.plain)) for s in self.sentences)

    def _parse(self, raw):
        stored = []

        def keep(shown, newlines=0):
            stored.append(shown)
            return CODE + chr(_FIRST + len(stored) - 1) + "\n" * newlines

        # Inline code and comments, together, so that neither opens inside the other
        def code_or_comment(match):
            if match.group(0).startswith("<!--"):
                return "\n" * match.group(0).count("\n")
            return keep(match.group(0).replace("\n", " "), match.group(0).count("\n"))

        text = raw.replace(CODE, "").replace(_OPEN, "").replace(_CLOSE, "")
        text = re.sub(r"<!--.*?-->|(?<![`\\])(`+)(?!`).+?(?<!`)\1(?!`)", code_or_comment, text, flags=re.DOTALL)
        text = re.sub(r"\[@[^\]]*\]", lambda m: keep(m.group(0).replace("\n", " "), m.group(0).count("\n")), text)
        text = re.sub(r"\[\^[^\]]+\]", lambda m: "\n" * m.group(0).count("\n"), text)
        # As pymdownx.arithmatex: no space inside the dollars, so that two amounts are not math
        math = r"(?<![\\$])\$\$[^$\n]+\$\$|(?<![\\$])\$(?![\s$])(?:\\.|[^\\$\n])+?(?<![\s\\])\$(?!\$)|\\\(.*?\\\)"
        text = re.sub(math, lambda m: keep(m.group(0)), text)

        def image(match):
            self.images += 1
            alt = match.group(1)
            if alt.strip():
                line = self.line + match.string[:match.start()].count("\n")
                self.alts.extend(self._split(alt, line, stored, lead=False))
            return "\n" * match.group(0).count("\n")

        target = r"\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)"
        text = re.sub(r"!\[((?:[^\[\]]|\[[^\[\]]*\])*)\](?:%s|\[[^\]]*\])" % target, image, text)
        text = re.sub(r"<img\b[^>]*>", lambda m: self._html_image(m, stored), text)
        link = r"(?<!\\)\[((?:[^\[\]]|\[(?:[^\[\]]|\[[^\[\]]*\])*\])*)\](?:%s|\[[^\]]*\])" % target
        for _ in range(2):
            text = re.sub(link, lambda m: _OPEN + m.group(1) + _CLOSE + "\n" * (m.group(0).count("\n") - m.group(1).count("\n")), text)
        text = re.sub(r"<((?:https?|mailto):[^>\s]*)>|\bhttps?://[^\s<>)]+[^\s<>).,:;!?]", lambda m: keep(m.group(0)), text)
        text = re.sub(r"\{:?\s*(?:[#.]|[\w-]+=)[^{}\n]*\}", "", text)
        text = re.sub(r":(?:material|octicons|fontawesome|simple)-[a-z0-9-]+:", "", text)
        # A reference mark after a period goes before it, so that the sentence still ends
        text = re.sub(r"([.!?:])<sup>([^\n]*?)</sup>", r" \2\1", text)
        text = re.sub(r"<br\b[^<>]*>", lambda m: " " + "\n" * m.group(0).count("\n"), text)
        text = re.sub(r"</?[A-Za-z][^<>]*>", lambda m: "\n" * m.group(0).count("\n"), text)
        text = re.sub(r"(\*\*|__)(?=\S)(.+?)(?<=\S)\1", lambda m: _OPEN + m.group(2) + _CLOSE, text, flags=re.DOTALL)
        text = re.sub(r"(?<![\w*])\*(?=[^\s*])|(?<=[^\s*])\*(?![\w*])|(?<!\w)_(?=[^\s_])|(?<=[^\s_])_(?!\w)|~~", "", text)
        text = re.sub(r"&(?:amp);", "&", text)
        text = re.sub(r"\\([\\`*_{}\[\]()#+.!|<>-])", r"\1", text)
        self.sentences = self._split(text, self.line, stored, lead=True)

    def _html_image(self, match, stored):
        self.images += 1
        tag = match.group(0)
        alt = re.search(r"\balt\s*=\s*(?:\"([^\"]*)\"|'([^']*)')", tag)
        words = alt and (alt.group(1) or alt.group(2))
        if words and words.strip():
            line = self.line + match.string[:match.start()].count("\n") + tag[:alt.start()].count("\n")
            self.alts.extend(self._split(words, line, stored, lead=False))
        return "\n" * tag.count("\n")

    def _split(self, text, line, stored, lead):
        """Split `text` into sentences. `stored` holds what each `CODE` stands for."""
        # The position after a bold text or a link that starts the block
        lead_end = None
        if lead:
            start = len(text) - len(text.lstrip())
            depth = 0
            for i in range(start, len(text)):
                if text[i] == _OPEN:
                    depth += 1
                elif text[i] == _CLOSE:
                    depth -= 1
                elif i == start:
                    break
                if depth == 0:
                    lead_end = i + 1
                    break
        breaks = []
        for match in re.finditer(r"[.!?]+[\"'\u201d\u2019)\]\x02]*(?=\s+[\"'\u201c\u2018(\[\x01]*[A-Z0-9\x00]|\s*$)", text):
            before = text[:match.start() + 1].replace(_OPEN, "").replace(_CLOSE, "")
            if any(before.endswith(a) and not before[:-len(a)][-1:].isalnum() for a in ABBREVIATIONS):
                continue
            breaks.append(match.end())
        sentences = []
        previous = 0
        for end in breaks + [len(text)]:
            piece = text[previous:end]
            body = piece.strip()
            if body and re.search(r"[\w\x00?]", body):
                skipped = len(piece) - len(piece.lstrip())
                first = line + text[:previous + skipped].count("\n")
                after = None
                if lead_end is not None and previous < lead_end <= end:
                    after = len(_clean(_plain(body[:lead_end - previous - skipped])))
                plain = _clean(_plain(body))
                sentences.append(Sentence(_clean(_shown(body, stored)), plain, first, first + body.count("\n"), after))
            previous = end
        return sentences


def _plain(text):
    """Leave one `CODE` character for each inline code and citation."""
    return re.sub(CODE + ".", CODE, text, flags=re.DOTALL)


def _shown(text, stored):
    """Put back what each `CODE` of `text` stands for."""
    return re.sub(CODE + "(.)", lambda m: _shown(stored[ord(m.group(1)) - _FIRST], stored), text, flags=re.DOTALL)


def _clean(text):
    """Remove the marks of bold texts and links, and join the lines."""
    return re.sub(r"\s+", " ", text.replace(_OPEN, "").replace(_CLOSE, "")).strip()


class Block:
    def __init__(self, kind, line, end, text=None, children=None, level=0):
        self.kind = kind
        self.line = line
        self.end = end
        self.text = text
        self.children = children if children is not None else []
        self.level = level


class Section:
    def __init__(self, level, title, line):
        self.level = level
        self.title = title
        self.line = line
        self.blocks = []
        self.subsections = []


class Page:
    def __init__(self, blocks):
        self.blocks = blocks

    def walk(self):
        """Yield `(block, parents)` for each block, parents first."""
        def visit(blocks, parents):
            for block in blocks:
                yield block, parents
                yield from visit(block.children, parents + (block,))
        yield from visit(self.blocks, ())

    def containers(self):
        """Yield each list of sibling blocks that are read one after another."""
        yield self.blocks
        for block, _ in self.walk():
            if block.kind in ("box", "quote", "item", "definition"):
                yield block.children

    @property
    def sections(self):
        """Return the sections of the page. The one of level 0 holds what is before any heading."""
        root = Section(0, None, 1)
        stack = [root]
        for block in self.blocks:
            if block.kind == "heading":
                while stack[-1].level >= block.level:
                    stack.pop()
                section = Section(block.level, block.text, block.line)
                stack[-1].subsections.append(section)
                stack.append(section)
            else:
                stack[-1].blocks.append(block)
        return [root]


def parse(text):
    """Return the `Page` of the Markdown `text`."""
    lines = [line.rstrip("\r").expandtabs(4) for line in text.split("\n")]
    if lines and lines[-1] == "":
        lines.pop()
    blocks = []
    start = 0
    if lines and lines[0].strip() == "---":
        for i in range(1, len(lines)):
            if lines[i].strip() == "---":
                block = Block("front-matter", 1, i + 1)
                for j in range(1, i):
                    title = re.match(r"^title:\s*[\"']?(.*?)[\"']?\s*$", lines[j])
                    if title:
                        block.text = Inline(title.group(1), j + 1)
                        block.line = block.end = j + 1
                blocks.append(block)
                start = i + 1
                break
    blocks += _blocks(lines[start:], start + 1, False)
    return Page(blocks)


def _indent(line):
    return len(line) - len(line.lstrip(" "))


def _indented(lines, i, width):
    """Return the index after the lines from `i` that are blank or indented by `width`."""
    end = i
    j = i
    while j < len(lines):
        if lines[j].strip():
            if _indent(lines[j]) < width:
                break
            end = j + 1
        j += 1
    return end


def _dedent(lines, width):
    return [line[min(width, _indent(line)):] for line in lines]


def _is_table(lines, i):
    return "|" in lines[i] and i + 1 < len(lines) and "-" in lines[i + 1] and "|" in lines[i + 1] \
        and TABLE_DELIMITER.match(lines[i + 1]) is not None


def _interrupts(lines, i, in_item):
    """Return whether line `i` ends the paragraph before it."""
    line = lines[i]
    return bool(FENCE.match(line) or HEADING.match(line) or BOX.match(line) or QUOTE.match(line)
                or INCLUDE.match(line) or HTML_START.match(line) or line.lstrip().startswith("<!--")
                or DEFINITION_ITEM.match(line) or (in_item and ITEM.match(line)))


def _cells(line):
    """Split a table row into its cells, leaving alone the pipes in code."""
    masked = re.sub(r"(`+).+?\1|\\\|", lambda m: "x" * len(m.group(0)), line)
    cuts = [i for i, c in enumerate(masked) if c == "|"]
    cells = [line[a:b] for a, b in zip([0] + [c + 1 for c in cuts], cuts + [len(line)])]
    if cells and not cells[0].strip():
        cells = cells[1:]
    if cells and not cells[-1].strip():
        cells = cells[:-1]
    return cells


def _text_block(kind, raw, line, end):
    block = Block(kind, line, end, Inline(raw, line))
    if kind == "paragraph" and block.text.images and block.text.words() <= CAPTION_WORDS:
        block.kind = "image"
    return block


def _html_block(lines, first):
    """Return the block of some lines of HTML. Its children are the texts between the block tags."""
    raw = "\n".join(lines)
    raw = re.sub(r"<(pre|script|style)\b.*?</\1>", lambda m: "\n" * m.group(0).count("\n"), raw,
                 flags=re.DOTALL | re.IGNORECASE)
    block = Block("html", first, first + len(lines) - 1)
    number = first
    # The odd pieces are the tags
    for position, piece in enumerate(re.split("(%s)" % BLOCK_TAG.pattern, raw, flags=re.IGNORECASE)):
        newlines = piece.count("\n")
        if position % 2 == 0 and piece.strip():
            skipped = piece[:len(piece) - len(piece.lstrip())].count("\n")
            last = number + skipped + piece.strip().count("\n")
            cell = _text_block("cell", piece.strip(), number + skipped, last)
            if cell.text.sentences or cell.text.images:
                block.children.append(cell)
        number += newlines
    return block


def _blocks(lines, first, in_item):
    """Return the blocks of `lines`, whose first line is the line `first` of the page."""
    blocks = []
    i = 0
    count = len(lines)
    while i < count:
        line = lines[i]
        number = first + i
        if not line.strip():
            i += 1
            continue

        # An opening without its end is read as text, so that nothing after it is lost
        if line.lstrip().startswith("<!--"):
            j = i
            while j < count and "-->" not in lines[j]:
                j += 1
            if j < count and not lines[j].split("-->", 1)[1].strip():
                blocks.append(Block("comment", number, first + j))
                i = j + 1
                continue

        fence = FENCE.match(line)
        if fence:
            mark = fence.group(1)
            j = i + 1
            while j < count and not (lines[j].strip().startswith(mark) and not lines[j].strip().strip(mark[0])):
                j += 1
            if j < count:
                kind = "diagram" if fence.group(2).strip().startswith("mermaid") else "code"
                blocks.append(Block(kind, number, first + j))
                i = j + 1
                continue

        if _indent(line) >= 4:
            j = _indented(lines, i, 4)
            blocks.append(Block("code", number, first + j - 1))
            i = j
            continue

        tag = CODE_TAG.match(line)
        if tag:
            close = "</%s>" % tag.group(1).lower()
            j = i
            while j < count and close not in lines[j].lower():
                j += 1
            if j < count and not lines[j].lower().split(close, 1)[1].strip():
                blocks.append(Block("code", number, first + j))
                i = j + 1
                continue

        if INCLUDE.match(line):
            j = i + 1
            if re.match(r"^\s*-+8<-+\s*$", line):
                while j < count and not INCLUDE.match(lines[j]):
                    j += 1
                j += 1
            if j <= count:
                blocks.append(Block("include", number, first + j - 1))
                i = j
                continue

        math = line.strip()
        if math.startswith(("$$", "\\[")):
            close = "$$" if math.startswith("$$") else "\\]"
            end = None
            if len(math) > 4 and math.endswith(close) and math.count(close) == (2 if close == "$$" else 1):
                end = i
            elif math in ("$$", "\\["):
                # A math block has no empty line
                j = i + 1
                while j < count and lines[j].strip() and not lines[j].strip().endswith(close):
                    j += 1
                if j < count and lines[j].strip():
                    end = j
            if end is not None:
                blocks.append(Block("math", number, first + end))
                i = end + 1
                continue

        heading = HEADING.match(line)
        if heading:
            title = re.sub(r"(?:^|\s+)#+\s*$", "", heading.group(2) or "")
            blocks.append(Block("heading", number, number, Inline(title, number), level=len(heading.group(1))))
            i += 1
            continue

        box = BOX.match(line)
        if box:
            j = _indented(lines, i + 1, 4)
            title = re.search(r"\"(.*)\"", box.group(2))
            text = Inline(title.group(1), number) if title and title.group(1) else None
            children = _blocks(_dedent(lines[i + 1:j], 4), number + 1, False)
            blocks.append(Block("box", number, first + max(j - 1, i), text, children))
            i = max(j, i + 1)
            continue

        if QUOTE.match(line):
            j = i
            inner = []
            while j < count and lines[j].strip() and (QUOTE.match(lines[j]) or not _interrupts(lines, j, False)):
                inner.append(QUOTE.sub("", lines[j]))
                j += 1
            blocks.append(Block("quote", number, first + j - 1, children=_blocks(inner, number, False)))
            i = j
            continue

        definition = DEFINITION_ITEM.match(line)
        if definition:
            # The lines of the paragraph before it are its terms
            if blocks and blocks[-1].kind == "paragraph":
                term = blocks.pop()
                blocks += [_text_block("term", lines[n - first].strip(), n, n) for n in range(term.line, term.end + 1)]
            j = i + 1
            blank = False
            while j < count:
                current = lines[j]
                if not current.strip():
                    blank = True
                elif _indent(current) >= 4:
                    blank = False
                elif blank or DEFINITION_ITEM.match(current) or _interrupts(lines, j, False):
                    break
                j += 1
            while not lines[j - 1].strip():
                j -= 1
            inner = [definition.group(1)] + _dedent(lines[i + 1:j], 4)
            blocks.append(Block("definition", number, first + j - 1, children=_blocks(inner, number, False)))
            i = j
            continue

        if RULE_LINE.match(line):
            blocks.append(Block("rule", number, number))
            i += 1
            continue

        if _is_table(lines, i):
            j = i + 2
            while j < count and lines[j].strip() and "|" in lines[j]:
                j += 1
            rows = [i] + list(range(i + 2, j))
            cells = [_text_block("cell", cell.strip(), first + r, first + r)
                     for r in rows for cell in _cells(lines[r]) if cell.strip()]
            blocks.append(Block("table", number, first + j - 1, children=cells))
            i = j
            continue

        item = ITEM.match(line)
        if item:
            items = []
            j = i
            while j < count:
                item = ITEM.match(lines[j])
                if not item or RULE_LINE.match(lines[j]):
                    break
                width = len(item.group(1)) + len(item.group(2)) + len(item.group(3))
                content = [re.sub(r"^\[[ xX]\]\s+", "", item.group(4))]
                k = j + 1
                blank = False
                while k < count:
                    current = lines[k]
                    if not current.strip():
                        blank = True
                    elif _indent(current) >= 2 and (_indent(current) > len(item.group(1)) + 1):
                        blank = False
                    elif blank or ITEM.match(current) or _interrupts(lines, k, False):
                        break
                    content.append(current)
                    k += 1
                while len(content) > 1 and not content[-1].strip():
                    content.pop()
                rest = content[1:]
                step = min([_indent(r) for r in rest if r.strip() and _indent(r) >= 2] or [4])
                inner = [content[0]] + _dedent(rest, min(max(step, min(width, 4)), 4))
                items.append(Block("item", first + j, first + j + len(content) - 1,
                                   children=_blocks(inner, first + j, True)))
                j += len(content)
                following = j
                while following < count and not lines[following].strip():
                    following += 1
                if following < count and ITEM.match(lines[following]):
                    j = following
            end = items[-1].end
            blocks.append(Block("list", number, end, children=items))
            i = end - first + 1
            continue

        if HTML_START.match(line):
            j = i + 1
            while not MARKDOWN_TAG.match(lines[j - 1]) and j < count and lines[j].strip() \
                    and not FENCE.match(lines[j]) and not CODE_TAG.match(lines[j]):
                j += 1
            blocks.append(_html_block(lines[i:j], number))
            i = j
            continue

        footnote = FOOTNOTE.match(line)
        if footnote:
            j = _indented(lines, i + 1, 4)
            raw = "\n".join([footnote.group(1)] + [r.strip() for r in lines[i + 1:j]])
            blocks.append(_text_block("footnote", raw, number, first + max(j - 1, i)))
            i = max(j, i + 1)
            continue

        if DEFINITION.match(line):
            i += 1
            continue

        j = i + 1
        level = 0
        while j < count and lines[j].strip():
            setext = SETEXT.match(lines[j])
            if setext:
                level = 1 if setext.group(1)[0] == "=" else 2
                break
            if _interrupts(lines, j, in_item) or _is_table(lines, j):
                break
            j += 1
        raw = "\n".join(re.sub(r"^\s*:\s{3}", "", r).strip() for r in lines[i:j])
        if level:
            blocks.append(Block("heading", number, first + j, Inline(raw, number), level=level))
            j += 1
        else:
            blocks.append(_text_block("paragraph", raw, number, first + j - 1))
        i = j
    return blocks
