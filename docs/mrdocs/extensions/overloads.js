// Summaries for the pages of overloaded functions, which MrDocs describes only as
// "`plot` overloads". Most summaries come from the comments of the overloads:
//
//   "Get the width" and "Set the width"                 "Get or set the width"
//   "Check whether it is visible" and "Set whether..."  "Check or set whether it is visible"
//   "Draw a line in a given axes" and "...the current"  "Draw a line"
//
// The others are in `written`. A new overloaded function that needs a line there is a
// warning, and `check_reference.py` fails on any warning. A line for overloads that
// do not exist is an error.

const written = {
    "matplot::axes": "Create axes, or make existing axes the current ones",
    "matplot::axis": "Set the axis limits, the scale or the visibility of the axes lines",
    "matplot::box": "Show or hide the box around the axes",
    "matplot::cla": "Clear the axes",
    "matplot::colorbar": "Show or hide the color bar",
    "matplot::colororder": "Set the colors for successive objects",
    "matplot::close": "Close a figure",
    "matplot::concat": "Vector with the elements of two or more vectors joined",
    "matplot::contour": "Draw contour lines",
    "matplot::contourf": "Draw filled contours",
    "matplot::deg2rad": "Angles in radians from angles in degrees",
    "matplot::elliptic2cart": "Cartesian coordinates from elliptical angles and radii",
    "matplot::fcontour": "Draw contour lines of a function",
    "matplot::figure": "Create a new figure, or set the current one",
    "matplot::fsurf": "Draw the surface of a function",
    "matplot::gcf": "Get the current figure",
    "matplot::geolimits": "Set the map limits",
    "matplot::geoplot": "Draw a line plot on a world map",
    "matplot::gradient": "Numerical gradient of a vector or a matrix",
    "matplot::gray2rgb": "Color image from a grayscale image",
    "matplot::grid": "Show or hide the grid lines or the minor grid lines",
    "matplot::histcounts": "Number of values in each bin of a histogram",
    "matplot::hold": "Keep or remove plotted objects when a new object is added",
    "matplot::imresize": "Resize an image by a scale factor or to a given size",
    "matplot::imwrite": "Save an image to a file",
    "matplot::iota": "Values from a lower bound to an upper bound with a constant step",
    "matplot::legend": "Create, show or hide the legend, or set its names",
    "matplot::linspace": "Linearly spaced values between two bounds",
    "matplot::logspace": "Powers of 10 at linearly spaced exponents",
    "matplot::max": "Largest of two or more values, or of a vector or matrix",
    "matplot::meshgrid": "Grid of coordinates from one or two vectors",
    "matplot::min": "Smallest of two or more values, or of a vector or matrix",
    "matplot::nexttile": "Add a tile to the tiled layout of the current figure",
    "matplot::num2str": "Text from a number",
    "matplot::peaks": "Values of the MATLAB peaks function, an example surface",
    "matplot::pie": "Draw a pie chart",
    "matplot::plot": "Draw line plots",
    "matplot::pol2cart": "Cartesian coordinates from polar coordinates",
    "matplot::rand": "Random values from a uniform distribution",
    "matplot::rande": "Random values from an exponential distribution",
    "matplot::randi": "Random integers from a uniform distribution",
    "matplot::randn": "Random values from a normal distribution",
    "matplot::randp": "Random values from a Pareto distribution",
    "matplot::save": "Save a figure to a file",
    "matplot::sgtitle": "Set the title of a figure",
    "matplot::show": "Show a figure",
    "matplot::subplot": "Create axes in a grid of subplots, or move existing axes to it",
    "matplot::text": "Draw text at one or more positions",
    "matplot::tiledlayout": "Start a tiled layout in the current figure",
    "matplot::title": "Set the title of the axes or of a legend",
    "matplot::to_array": "Color or fixed-size array from another representation",
    "matplot::to_string": "Name or hex string of a color",
    "matplot::transform": "Vector or matrix with a function applied to each element",
    "matplot::vector_magnitude": "Length of a vector or of a complex number",
    "matplot::vector_radians": "Angle in radians of a vector or of a complex number",
    "matplot::vectorize": "Vector from a single value or from a vector",
    "matplot::wordcount": "Count the occurrences of each word",
    "matplot::world_cities": "Position and name of major world cities",
    "matplot::xticklabels": "Set the x tick labels, or make them automatic",
    "matplot::xticks": "Set the x tick positions, or make them automatic",
    "matplot::y2ticklabels": "Set the second y tick labels, or make them automatic",
    "matplot::y2ticks": "Set the second y tick positions, or make them automatic",
    "matplot::yticklabels": "Set the y tick labels, or make them automatic",
    "matplot::yticks": "Set the y tick positions, or make them automatic",
    "matplot::zticklabels": "Set the z tick labels, or make them automatic",
    "matplot::zticks": "Set the z tick positions, or make them automatic",
    "axes_object::parent": "Get or set the parent axes of the object",
    "axes_type::area": "Create filled area plots",
    "axes_type::axis": "Set the axis limits, the scale or the visibility of the axes",
    "axes_type::bar": "Create a bar plot",
    "axes_type::barstacked": "Create stacked bars",
    "axes_type::binscatter": "Create a binned scatter plot",
    "axes_type::boxplot": "Create a box plot",
    "axes_type::candle": "Create a candlestick chart",
    "axes_type::children": "Get or replace the plot objects in the axes",
    "axes_type::contour": "Create a contour plot",
    "axes_type::contourf": "Create a filled contour plot",
    "axes_type::emplace_object": "Add a plot object to the axes",
    "axes_type::errorbar": "Create an error bar plot",
    "axes_type::ezpolar": "Create polar plots from functions",
    "axes_type::fcontour": "Create a contour plot of a function",
    "axes_type::fence": "Create a 3D fence plot",
    "axes_type::fill": "Create a filled polygon",
    "axes_type::fimplicit": "Create a line plot of the zero contour of an implicit function",
    "axes_type::fmesh": "Create a mesh plot of a function",
    "axes_type::fplot": "Create line plots from functions",
    "axes_type::fsurf": "Create a surface plot of a function",
    "axes_type::geolimits": "Set the map limits and reload the map detail for that region",
    "axes_type::geoplot": "Create a line plot on a world map",
    "axes_type::graph": "Create an undirected network graph",
    "axes_type::hist": "Create a histogram",
    "axes_type::image": "Show matrices of values or of color channels as an image",
    "axes_type::imshow": "Show an image from a file or from matrices",
    "axes_type::limits_mode": "Set all axis limits to automatic or manual",
    "axes_type::mesh": "Create a mesh plot",
    "axes_type::parallelplot": "Create a parallel coordinates plot",
    "axes_type::pie": "Create a pie chart",
    "axes_type::plot": "Create line plots",
    "axes_type::plot3": "Create 3D line plots",
    "axes_type::polarplot": "Create a line plot in polar coordinates",
    "axes_type::polarscatter": "Create a scatter plot in polar coordinates",
    "axes_type::quiver": "Create a quiver plot",
    "axes_type::quiver3": "Create a 3D quiver plot",
    "axes_type::ribbon": "Create a ribbon plot",
    "axes_type::scatter": "Create a scatter plot",
    "axes_type::scatter3": "Create a 3D scatter plot",
    "axes_type::stairs": "Create stairs plots",
    "axes_type::stem": "Create a stem plot",
    "axes_type::stem3": "Create a 3D stem plot",
    "axes_type::surf": "Create a surface plot",
    "axes_type::t_axis": "Get or replace the angular axis of a polar plot",
    "axes_type::text": "Create text at one or more positions",
    "axes_type::waterfall": "Create a waterfall plot",
    "axes_type::wordcloud": "Create a word cloud",
    "contours::determine_contour_levels": "Calculate automatic contour levels",
    "figure_type::add_axes": "Create new axes in the figure, or add existing ones",
    "figure_type::add_subplot": "Create axes in a grid of subplots, or move existing axes to it",
    "figure_type::children": "Get or replace the axes in the figure",
    "figure_type::current_axes": "Get or set the current axes",
    "figure_type::nexttile": "Add a tile to the tiled layout",
    "figure_type::number_title": "Check or set whether the window title starts with the figure number",
    "figure_type::plotmatrix": "Create a matrix of scatter plots",
    "figure_type::save": "Save the figure to a file",
};

