# Quick Reference: Graph Representation & BFS

Below are compact notes and short examples for Adjacency List, Adjacency Matrix, Edge List, and Breadth-First Search (BFS) in C++.

---

# 1. Graph Basics

A **Graph** is a data structure consisting of vertices (nodes) and edges (connections).

```text
Vertices: V
Edges: E
```

Example:

```text
    0 ----- 1
    |       |
    |       |
    2 ----- 3
```

Vertices:

```text
V = {0, 1, 2, 3}
```

Edges:

```text
E = {(0,1), (0,2), (1,3), (2,3)}
```

### Types of Graphs

- **Undirected Graph:** Edges work in both directions.
- **Directed Graph:** Edges have a direction.
- **Weighted Graph:** Edges have weights or costs.
- **Unweighted Graph:** Edges have no weights.
- **Connected Graph:** Every vertex is reachable from every other vertex (undirected graph).
- **Cyclic Graph:** Contains at least one cycle.
- **Acyclic Graph:** Contains no cycles.

---

# 2. Adjacency List

An **Adjacency List** stores the neighbors of each vertex.

**Header:**

```cpp
#include <vector>
```

**Type:**

```cpp
vector<vector<int>> adj;
```

Example graph:

```text
    0 ----- 1
    |       |
    |       |
    2 ----- 3
```

Adjacency List:

```text
0 -> 1, 2
1 -> 0, 3
2 -> 0, 3
3 -> 1, 2
```

### Implementation

```cpp
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n = 4;

    vector<vector<int>> adj(n);

    // Undirected graph
    adj[0].push_back(1);
    adj[1].push_back(0);

    adj[0].push_back(2);
    adj[2].push_back(0);

    adj[1].push_back(3);
    adj[3].push_back(1);

    adj[2].push_back(3);
    adj[3].push_back(2);

    for (int i = 0; i < n; i++) {
        cout << i << ": ";

        for (int neighbor : adj[i]) {
            cout << neighbor << " ";
        }

        cout << endl;
    }
}
```

Output:

```text
0: 1 2
1: 0 3
2: 0 3
3: 1 2
```

### Add Edge

Undirected Graph:

```cpp
adj[u].push_back(v);
adj[v].push_back(u);
```

Directed Graph:

```cpp
adj[u].push_back(v);
```

**Complexity:**

| Operation | Complexity |
|---|---|
| Add Edge | O(1) amortized |
| Find Neighbors | O(degree(v)) |
| Check Edge | O(degree(v)) |
| Space | O(V + E) |

**Advantages:**

- Memory efficient for sparse graphs.
- Easy to iterate through neighbors.
- Efficient for BFS and DFS.

---

# 3. Adjacency Matrix

An **Adjacency Matrix** represents a graph using a 2D array.

**Type:**

```cpp
vector<vector<int>> matrix;
```

For `V` vertices:

```text
Matrix Size = V × V
```

Example graph:

```text
    0 ----- 1
    |       |
    |       |
    2 ----- 3
```

Adjacency Matrix:

```text
    0 1 2 3

0   0 1 1 0
1   1 0 0 1
2   1 0 0 1
3   0 1 1 0
```

Where:

```text
1 -> Edge exists
0 -> No edge
```

### Implementation

```cpp
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n = 4;

    vector<vector<int>> matrix(n, vector<int>(n, 0));

    // Undirected graph
    matrix[0][1] = matrix[1][0] = 1;
    matrix[0][2] = matrix[2][0] = 1;
    matrix[1][3] = matrix[3][1] = 1;
    matrix[2][3] = matrix[3][2] = 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
}
```

Output:

```text
0 1 1 0
1 0 0 1
1 0 0 1
0 1 1 0
```

### Add Edge

Undirected Graph:

```cpp
matrix[u][v] = 1;
matrix[v][u] = 1;
```

Directed Graph:

```cpp
matrix[u][v] = 1;
```

### Check Edge

```cpp
if (matrix[u][v] == 1) {
    cout << "Edge exists";
}
```

**Complexity:**

| Operation | Complexity |
|---|---|
| Add Edge | O(1) |
| Check Edge | O(1) |
| Find Neighbors | O(V) |
| Space | O(V²) |

**Advantages:**

