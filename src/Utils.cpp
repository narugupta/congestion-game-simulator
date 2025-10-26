    #include "Utils.h"
    #include <fstream>
    #include <sstream>
    #include <iostream>
    #include <sys/stat.h>
    #include <sys/types.h>
    #ifdef _WIN32
    #include <direct.h>
    #endif
    using namespace std;
    
    Graph read_network(const string &filename) {
        ifstream ifs(filename);
        if (!ifs) throw runtime_error("Cannot open network file: " + filename);
        string line;
        vector<tuple<int,int,double,double,string>> tmp;
        int maxnode = -1;
        while (getline(ifs, line)) {
            // skip comments
            string s = line;
            if (s.size()==0) continue;
            if (s[0]=='#') continue;
            istringstream iss(s);
            int u,v; double t0, cap; string name;
            if (!(iss >> u >> v >> t0 >> cap)) continue;
            if (!(iss >> name)) name = "";
            tmp.emplace_back(u,v,t0,cap,name);
            maxnode = max(maxnode, max(u,v));
        }
        Graph G(maxnode+1);
        for (auto &t: tmp) {
            G.addEdge(get<0>(t), get<1>(t), get<2>(t), get<3>(t), get<4>(t));
        }
        return G;
    }

    vector<tuple<int,int,double>> read_od(const string &filename) {
        ifstream ifs(filename);
        if (!ifs) throw runtime_error("Cannot open OD file: " + filename);
        string line;
        vector<tuple<int,int,double>> od;
        while (getline(ifs, line)) {
            if (line.size()==0) continue;
            if (line[0]=='#') continue;
            istringstream iss(line);
            int o,d; double dem;
            if (!(iss >> o >> d >> dem)) continue;
            od.emplace_back(o,d,dem);
        }
        return od;
    }

    void save_equilibrium(const Graph &G, const string &filename) {
        ofstream of(filename);
        of << "edge_id,from,to,name,free_flow_time,capacity,flow\n";
        for (const auto &e : G.edges) {
            of << e.id << "," << e.from << "," << e.to << "," << e.name << ","
               << e.free_flow_time << "," << e.capacity << "," << e.flow << "\n";
        }
    }

    void ensure_dir(const string &path) {
        // simple mkdir -p like
        struct stat st;
        if (stat(path.c_str(), &st) != 0) {
#ifdef _WIN32
            _mkdir(path.c_str());
#else
            mkdir(path.c_str(), 0755);
#endif
        }
    }
