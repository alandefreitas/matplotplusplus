// Color the C++ signatures of the API reference like the other code blocks.
// The website colors Markdown code blocks when it is built, but those cannot
// have links, so the signatures are HTML and get the same classes here.
(function () {
  const types = /^(auto|bool|char|char8_t|char16_t|char32_t|double|float|int|long|short|signed|unsigned|void|wchar_t|size_t)$/;
  const keywords = /^(alignas|class|concept|const|consteval|constexpr|constinit|decltype|default|delete|enum|explicit|extern|false|final|friend|inline|mutable|namespace|noexcept|nullptr|operator|override|private|protected|public|requires|sizeof|static|struct|template|this|true|typedef|typename|union|using|virtual|volatile)$/;
  // Spaces and HTML elements, comments, strings, entities, words, numbers, and any other character
  const tokens = /\s+|<[^>]*>|\/\*[\s\S]*?\*\/|\/\/[^\n]*|"[^"\n]*"|&\w+;|[A-Za-z_]\w*|\d[\w.]*|./g;

  function kind(text, previous, next) {
    if (/^\/[*/]/.test(text)) return "c1";
    if (text.length > 1 && text[0] === '"') return "s";
    if (types.test(text)) return "kt";
    if (keywords.test(text)) return "k";
    if (/^\d/.test(text)) return "mi";
    if (!/^[A-Za-z_]/.test(text)) return "o";
    if (/^(class|struct|enum|union|namespace|concept)$/.test(previous)) return "nc";
    return next === "(" ? "nf" : "n";
  }

  document.querySelectorAll("pre.highlight > code.cpp").forEach(function (code) {
    const parts = code.innerHTML.match(tokens) || [];
    const isCode = (part) => !/^(\s|<)/.test(part);
    let previous = "";
    let inLink = false;
    code.innerHTML = parts.map(function (part, i) {
      if (/^<\/?a\b/.test(part)) inLink = part[1] !== "/";
      if (!isCode(part)) return part;
      const name = kind(part, previous, parts.slice(i + 1).find(isCode));
      previous = part;
      // A link keeps its own color
      if (inLink) return part;
      return '<span class="' + name + '">' + part + "</span>";
    }).join("");
  });

  // Break a long title, such as matplot::bars::face_color, after "::" and not inside a name
  document.querySelectorAll("h1").forEach(function (title) {
    if (title.textContent.includes("::")) title.innerHTML = title.innerHTML.replace(/::/g, "::<wbr>");
  });
})();
