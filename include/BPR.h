#pragma once
#pragma once
#include <cmath>
using namespace std;

inline double BPR(double t0, double flow, double capacity, double alpha=0.15, double beta=4.0) {
    return t0 * (1.0 + alpha * pow(flow / capacity, beta));
}

