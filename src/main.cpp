#include <iostream>
#include <string>
#include "Utils.h"
#include "MSA.h"
using namespace std;

void print_usage() {
    cout << "Usage: congestion_sim <network_file> <od_file> [--iterations N] [--tol X] [--out dir]\n";
}

int main(int argc, char **argv) {
    if (argc < 3) {
        print_usage(); return 1;
    }
    string netfile = argv[1];
    string odfile = argv[2];
    int max_iters = 200;
    double tol = 1e-6;
    string out_dir = "results";
    for (int i=3;i<argc;++i) {
        string s = argv[i];
        if (s=="--iterations" && i+1<argc) { max_iters = stoi(argv[++i]); }
        else if (s=="--tol" && i+1<argc) { tol = stod(argv[++i]); }
        else if (s=="--out" && i+1<argc) { out_dir = argv[++i]; }
    }
    try {
        auto G = read_network(netfile);
        auto od = read_od(odfile);
        cout << "Loaded network with "<<G.num_nodes<<" nodes and "<<G.numEdges()<<" edges.\n";
        run_msa(G, od, max_iters, tol, out_dir);
    } catch (const exception &ex) {
        cerr << "Error: "<<ex.what()<<"\n";
        return 1;
    }
    return 0;
}
