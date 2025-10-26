#include "Graph.h"
#include <stdexcept>
using namespace std;

Graph::Graph(int n) : num_nodes(n) {
    adj.assign(n, {});
}

void Graph::addEdge(int from,int to,double t0,double cap,const string &name) {
    if (from < 0 || from >= num_nodes || to < 0 || to >= num_nodes) {
        throw out_of_range("Node id out of range in addEdge");
    }
    int id = (int)edges.size();
    edges.emplace_back(id, from, to, t0, cap, name);
    adj[from].push_back(id);
}

int Graph::numEdges() const { return (int)edges.size(); }

void Graph::resetFlows() {
    for (auto &e : edges) e.flow = 0.0;
}
