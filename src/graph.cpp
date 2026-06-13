#include "graph.hpp"
#include <algorithm>
#include <queue>
#include <unordered_map>

bool Graph::userExists(const std::string& username) const {
    return users_.count(username) > 0;
}

bool Graph::addUser(const std::string& username) {
    if (userExists(username)) return false;
    users_.emplace(username, User(username));
    return true;
}

bool Graph::addFriend(const std::string& u1, const std::string& u2) {
    if (!userExists(u1) || !userExists(u2)) return false;
    if (u1 == u2) return false;
    if (users_.at(u1).friends.count(u2)) return false; // already friends
    users_.at(u1).friends.insert(u2);
    users_.at(u2).friends.insert(u1);
    return true;
}

std::vector<std::string> Graph::listFriends(const std::string& username) const {
    if (!userExists(username)) return {};
    const auto& fset = users_.at(username).friends;
    std::vector<std::string> result(fset.begin(), fset.end());
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::string> Graph::suggestFriends(const std::string& username, int n) const {
    if (n == 0 || !userExists(username)) return {};

    const auto& user = users_.at(username);

    // Count mutual friends for each friend-of-friend
    std::unordered_map<std::string, int> mutualCount;

    for (const auto& friendName : user.friends) {
        const auto& friendUser = users_.at(friendName);
        for (const auto& fof : friendUser.friends) {
            // Must not be the user themselves or already a friend
            if (fof == username) continue;
            if (user.friends.count(fof)) continue;
            mutualCount[fof]++;
        }
    }

    // Build and sort candidates
    std::vector<std::pair<std::string, int>> candidates(mutualCount.begin(), mutualCount.end());
    std::sort(candidates.begin(), candidates.end(),
        [](const std::pair<std::string,int>& a, const std::pair<std::string,int>& b) {
            if (a.second != b.second) return a.second > b.second; // descending mutual count
            return a.first < b.first;                              // alphabetical tie-break
        });

    std::vector<std::string> result;
    int limit = (n == -1) ? (int)candidates.size() : std::min(n, (int)candidates.size());
    for (int i = 0; i < limit; ++i)
        result.push_back(candidates[i].first);
    return result;
}

int Graph::degreesOfSeparation(const std::string& u1, const std::string& u2) const {
    if (!userExists(u1) || !userExists(u2)) return -1;
    if (u1 == u2) return 0;

    std::unordered_map<std::string, int> dist;
    std::queue<std::string> q;

    dist[u1] = 0;
    q.push(u1);

    while (!q.empty()) {
        std::string cur = q.front(); q.pop();
        int d = dist[cur];

        for (const auto& nb : users_.at(cur).friends) {
            if (!dist.count(nb)) {
                dist[nb] = d + 1;
                if (nb == u2) return dist[nb];
                q.push(nb);
            }
        }
    }
    return -1;
}

bool Graph::addPost(const std::string& username, const std::string& content) {
    if (!userExists(username)) return false;
    // Use a static counter for monotonically increasing timestamps
    static long long ts = 0;
    Post p;
    p.content   = content;
    p.timestamp = ++ts;
    users_.at(username).posts.insert(p);
    return true;
}

std::vector<Post> Graph::outputPosts(const std::string& username, int n) const {
    if (!userExists(username)) return {};
    return users_.at(username).posts.getMostRecent(n);
}
