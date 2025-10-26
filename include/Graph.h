#pragma once
#include <vector>
#include <string>
using namespace std;

struct Edge {
    int id;
    int from;
    int to;
    double free_flow_time;
    double capacity;
    string name;
    double flow;
    Edge(int _id=0,int _from=0,int _to=0,double _t0=0,double _cap=1,const string &_name="") :
        id(_id), from(_from), to(_to), free_flow_time(_t0), capacity(_cap), name(_name), flow(0.0) {}
};

class Graph {
public:
    int num_nodes;
    vector<Edge> edges;
    // adjacency: node -> list of edge ids leaving node
    vector<vector<int>> adj;

    Graph(int n=0);
    void addEdge(int from,int to,double t0,double cap,const string &name="");
    int numEdges() const;
    void resetFlows();
};
