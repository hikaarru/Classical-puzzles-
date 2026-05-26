# Skynet Revolution – Solution Walkthrough

## Problem in Plain Words

- You have a network (graph) of nodes connected by links.
- Some nodes are **gateways** (exits).
- A **Bobnet agent** moves one node per turn toward a gateway.
- Each turn **you cut one link**, then the agent moves.
- Win condition: agent can no longer reach any gateway.

---

## Key Constraint

> "Nodes can only be connected to **at most one** gateway."

This means no non-gateway node has two gateway neighbours.
It guarantees that cutting **one** link per turn is always enough
(the agent can never threaten two gateways from the same node).

---

## Thinking Through the Strategy

### Naive idea (wrong)
Cut any random link → the agent will just find another path.

### Better idea
Always cut the link the **agent can reach fastest**.

Since we need the fastest-reachable gateway link, we use **BFS** from the
agent's current position. The first gateway BFS reaches is the nearest one.
We then cut the edge that leads directly into that gateway.

### Why cut near the gateway, not near the agent?

Cutting near the agent removes one path but leaves alternatives.
Cutting the **gateway-side edge** eliminates access to that entire gateway,
regardless of which path the agent takes to approach it.

```
Agent                    Gateway
  0 ──── 1 ──── 3 ──── [G]
         │             ↑
         2 ────────────┘
         
Cut 3–G  →  both paths (0→1→3→G and 0→1→2→G) are blocked at once.
Cut 0–1  →  agent could still reach G via a different entry to node 1.
```

---

## Algorithm (Step by Step)

```
Each turn:
  Read agent position SI

  PRIORITY 1 — immediate threat
    For each gateway G:
      If SI is directly linked to G:
        cut SI–G immediately  ← agent would walk in next turn!
        break

  PRIORITY 2 — advance threat
    BFS from SI:
      Explore nodes level by level
      First time a gateway node G is dequeued:
        record its predecessor P (the non-gateway node just before G)
        cut P–G

  Output the two endpoints of the severed link
```

---

## BFS Trace on the Example

**Input:**
```
4 4 1
0 1 / 0 2 / 1 3 / 2 3
Gateway: 3
```

**Graph:**
```
    0
   / \
  1   2
   \ /
    3 [G]
```

### Turn 1 — Agent at node 0

BFS from 0:
```
Queue: [0]
Visit 1, parent[1]=0   → not gateway, enqueue
Visit 2, parent[2]=0   → not gateway, enqueue
Visit 3, parent[3]=1   → GATEWAY FOUND
```
Predecessor of 3 is **1** → cut **1–3**

```
    0
   / \
  1   2
      |
      3 [G]      (1–3 severed)
```

### Turn 2 — Agent moves to node 2

2 is directly adjacent to 3 (gateway) → **Priority 1** fires → cut **2–3**

```
    0
   / \
  1   2
              (all paths to 3 severed)
      3 [G]
```

### Result: Agent is trapped — **Victory!**

---

## Complexity Analysis

| Operation        | Cost per turn  |
|------------------|---------------|
| BFS traversal    | O(N + L)      |
| Edge removal     | O(log N)      |
| Total per turn   | O(N + L)      |

With N ≤ 500 and L ≤ 1000, each turn runs in microseconds — well within 150 ms.

---

## Common Mistakes to Avoid

| Mistake | Why it fails |
|---------|-------------|
| Cutting near the agent | Agent re-routes around the cut |
| Not flushing stdout (`"\n"` without flush) | CodingGame hangs waiting for output → **timeout** |
| Using C++17 structured bindings (`auto [a,b]=...`) | May not compile on C++14 targets |
| Not removing edges from both `adj[u]` and `adj[v]` | Ghost links remain, BFS finds already-cut paths |

---

## Final Code Flow

```
main()
 ├── read N, L, E
 ├── build adj (vector<set<int>>)
 ├── read gateways into set<int>
 └── loop forever
      ├── read SI
      ├── check Priority 1 (direct gateway neighbour)
      ├── if none → BFS via nearest_gateway()
      ├── erase edge in adj[cut1] and adj[cut2]
      └── print "cut1 cut2" + endl   ← endl flushes stdout
```
