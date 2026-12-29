const { instance } = await WebAssembly.instantiate(await (await fetch("bst.wasm")).arrayBuffer());
const bst = instance.exports;

const MAX_NODES = 31;
const $ = (id) => document.getElementById(id);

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

function layout() {
  const items = [];
  const visit = (node, depth, parent) => {
    if (!node) return;
    const item = { node, parent, y: depth * 72 };
    visit(bst.left(node), depth + 1, item);
    item.x = items.length * 44;
    items.push(item);
    visit(bst.right(node), depth + 1, item);
  };
  visit(bst.root(), 0, null);
  return items;
}

function show(message, path = [], target = 0) {
  const items = layout();
  const state = ({ node }) => `${path.includes(node) ? "path" : ""} ${node === target ? "target" : ""}`;
  const lines = items.filter((item) => item.parent).map((item) =>
    `<g class="${state(item)}"><line x1="${item.parent.x}" y1="${item.parent.y}" x2="${item.x}" y2="${item.y}"/></g>`);
  const nodes = items.map((item) =>
    `<g class="${state(item)}" transform="translate(${item.x} ${item.y})"><circle r="20"/><text>${bst.value(item.node)}</text></g>`);
  $("tree").innerHTML = lines.join("") + nodes.join("");

  const span = Math.max(0, items.length - 1) * 44;
  const width = Math.max(560, span + 48);
  const height = Math.max(300, ...items.map((item) => item.y)) + 48;
  $("tree").setAttribute("viewBox", `${(span - width) / 2} -24 ${width} ${height}`);
  $("tree").setAttribute("aria-label", `Tree with ${bst.size()} nodes`);

  $("result").textContent = message;
  $("info").textContent = `Nodes: ${bst.size()}, height: ${bst.height()}`;
  for (const button of document.querySelectorAll("[value=search], [value=remove], [data-order], #empty")) {
    button.disabled = bst.size() === 0;
  }
}

const actions = {
  insert(value) {
    if (bst.search(value)) return show(`${value} is already in the tree`, pathTo(value), bst.search(value));
    if (bst.size() === MAX_NODES) return show(`The tree is limited to ${MAX_NODES} nodes`);
    bst.insert(value);
    show(`Inserted ${value}`, pathTo(value), bst.search(value));
  },
  search(value) {
    const path = pathTo(value);
    const node = bst.search(value);
    show(node ? `Found ${value} after visiting ${path.length} of ${bst.size()} nodes` : `${value} is not in the tree`, path, node);
  },
  remove(value) {
    show(bst.remove(value) ? `Removed ${value}` : `${value} is not in the tree`);
  },
};

function build(values, message) {
  bst.reset();
  values.forEach((value) => bst.insert(value));
  show(message);
}

$("form").addEventListener("submit", (event) => {
  event.preventDefault();
  actions[event.submitter?.value ?? "insert"]($("value").valueAsNumber);
});

for (const button of document.querySelectorAll("[data-order]")) {
  button.addEventListener("click", () => {
    const length = bst.traverse(Number(button.dataset.order));
    show(new TextDecoder().decode(new Uint8Array(bst.memory.buffer, bst.output(), length)).trim());
  });
}

$("random").addEventListener("click", () => {
  const values = new Set();
  while (values.size < 15) values.add(1 + Math.floor(Math.random() * 99));
  build([...values], "Random tree");
});

$("empty").addEventListener("click", () => build([], "Empty tree"));

build([50, 25, 75, 12, 37, 62, 87, 6, 18, 31, 43, 56, 68, 81, 93], "");
actions.search(43);
