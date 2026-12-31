# Organization

The website has guides to read, a gallery to look at, and a reference to look things up. The kind of reading decides the place of a page, not its topic. The colors of a plot, for example, are explained in a guide, shown in the gallery and listed in the reference.

## Guides

A guide is for a person who is learning. It is read in order, at least at first, so each part can use the ones before it. The User Guide and this Contributor Guide have the same shape, for two different readers:

1. **Getting started.** The shortest way from nothing to a first result. It has only the steps that everyone needs, and it sends each kind of reader to a good place to continue.
2. **Common tasks.** Whole examples of things that people often come to do. A reader finds their own problem here, or one close to it, and adapts the code before knowing the details of the library.
3. **Topics.** The largest part, with one section for each idea that a person has to learn. A page starts from something the reader can do and explains the idea with it, so the explanation and the instructions stay together.
4. **The way out.** The last pages are about life after the guide. A user joins the community, and a contributor closes the loop on a contribution.

A new page goes in the part that fits the state of its reader. Somebody with a problem and no knowledge of the library needs a common task. Somebody who already draws plots and needs control over one thing needs a topic.

??? design "Design rationale: one shape for both guides"

    A contributor is also a person who starts, does common things, and then learns the details. With the same shape in both guides, a reader of one already knows the way around the other.

??? design "Design rationale: explanations beside instructions"

    Some projects keep tutorials, instructions and explanations in separate sections. For a library, a good example is already a tutorial, and it is hard to follow without its explanation. Separate sections would split one idea over several pages, so a topic has all of it.

## Gallery

The gallery is for a person who knows the picture they want, or wants to see the possibilities. It has simple examples of every kind of plot, each with its picture and its code. There is little text, because the reader compares pictures and copies code.

An example shows one plot with the least code that draws it. The story of a real problem, or a program with several figures, is a common task of the User Guide instead.

??? design "Design rationale: a gallery apart from the guides"

    A guide has an order, and its pages would grow long with every variation of every plot. In the gallery each variation has a place of its own, and a guide links to it.

## Reference

The reference is for a person with a precise question, who arrives from a search or a link and leaves with the answer. Nobody reads it in order. It has three kinds of content:

- **Generated pages.** The API, the glossary, the literature, the releases and the contributors come from one source each, such as the comments of the headers. No page is edited by hand, so it cannot disagree with its source.
- **Background.** The design rationale has the reason of each decision, and the research has the facts behind them. A guide shows only the part of a reason that affects its reader, in a box such as the ones on this page.
- **Utilities.** The programs that come with the library, such as the bootstrap script, with each option and message. These pages are written by hand.

The other sections refer to these pages by name: a function in backticks, a term, or the key of a citation becomes a link. The build fails on a term or a key that does not exist, and a check fails on an entry of the literature that is never cited. A function in backticks that is not in the reference stays as code, with no link and no error.

??? design "Design rationale: checks for every reference"

    A generated page is only useful when the rest of the website points to it. A term or a citation that is removed would leave broken links in many pages, and nobody would notice. A check finds them in the same change.

## One Home for Each Fact

A fact is explained in one page, and the other pages link to it. A page that needs a sentence from another one includes the text from its file instead of a copy. Two copies start equal, one of them is updated, and the reader of the other is misled.

## Lists of Links

The menu is already a list of the pages, so a page does not repeat it. A list of links has a reason to exist only when it adds something the menu cannot say, such as the case in which a reader needs each page. [Next Steps](brand.md#end-of-a-page) is the element for that.

The rules with an automatic check, such as the ones for links, code and titles, are in the [Project Invariants](../project-invariants/documentation.md).
