#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cctype>
#include "graph.hpp"

// ── helpers ──────────────────────────────────────────────────────────────────

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return s;
}

// Parse a quoted string starting at position pos in line.
// Returns the content (without quotes) and advances pos past the closing quote.
// Returns empty string on failure.
static std::string parseQuoted(const std::string& line, size_t& pos) {
    // skip leading spaces
    while (pos < line.size() && line[pos] == ' ') ++pos;
    if (pos >= line.size() || line[pos] != '"') return "";
    ++pos; // skip opening quote
    std::string result;
    while (pos < line.size() && line[pos] != '"') {
        result += line[pos++];
    }
    if (pos < line.size()) ++pos; // skip closing quote
    return result;
}

// ── command handlers ─────────────────────────────────────────────────────────

static void handleAddUser(std::istringstream& iss, Graph& g) {
    std::string username;
    if (!(iss >> username)) { std::cout << "ERROR: missing username\n"; return; }
    username = toLower(username);
    if (g.addUser(username))
        std::cout << "User " << username << " added.\n";
    else
        std::cout << "ERROR: User " << username << " already exists.\n";
}

static void handleAddFriend(std::istringstream& iss, Graph& g) {
    std::string u1, u2;
    if (!(iss >> u1 >> u2)) { std::cout << "ERROR: missing usernames\n"; return; }
    u1 = toLower(u1); u2 = toLower(u2);
    if (!g.userExists(u1)) { std::cout << "ERROR: User " << u1 << " does not exist.\n"; return; }
    if (!g.userExists(u2)) { std::cout << "ERROR: User " << u2 << " does not exist.\n"; return; }
    if (g.addFriend(u1, u2))
        std::cout << u1 << " and " << u2 << " are now friends.\n";
    else
        std::cout << "ERROR: Could not add friendship (already friends or same user).\n";
}

static void handleListFriends(std::istringstream& iss, Graph& g) {
    std::string username;
    if (!(iss >> username)) { std::cout << "ERROR: missing username\n"; return; }
    username = toLower(username);
    if (!g.userExists(username)) { std::cout << "ERROR: User " << username << " does not exist.\n"; return; }
    auto friends = g.listFriends(username);
    if (friends.empty()) {
        std::cout << username << " has no friends.\n";
    } else {
        for (const auto& f : friends)
            std::cout << f << "\n";
    }
}

static void handleSuggestFriends(std::istringstream& iss, Graph& g) {
    std::string username;
    int n;
    if (!(iss >> username >> n)) { std::cout << "ERROR: invalid arguments\n"; return; }
    username = toLower(username);
    if (!g.userExists(username)) { std::cout << "ERROR: User " << username << " does not exist.\n"; return; }
    auto suggestions = g.suggestFriends(username, n);
    if (suggestions.empty()) {
        std::cout << "No suggestions available.\n";
    } else {
        for (const auto& s : suggestions)
            std::cout << s << "\n";
    }
}

static void handleDegreesOfSeparation(std::istringstream& iss, Graph& g) {
    std::string u1, u2;
    if (!(iss >> u1 >> u2)) { std::cout << "ERROR: missing usernames\n"; return; }
    u1 = toLower(u1); u2 = toLower(u2);
    if (!g.userExists(u1)) { std::cout << "ERROR: User " << u1 << " does not exist.\n"; return; }
    if (!g.userExists(u2)) { std::cout << "ERROR: User " << u2 << " does not exist.\n"; return; }
    int d = g.degreesOfSeparation(u1, u2);
    std::cout << d << "\n";
}

static void handleAddPost(const std::string& line, size_t afterCmd, Graph& g) {
    // line format after "ADD POST": <username> "<post content>"
    std::istringstream iss(line.substr(afterCmd));
    std::string username;
    if (!(iss >> username)) { std::cout << "ERROR: missing username\n"; return; }
    username = toLower(username);

    // find the quoted content in the original line after username
    size_t pos = line.find('"', afterCmd);
    if (pos == std::string::npos) { std::cout << "ERROR: post content must be quoted\n"; return; }
    std::string content = parseQuoted(line, pos);
    content = toLower(content);

    if (!g.userExists(username)) { std::cout << "ERROR: User " << username << " does not exist.\n"; return; }
    g.addPost(username, content);
    std::cout << "Post added for " << username << ".\n";
}

static void handleOutputPosts(std::istringstream& iss, Graph& g) {
    std::string username;
    int n;
    if (!(iss >> username >> n)) { std::cout << "ERROR: invalid arguments\n"; return; }
    username = toLower(username);
    if (!g.userExists(username)) { std::cout << "ERROR: User " << username << " does not exist.\n"; return; }
    auto posts = g.outputPosts(username, n);
    if (posts.empty()) {
        std::cout << username << " has no posts.\n";
    } else {
        for (const auto& p : posts)
            std::cout << p.content << "\n";
    }
}

// ── main ──────────────────────────────────────────────────────────────────────

int main() {
    Graph g;
    std::string line;

    while (std::getline(std::cin, line)) {
        // trim trailing whitespace/\r
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        if (line.empty()) continue;

        // uppercase prefix for command matching; content may stay mixed
        std::string upper = line;
        std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);

        if (upper.substr(0, 8) == "ADD USER") {
            std::istringstream iss(line.substr(8));
            handleAddUser(iss, g);

        } else if (upper.substr(0, 10) == "ADD FRIEND") {
            std::istringstream iss(line.substr(10));
            handleAddFriend(iss, g);

        } else if (upper.substr(0, 12) == "LIST FRIENDS") {
            std::istringstream iss(line.substr(12));
            handleListFriends(iss, g);

        } else if (upper.substr(0, 15) == "SUGGEST FRIENDS") {
            std::istringstream iss(line.substr(15));
            handleSuggestFriends(iss, g);

        } else if (upper.substr(0, 21) == "DEGREES OF SEPARATION") {
            std::istringstream iss(line.substr(21));
            handleDegreesOfSeparation(iss, g);

        } else if (upper.substr(0, 8) == "ADD POST") {
            handleAddPost(line, 8, g);

        } else if (upper.substr(0, 12) == "OUTPUT POSTS") {
            std::istringstream iss(line.substr(12));
            handleOutputPosts(iss, g);

        } else {
            std::cout << "ERROR: Unknown command: " << line << "\n";
        }
    }

    return 0;
}
