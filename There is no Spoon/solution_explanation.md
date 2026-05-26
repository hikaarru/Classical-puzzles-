# There is no Spoon – Solution Walkthrough

## Problem in Plain Words

Read a grid. For every `0` cell, find:
1. The **first `0` to its right** on the same row.
2. The **first `0` below it** on the same column.

Print six numbers per node: `x1 y1  x2 y2  x3 y3`.
Print `-1 -1` when a neighbour does not exist.

---

## Why No BFS/DFS Needed

Unlike the Skynet puzzle, there is no pathfinding here.
The neighbours are defined by a simple **directional scan**:
- Right neighbour → scan the same row, increasing x.
- Bottom neighbour → scan the same column, increasing y.

No shortest path, no graph traversal — just linear search.

---

## Algorithm

```
Read width, height
Read grid (vector of strings)

For each row y (top → bottom):
  For each column x (left → right):
    If grid[y][x] == '0':

      // Search RIGHT
      right_x = -1, right_y = -1
      For nx = x+1 to width-1:
        If grid[y][nx] == '0':
          right_x = nx, right_y = y
          break

      // Search DOWN
      bot_x = -1, bot_y = -1
      For ny = y+1 to height-1:
        If grid[ny][x] == '0':
          bot_x = x, bot_y = ny
          break

      Print: x y  right_x right_y  bot_x bot_y
```

---

## Traced Example

**Grid (2 × 2):**
```
      x=0  x=1
y=0 [  0 ][  0 ]
y=1 [  0 ][ '.' ]
```

### Node (0, 0)

Search RIGHT along row 0 starting at x=1:
```
grid[0][1] == '0'  →  right neighbour = (1, 0)
```

Search DOWN along column 0 starting at y=1:
```
grid[1][0] == '0'  →  bottom neighbour = (0, 1)
```

Output: `0 0 1 0 0 1` ✓

---

### Node (1, 0)

Search RIGHT along row 0 starting at x=2:
```
x=2 is out of bounds  →  no right neighbour  →  -1 -1
```

Search DOWN along column 1 starting at y=1:
```
grid[1][1] == '.'  →  no bottom neighbour  →  -1 -1
```

Output: `1 0 -1 -1 -1 -1` ✓

---

### Node (0, 1)

Search RIGHT along row 1 starting at x=1:
```
grid[1][1] == '.'  →  no right neighbour  →  -1 -1
```

Search DOWN along column 0 starting at y=2:
```
y=2 is out of bounds  →  no bottom neighbour  →  -1 -1
```

Output: `0 1 -1 -1 -1 -1` ✓

---

## Complexity

| Step              | Cost              |
|-------------------|-------------------|
| Read grid         | O(W × H)          |
| Outer double loop | O(W × H) nodes    |
| Right scan        | O(W) per node     |
| Down scan         | O(H) per node     |
| **Total**         | **O(W × H × (W+H))** |

30 × 30 × 60 ≈ 54 000 operations — runs in microseconds.

---

## Common Mistakes

| Mistake | Fix |
|---------|-----|
| `grid[x][y]` instead of `grid[y][x]` | Always row (`y`) first, column (`x`) second |
| Forgetting `-1 -1` when no neighbour found | Initialise `rx=ry=bx=by=-1` before the search loop |
| Missing `endl` / flush | CodingGame may timeout waiting for output |
| Scanning from `x` (inclusive) instead of `x+1` | A node is not its own neighbour — start at `x+1` / `y+1` |

---

## Final Code Flow

```
main()
 ├── read width, height
 ├── read grid into vector<string>
 └── for y in [0, height):
       for x in [0, width):
         if grid[y][x] == '0':
           scan row y  from x+1 → first '0'  = right neighbour
           scan col x  from y+1 → first '0'  = bottom neighbour
           print x y rx ry bx by  + endl
```
