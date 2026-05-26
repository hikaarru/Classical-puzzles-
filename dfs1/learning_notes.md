# Graph Theory — What We Learned

## 1. What is a Graph?

A **graph** is a set of **nodes** (vertices) connected by **edges** (links).

```
    0 ── 1
    │    │
    2 ── 3
```

- **Nodes:** 0, 1, 2, 3
- **Edges:** 0-1, 0-2, 1-3, 2-3

### Types of graphs

| Type          | Description                                      |
|---------------|--------------------------------------------------|
| Undirected    | Edges have no direction (A–B == B–A)             |
| Directed      | Edges have a direction (A→B ≠ B→A)               |
| Weighted      | Each edge carries a cost/distance                |
| Unweighted    | All edges are equal                              |

In this puzzle we use an **undirected, unweighted** graph.

---

## 2. How to Store a Graph in C++

### Adjacency List (used in this puzzle)
Each node holds a list of its neighbours.

```cpp
vector<set<int>> adj(N);   // adj[u] = set of nodes connected to u

// Add edge u–v
adj[u].insert(v);
adj[v].insert(u);

// Remove edge u–v
adj[u].erase(v);
adj[v].erase(u);
```

Using `set` instead of `vector` makes **edge removal O(log N)** — crucial here
because we sever links every turn.

---

## 3. BFS — Breadth First Search

BFS explores nodes **level by level** (nearest nodes first).

### How it works

1. Start from a source node, mark it visited, push it into a **queue**.
2. While the queue is not empty:
   - Dequeue the front node.
   - For each unvisited neighbour: mark visited, record parent, enqueue.
3. The first time you reach a target, you have the **shortest path**.

```cpp
queue<int> q;
vector<int> parent(N, -1);
vector<bool> visited(N, false);

q.push(start);
visited[start] = true;

while (!q.empty()) {
    int cur = q.front(); q.pop();
    for (int nb : adj[cur]) {
        if (!visited[nb]) {
            visited[nb] = true;
            parent[nb]  = cur;
            q.push(nb);
        }
    }
}
```

### BFS properties

| Property             | Value        |
|----------------------|--------------|
| Time complexity      | O(N + L)     |
| Space complexity     | O(N)         |
| Finds shortest path? | ✓ (unweighted graph) |

---

## 4. DFS — Depth First Search

DFS explores nodes by going **as deep as possible** before backtracking.

### Recursive version

```cpp
vector<bool> visited(N, false);

void dfs(int node, vector<set<int>>& adj) {
    visited[node] = true;
    for (int nb : adj[node]) {
        if (!visited[nb])
            dfs(nb, adj);
    }
}
```

### Iterative version (uses a stack instead of a queue)

```cpp
stack<int> s;
s.push(start);
visited[start] = true;

while (!s.empty()) {
    int cur = s.top(); s.pop();
    for (int nb : adj[cur]) {
        if (!visited[nb]) {
            visited[nb] = true;
            s.push(nb);
        }
    }
}
```

### DFS properties

| Property             | Value        |
|----------------------|--------------|
| Time complexity      | O(N + L)     |
| Space complexity     | O(N)         |
| Finds shortest path? | ✗ (not guaranteed) |
| Good for?            | Connectivity, cycles, topological sort |

---

## 5. BFS vs DFS — When to Use Which

| Situation                                    | Use   |
|----------------------------------------------|-------|
| Shortest path in unweighted graph             | BFS   |
| Check if a path exists                        | Either|
| Find all connected components                 | Either|
| Detect cycles                                 | DFS   |
| Topological sorting (DAG)                     | DFS   |
| Nearest node matching a condition             | BFS ← used here |

---

## 6. Key Concepts Used in This Puzzle

### Connectivity
A graph is **connected** if every node can reach every other node.
Severing links can **disconnect** parts of the graph — exactly our goal.

### Shortest Path (BFS)
We use BFS to find the **closest gateway** to the agent each turn,
so we always cut the most urgent threat first.

### Dynamic Graph Updates
We modify the graph each turn by removing edges.
Using `set<int>` for the adjacency list makes this efficient.

### Greedy Strategy
We make the locally optimal cut each turn (nearest threat first).
This works here because of the "at most one gateway per node" constraint,
which ensures no node can be simultaneously adjacent to two gateways.
