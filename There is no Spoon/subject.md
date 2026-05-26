# There is no Spoon – Episode 1

## What Will I Learn?
You will practice reading and navigating a **2D grid**, a fundamental data
structure used in countless puzzles and real applications (pathfinding, image
processing, game boards, etc.).

**Learning Opportunities:** Grids · 2D Arrays · Linear Search

---

## Story
There is no spoon… but there are plenty of power nodes!
Find the neighbours of each node in a rectangular grid.

---

## Goal
The game is played on a rectangular grid of given size.
Some cells contain **power nodes** (`0`). The rest are empty (`.`).

For every node, find:
- Its **closest right neighbour** (same row, first node to the right).
- Its **closest bottom neighbour** (same column, first node below).

If a neighbour does not exist, output `-1 -1` for that direction.

---

## Example

Grid (width=2, height=2):
```
00
0.
```

| Node  | Right neighbour | Bottom neighbour | Output line       |
|-------|-----------------|------------------|-------------------|
| (0,0) | (1,0)           | (0,1)            | `0 0 1 0 0 1`     |
| (1,0) | none            | none             | `1 0 -1 -1 -1 -1` |
| (0,1) | none            | none             | `0 1 -1 -1 -1 -1` |

---

## Lose Conditions
- Incorrect neighbour for a node.
- Output for an empty cell.
- Same node computed twice.
- A node is forgotten.

---

## Game Input

### Initialization (read once)
```
width          ← number of columns
height         ← number of rows
<row 0>        ← string of width chars ('0' = node, '.' = empty)
<row 1>
...
<row height-1>
```

### Output
One line **per node**, in any order:
```
x1 y1   x2 y2   x3 y3
```

| Symbol     | Meaning                               |
|------------|---------------------------------------|
| (x1, y1)   | Coordinates of the node               |
| (x2, y2)   | Closest right neighbour (or -1 -1)    |
| (x3, y3)   | Closest bottom neighbour (or -1 -1)   |

---

## Constraints

| Variable      | Range              |
|---------------|--------------------|
| width, height | 1 – 30             |
| x1, y1        | 0 ≤ · < width/height |
| x2, x3        | -1 ≤ · < width     |
| y2, y3        | -1 ≤ · < height    |

- Time to first output line: ≤ 1 s
- Time between output lines: ≤ 100 ms
