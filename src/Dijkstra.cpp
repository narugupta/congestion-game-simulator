#include "Dijkstra.h"
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

using Pair = pair<double,int>;

pair<double, vector<int>> shortest_path_dijkstra(const Graph &G, int source, int target, const vector<double> &edge_costs) {
    const double INF = numeric_limits<double>::infinity();
    int n = G.num_nodes;
    vector<double> dist(n, INF);
    vector<int> parent_edge(n, -1);
    dist[source] = 0.0;
    priority_queue<Pair, vector<Pair>, greater<Pair>> pq;
    pq.push({0.0, source});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == target) break;
        for (int eid : G.adj[u]) {
            const auto &e = G.edges[eid];
            int v = e.to;
            double w = edge_costs[eid];
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                parent_edge[v] = eid;
                pq.push({dist[v], v});
            }
        }
    }
    if (dist[target] == INF) return {INF, {}};

    // reconstruct path via parent_edge
    vector<int> path_edges;
    int cur = target;
    while (cur != source) {
        int pe = parent_edge[cur];
        if (pe == -1) { path_edges.clear(); break; }
        path_edges.push_back(pe);
        cur = G.edges[pe].from;
    }
    reverse(path_edges.begin(), path_edges.end());
    return {dist[target], path_edges};
}
