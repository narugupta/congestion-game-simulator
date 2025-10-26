# Simulation and Analysis of User Equilibrium in Congestion Games (Full Structured Version)

This repository contains a full structured C++ implementation to compute user equilibrium
(Nash equilibrium) for traffic congestion games using the **Method of Successive Averages (MSA)**,
BPR latency functions, and Dijkstra for all-or-nothing shortest-path assignments.

## Features
- Directed graph representation with edges (capacity, free-flow time, current flow).
- BPR travel time function: t = t0 * (1 + alpha * (flow / capacity)^beta)
- MSA algorithm for single- and multi-origin-destination (OD) demand matrices.
- All-or-nothing assignment using Dijkstra (priority queue).
- CSV export of equilibrium flows and convergence logs.
- Example: Braess network included in `data/`.
- Simple Python script for visualization of results in `scripts/visualize.py`.

## Build & Run (Linux / WSL / macOS)
```bash
mkdir build && cd build
cmake ..
make -j
./congestion_sim ../data/braess_network.txt ../data/od_pairs.txt --iterations 200 --tol 1e-6 --out results
```

The program will output:
- `results/equilibrium_flows.csv` (edge flows)
- `results/convergence.csv` (iteration, step-size, total_system_cost, max_flow_change)

## File structure
- `include/` : headers (Graph, MSA, Dijkstra, BPR, Utils)
- `src/`     : implementation files
- `data/`    : sample networks and OD file
- `results/` : generated after running the program
- `scripts/` : Python script for quick plotting

## Network file format (plain text)
Lines: `from to free_flow_time capacity edge_name(optional)`
Example:
```
0 1 10 100 a
1 3 10 100 b
0 2 10 100 c
2 3 10 100 d
1 2 0 100 e
```

## OD file format (plain text)
Lines: `origin destination demand`
Example:
```
0 3 4000
```

## Notes & Extensions
- You can extend the BPR parameters (alpha, beta) by editing `src/BPR.cpp`.
- Implement Frank-Wolfe or other algorithms by following the MSA structure in `src/MSA.cpp`.