- Fast edge checking.
- Simple implementation.
- Useful for dense graphs.

**Disadvantages:**

- Requires O(V²) memory.
- Inefficient for sparse graphs.

---

# 4. Edge List

An **Edge List** stores all edges as pairs of vertices.

**Type:**

```cpp
vector<pair<int, int>> edges;
```

Example graph:

```text
    0 ----- 1
    |       |
    |       |
    2 ----- 3
```

Edge List:

```text
(0, 1)
(0, 2)
(1, 3)
(2, 3)
```

### Implementation

```cpp
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

int main() {
    vector<pair<int, int>> edges;

    edges.push_back({0, 1});
    edges.push_back({0, 2});
    edges.push_back({1, 3});
    edges.push_back({2, 3});

    for (auto [u, v] : edges) {
        cout << u << " -> " << v << endl;
    }
}
```

Output:

```text
0 -> 1
0 -> 2
1 -> 3
2 -> 3
```

### Weighted Edge List

For weighted graphs:

```cpp
vector<tuple<int, int, int>> edges;
```

Where:

```text
(u, v, weight)
```

Example:

```cpp
#include <tuple>

vector<tuple<int, int, int>> edges;

edges.push_back({0, 1, 5});
edges.push_back({1, 2, 10});
edges.push_back({2, 3, 3});
```

**Complexity:**

| Operation | Complexity |
|---|---|
| Add Edge | O(1) amortized |
| Check Edge | O(E) |
| Find Neighbors | O(E) |
| Space | O(E) |

**Advantages:**

- Simple representation.
- Memory efficient.
- Useful for Kruskal's Algorithm.
- Easy to sort edges by weight.

---

# 5. Graph Representations Comparison

| Feature | Adjacency List | Adjacency Matrix | Edge List |
|---|---|---|---|
| Storage | Neighbors | 2D Matrix | Edge Pairs |
| Space | O(V + E) | O(V²) | O(E) |
| Add Edge | O(1) amortized | O(1) | O(1) amortized |
| Check Edge | O(degree(v)) | O(1) | O(E) |
| Find Neighbors | O(degree(v)) | O(V) | O(E) |
| Best For | Sparse Graphs | Dense Graphs | Edge Algorithms |

**Remember:**

```text
Adjacency List   -> Best for BFS and DFS

Adjacency Matrix -> Best for checking edges

Edge List        -> Best for processing edges
```

---

# 6. Breadth-First Search (BFS)

**BFS** is a graph traversal algorithm that explores vertices level by level.

**Data Structure:** Queue (FIFO)

**Headers:**

```cpp
#include <queue>
#include <vector>
```

**Idea:**

1. Start from a vertex.
2. Mark it as visited.
3. Add it to a queue.
4. Remove the front vertex.
5. Visit all unvisited neighbors.
6. Repeat until the queue is empty.

**Complexity:**

- Time: O(V + E) using an adjacency list.
- Space: O(V) auxiliary space.

---

# 7. How BFS Works

Example:

```text
        0
       / \
      1   2
     / \   \
    3   4   5
```

Start BFS from vertex `0`.

### Step 1

```text
Queue: [0]

Visited: 0
```

### Step 2

Remove `0`, add its neighbors:

```text
Queue: [1, 2]

Visited: 0, 1, 2
```

### Step 3

Remove `1`, add its neighbors:

```text
Queue: [2, 3, 4]

Visited: 0, 1, 2, 3, 4
```

### Step 4

Remove `2`, add its neighbor:

```text
Queue: [3, 4, 5]

Visited: 0, 1, 2, 3, 4, 5
```

### Step 5

Process remaining vertices:

```text
Queue: []
```

Final BFS Order:

```text
0 1 2 3 4 5
```

**Important:** BFS order depends on the order of neighbors in the adjacency list.

---

# 8. BFS Implementation

```cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void bfs(int start, const vector<vector<int>>& adj) {
    int n = adj.size();

    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        cout << v << " ";

        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
}

int main() {
    int n = 6;

    vector<vector<int>> adj(n);

    adj[0] = {1, 2};
    adj[1] = {0, 3, 4};
    adj[2] = {0, 5};
    adj[3] = {1};
    adj[4] = {1};
    adj[5] = {2};

    bfs(0, adj);

    // Output: 0 1 2 3 4 5
}
```

