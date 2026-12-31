# Documentation

## Every Page in the Menu { #menu }

A page that no menu entry names is found only by a search. CI checks that each page under `docs/src` is in the `nav` list of `docs/mkdocs.yml`.

A page that stays out on purpose goes in `not_in_nav` of the same file:

```yaml
not_in_nav: |
  /user/some-page.md
```

A new page in neither list fails:

```text
menu: docs/src/contributor/example.md is not in the menu; add it to `nav` in docs/mkdocs.yml, or to `not_in_nav` to leave it out
```

The fix is a line in `nav`, or in `not_in_nav` when readers should not find the page.

!!! guard "Guard"

    `utils/lint/check_menu.py`, the `menu` guard of `lint.py`, names each page outside the menu. It compares whole files, so it runs only when the change touched a page or `docs/mkdocs.yml`, and it does not check the order of the menu.

## Links to Existing Files { #markdown-links }

A link to a file that does not exist is a dead end. CI checks the links and the pictures of the Markdown files a change touched. A target is valid when it exists relative to the Markdown file, for a link or a picture, or relative to the repository, for a file included with `--8<--`.

```text
markdown-links: docs/src/contributor/example.md:5: link to a file that does not exist: no-such-page.md
```

The fix is the address of the file, or the file itself.

!!! guard "Guard"

    `utils/lint/check_markdown_links.py`, the `markdown-links` guard of `lint.py`, compares the targets with the files git knows, so a link to an ignored file, or one with the wrong case, fails too. Web addresses and the `#section` of a link are not checked, and a link inside code is not a link. With `--all` it also finds the links of pages the change did not touch, such as a link to a file that moved.

## C++ From Tested Files { #code-in-the-pages }

The C++ of the guides is compiled and run, so a page cannot show code that stopped working. The blocks of the User Guide, the Contributor Guide and the pages of `docs/src/reference/design-rationale` and `docs/src/reference/research` live in `tests/documentation`, and a page includes them by name:

````markdown
```cpp
;--8<-- "tests/documentation/data_arguments.cpp:range"
```
````

A block of C++ written in the page fails:

```text
code-in-the-pages: docs/src/contributor/example.md:17: C++ written by hand; include it from tests/documentation, or write <!-- not tested: <reason> --> in the line before the block
```

Move the code to a file of `tests/documentation`, mark the part the page shows, and include that name. The indentation of the section is removed:

<!-- not tested: the marks around a section -->
```cpp
// ;--8<-- [start:range]
deque<int> y = {6,3,8,2,5};
plot(y);
// ;--8<-- [end:range]
```

A block that is not meant to compile, such as a signature or the wrong way to do something, says why in the line before its fence:

````markdown
<!-- not tested: a signature -->
```cpp
line_handle plot(const std::vector<double> &y);
```
````

A new `.cpp` file of that directory becomes a test on its own. It opens no window and needs no gnuplot, so it starts with `figure_no_backend(true)`, outside the marked sections. Code that shows, saves or resizes a figure goes in a function that `main` does not call.

A page can also include a whole program of `examples/gallery`, of `examples/scenarios`, which the examples build, or of `tests/integration`, which CI builds against the installed library.

!!! guard "Guard"

    `utils/lint/check_snippets.py`, the `code-in-the-pages` guard of `lint.py`, judges the blocks the change touched, or every block with `--all`. It does not run the code: the tests `documentation_*` compile and run the files of `tests/documentation`.

## Cited References { #literature }

A reference that no page cites is a leftover, and a citation of a key that no entry defines is a broken link. The entries are in `docs/literature.bib`, and a page cites one by its key:

```markdown
Matplotlib [@hunter2007] had that philosophy. Two works [@barrett2005; @zakai2011].
```

The key shows as a link to [Literature](../../reference/literature.md), with the whole citation as its tooltip.

A key that is not in the file fails, as it does in the build of the website:

```text
literature: docs/src/contributor/example.md:15: @nosuchkey2099 is not in docs/literature.bib
```

The fix is the key of the entry, or a new entry. A reference that stays without a citation on purpose says why:

```bibtex
  uncited = {why this reference stays without a citation}
```

No reference needs this field today.

!!! guard "Guard"

    `utils/lint/check_literature.py`, the `literature` guard of `lint.py`, checks that each entry is cited and that no key is repeated. It compares whole files, so it runs only when the change touched a page or `docs/literature.bib`. Citations in code and in HTML comments do not count.

## Glossary Terms { #glossary }

