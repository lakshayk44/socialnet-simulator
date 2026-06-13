#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include "avl_tree.hpp"

struct User {
    std::string username;           // lowercase canonical form
    std::unordered_set<std::string> friends;
    AVLTree posts;

    User() = default;
    explicit User(const std::string& name) : username(name) {}
};

class Graph {
public:
    // Returns false if user already exists
    bool addUser(const std::string& username);

    // Returns false if either user doesn't exist or friendship already exists
    bool addFriend(const std::string& u1, const std::string& u2);

    // Returns alphabetically sorted friend list; empty if user doesn't exist
    std::vector<std::string> listFriends(const std::string& username) const;

    // Returns up to N friend-of-friend suggestions ranked by mutual friends,
    // ties broken alphabetically
    std::vector<std::string> suggestFriends(const std::string& username, int n) const;

    // BFS shortest path length; -1 if no path or user not found
    int degreesOfSeparation(const std::string& u1, const std::string& u2) const;

    // Returns false if user doesn't exist
    bool addPost(const std::string& username, const std::string& content);

    // Returns empty vector if user doesn't exist
    std::vector<Post> outputPosts(const std::string& username, int n) const;

    bool userExists(const std::string& username) const;

private:
    // username (lowercase) -> User
    std::unordered_map<std::string, User> users_;
};
