# Binary Search Tree

Header-only binary search tree in C++20.

**[Live demo](https://bryannsss140101.github.io/BinarySearchTree/)**

![Demo](img/demo.png)

## Usage

```cpp
#include <bst/BST.h>

BST<int> tree;
for (int value : {8, 14, 6, 7, 3, 21})
    tree.insert(value);

tree.search(7);
tree.remove(6);
tree.inorder();   // Inorder: 3 7 8 14 21
```

## Complexity

| Operation | Average | Worst |
| --- | --- | --- |
| `insert`, `search`, `remove` | O(log n) | O(n) |
| `inorder`, `preorder`, `postorder` | O(n) | O(n) |
| `height` | O(n) | O(n) |
| `size` | O(1) | O(1) |

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## License

[MIT](LICENSE)