---

# 9. BFS Using Adjacency Matrix

BFS can also work with an adjacency matrix.

```cpp
void bfsMatrix(int start, const vector<vector<int>>& matrix) {
    int n = matrix.size();

    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        cout << v << " ";

        for (int u = 0; u < n; u++) {
            if (matrix[v][u] == 1 && !visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
}
```

**Complexity:**

```text
Time: O(V²)
Space: O(V) auxiliary space
```

---

# 10. BFS Shortest Path

BFS finds the shortest path in an **unweighted graph**.

The shortest path means the minimum number of edges.

Example:

```text
        0
       / \
      1   2
     /     \
    3       4
     \     /
       5
```

Shortest path from `0` to `5`:

```text
0 -> 1 -> 3 -> 5
```

Distance:

```text
3 edges
```

### Implementation

```cpp
vector<int> bfsDistance(int start, const vector<vector<int>>& adj) {
    int n = adj.size();

    vector<int> dist(n, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int u : adj[v]) {
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
    }

    return dist;
}
```

Usage:

```cpp
vector<int> dist = bfsDistance(0, adj);

cout << dist[5]; // Minimum number of edges to vertex 5
```

**Important:**

```text
dist[start] = 0

dist[neighbor] = dist[current] + 1

dist[v] = -1 -> Unreachable vertex
```

---

# 11. BFS Path Reconstruction

To reconstruct the shortest path, store the parent of each vertex.

### Implementation

```cpp
vector<int> shortestPath(
    int start,
    int target,
    const vector<vector<int>>& adj
) {
    int n = adj.size();

    vector<int> parent(n, -1);
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                parent[u] = v;
                q.push(u);
            }
        }
    }

    if (!visited[target]) {
        return {};
    }

    vector<int> path;

    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());

    return path;
}
```

**Additional Header:**

```cpp
#include <algorithm>
```

Usage:

```cpp
vector<int> path = shortestPath(0, 5, adj);

for (int v : path) {
    cout << v << " ";
}
```

---

# 12. Connected Components Using BFS

A **Connected Component** is a group of vertices connected to each other.

For an undirected graph:

```text
Component 1:       Component 2:

    0 --- 1            4 --- 5
    |
    2 --- 3
```

There are:

```text
2 connected components
```

### Implementation

```cpp
int countComponents(const vector<vector<int>>& adj) {
    int n = adj.size();

    vector<bool> visited(n, false);
    queue<int> q;

    int components = 0;

    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            continue;
        }

        components++;

        visited[i] = true;
        q.push(i);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
    }

    return components;
}
```

**Complexity:** O(V + E)

**Important:** This implementation counts connected components in an undirected graph. Directed graphs require a different approach for strongly connected components.

---

# 13. BFS vs DFS

| Feature | BFS | DFS |
|---|---|---|
| Full Name | Breadth-First Search | Depth-First Search |
| Data Structure | Queue | Stack / Recursion |
| Traversal | Level by level | Depth first |
| Shortest Path (Unweighted) | Yes | Not guaranteed |
| Time | O(V + E) | O(V + E) |
| Space | O(V) | O(V) |

### BFS

```text
        0
       / \
      1   2
     / \   \
    3   4   5

BFS: 0 1 2 3 4 5
```

### DFS

```text
        0
       / \
      1   2
     / \   \
    3   4   5

DFS: 0 1 3 4 2 5
```

**Note:** Traversal order depends on neighbor ordering.

---

# 14. Complete BFS Example

```cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        // Undirected graph
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int start;
    cin >> start;

    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        cout << v << " ";

        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }

    return 0;
}
```

### Input

```text
6 5
0 1
0 2
1 3
1 4
2 5
0
```

### Output

```text
0 1 2 3 4 5
```

---

# 15. Common Mistakes

### Mistake 1: Forgetting Reverse Edge

For undirected graphs:

Incorrect:

```cpp
adj[u].push_back(v);
```

Correct:

```cpp
adj[u].push_back(v);
adj[v].push_back(u);
```

For directed graphs, only the first line is needed.

### Mistake 2: Marking Visited Too Late

Incorrect:

