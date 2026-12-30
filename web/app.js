const { instance } = await WebAssembly.instantiate(await (await fetch("bst.wasm")).arrayBuffer());
const bst = instance.exports;

const MAX_NODES = 31;
const MAX_SCALE = 1.15;
const MIN_SCALE = 0.7;
const small = matchMedia("(max-width: 760px)");
const $ = (id) => document.getElementById(id);
const orders = document.querySelectorAll("[data-order]");
let playing = null;

function pathTo(value) {
  const path = [];
  let node = bst.root();
  while (node) {
    path.push(node);
    const data = bst.value(node);
    if (data === value) break;
    node = value < data ? bst.left(node) : bst.right(node);
  }
  return path;
}

// Nodes on the same level are at least two columns apart, so columns can be half a node wide
function layout() {
  const column = small.matches ? 23 : 44;
  const row = small.matches ? 64 : 72;
  const items = [];
  const visit = (node, depth, parent) => {
    if (!node) return;
    const item = { node, parent, y: depth * row };
    visit(bst.left(node), depth + 1, item);
    item.x = items.length * column;
    items.push(item);
    visit(bst.right(node), depth + 1, item);
  };
  visit(bst.root(), 0, null);
  return items;
}

function traversal(order) {
  const length = bst.traverse(order);
  const text = new TextDecoder().decode(new Uint8Array(bst.memory.buffer, bst.output(), length));
  return text.split(": ")[1].trim().split(" ");
}

function reveal(node) {
  const view = $("tree").parentElement;
  const box = view.getBoundingClientRect();
  const { left, right } = node.getBoundingClientRect();
  if (left < box.left || right > box.right) view.scrollLeft += (left + right - box.left - box.right) / 2;
}

async function play(button) {
  show("");
  const run = playing = {};
  button.setAttribute("aria-pressed", true);
  const values = traversal(Number(button.dataset.order));
  for (const [i, value] of values.entries()) {
    const node = $("tree").querySelector(`[data-value="${value}"]`);
    node.classList.add("path", "target");
    reveal(node);
    $("values").textContent = values.slice(0, i + 1).join(" ");
    await new Promise((resolve) => setTimeout(resolve, 400));
    if (playing !== run) return;
    node.classList.remove("target");
  }
}

function show(message, path = [], target = 0) {
  playing = null;
  const items = layout();
  const state = ({ node }) => `${path.includes(node) ? "path" : ""} ${node === target ? "target" : ""}`;
  const lines = items.filter((item) => item.parent).map((item) =>
    `<g class="${state(item)}"><line x1="${item.parent.x}" y1="${item.parent.y}" x2="${item.x}" y2="${item.y}"/></g>`);
  const nodes = items.map((item) =>
    `<g class="${state(item)}" data-value="${bst.value(item.node)}" transform="translate(${item.x} ${item.y})"><circle r="20"/><text>${bst.value(item.node)}</text></g>`);
  $("tree").innerHTML = lines.join("") + nodes.join("");

  const width = Math.max(0, ...items.map((item) => item.x)) + 48;
  const height = Math.max(0, ...items.map((item) => item.y)) + 48;
  $("tree").setAttribute("viewBox", `-24 -24 ${width} ${height}`);
  $("tree").style.maxWidth = `${width * MAX_SCALE}px`;
  $("tree").style.minWidth = small.matches ? `${width * MIN_SCALE}px` : "";
  $("tree").setAttribute("aria-label", `Tree with ${bst.size()} nodes`);

  const focus = $("tree").querySelector(".target") ?? $("tree").querySelector(`[data-value="${bst.root() && bst.value(bst.root())}"]`);
  if (focus) reveal(focus);

  $("message").textContent = message;
  $("info").textContent = `Nodes: ${bst.size()}, height: ${bst.height()}`;
  $("values").textContent = "";
  for (const button of document.querySelectorAll("[data-order], #empty")) button.disabled = bst.size() === 0;
  for (const button of orders) button.setAttribute("aria-pressed", false);
}

const actions = {
  insert(value) {
    if (bst.search(value)) return show(`${value} is already in the tree`, pathTo(value), bst.search(value));
    if (bst.size() === MAX_NODES) return show(`The tree is limited to ${MAX_NODES} nodes`);
    bst.insert(value);
    show("", pathTo(value), bst.search(value));
  },
  search(value) {
    const node = bst.search(value);
    show(node ? "" : `${value} is not in the tree`, pathTo(value), node);
  },
  remove(value) {
    show(bst.remove(value) ? "" : `${value} is not in the tree`);
  },
};

function build(values) {
  bst.reset();
  values.forEach((value) => bst.insert(value));
  show("");
}

$("form").addEventListener("submit", (event) => {
  event.preventDefault();
  actions[event.submitter?.value ?? "insert"]($("value").valueAsNumber);
});

for (const button of orders) button.addEventListener("click", () => play(button));

small.addEventListener("change", () => show(""));

$("empty").addEventListener("click", () => build([]));

$("random").addEventListener("click", () => {
  const values = new Set();
  while (values.size < 15) values.add(1 + Math.floor(Math.random() * 99));
  build([...values]);
});

build([50, 25, 75, 12, 37, 62, 87, 6, 18, 31, 43, 56, 68, 81, 93]);
