# SocialNet Simulator — COL106 Assignment 2

A command-line simulator for a social network backend, built on **AVL Trees** and an **undirected Graph** (implemented from scratch in C++17).

---

## Project Structure

```
socialnet/
├── include/
│   ├── avl_tree.hpp     # AVL Tree (stores user posts sorted by timestamp)
│   └── graph.hpp        # Graph (social network: users + friendships)
├── src/
│   ├── avl_tree.cpp     # AVL Tree implementation
│   ├── graph.cpp        # Graph implementation (BFS, friend suggestions, etc.)
│   └── main.cpp         # Command parser + main loop
├── compile.sh           # Build script
└── README.md
```

---

## How to Compile

```bash
chmod +x compile.sh
./compile.sh
```

Requires `g++` with C++17 support.

---

## How to Run

```bash
./socialnet
```

Commands are read from **stdin**, one per line. You can also pipe a file:

```bash
./socialnet < test_input.txt
```

---

## Command Reference

All commands and usernames are **case-insensitive**.

### Social Network Operations

| Command | Description |
|---|---|
| `ADD USER <username>` | Add a new user (no friends, no posts) |
| `ADD FRIEND <username1> <username2>` | Create bidirectional friendship |
| `LIST FRIENDS <username>` | Print friends alphabetically |
| `SUGGEST FRIENDS <username> <N>` | Suggest up to N friend-of-friends, ranked by mutual friends (ties broken alphabetically) |
| `DEGREES OF SEPARATION <username1> <username2>` | Shortest friendship path length (-1 if none) |

### Content Operations

| Command | Description |
|---|---|
| `ADD POST <username> "<post content>"` | Add a post (content must be in double quotes) |
| `OUTPUT POSTS <username> <N>` | Print N most recent posts; use -1 for all |

---

## Example Session

```
ADD USER alice
ADD USER bob
ADD USER carol
ADD FRIEND alice bob
ADD FRIEND bob carol
LIST FRIENDS alice
SUGGEST FRIENDS alice 5
DEGREES OF SEPARATION alice carol
ADD POST alice "Hello world!"
ADD POST alice "Second post here"
OUTPUT POSTS alice 1
OUTPUT POSTS alice -1
```

Expected output:
```
User alice added.
User bob added.
User carol added.
alice and bob are now friends.
bob and carol are now friends.
bob
carol
2
1
hello world!
second post here
hello world!
```

---

## Data Structures

- **AVL Tree**: Each user has their own AVL Tree storing posts keyed by insertion timestamp, guaranteeing O(log n) insert and O(n) traversal for retrieval.
- **Graph**: Adjacency list using `std::unordered_map` + `std::unordered_set`. BFS used for shortest-path (degrees of separation). C++ standard library hashmaps are permitted per the assignment spec.

---

## Notes

- `std::unordered_map` and `std::unordered_set` are used only for O(1) username lookup (as permitted by the assignment). The AVL Tree and Graph are implemented from scratch.
- All usernames and post contents are stored and compared in lowercase.
