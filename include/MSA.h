#pragma once
#include <string>
#include "Graph.h"
using namespace std;
//Run MSA. od_pairs: list of tuples (origin,destination,demand)
void run_msa(Graph &G, const vector<tuple<int,int,double>> &od_pairs,
             int max_iters, double tol, const string &out_dir);
