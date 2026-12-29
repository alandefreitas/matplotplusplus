// Links between symbols that belong together, which MrDocs does not find by itself.
//
// A handle, its class and its functions:
//
//   axes_type     the class
//   axes_handle   std::shared_ptr<axes_type>
//   axes, gca     the functions that return an axes_handle, alone or in a pair or vector
//
// The page of each one links to the others. The groups come from the types, because
// the names do not always match: `hist` returns a histogram_handle. A function that
// returns `auto` has the type of the axes_type or figure_type member it calls, which
// has the same name. When that one is also `auto`, the comment says it: `@relates box_chart`.
//
// A keyword and its type:
//
//   keyword_manual_type   an empty class
//   manual                a constant of that class, for calls such as axis(manual)
//
// They link to each other, and the constant also lists the functions of the type.

/**
 * The symbols a type names, also in its template arguments.
 * @param {object} type - A type, such as `std::pair<bars_handle, line_handle>`.
 * @returns {string[]} The ids of the symbols, with the outer one first.
 */
function namedIds(type) {
    const name = type && type.kind === "named" ? type.name : null;
    if (!name) {
        return [];
    }
    return (name.templateArgs || []).reduce(function (ids, arg) {
        return ids.concat(namedIds(arg.type));
    }, [name.id]);
}

/**
 * Add an item to the list of a key, once.
 * @param {object} lists - The lists by key.
 * @param {string} key - The key of the list.
 * @param {string} item - The item to add.
 */
function addTo(lists, key, item) {
    lists[key] = lists[key] || [];
    if (lists[key].indexOf(item) < 0) {
        lists[key].push(item);
    }
}

/**
 * A copy of documentation nodes that can be assigned. MrDocs refuses its own `$meta`.
 * @param {object[]} nodes - The nodes, or nothing.
 * @returns {object[]} The copies.
 */
function copyOf(nodes) {
    return JSON.parse(JSON.stringify(nodes || [], function (key, value) {
        return key === "$meta" ? undefined : value;
    }));
}

/**
 * A link to a symbol.
 * @param {object} sym - The symbol.
 * @returns {object} The documentation node.
 */
function linkTo(sym) {
    return { kind: "reference", literal: sym.name, id: sym.id };
}

/**
 * Add links to the "See Also" section of a symbol.
 * @param {object} sym - The symbol.
 * @param {object[]} others - The symbols to link to.
 */
function seeAlso(sym, others) {
    sym.doc.sees = copyOf(sym.doc.sees).concat(others.map(function (other) {
        return { kind: "see", children: [linkTo(other)] };
    }));
}

/**
 * Whether a class has no base classes and no members.
 * @param {object} record - The class.
 * @returns {boolean} True when it is empty.
 */
function isEmptyClass(record) {
    return !(record.bases || []).length && ["public", "protected", "private"].every(function (access) {
        const members = record.interface[access];
        return Object.keys(members).every(function (kind) {
            return !Array.isArray(members[kind]) || !members[kind].length;
        });
    });
}

mrdocs.register_transform("keywords", function (ctx) {
    for (const sym of ctx.corpus.symbols) {
        if (sym.kind !== "variable" || sym.isRecordField || !sym.doc || !(sym.isConstexpr || sym.type.isConst)) {
            continue;
        }
        const id = namedIds(sym.type)[0];
        const type = id ? ctx.corpus.get(id) : null;
        if (type && type.kind === "record" && type.doc && isEmptyClass(type)) {
            seeAlso(type, [sym]);
            seeAlso(sym, [type]);
            sym.doc.related = copyOf(sym.doc.related).concat(copyOf(type.doc.related));
        }
    }
});

mrdocs.register_transform("handles", function (ctx) {
    const byId = {};
    const members = {};
    const functions = {};
    const handles = {};
    const library = ctx.corpus.lookup("matplot").id;
    const owners = ["axes_type", "figure_type"].map(function (name) {
        return ctx.corpus.lookup("matplot::" + name).id;
    });
    for (const sym of ctx.corpus.symbols) {
        const target = sym.kind === "typedef" && /_handle$/.test(sym.name) ? namedIds(sym.type)[1] : "";
        if (target && ctx.corpus.get(target)) {
            handles[sym.id] = target;
            byId[sym.id] = sym;
            byId[target] = ctx.corpus.get(target);
        } else if ((sym.kind === "function" || sym.kind === "overloads") && sym.doc
                && (sym.parent === library || owners.indexOf(sym.parent) >= 0)) {
            addTo(sym.parent === library ? functions : members, sym.name, sym.id);
            byId[sym.id] = sym;
        }
    }
    const handleIds = Object.keys(handles);

    // The handles that the functions with these ids return
    function returned(ids) {
        const found = [];
        (ids || []).forEach(function (id) {
            const types = namedIds(byId[id].returnType);
            const relates = byId[id].doc.relates || [];
            handleIds.forEach(function (handle) {
                const related = relates.length && relates[0].id === handles[handle]
                    && byId[handle].name === byId[handles[handle]].name.replace(/_type$/, "") + "_handle";
                if ((types.indexOf(handle) >= 0 || related) && found.indexOf(handle) < 0) {
                    found.push(handle);
                }
            });
        });
        return found;
    }

    const functionsOf = {};
    const links = {};
    Object.keys(functions).sort().forEach(function (name) {
        const ids = functions[name];
        let found = returned(ids);
        found = found.length ? found : returned(members[name]);
        // The page of all the overloads, when there are several
        const page = ids.filter(function (id) { return byId[id].kind === "overloads"; })[0] || ids[0];
        found.forEach(function (handle) {
            // scatter returns a line_handle, and scatter_handle is the same type
            handleIds.forEach(function (other) {
                if (other === handle || (handles[other] === handles[handle] && byId[other].name === name + "_handle")) {
                    addTo(functionsOf, other, page);
                    addTo(functionsOf, handles[other], page);
                    ids.forEach(function (id) {
                        addTo(links, id, handles[other]);
                        addTo(links, id, other);
                    });
                }
            });
        });
    });
    handleIds.forEach(function (handle) {
        addTo(links, handle, handles[handle]);
        addTo(links, handles[handle], handle);
    });

    function symbolOf(id) {
        return byId[id];
    }
    Object.keys(links).forEach(function (id) { seeAlso(byId[id], links[id].map(symbolOf)); });
    Object.keys(functionsOf).forEach(function (id) {
        const names = functionsOf[id].map(function (page) { return byId[page].name; });
        const others = copyOf(byId[id].doc.related).filter(function (item) {
            return names.indexOf(item.literal) < 0;
        });
        byId[id].doc.related = functionsOf[id].map(symbolOf).map(linkTo).concat(others);
    });
});
