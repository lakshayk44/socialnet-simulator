#pragma once
#include <string>
#include <vector>

struct Post {
    std::string content;
    long long timestamp; // insertion order, higher = more recent
};

struct AVLNode {
    Post post;
    int height;
    AVLNode* left;
    AVLNode* right;

    AVLNode(const Post& p)
        : post(p), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
public:
    AVLTree();
    ~AVLTree();

    // Insert a post (timestamp must be unique / monotonically increasing)
    void insert(const Post& p);

    // Return up to N most-recent posts (sorted descending by timestamp).
    // If N == -1, return all posts.
    std::vector<Post> getMostRecent(int n) const;

    int size() const { return count_; }

private:
    AVLNode* root_;
    int count_;

    // helpers
    int height(AVLNode* node) const;
    int balanceFactor(AVLNode* node) const;
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insert(AVLNode* node, const Post& p);
    void destroy(AVLNode* node);

    // in-order traversal collecting all posts
    void inorder(AVLNode* node, std::vector<Post>& out) const;
};
