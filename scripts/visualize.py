#Simple visualization of results produced by the C++ program.
#Usage: python3 scripts/visualize.py results/convergence.csv results/equilibrium_flows.csv
import sys
import pandas as pd
import matplotlib.pyplot as plt

if len(sys.argv) < 3:
    print("Usage: python3 scripts/visualize.py convergence.csv equilibrium_flows.csv")
    sys.exit(1)

conv = pd.read_csv(sys.argv[1])
flows = pd.read_csv(sys.argv[2])

plt.figure(figsize=(8,4))
plt.plot(conv['iteration'], conv['total_system_cost'], marker='o')
plt.xlabel('Iteration')
plt.ylabel('Total system travel time (sum over edges of flow * travel_time)')
plt.title('Convergence: Total System Travel Time')
plt.grid(True)
plt.tight_layout()
plt.show()

plt.figure(figsize=(8,4))
plt.bar(flows['edge_id'].astype(str), flows['flow'])
plt.xlabel('Edge ID')
plt.ylabel('Equilibrium Flow')
plt.title('Equilibrium Edge Flows')
plt.tight_layout()
plt.show()
