// Pretty anchors: the names of the pages, such as matplot/plot.md.
//
// MrDocs tells symbols with the same name apart with part of a hash, as in plot-0ed.md.
// The hash depends on the system, so a link from another website could break. Here, the
// anchors depend only on our headers:
//
//   matplot/plot.md             all the overloads of a function, or a type
//   matplot/plot-1.md           each overload, in the order of the headers
//   matplot/line-function.md    a function with the same name as a type
//
// Symbols with the same anchor go through CRITERIA, one by one, until all of them are
// different. It is an error when they are still the same after the last one.

// The first of these kinds in a group keeps the plain name
const KINDS = ["namespace", "record", "enum", "typedef", "concept", "variable", "function"];

/**
 * Tell x_data and X_data apart, which are the same file in some systems.
 *
 * The name with fewer uppercase letters stays plain, and the other is X_data-uppercase.
 */
function byCase(symbols) {
    const counts = symbols.map((sym) => sym.name ? sym.name.replace(/[^A-Z]/g, "").length : 0);
    const fewest = Math.min(...counts);
    return counts.map((count) => count === fewest ? "" : "-uppercase");
}

/**
 * Tell a type and a function apart, as in line and line-function.
 */
function byKind(symbols) {
    const kinds = symbols.map((sym) => sym.kind === "overloads" ? "function" : sym.kind);
    const main = KINDS.find((kind) => kinds.includes(kind));
    return kinds.map((kind) => kind === main ? "" : "-" + kind);
}

/**
 * Tell a template and its specializations apart, as in box and box-specialization.
 */
function bySpecialization(symbols) {
    return symbols.map((sym) => sym.template && sym.template.primary ? "-specialization" : "");
}

/**
 * Number the symbols in the order of the headers, as in plot-1 and plot-2.
 *
 * The page with all the overloads stays plain.
 */
function byOrder(symbols) {
    const sorted = symbols.filter((sym) => sym.kind !== "overloads").sort(comparePlaces);
    return symbols.map((sym) => sym.kind === "overloads"
        ? ""
        : "-" + (1 + sorted.findIndex((other) => comparePlaces(sym, other) === 0)));
}

/**
 * Tell functions from the same line of a macro apart, as in f-1-2-parameters.
 */
function byParameters(symbols) {
    return symbols.map((sym) => sym.params ? "-" + sym.params.length + "-parameters" : "");
}

// Each one receives symbols with the same anchor and returns a suffix for each of them
const CRITERIA = [byCase, byKind, bySpecialization, byOrder, byParameters];

/**
 * The place of a symbol in the headers.
 */
function placeOf(sym) {
    return sym.loc.defLoc || sym.loc.loc[0];
}

/**
 * Compare the places of two symbols: negative when `a` comes first, and 0 when they are the same.
 */
function comparePlaces(a, b) {
    const x = placeOf(a);
    const y = placeOf(b);
    if (x.shortPath !== y.shortPath) {
        return x.shortPath < y.shortPath ? -1 : 1;
    }
    return x.lineNumber - y.lineNumber || x.columnNumber - y.columnNumber;
}

/**
 * Step 1: the symbols with a page, each with its anchor without the hash.
 */
function plainAnchors(symbols) {
    return symbols
        .filter((sym) => sym.parent && ["regular", "see-below"].includes(sym.extraction))
        .map((sym) => ({ sym: sym, anchor: sym.anchor.replace(/-[0-9a-fA-F]+$/, "") }));
}

/**
 * Step 2: the groups of pages in the same scope with the same anchor.
 */
function sameAnchor(pages) {
    const groups = new Map();
    for (const page of pages) {
        const key = page.sym.parent + " " + page.anchor.toLowerCase();
        groups.set(key, [...(groups.get(key) || []), page]);
    }
    return [...groups.values()].filter((group) => group.length > 1);
}

/**
 * Step 3: add suffixes to the anchors of a group, until each page has its own.
 *
 * A criterion that gives the same suffix to the whole group is skipped.
 */
function tellApart(group, criteria) {
    if (criteria.length === 0) {
        return;
    }
    const suffixes = criteria[0](group.map((page) => page.sym));
    if (new Set(suffixes).size > 1) {
        group.forEach((page, i) => { page.anchor += suffixes[i]; });
    }
    sameAnchor(group).forEach((rest) => tellApart(rest, criteria.slice(1)));
}

/**
 * Step 4: stop when some pages still have the same anchor.
 */
function checkAnchors(pages) {
    const conflicts = sameAnchor(pages).map((group) => group.map((page) => {
        const place = placeOf(page.sym);
        return page.anchor + " (" + place.shortPath + ":" + place.lineNumber + ")";
    }).join(", "));
    if (conflicts.length > 0) {
        throw new Error("docs/mrdocs/extensions/pretty-anchors.js needs another criterion for symbols"
            + " with the same anchor: " + conflicts.join("; "));
    }
}

mrdocs.register_transform("pretty-anchors", (ctx) => {
    const pages = plainAnchors([...ctx.corpus.symbols]);
    sameAnchor(pages).forEach((group) => tellApart(group, CRITERIA));
    checkAnchors(pages);
    pages.forEach((page) => { page.sym.anchor = page.anchor; });
});