/**
 * The text of a documentation node and the nodes inside it.
 * @param {object} node - A node with `literal` and `children`.
 * @returns {string} The text.
 */
function plainText(node) {
    return node ? (node.literal || "") + (node.children || []).map(plainText).join("") : "";
}

/**
 * Remove the repeated texts of a list.
 * @param {string[]} texts - The texts.
 * @returns {string[]} The texts, without the empty ones and the repeated ones.
 */
function unique(texts) {
    return texts.filter(function (text, i) { return text && texts.indexOf(text) === i; });
}

const place = / (in|of|on|for|to) (the current|a given|given) (axes|figure)$/;
const access = / for modification$| as a (read-only|mutable) reference$/;
const setter = /^(Set|Show or hide|Enable or disable|Reverse|Keep or replace) /;
const accessor = /^Get a (mutable )?(reference|iterator) /;

/**
 * One summary for all the overloads of a function.
 * @param {string[]} briefs - The summaries of the overloads.
 * @returns {string} The summary, or "" when they are too different.
 */
function commonSummary(briefs) {
    const texts = unique(briefs.map(function (text) { return text.replace(place, "").replace(access, ""); }));
    if (texts.length === 1) {
        return texts[0];
    }
    let getters = texts.filter(function (text) { return !setter.test(text); });
    const values = getters.filter(function (text) { return !accessor.test(text); });
    getters = values.length ? values : getters.slice(0, 1);
    if (getters.length !== 1) {
        return "";
    }
    const text = getters[0];
    if (!texts.some(function (other) { return setter.test(other); })) {
        return /^Get /.test(text) ? text : "";
    }
    if (/^(Check|True) (whether|if) /.test(text)) {
        return text.replace(/^\w+ \w+/, "Check or set whether");
    }
    if (/^Get /.test(text)) {
        return text.replace(/^Get/, "Get or set");
    }
    // Some getters say what the value is, such as "Height of the window"
    return "Get or set the " + text.replace(/^Current /, "").replace(/^./, function (c) { return c.toLowerCase(); });
}

mrdocs.register_transform("overloads", function (ctx) {
    const used = {};
    for (const sym of ctx.corpus.symbols) {
        if (sym.kind !== "overloads" || sym.extraction !== "regular" || !sym.doc
                || !/ overloads$/.test(plainText(sym.doc.brief))) {
            continue;
        }
        const name = ctx.corpus.get(sym.parent).name + "::" + sym.name;
        const briefs = sym.members.map(function (id) {
            const member = ctx.corpus.get(id);
            return member.doc ? plainText(member.doc.brief).trim() : "";
        });
        used[name] = true;
        const text = written[name]
            || (sym.name === "legend_string" ? "Create the gnuplot key entry" : commonSummary(unique(briefs)));
        if (text) {
            sym.doc.brief = { kind: "brief", children: [{ kind: "text", literal: text }], copiedFrom: [] };
        } else {
            ctx.report.warn(name + ": its overloads need one summary in docs/mrdocs/extensions/overloads.js");
        }
    }
    const unused = Object.keys(written).filter(function (name) { return !used[name]; });
    if (unused.length) {
        throw new Error("docs/mrdocs/extensions/overloads.js has summaries for overloads that do not exist: "
            + unused.join(", "));
    }
});
