        #include "MSA.h"
#include "BPR.h"
#include "Dijkstra.h"
#include <vector>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iomanip>
#include "Utils.h"
using namespace std;

void write_convergence_header(const string &fname) {
    ofstream of(fname);
    of << "iteration,step_size,total_system_cost,max_flow_change\n";
}

void append_convergence(const string &fname, int iter, double step, double total_cost, double max_change) {
    ofstream of(fname, ios::app);
    of << iter << "," << step << "," << total_cost << "," << max_change << "\n";
}

void run_msa(Graph &G, const vector<tuple<int,int,double>> &od_pairs,
             int max_iters, double tol, const string &out_dir) {
    ensure_dir(out_dir);
    int m = G.numEdges();
    vector<double> flows(m, 0.0);
    vector<double> aux(m, 0.0);
    vector<double> edge_costs(m, 0.0);

    // convergence file
    string conv_file = out_dir + "/convergence.csv";
    write_convergence_header(conv_file);

    // initialize
    for (int i=0;i<m;++i) {
        edge_costs[i] = BPR(G.edges[i].free_flow_time, flows[i], G.edges[i].capacity);
    }

    for (int k=1; k<=max_iters; ++k) {
        // all-or-nothing assignment to build aux flows
        fill(aux.begin(), aux.end(), 0.0);
        for (auto &od : od_pairs) {
            int o = get<0>(od);
            int d = get<1>(od);
            double demand = get<2>(od);
            if (demand <= 0) continue;
            auto [dist, path] = shortest_path_dijkstra(G, o, d, edge_costs);
            if (path.empty()) continue; // unreachable
            for (int eid : path) aux[eid] += demand;
        }

        double step = 1.0 / double(k);
        double max_change = 0.0;
        for (int i=0;i<m;++i) {
            double newf = flows[i] + step * (aux[i] - flows[i]);
            max_change = max(max_change, abs(newf - flows[i]));
            flows[i] = newf;
        }

        // update graph flows and edge costs
        double total_system_cost = 0.0;
        for (int i=0;i<m;++i) {
            G.edges[i].flow = flows[i];
            edge_costs[i] = BPR(G.edges[i].free_flow_time, flows[i], G.edges[i].capacity);
            total_system_cost += flows[i] * edge_costs[i];
        }

        append_convergence(conv_file, k, step, total_system_cost, max_change);
        cout << "Iter "<<k<<" step="<<step<<" TCost="<<fixed<<setprecision(6)
                  << total_system_cost << " maxFlowChange="<<max_change<<"\n";

        if (max_change < tol) {
            cout << "Converged after "<<k<<" iterations (max_flow_change="<<max_change<<")\n";
            break;
        }
    }

    // save equilibrium flows
    save_equilibrium(G, out_dir + "/equilibrium_flows.csv");
}
