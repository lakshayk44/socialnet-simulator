#include "avl_tree.hpp"
#include <algorithm>

AVLTree::AVLTree() : root_(nullptr), count_(0) {}

AVLTree::~AVLTree() { destroy(root_); }

void AVLTree::destroy(AVLNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int AVLTree::height(AVLNode* node) const {
    return node ? node->height : 0;
}

int AVLTree::balanceFactor(AVLNode* node) const {
    return node ? height(node->left) - height(node->right) : 0;
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x  = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left  = T2;

    y->height = 1 + std::max(height(y->left), height(y->right));
    x->height = 1 + std::max(height(x->left), height(x->right));

    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y  = x->right;
    AVLNode* T2 = y->left;

    y->left  = x;
    x->right = T2;

    x->height = 1 + std::max(height(x->left), height(x->right));
    y->height = 1 + std::max(height(y->left), height(y->right));

    return y;
}

AVLNode* AVLTree::insert(AVLNode* node, const Post& p) {
    if (!node) return new AVLNode(p);

    if (p.timestamp < node->post.timestamp)
        node->left  = insert(node->left,  p);
    else
        node->right = insert(node->right, p);

    node->height = 1 + std::max(height(node->left), height(node->right));

    int bf = balanceFactor(node);

    // Left-Left
    if (bf > 1 && p.timestamp < node->left->post.timestamp)
        return rotateRight(node);
    // Right-Right
    if (bf < -1 && p.timestamp > node->right->post.timestamp)
        return rotateLeft(node);
    // Left-Right
    if (bf > 1 && p.timestamp > node->left->post.timestamp) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right-Left
    if (bf < -1 && p.timestamp < node->right->post.timestamp) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLTree::insert(const Post& p) {
    root_ = insert(root_, p);
    ++count_;
}

void AVLTree::inorder(AVLNode* node, std::vector<Post>& out) const {
    if (!node) return;
    inorder(node->left,  out);
    out.push_back(node->post);
    inorder(node->right, out);
}

std::vector<Post> AVLTree::getMostRecent(int n) const {
    std::vector<Post> all;
    all.reserve(count_);
    inorder(root_, all);
    // all is sorted ascending by timestamp; we want descending
    std::reverse(all.begin(), all.end());
    if (n == -1 || n >= (int)all.size())
        return all;
    return std::vector<Post>(all.begin(), all.begin() + n);
}
