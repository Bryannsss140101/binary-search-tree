#include <bst/BST.h>

#define EXPORT(name) extern "C" __attribute__((export_name(#name)))

// Fixed-size allocator
using size_type = decltype(sizeof 0);
extern "C" unsigned char __heap_base;

static constexpr size_type BLOCK = 16;
static void *freeList = nullptr;
static size_type heap = 0;

void *operator new(size_type size) {
    if (size > BLOCK)
        __builtin_trap();
    if (freeList != nullptr) {
        void *block = freeList;
        freeList = *static_cast<void **>(block);
        return block;
    }
    if (heap == 0)
        heap = (reinterpret_cast<size_type>(&__heap_base) + BLOCK - 1) / BLOCK * BLOCK;
    const size_type block = heap;
    heap += BLOCK;
    if (heap > __builtin_wasm_memory_size(0) * 65536 && __builtin_wasm_memory_grow(0, 16) == static_cast<size_type>(-1))
        __builtin_trap();
    return reinterpret_cast<void *>(block);
}

void operator delete(void *block) noexcept {
    if (block == nullptr)
        return;
    *static_cast<void **>(block) = freeList;
    freeList = block;
}

void operator delete(void *block, size_type) noexcept {
    operator delete(block);
}

using NodeInt = Node<int>;

// Interactive tree
static BST<int> *tree = nullptr;

EXPORT(reset) void reset() {
    delete tree;
    tree = new BST<int>;
}

EXPORT(insert) void insert(int value) { tree->insert(value); }
EXPORT(remove) bool remove(int value) { return tree->remove(value); }
EXPORT(search) const NodeInt *search(int value) { return tree->search(value); }
EXPORT(size) int size() { return tree->size(); }
EXPORT(height) int height() { return tree->height(); }

EXPORT(root) const NodeInt *root() { return tree->getRoot(); }
EXPORT(left) const NodeInt *left(const NodeInt *node) { return node->left; }
EXPORT(right) const NodeInt *right(const NodeInt *node) { return node->right; }
EXPORT(value) int value(const NodeInt *node) { return node->data; }

static std::ostream out;

EXPORT(output) const char *output() { return out.buffer; }

EXPORT(traverse) int traverse(int order) {
    out.length = 0;
    if (order == 0)
        tree->inorder(out);
    else if (order == 1)
        tree->preorder(out);
    else
        tree->postorder(out);
    return out.length;
}