A term links to its definition, so a reader sees the same definition in every page. The terms and their other names are in `docs/glossary.yml`:

```yaml
- term: quiet mode
  also: [non-reactive mode]
  definition: Figures in quiet mode are updated by calling the functions draw() or show().
```

A page links to a term where it first matters:

```markdown
Figures in [quiet mode][glossary] are updated by calling `draw()`.
```

A term shows with its definition as the tooltip. A term that is not in the file stops the build of the website:

```text
ValueError: user/term-example.md: "quiet mod" is not in docs/glossary.yml
```

Write the term of the file, or add the new term to `docs/glossary.yml` with its other names and its definition.

!!! guard "Guard"

    The build of the website makes the link of each term from the file. No linter checks that a page links to a term where a reader needs it.

## The Parts of a Design Rationale { #rationale }

An important decision has a page in [Design Rationale](../../reference/design-rationale/index.md) with its reasons, so the reason is written once and every guide shows the parts it needs. The page has three parts in this order: the decision and its reasons, in free sections, then `## For contributors` and `## For users`. The last two end the page, and each one holds all its text between marks:

````markdown
## For contributors

<!-- ;--8<-- [start:contributors] -->
The rule to keep in the code.

**Checked by:** review.
<!-- ;--8<-- [end:contributors] -->
````

The part for contributors also says what checks the rule, after `**Checked by:**`: a linter, a test, or `review` when only a code review does. Nothing comes after the part for users. A part that is missing, out of place or without its marks fails:

```text
rationale: docs/src/reference/design-rationale/example.md:1: needs exactly one `## For users`
```

A guide includes a part by name:

````markdown
;--8<-- "docs/src/reference/design-rationale/reactive-figures.md:contributors"
````

The Contributor Guide includes each part for contributors as it is, in [C++ Conventions](cpp.md). A page of the User Guide shows a part for users in a box, with a link to the full page below it:

````markdown
??? design "Design rationale: two modes"

    ;--8<-- "docs/src/reference/design-rationale/reactive-figures.md:users"

    [The full design rationale](../../reference/design-rationale/reactive-figures.md)
````

A shared part has no relative link, which would break in another folder. Link by name, such as `[quiet mode][glossary]` and `[@key]`, or write the full address. The studies of other work go to [Research](../../reference/research/index.md). A rationale page holds the decision of Matplot++ and its reasons, and names a finding it rests on in one sentence with a link to the research.

!!! guard "Guard"

    `utils/lint/check_rationale.py`, the `rationale` guard of `lint.py`, checks the three parts, their order, their marks, the line `**Checked by:**` and the relative links. It also checks that a page of the Contributor Guide includes the part for contributors, that a page of the User Guide includes the part for users, and that `index.md` of the folder links to every page. It compares whole files, so it runs only when the change touched a page. It does not read the reasons.

## Text Rules { #text-rules }

The pages read the same way throughout, in short sentences with a visible structure. `python3 -I utils/lint/check_prose.py --all` lists every error of the pages the check reads.

### Question Words { #question-word }

No heading, sentence, list item, table cell or fragment after a colon starts with "what", "how", "why", "which", "who", "whose" or "where", and the same holds for the text after a bold text or a link that starts a list item. The word "when" is an error in a title or a fragment, and a warning at the start of a sentence.

A title that breaks it fails:

```text
question-word: docs/src/contributor/example.md:3: a title starts with "what": "What Goes Wrong"
```

Write the name of the concept instead, so a reader scans the title and knows the subject:

| Error | Fix |
| --- | --- |
| `## What Can Go Wrong` | `## Common Errors` |
| `[Backends](backends.md): how figures are drawn` | `[Backends](backends.md): the drawing of figures` |

### Questions { #question }

No sentence, heading or alternative text of a picture ends with a question mark. A question in a page promises an answer the page does not give.

```text
question: docs/src/contributor/example.md:9: a question: "Is this a real question?"
```

Write the statement the question asks for: the heading `## No Window Opens?` becomes `## Missing Window`.

### Titles With Verbs { #verb-title }

A heading of level 1 to 3, and a title of the menu, is a noun phrase. The pages of the How To section follow the same rule, as in `New Plot Type`.

```text
verb-title: docs/src/contributor/example.md:11: a title starts with the verb "Use", use a noun: "Use a Second Y Axis"
```

The fix is the noun of the concept, as in `## Secondary Y-Axis`. The linter knows a list of verbs, `VERBS` in `utils/lint/check_prose.py`, and no grammar, so a title such as `Color Order` passes and `Color the Background` fails.

