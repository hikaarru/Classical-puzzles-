# Grids and 2D Arrays — What We Learned

## 1. What is a Grid?

A **grid** is a 2D array of cells addressed by (column, row) = **(x, y)**.

```
     x=0  x=1  x=2
y=0 [ 0 ][ 0 ][ . ]
y=1 [ . ][ 0 ][ . ]
y=2 [ 0 ][ . ][ 0 ]
```

- **x** increases going RIGHT.
- **y** increases going DOWN.
- Cell (x, y) is accessed as `grid[y][x]` in a row-major array.

---

## 2. Storing a Grid in C++

```cpp
int width, height;
cin >> width >> height;

vector<string> grid(height);
for (int y = 0; y < height; y++)
    cin >> grid[y];

// Access cell (x, y):
char cell = grid[y][x];
```

Using `vector<string>` is the simplest approach for character grids.

---

## 3. Navigating a Grid

### The 4 cardinal directions

| Direction | dx | dy |
|-----------|----|----|
| Right     | +1 |  0 |
| Left      | -1 |  0 |
| Down      |  0 | +1 |
| Up        |  0 | -1 |

### Bounds checking (always required)

```cpp
bool in_bounds(int x, int y, int width, int height) {
    return x >= 0 && x < width && y >= 0 && y < height;
}
```

Never access `grid[y][x]` without checking bounds first.

---

## 4. Linear Search Along a Row or Column

To find the **next node to the right** of (x, y):
```cpp
for (int nx = x + 1; nx < width; nx++) {
    if (grid[y][nx] == '0') {
        // found at (nx, y)
        break;
    }
}
```

To find the **next node below** (x, y):
```cpp
for (int ny = y + 1; ny < height; ny++) {
    if (grid[ny][x] == '0') {
        // found at (x, ny)
        break;
    }
}
```

Both are simple **O(width)** and **O(height)** scans.

---

## 5. Iterating Over All Cells

The standard double loop — **row first, column second**:

```cpp
for (int y = 0; y < height; y++) {       // rows top → bottom
    for (int x = 0; x < width; x++) {    // columns left → right
        if (grid[y][x] == '0') {
            // process node at (x, y)
        }
    }
}
```

Iterating row-first is **cache-friendly** because strings are stored
contiguously in memory.

---

## 6. Complexity

| Operation               | Time       |
|-------------------------|------------|
| Read grid               | O(W × H)   |
| Find right neighbour    | O(W)       |
| Find bottom neighbour   | O(H)       |
| Process all nodes       | O(W × H × (W + H)) |

For the maximum 30×30 grid: 30×30×60 = **54 000 operations** — instant.

---

## 7. Grid vs Graph

| Feature          | Grid                        | Graph (general)         |
|------------------|-----------------------------|-------------------------|
| Structure        | Regular, rectangular        | Arbitrary               |
| Node addressing  | (x, y) coordinates          | Node index              |
| Neighbour lookup | Arithmetic (x±1, y±1)       | Adjacency list / matrix |
| Storage          | 2D array / vector of string | vector<vector<int>>     |

Grids **are** graphs — just a special, structured kind.
Many graph algorithms (BFS, DFS) apply directly to grids.

---

## 8. Key Takeaways

- Always use `grid[y][x]` — **row index first**, column index second.
- Check bounds before every access.
- Linear scan along row/column is the simplest neighbour search.
- Grid problems are often solved without any explicit graph structure —
  the coordinates themselves encode the topology.
