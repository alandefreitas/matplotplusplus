// The theme links only the icon to the home page, so link the title too
(function () {
  const title = document.querySelector(".md-header__topic > .md-ellipsis");
  const logo = document.querySelector(".md-header .md-logo");
  if (!title || !logo) return;
  const link = document.createElement("a");
  link.href = logo.href;
  link.textContent = title.textContent.trim();
  title.replaceChildren(link);
})();
