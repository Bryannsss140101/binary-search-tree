# Binary Search Tree

A header-only binary search tree for C++20. The [live demo](https://bryannsss140101.github.io/BinarySearchTree/) runs the same code in the browser.

<p align="center">
  <a href="https://bryannsss140101.github.io/BinarySearchTree/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="img/tree-dark.svg">
      <img src="img/tree-light.svg" alt="Search path to 43 in a binary search tree" width="620">
    </picture>
  </a>
</p>

## Usage

Copy `include/bst` into your project.

```cpp
#include <bst/BST.h>

BST<int> tree;
for (int value : {8, 14, 6, 7, 3, 21})
    tree.insert(value);

tree.search(7);     // pointer to the node, or nullptr
tree.remove(6);     // true if the value was removed

tree.inorder();     // Inorder: 3 7 8 14 21
tree.preorder();    // Preorder: 8 7 3 14 21
tree.postorder();   // Postorder: 3 7 21 14 8
```

## Complexity

| Operation | Average | Worst case |
| :--- | :---: | :---: |
| `insert` `search` `remove` | O(log n) | O(n) |
| `inorder` `preorder` `postorder` | O(n) | O(n) |
| `height` | O(n) | O(n) |
| `size` | O(1) | O(1) |

## Build and test

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

Released under the [MIT License](LICENSE).
