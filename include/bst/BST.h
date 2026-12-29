//
// Created by Bryannsss.
//

#ifndef BST_H
#define BST_H

#include <algorithm>
#include <iostream>
#include "Node.h"

template<class T>
class BST {
public:
    BST() : root(nullptr), count(0) {
    }

    BST(const BST &) = delete;

    BST &operator=(const BST &) = delete;

    ~BST() {
        destroy(root);
    }

    int size() const {
        return count;
    }

    int height() const {
        return height(root);
    }

    void insert(const T &data) {
        Node<T> **link = &root;
        while (*link != nullptr)
            link = data < (*link)->data ? &(*link)->left : &(*link)->right;

        *link = new Node<T>(data);
        ++count;
    }

    bool remove(const T &data) {
        Node<T> **link = &root;
        while (*link != nullptr && !(data == (*link)->data))
            link = data < (*link)->data ? &(*link)->left : &(*link)->right;

        if (*link == nullptr)
            return false;

        Node<T> *node = *link;
        if (node->left != nullptr && node->right != nullptr) {
            // Replace with the inorder successor
            link = &node->right;
            while ((*link)->left != nullptr)
                link = &(*link)->left;

            node->data = (*link)->data;
            node = *link;
        }

        *link = node->left != nullptr ? node->left : node->right;
        delete node;
        --count;
        return true;
    }

    Node<T> *search(const T &data) const {
        Node<T> *node = root;
        while (node != nullptr && !(data == node->data))
            node = data < node->data ? node->left : node->right;
        return node;
    }

    const Node<T> *getRoot() const {
        return root;
    }

    void inorder(std::ostream &os = std::cout) const {
        os << "Inorder: ";
        inorder(root, os);
        os << "\n";
    }

    void preorder(std::ostream &os = std::cout) const {
        os << "Preorder: ";
        preorder(root, os);
        os << "\n";
    }

    void postorder(std::ostream &os = std::cout) const {
        os << "Postorder: ";
        postorder(root, os);
        os << "\n";
    }

private:
    Node<T> *root;
    int count;

    int height(const Node<T> *node) const {
        if (node == nullptr)
            return 0;
        return 1 + std::max(height(node->left), height(node->right));
    }

    void destroy(Node<T> *node) {
        while (node != nullptr) {
            Node<T> *next = node->left;
            if (next != nullptr) {
                node->left = next->right;
                next->right = node;
            } else {
                next = node->right;
                delete node;
            }
            node = next;
        }
    }

    void inorder(const Node<T> *node, std::ostream &os) const {
        if (node == nullptr)
            return;

        inorder(node->left, os);
        os << node->data << " ";
        inorder(node->right, os);
    }

    void preorder(const Node<T> *node, std::ostream &os) const {
        if (node == nullptr)
            return;

        os << node->data << " ";
        preorder(node->left, os);
        preorder(node->right, os);
    }

    void postorder(const Node<T> *node, std::ostream &os) const {
        if (node == nullptr)
            return;

        postorder(node->left, os);
        postorder(node->right, os);
        os << node->data << " ";
    }
};

#endif //BST_H
