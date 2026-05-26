/*
 * Skynet Revolution – Episode 1
 *
 * Strategy (greedy, one cut per turn):
 *   1. If the agent is directly adjacent to a gateway  →  cut that link now.
 *   2. Otherwise BFS from the agent to the nearest gateway, then cut the
 *      edge that connects the gateway to its closest non-gateway neighbour
 *      (i.e. the last edge on the shortest path).
 *
 * Key constraint: every non-gateway node has at most ONE gateway neighbour,
 * so cutting the gateway-side edge of the shortest path is always safe.
 */

#include <iostream>
#include <vector>
#include <set>
#include <queue>

using namespace std;

// BFS from `start`; returns {gateway, predecessor} on the shortest path,
// or {-1,-1} if no gateway is reachable.
pair<int,int> nearest_gateway(int start,
                              const vector<set<int>>& adj,
                              const set<int>& gateways,
                              int N)
{
    vector<int>  parent(N, -1);
    vector<bool> visited(N, false);
    queue<int>   q;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int cur = q.front(); q.pop();

        for (int nb : adj[cur]) {
            if (visited[nb]) continue;
            visited[nb]  = true;
            parent[nb]   = cur;

            if (gateways.count(nb))
                return make_pair(nb, cur);  // last edge: cur -- nb(gateway)

            q.push(nb);
        }
    }
    return make_pair(-1, -1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, L, E;
    cin >> N >> L >> E;

    // Adjacency as sets: O(log N) erase keeps link removal clean
    vector<set<int>> adj(N);
    for (int i = 0; i < L; ++i) {
        int n1, n2; cin >> n1 >> n2;
        adj[n1].insert(n2);
        adj[n2].insert(n1);
    }

    set<int> gateways;
    for (int i = 0; i < E; ++i) {
        int ei; cin >> ei;
        gateways.insert(ei);
    }

    // ── Game loop ─────────────────────────────────────────────────────────────
    while (true) {
        int SI; cin >> SI;

        int cut1 = -1, cut2 = -1;

        // Priority 1 – agent is one hop from a gateway
        for (int g : gateways) {
            if (adj[SI].count(g)) {
                cut1 = SI;
                cut2 = g;
                break;
            }
        }

        // Priority 2 – BFS to nearest gateway, cut its gateway-side edge
        if (cut1 == -1) {
            pair<int,int> res = nearest_gateway(SI, adj, gateways, N);
            cut2 = res.first;   // gateway
            cut1 = res.second;  // predecessor (non-gateway)
        }

        // Sever the link in both directions
        adj[cut1].erase(cut2);
        adj[cut2].erase(cut1);

        // endl flushes stdout – required by CodingGame's per-turn I/O
        cout << cut1 << " " << cut2 << endl;
    }

    return 0;
}