### Walls of Text { #wall-of-text }

Text has a visible structure: at most 2 paragraphs in a row, and at most 80 words in a paragraph. A list, table, picture, diagram, code block, box or heading ends the run.

```text
wall-of-text: docs/src/contributor/example.md:23: a paragraph of 90 words, at most 80
```

The fix is a shorter paragraph, or a list, a table or a heading for the parts of it.

### Parentheses in Titles { #parentheses-title }

A heading has no plain word in parentheses. Code, such as `cla()`, and acronyms are fine.

```text
parentheses-title: docs/src/contributor/example.md:13: a title has words in parentheses: "Saving (Manually)"
```

The fix is the word on its own, as in `## Manual Saving`.

### Exceptions { #text-exceptions }

No line is silenced with a marker: a real case that a rule gets wrong needs a new narrow rule in the code of the linter. One exception is in place, the name of the How To section of this guide, as a whole title, table cell or link.

!!! guard "Guard"

    `utils/lint/check_prose.py`, the `prose` guard of `lint.py`, reports the five rules on the lines the change touched, and on every page with `--all`. It reads the pages, the glossary and the titles of the menu, except the gallery, the titles of the Gallery menu, and the pages that the build generates, such as the reference of the API. A warning never fails the run.

## A Page for Each Gallery Example { #gallery }

The gallery is the quick reference of the plot types, so every example has a page. A page of `docs/src/gallery` shows an example of `examples/gallery` and includes its code:

````markdown
```cpp
;--8<-- "examples/gallery/line_plot/plot/plot_4.cpp"
```
````

An example with no page fails:

```text
gallery: examples/gallery/line_plot/plot/plot_4.cpp has no page in docs/src/gallery/; add one, or move the example out of examples/gallery/ if it is not for the gallery
```

The fix is a page that includes the code. An example that is not for the gallery belongs in another directory of `examples/`.

!!! guard "Guard"

    `utils/lint/check_gallery.py`, the `gallery` guard of `lint.py`, looks for an include of each `.cpp` of `examples/gallery`. It compares whole files, so it runs only when the change touched an example or a page of the gallery.

## Comments of the Public API { #reference }

Every public symbol has a comment with a summary, its parameters and its return value, so the reference answers for the library without reading its code. The comment goes on the declaration:

```cpp
--8<-- "tests/documentation/website.cpp:comment"
```

A symbol without one, or with a comment written in another form, fails:

```text
reference: some comments are missing or do not follow the rules
```

The fix is a comment in the form of the example. An overloaded function has one page, whose summary comes from the comments of the overloads when they say the same thing, or from `docs/mrdocs/extensions/overloads.js` otherwise. A name that users do not need is listed in `docs/mrdocs.yml`: a name in `implementation-defined`, such as `matplot::detail`, has no page, and a signature shows it as `/* implementation-defined */`. A name in `see-below`, such as `matplot::NotAxesHandle`, keeps its page and its comment, without the implementation.

!!! guard "Guard"

    `utils/lint/check_reference.py`, run by the `docs` job, and not by `lint.py`, because it needs MrDocs. MrDocs finds what is missing, with the settings in `docs/mrdocs.yml` and our rules in `docs/mrdocs/extensions/documentation.js`. It reads the headers, so it cannot tell whether a comment is true.

## Addresses of the Reference { #reference-addresses }

The address of a page of the reference depends on the headers and not on the system that ran the generator, so a link from another website keeps working. The function `plot` has its page at `reference/matplot/plot/`. The page of a single overload, such as `reference/matplot/plot-1/`, carries the number of the overload in the order of the headers, so it moves when an overload is added. Link to the page of the function. The criteria are in `docs/mrdocs/extensions/pretty-anchors.js`.

!!! guard "Guard"

    The build of the website stops when two pages of the reference get the same address. MrDocs writes the names of our reference to `docs/src/reference/reference.tag.xml`, which the links of the pages use.

## A Website With No Warning { #website }

The website builds with no warning, so a link to a page that does not exist, an include with no file or a term with no definition stops the build of the website instead of reaching a reader.

```bash
.venv/bin/python docs/build.py
```

The build replaces `docs/site` and the pages it generates under `docs/src/reference`, so an edit there is lost.

!!! guard "Guard"

    `docs/build.py`, which builds the website with `--strict` and runs in the `docs` job and in your checkout. The `--serve` preview shows the warnings and keeps going. The build also runs the generator of the reference, which needs CMake, a compiler and the image libraries that the job installs.
