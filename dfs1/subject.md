# Skynet Revolution – Episode 1

## What Will I Learn?
In this puzzle, you will learn to store data in a **graph** data structure.
Searching through and updating the graph you've created will help you get to grips with **Graph Theory**.

**External resources:** Graph Theory · Breadth First Search

**Learning Opportunities:** BFS · Graphs

---

## Story
The virus from the resistance is spreading through the Bobnet network.
But Bobnet is sending its agents to fight back!
Prevent Bobnet from destroying the virus by severing the right network links.

> This easy puzzle is the first in a series of two.
> Once solved, try « Death First Search – Episode 2 » for increased difficulty!

---

## Goal
Your virus has caused a backdoor to open on the Bobnet network enabling you to
send new instructions in real time.

You decide to take action by **stopping Bobnet from communicating** on its own
internal network.

Bobnet's network is divided into several smaller networks. In each sub-network
is a Bobnet agent tasked with transferring information by moving from node to
node along links and accessing gateways leading to other sub-networks.

Your mission: reprogram the virus so it will **sever links** in such a way that
the Bobnet Agent is **unable to access another sub-network**, thus preventing
information concerning the presence of our virus from reaching Bobnet's central hub.

---

## Rules

For each test you are given:
- A map of the network.
- The position of the exit gateways.
- The starting position of the Bobnet agent.

> **Key constraint:** Nodes can only be connected to **at most one** gateway.

Each game turn:
1. First, you **sever one link** in the network.
2. Then the Bobnet agent **moves** from one node to another accessible node.

### Victory
The Bobnet agent **cannot reach** an exit gateway.

### Defeat
The Bobnet agent **has reached** a gateway.

---

## Example

```
4 4 1        ← N=4 nodes, L=4 links, E=1 gateway
0 1
0 2
1 3
2 3
3            ← gateway index
```

| Turn | Agent (SI) | Action        | Result                          |
|------|-----------|---------------|---------------------------------|
| 1    | 0         | Cut link 1–3  | Gateway 3 loses one route       |
| 2    | 2         | Cut link 2–3  | Agent is fully cut off — WIN ✓  |

---

## Game Input

### Initialization (read once)
```
N L E
N1 N2      ← repeated L times (one link per line)
EI         ← repeated E times (one gateway index per line)
```

| Symbol | Meaning |
|--------|---------|
| N      | Total number of nodes (including gateways) |
| L      | Number of links |
| E      | Number of exit gateways |
| N1, N2 | Endpoints of a link |
| EI     | Index of a gateway node |

### Each game turn (read in loop)
**Input:** `SI` – current node of the Bobnet agent

**Output:** `C1 C2` – indices of the link to sever

---

## Constraints

| Variable | Range        |
|----------|--------------|
| N        | 2 ≤ N ≤ 500  |
| L        | 1 ≤ L ≤ 1000 |
| E        | 1 ≤ E ≤ 20   |
| N1, N2   | 0 ≤ · < N    |
| SI       | 0 ≤ · < N    |
| C1, C2   | 0 ≤ · < N    |

Response time per turn: **≤ 150 ms**
