
```markdown
# Quetta City Routing Algorithms Project

I made this project because I wanted to understand how different graph algorithms work on real map data and I used the map of Quetta city and I created nodes and edges from real places like Serena Chowk Meezan Chowk Joint Road Airport Road Sabzal Road Sariab Road Spinny Road BUITEMS and many other places and I used these places to make a small graph and then I applied many different algorithms like BFS DFS Dijkstra Dynamic Routing Vehicle Scheduling TSP and VRP and I generated outputs and charts and I also created CSV files for nodes and edges and I used Python to run everything.

---

## 📍 Project Structure

```

project/
│── data/
│   ├── node_names.csv
│   ├── edges.csv
│   ├── bfs_output.csv
│   ├── dfs_output.csv
│   ├── dijkstra_output.csv
│   ├── tsp_output.csv
│   ├── vehicle_scheduling_output.csv
│   └── dynamic_routing_output.csv
│
│── images/
│   ├── quetta_map.png
│   ├── bfs_chart.png
│   ├── dfs_chart.png
│   ├── dijkstra_chart.png
│   ├── dynamic_routing_chart.png
│   ├── tsp_chart.png
│   ├── vrp_chart.png
│   └── vehicle_scheduling_chart.png
│
│── algorithms/
│   ├── bfs.py
│   ├── dfs.py
│   ├── dijkstra.py
│   ├── dynamic_routing.py
│   ├── vehicle_scheduling.py
│   └── tsp_vrp.py
│
└── main.py

```

---

## 🗺️ Quetta Map Preview

(Add your Quetta map image here)

```

![Quetta Map](images/quetta_map.png)

```

---

## 📂 Input Data (CSV Files)

### ✔ node_names.csv  
This file stores node numbers and real Quetta location names.

```

Node,Name
0,Serena Hotel Chowk
1,Meezan Chowk (Jinnah Road)
2,Abdul Sattar Road
3,Airport Road (Askari Checkpost)
4,Samungli Road
5,Joint Road (KFC Chowk)
6,Sabzal Road
7,Sariab Road Junction
8,Spinny Road
9,BUITEMS Takatu Campus

```

### ✔ edges.csv  
This file stores road distances between locations.

```

From,To,Distance
0,1,2.1
0,5,2.8
1,2,1.3
1,4,1.1
2,3,4.6
5,3,5.1
5,7,3.4
6,7,2.8
8,7,3.1
7,9,12.4
2,5,2.2
4,5,1.7
6,8,3.3
3,9,11.8
1,5,2.0

```

---

# 📘 Algorithms Implemented

I used 6 main algorithms in this project and I generated CSV results and charts for each algorithm.

| Algorithm | Description |
|----------|-------------|
| BFS | Breadth First Search on Quetta map |
| DFS | Depth First Search traversal |
| Dijkstra | Shortest path algorithm |
| Dynamic Routing | Changes path based on traffic weight |
| Vehicle Scheduling | Assigns vehicles to routes |
| TSP / VRP | Computes best visiting order of nodes |

---

# 📊 Outputs & Charts

You can preview your images by uploading them inside `images/` folder.

## BFS Output  
```

![BFS Chart](images/bfs_chart.png)

```

## DFS Output
```

![DFS Chart](images/dfs_chart.png)

```

## Dijkstra Shortest Paths  
```

![Dijkstra Chart](images/dijkstra_chart.png)

```

## Dynamic Routing  
```

![Dynamic Routing](images/dynamic_routing_chart.png)

```

## Vehicle Scheduling  
```

![Vehicle Scheduling](images/vehicle_scheduling_chart.png)

```

## TSP & VRP Results  
```

![TSP VRP](images/tsp_chart.png)

```

---

# 🧮 Complexity Analysis (Simple Explanation)

I wrote all complexity in very easy words so I can understand it later.

- **BFS:** O(V + E) because I visit every node and every edge one time.  
- **DFS:** O(V + E) because I go deep and visit each edge once.  
- **Dijkstra:** O((V + E) log V) because I use priority queue and update distances.  
- **Dynamic Routing:** O(R × (V + E) log V) because I run Dijkstra many times.  
- **Vehicle Scheduling:** O(V log V) because I sort and assign routes.  
- **TSP Exact:** O(n!) very slow when nodes increase.  
- **TSP Approx:** O(n²) faster and works for larger problems.  

---

# 🖥️ How to Run

```

python main.py

```

This will:

- load node_names.csv  
- load edges.csv  
- run all algorithms  
- generate csv outputs  
- generate charts  
- save everything inside /data and /images folders  

---

# ✔ What I Learned

I learned how to:

- load real map data from csv  
- draw graphs  
- calculate shortest paths  
- compare algorithms  
- generate charts  
- create empirical results  
- write a full report in Overleaf  

---

# 📬 Contact

If you want to ask anything you can message me on GitHub.

---

# ⭐ If You Like This Work

Please give a **star** ⭐ to my repository.
