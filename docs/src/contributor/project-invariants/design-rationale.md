# Design Rationale { #rationale }

Each important decision has a page in [Reference, Design Rationale](../../reference/design-rationale/index.md), with three parts in this order: the decision and its reasons, in free sections, then "For contributors" and "For users". The last two are copied into the guides, so each one has marks around it:

````markdown
## For contributors

<!-- ;--8<-- [start:contributors] -->
The rule to keep in the code.

**Checked by:** review.
<!-- ;--8<-- [end:contributors] -->
````

Studies of other work go to [Reference, Research](../../reference/research/index.md), not to these pages. Research is true without Matplot++: the practice of others, the existing tools, and the pros and cons of alternatives. A rationale page has the decision of Matplot++ and its reasons, and can name a finding it rests on in one sentence, with a link to the research.

After `**Checked by:**`, write what checks the rule, such as the name of a linter or a test, or `review` when only a code review does. In these two parts, all the text goes between the marks, and nothing comes after "For users". This page includes the part for contributors:

````markdown
;--8<-- "docs/src/reference/design-rationale/reactive-figures.md:contributors"
````

A page of the User Guide includes the part for users in a box, with a link to the full page below it:

````markdown
??? design "Design rationale: two modes"

    ;--8<-- "docs/src/reference/design-rationale/reactive-figures.md:users"

    [The full design rationale](../../reference/design-rationale/reactive-figures.md)
````

The two shared parts have no relative links, which would break in another folder. Use links by name, such as `[quiet mode][glossary]` and `[@key]`, or full addresses.

CI checks the pages. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```

## Design Goals

--8<-- "docs/src/reference/design-rationale/design-goals.md:contributors"

[The full design rationale](../../reference/design-rationale/design-goals.md)

## A Native C++ Library

--8<-- "docs/src/reference/design-rationale/native-cpp-library.md:contributors"

[The full design rationale](../../reference/design-rationale/native-cpp-library.md)

## Functions and Objects

--8<-- "docs/src/reference/design-rationale/functions-and-objects.md:contributors"

[The full design rationale](../../reference/design-rationale/functions-and-objects.md)

## Reactive Figures

--8<-- "docs/src/reference/design-rationale/reactive-figures.md:contributors"

[The full design rationale](../../reference/design-rationale/reactive-figures.md)

## Any Range as Data

--8<-- "docs/src/reference/design-rationale/any-range-as-data.md:contributors"

[The full design rationale](../../reference/design-rationale/any-range-as-data.md)

## Method Chaining

--8<-- "docs/src/reference/design-rationale/method-chaining.md:contributors"

[The full design rationale](../../reference/design-rationale/method-chaining.md)

## A Separate Backend Interface

--8<-- "docs/src/reference/design-rationale/backend-interface.md:contributors"

[The full design rationale](../../reference/design-rationale/backend-interface.md)

## Gnuplot by Default

--8<-- "docs/src/reference/design-rationale/gnuplot-by-default.md:contributors"

[The full design rationale](../../reference/design-rationale/gnuplot-by-default.md)
