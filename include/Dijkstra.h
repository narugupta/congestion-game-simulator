#pragma once
#include <vector>
#include "Graph.h"
using namespace std;
// returns pair (total_dist, vector of edge ids representing path). If...
pair<double, vector<int>> shortest_path_dijkstra(const Graph &G, int source, int target, const vector<double> &edge_costs);
