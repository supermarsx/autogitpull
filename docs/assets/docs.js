"use strict";

const menu = document.getElementById("docs-menu");
if (matchMedia("(max-width: 46rem)").matches) menu.open = false;

const current = document.querySelector('#docs-nav a[aria-current="page"]');
const article = document.getElementById("content");
const headings = article.querySelectorAll("h2[id], h3[id], h4[id]");
if (current && headings.length) {
  const links = document.createElement("ul");
  for (const heading of headings) {
    const row = document.createElement("li");
    const link = document.createElement("a");
    row.className = "level-" + heading.tagName.slice(1);
    link.href = "#" + encodeURIComponent(heading.id);
    link.textContent = heading.textContent;
    row.append(link);
    links.append(row);
  }
  current.after(links);
}

const input = document.getElementById("docs-search");
const status = document.getElementById("search-status");
const results = document.getElementById("search-results");
document.getElementById("search-panel").hidden = false;

const pages = Array.from(document.querySelectorAll("#docs-nav .nav-group > a"));
const index = [];
let loading = true;
let missing = 0;
const normalize = (value) => value.toLocaleLowerCase().replace(/\s+/g, " ").trim();

function addPage(link, main) {
  const name = link.textContent.trim();
  let section = { name, title: name, href: link.href, body: "" };
  index.push(section);
  for (const child of main.children) {
    if (child.matches("h2[id], h3[id], h4[id]")) {
      section = { name, title: child.textContent.trim(),
        href: link.href + "#" + encodeURIComponent(child.id), body: "" };
      index.push(section);
    } else {
      section.body += " " + child.textContent;
    }
  }
}

function showResults() {
  results.replaceChildren();
  const tokens = normalize(input.value).split(" ").filter(Boolean);
  if (!tokens.length) {
    status.textContent = "";
    return;
  }
  const matches = index.map((entry) => {
    const title = normalize(entry.title);
    const text = normalize(entry.name + " " + entry.body);
    let score = 0;
    for (const token of tokens) {
      if (title.includes(token)) score += 4;
      else if (text.includes(token)) score += 1;
      else return null;
    }
    return { entry, score };
  }).filter(Boolean).sort((a, b) => b.score - a.score);
  const max = 8;
  const count = matches.length;
  status.textContent = loading ? "Indexing documentation…" :
    (count ? (count > max ? "Showing " + max + " of " : "") + count + " matches." : "No matches.") +
    (missing ? " Some pages could not be indexed." : "");
  for (const { entry } of matches.slice(0, max)) {
    const row = document.createElement("li");
    const link = document.createElement("a");
    link.href = entry.href;
    link.textContent = entry.title === entry.name ? entry.title : entry.title + " · " + entry.name;
    row.append(link);
    results.append(row);
  }
}
input.addEventListener("input", showResults);
input.addEventListener("keydown", (event) => {
  if (event.key === "Escape") {
    input.value = "";
    showResults();
  } else if (event.key === "ArrowDown" && results.firstElementChild) {
    event.preventDefault();
    results.firstElementChild.firstElementChild.focus();
  }
});
function loadIndex() {
  Promise.all(pages.map(async (link) => {
    try {
      if (link === current) return addPage(link, article);
      const response = await fetch(link.href, { credentials: "same-origin" });
      if (!response.ok) throw new Error("Missing page");
      const doc = new DOMParser().parseFromString(await response.text(), "text/html");
      const main = doc.getElementById("content");
      if (!main) throw new Error("Missing article");
      addPage(link, main);
    } catch {
      missing += 1;
    }
  })).then(() => {
    loading = false;
    showResults();
  });
}
if (menu.open) loadIndex();
else menu.addEventListener("toggle", function onOpen() {
  if (!menu.open) return;
  menu.removeEventListener("toggle", onOpen);
  loadIndex();
});
