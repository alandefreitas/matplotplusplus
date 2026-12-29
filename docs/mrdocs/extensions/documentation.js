// Rules for the comments of the public headers that MrDocs does not check itself.
// Each broken rule is a warning, and `check_reference.py` fails on any
// warning. To add a rule, add a function to `rules` that returns the problem, or
// "" when there is none.

/**
 * The text of a documentation node and the nodes inside it.
 * @param {object} node - A node with `literal` and `children`.
 * @returns {string} The text, without spaces at the ends.
 */
function textOf(node) {
    if (!node) {
        return "";
    }
    let text = node.literal || "";
    const children = node.children || [];
    for (let i = 0; i < children.length; ++i) {
        text += textOf(children[i]);
    }
    return text.trim();
}

/**
 * Whether a text is a stray comment, such as "x" or "-----", and not a description.
 * @param {string} text - The text to check.
 * @returns {boolean} True when it is too short or has more symbols than letters.
 */
function isStray(text) {
    const visible = text.replace(/\s/g, "");
    const symbols = visible.replace(/[A-Za-z0-9]/g, "").length;
    return text.length < 4 || symbols > visible.length / 2;
}

/**
 * All the text of a comment: summary, details, parameters and return value.
 * @param {object} doc - The documentation of a symbol.
 * @returns {string} The texts, separated by spaces.
 */
function allText(doc) {
    let text = textOf(doc.brief);
    [doc.document, doc.params, doc.tparams, doc.returns].forEach(function (nodes) {
        for (let i = 0; nodes && i < nodes.length; ++i) {
            text += " " + textOf(nodes[i]);
        }
    });
    return text;
}

// The summaries are in tables, where a longer one takes more than a line
const longestSummary = 100;

const rules = [
    function longSummary(sym) {
        const length = textOf(sym.doc.brief).length;
        return length > longestSummary
            ? "the summary has " + length + " characters, and the limit is " + longestSummary
                + ". Keep one short sentence and move the rest to a paragraph after an empty line" : "";
    },
    function questionSummary(sym) {
        const word = textOf(sym.doc.brief).match(/^(What|How|Why|When|Where|Which|Who)\b/i);
        return word ? "the summary starts with '" + word[1] + "'. Name the thing or the action, such as "
            + "'Width of the line' and not 'How wide the line is'" : "";
    },
    function poorSummary(sym) {
        const summary = textOf(sym.doc.brief);
        return summary && isStray(summary) ? 'the summary is not a description: "' + summary + '"' : "";
    },
    function emptyParameter(sym) {
        const params = sym.doc.params || [];
        for (let i = 0; i < params.length; ++i) {
            const text = textOf(params[i]);
            if (!text || text.toLowerCase() === String(params[i].name).toLowerCase()) {
                return "the description of the parameter '" + params[i].name + "' says nothing";
            }
        }
        return "";
    },
    function emptyReturn(sym) {
        const returns = sym.doc.returns || [];
        for (let i = 0; i < returns.length; ++i) {
            if (!textOf(returns[i])) {
                return "the description of the return value is empty";
            }
        }
        return "";
    },
    function internalName(sym) {
        const name = allText(sym.doc).match(/(^|[^A-Za-z0-9_:])([A-Za-z][A-Za-z0-9_]*_)(?![A-Za-z0-9_])/);
        return name ? "the comment names the internal member '" + name[2] + "', which users do not see" : "";
    },
    function classAsAction(sym) {
        const verb = textOf(sym.doc.brief).match(/^(Create|Creates|Construct|Constructs|Get|Set|Make)\b/);
        return sym.kind === "record" && verb
            ? "the summary of a class says what it is, such as 'Bar plot', and does not start with '" + verb[1] + "'" : "";
    },
];

mrdocs.register_transform("documentation", function (ctx) {
    for (const sym of ctx.corpus.symbols) {
        if (!sym.doc || sym.extraction !== "regular") {
            continue;
        }
        for (let i = 0; i < rules.length; ++i) {
            const problem = rules[i](sym);
            if (problem) {
                const loc = (sym.loc && (sym.loc.defLoc || (sym.loc.loc || [])[0])) || {};
                ctx.report.warn(sym.name + ": " + problem + " at " + loc.sourcePath + " (" + loc.lineNumber + ")");
            }
        }
    }
});
