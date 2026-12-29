# Binary Search Tree

[![Build](https://github.com/Bryannsss140101/BinarySearchTree/actions/workflows/ci.yml/badge.svg)](https://github.com/Bryannsss140101/BinarySearchTree/actions/workflows/ci.yml)

A generic, header-only binary search tree for C++20, with no dependencies beyond the standard library.

**[Live demo](https://bryannsss140101.github.io/BinarySearchTree/)** · **[Documentation](https://github.com/Bryannsss140101/BinarySearchTree/wiki)**

<p align="center">
  <a href="https://bryannsss140101.github.io/BinarySearchTree/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="img/tree-dark.svg">
      <img src="img/tree-light.svg" alt="Search path to 43 in a binary search tree" width="620">
    </picture>
  </a>
</p>

The demo runs the same C++ class in the browser, compiled to WebAssembly.

## Usage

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

`T` can be any copyable type with `<` and `==`. The traversals also need `<<`.

## Functions

| Function | Description | Average | Worst case |
| :--- | :--- | :---: | :---: |
| `insert` | Adds a value | O(log n) | O(n) |
| `search` | Finds a value | O(log n) | O(n) |
| `remove` | Deletes one occurrence of a value | O(log n) | O(n) |
| `inorder` | Prints left, node, right | O(n) | O(n) |
| `preorder` | Prints node, left, right | O(n) | O(n) |
| `postorder` | Prints left, right, node | O(n) | O(n) |
| `height` | Counts the levels | O(n) | O(n) |
| `size` | Counts the nodes | O(1) | O(1) |

The tree does not rebalance itself. The worst case appears when values are inserted in sorted order.

## Installation

Copy `include/bst` into your project, or add the repository with CMake:

```cmake
add_subdirectory(BinarySearchTree)
target_link_libraries(your_target PRIVATE bst)
```

## Build and test

Requires CMake 3.16 and a C++20 compiler.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Project structure

```text
include/bst   Library
examples      Console example
tests         Tests
web           Browser demo
```

## License

Released under the [MIT License](LICENSE).
