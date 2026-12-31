# Brand

The look and voice of Matplot++, on the website and everywhere else.

## Name and Tagline

- Write the name as **Matplot++**, never "matplot++" or "Matplotplusplus" in a text.
- The tagline is **The C++ graphics library for data visualization**. Keep it as it is, with "The".

## Icon

A line plot that draws the letter M, with a plus on each peak: M++.

![Icon](../../img/logo.svg#only-light){ width="96" }
![Icon](../../img/logo-dark.svg#only-dark){ width="96" }

| File in `docs/src/img` | Use |
|---|---|
| `logo.svg` | Light backgrounds |
| `logo-dark.svg` | Dark backgrounds |
| `favicon.svg` | Browser tabs. Its colors work on light and dark tabs. |
| `plusplus.svg`, `plusplus-dark.svg` | The two large plus signs of the name. Only for the name in a large size, never as an icon. |
| `cover.png` | The README and links to the website |

## Colors

| Color | Light mode | Dark mode | Use |
|---|---|---|---|
| Blue | `#0072bd` | `#3d9fe6` | Links, buttons and the first plus |
| Orange | `#d95319` | `#f0703a` | The second plus |
| Purple | `#7e2f8e` | `#b86bc9` | Only where the two large plus signs overlap |
| Ink | `#16203a` | `#eceff5` | Name, headings and text |
| Page | `#ffffff` | `#12151d` | Background |

Blue, orange and purple are default colors of the plots. The page stays white and ink, so that the plots are the most colorful part of it. The brand doesn't change the colors of the plots.

## Letters

- [Archivo](https://fonts.google.com/specimen/Archivo) for everything except code. Only the name and the page titles use its widest and heaviest letters. They're hard to read when small, so sections and menus use the normal width.
- [Red Hat Mono](https://fonts.google.com/specimen/Red+Hat+Mono) for code.

## Drawings

- **Graph paper** goes behind the banner of the home page, the page titles and the footer. Don't put it behind paragraphs.
- **Contour lines** go behind "Reasons to Use Matplot++" on the home page and behind [Next Steps](#end-of-a-page). Keep them pale, and put any text over them on a solid card.

## End of a Page

The `next-steps` element closes a guide page. A reader who sees its contour lines knows that the page is over, and picks a way by their own case. The [end of this page](#next-steps) is a real one.

```markdown
<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-image-search: **You know the picture you want**

    Find it in the [gallery](../../gallery/index.md) and copy its code.

</div>

</div>
```

| Part | Rule |
| --- | --- |
| Heading | `Next Steps`, a level 2 section at the very end of the page |
| Bold text | The situation of the reader, not the title of a page |
| Sentence | One short sentence, with 1 to 3 links |
| Choice | Only situations that are likely for a reader of that page. A reader who just installed the library does not want to change it yet |
| Icon | One `:material-...:` icon that fits the situation |

- Add one only where a reader has different ways to go. A list of the pages near this one is not a reason.
- A router page, such as [Getting Started](../../user/getting-started/index.md), uses the same cards without the heading.

## Text

Write short facts, and don't sell. Only the tagline makes a big claim.

| Write | Don't write |
|---|---|
| Most plots take one line of code. | Incredibly powerful plots with zero effort! |
| Matplot++ draws with gnuplot, so install gnuplot first. | Don't worry, there's just one tiny thing to install. |
| Use `plot` to draw y against x. | The `plot` function is a function that can be used to plot data. |

The styles are in `docs/src/stylesheets/extra.css`.

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-web: **You are changing the website**

    See the parts of the site and the command that builds them in [Website](website.md).

- :material-file-document-edit: **You are writing a page**

    Find the section for your content in [Organization](organization.md).

</div>

</div>
