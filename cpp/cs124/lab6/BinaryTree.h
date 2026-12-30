#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <iostream>
#include <functional>

using namespace std;

template <typename T>
class BinaryTree {
public:
    struct Node {
        T data;
        Node* left;
        Node* right;
        explicit Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
    };

private:
    Node* root;

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    void preOrder(Node* n, function<void(const T&, int)> visit, int depth) const {
        if (!n) return;
        visit(n->data, depth);
        preOrder(n->left, visit, depth + 1);
        preOrder(n->right, visit, depth + 1);
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroy(root); }

    Node* getRoot() const { return root; }
    void setRoot(const T& data) {
        destroy(root);
        root = new Node(data);
    }

    Node* attachLeft(Node* parent, const T& data) {
        if (!parent) return nullptr;
        parent->left = new Node(data);
        return parent->left;
    }

    Node* attachRight(Node* parent, const T& data) {
        if (!parent) return nullptr;
        parent->right = new Node(data);
        return parent->right;
    }

    void traversePreOrder(function<void(const T&, int)> visit) const {
        preOrder(root, visit, 0);
    }
};

#endif