```cpp
q.push(u);
```

Without marking the vertex as visited.

Correct:

```cpp
visited[u] = true;
q.push(u);
```

Mark vertices as visited when adding them to the queue.

### Mistake 3: Using BFS for Weighted Shortest Paths

BFS finds shortest paths in unweighted graphs or graphs where all edges have equal weight.

For nonnegative weighted graphs with different edge weights, use Dijkstra's Algorithm.

### Mistake 4: Forgetting Disconnected Vertices

Starting BFS from one vertex only visits vertices reachable from that vertex.

To visit all vertices:

```cpp
for (int i = 0; i < n; i++) {
    if (!visited[i]) {
        // Start BFS from i
    }
}
```

---

# 16. Quick Cheat Sheet

## Adjacency List

```cpp
int n = 5;

vector<vector<int>> adj(n);

// Undirected edge
adj[u].push_back(v);
adj[v].push_back(u);

// Directed edge
adj[u].push_back(v);
```

## Adjacency Matrix

```cpp
vector<vector<int>> matrix(n, vector<int>(n, 0));

// Undirected edge
matrix[u][v] = 1;
matrix[v][u] = 1;

// Directed edge
matrix[u][v] = 1;
```

## Edge List

```cpp
vector<pair<int, int>> edges;

// Add edge
edges.push_back({u, v});
```

## Weighted Edge List

```cpp
vector<tuple<int, int, int>> edges;

// Add weighted edge
edges.push_back({u, v, weight});
```

## BFS

```cpp
vector<bool> visited(n, false);
queue<int> q;

visited[start] = true;
q.push(start);

while (!q.empty()) {
    int v = q.front();
    q.pop();

    for (int u : adj[v]) {
        if (!visited[u]) {
            visited[u] = true;
            q.push(u);
        }
    }
}
```

## BFS Shortest Distance

```cpp
vector<int> dist(n, -1);
queue<int> q;

dist[start] = 0;
q.push(start);

while (!q.empty()) {
    int v = q.front();
    q.pop();

    for (int u : adj[v]) {
        if (dist[u] == -1) {
            dist[u] = dist[v] + 1;
            q.push(u);
        }
    }
}
```

---

# 17. Remember

```text
GRAPH REPRESENTATIONS:

Adjacency List:
- Stores neighbors
- Space: O(V + E)
- Best for BFS / DFS

Adjacency Matrix:
- Stores V x V matrix
- Space: O(V²)
- Edge check: O(1)

Edge List:
- Stores pairs (u, v)
- Space: O(E)
- Useful for edge-based algorithms
```

```text
BFS:

1. Create queue
2. Mark start as visited
3. Push start into queue
4. Pop front vertex
5. Visit unvisited neighbors
6. Repeat until queue is empty
```

```text
BFS DATA STRUCTURE:

Queue (FIFO)
```

```text
BFS COMPLEXITY:

Adjacency List:
Time: O(V + E)

Adjacency Matrix:
Time: O(V²)

Auxiliary Space:
O(V)
```

```text
BFS SHORTEST PATH:

dist[start] = 0

dist[neighbor] = dist[current] + 1

Works for unweighted graphs.
```

---

# Final Summary

| Topic | Main Idea | Complexity |
|---|---|---|
| Adjacency List | Store neighbors | O(V + E) space |
| Adjacency Matrix | Store edges in 2D array | O(V²) space |
| Edge List | Store pairs of vertices | O(E) space |
| BFS | Traverse graph level by level | O(V + E) |
| BFS Shortest Path | Minimum number of edges | O(V + E) |
| Connected Components | Count disconnected groups | O(V + E) |

**Key Difference:**

- **Adjacency List:** Efficient for traversing sparse graphs.
- **Adjacency Matrix:** Efficient for checking whether an edge exists.
- **Edge List:** Simple representation for processing edges.
- **BFS:** Uses a queue to explore vertices level by level.

**Most Important BFS Pattern:**

```cpp
queue<int> q;
vector<bool> visited(n, false);

visited[start] = true;
q.push(start);

while (!q.empty()) {
    int v = q.front();
    q.pop();

    for (int u : adj[v]) {
        if (!visited[u]) {
            visited[u] = true;
            q.push(u);
        }
    }
}
```