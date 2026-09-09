# Quetta Transport Optimizer

A Python graph-algorithms project that models a small **Quetta-inspired transport network** and compares routing and traversal techniques across named city locations.

The project demonstrates how classical graph algorithms can be applied to transportation problems such as shortest-path discovery, route traversal, dynamic routing, vehicle scheduling, and multi-stop optimization.

## ✨ Highlights

- Models locations as graph nodes and road connections as weighted edges
- Uses CSV files for reproducible input and generated results
- Produces visual outputs for algorithm comparison
- Covers both graph traversal and optimization problems
- Uses recognizable Quetta locations to make the examples easier to understand

## 🧠 Algorithms Implemented

| Algorithm | Purpose |
| --- | --- |
| **BFS** | Breadth-first traversal of the road network |
| **DFS** | Depth-first traversal of the network |
| **Dijkstra** | Weighted shortest-path calculation |
| **Dynamic Routing** | Recalculates routes as edge/traffic weights change |
| **Vehicle Scheduling** | Assigns transport resources across routes |
| **TSP / VRP** | Explores efficient multi-stop visiting and routing order |

## 📁 Project Structure

```text
.
├── algorithms/
│   ├── bfs.py
│   ├── dfs.py
│   ├── dijkstra.py
│   ├── dynamic_routing.py
│   ├── vehicle_scheduling.py
│   └── tsp_vrp.py
├── data/
│   ├── node_names.csv
│   ├── edges.csv
│   └── generated algorithm outputs
├── images/
│   └── maps and algorithm charts
└── main.py
```

## 📍 Example Network Locations

The sample dataset includes locations such as:

- Serena Hotel Chowk
- Meezan Chowk / Jinnah Road
- Airport Road
- Samungli Road
- Joint Road
- Sabzal Road
- Sariab Road
- Spinny Road
- BUITEMS Takatu Campus

## ⏱️ Complexity Overview

- **BFS:** `O(V + E)`
- **DFS:** `O(V + E)`
- **Dijkstra:** `O((V + E) log V)` with a priority queue
- **Dynamic routing:** depends on how many route recalculations are performed
- **TSP exact approaches:** factorial growth in the general case
- **Approximate/heuristic routing:** substantially faster for larger inputs

## ▶️ Running the Project

Clone the repository and run the main entry point with Python:

```bash
python main.py
```

The project reads the graph input files, runs the implemented algorithms, and generates result data and visualizations in the project folders.

## 🎯 What This Project Demonstrates

- Graph modeling with real-world-style location data
- Algorithm comparison and complexity analysis
- Weighted shortest-path calculation
- Routing optimization concepts
- CSV-based data processing
- Programmatic chart/result generation

## 🛠️ Tech

**Python · Graph Algorithms · CSV · Data Visualization · Routing Optimization**

---

Built as a practical exploration of graph algorithms and transport-routing problems.
