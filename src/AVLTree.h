#pragma once
#include <cstddef>
#include "Bid.h"
class AVLTree {
    struct Node {
        Bid bid;
        Node *left = nullptr, *right = nullptr;
        int height = 1;
        Node(const Bid& b) : bid(b) {}
    };
    Node* root = nullptr;
    size_t count = 0, peakCount = 0;

    static int h(Node* n) { return n ? n->height : 0; }
    static void update(Node* n) {
        int l = h(n->left), r = h(n->right);
        n->height = 1 + (l > r ? l : r);
    }
    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y); update(x);
        return x;
    }
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x); update(y);
        return y;
    }
    static Node* balance(Node* n) {
        update(n);
        int bf = h(n->left) - h(n->right);
        if (bf > 1) {
            if (h(n->left->left) < h(n->left->right)) n->left = rotateLeft(n->left);   // LR
            return rotateRight(n);                                                    // LL
        }
        if (bf < -1) {
            if (h(n->right->right) < h(n->right->left)) n->right = rotateRight(n->right); // RL
            return rotateLeft(n);                                                        // RR
        }
        return n;
    }
    // Left subtree = higher ranked bids, so leftmost node = winner.
    Node* insert(Node* n, const Bid& b) {
        if (!n) { count++; if (count > peakCount) peakCount = count; return new Node(b); }
        if (higher(b, n->bid)) n->left = insert(n->left, b);
        else n->right = insert(n->right, b);
        return balance(n);
    }
    Node* removeMin(Node* n, Node*& minNode) {
        if (!n->left) { minNode = n; return n->right; }
        n->left = removeMin(n->left, minNode);
        return balance(n);
    }
    Node* remove(Node* n, const Bid& b, bool& found) {
        if (!n) return nullptr;
        if (b.id == n->bid.id) {
            found = true;
            Node *l = n->left, *r = n->right;
            delete n;
            count--;
            if (!r) return l;
            Node* m = nullptr;
            r = removeMin(r, m);
            m->left = l;
            m->right = r;
            return balance(m);
        }
        if (higher(b, n->bid)) n->left = remove(n->left, b, found);
        else n->right = remove(n->right, b, found);
        return balance(n);
    }
    static void collect(Node* n, int k, Bid* out, int& c) {
        if (!n || c >= k) return;
        collect(n->left, k, out, c);
        if (c < k) out[c++] = n->bid;
        collect(n->right, k, out, c);
    }
    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }
public:
    AVLTree() = default;
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    ~AVLTree() { destroy(root); }
    void insert(const Bid& b) { root = insert(root, b); }           // O(log n)
    bool highest(Bid& out) {                                        // O(log n)
        if (!root) return false;
        Node* n = root;
        while (n->left) n = n->left;
        out = n->bid;
        return true;
    }
    int topK(int k, Bid* out) { int c = 0; collect(root, k, out, c); return c; } // O(log n + k)
    bool retract(const Bid& b) {                                    // O(log n)
        bool found = false;
        root = remove(root, b, found);
        return found;
    }
    size_t peakBytes() const { return peakCount * sizeof(Node); }
};
