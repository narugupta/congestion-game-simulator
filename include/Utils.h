#pragma once
#include <string>
#include "Graph.h"
using namespace std;
Graph read_network(const string &filename);
vector<tuple<int,int,double>> read_od(const string &filename);
void save_equilibrium(const Graph &G, const string &filename);
void ensure_dir(const string &path);
