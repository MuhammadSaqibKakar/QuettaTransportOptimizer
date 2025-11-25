import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.gridspec as gridspec
import networkx as nx
import os

DATA_DIR = "../data"
OUTPUT_FILE = os.path.join(DATA_DIR, "aligned_charts_with_quetta_map.png")

# ---------------- NODE TABLE ----------------
nodes_path = os.path.join(DATA_DIR, "node_names.csv")
nodes_df = pd.read_csv(nodes_path)

node_letters = {row["Node"]: chr(65 + row["Node"]) for _, row in nodes_df.iterrows()}
node_names = {row["Node"]: row["Name"] for _, row in nodes_df.iterrows()}

# ---------------- CSV DATA ----------------
files = {
    "BFS": "bfs_output.csv",
    "DFS": "dfs_output.csv",
    "Dijkstra": "dijkstra_output.csv",
    "Dynamic Routing": "dynamic_routing.csv",
    "Vehicle Scheduling": "vehicle_scheduling.csv",
    "TSP": "tsp_vrp.csv"
}

data = {}
for key, fname in files.items():
    path = os.path.join(DATA_DIR, fname)
    if os.path.exists(path):
        data[key] = pd.read_csv(path)
    else:
        print(f"⚠️ Missing file: {fname}")

# ---------------- CREATE FIGURE ----------------
fig = plt.figure(figsize=(22, 35))  # Bigger figure to accommodate Quetta map
gs = gridspec.GridSpec(6, 2, height_ratios=[0.5,1,1,1,1,3], hspace=1.0)

# Top Tables
table_ax1 = fig.add_subplot(gs[0,0])
table_ax2 = fig.add_subplot(gs[0,1])
table_ax1.axis("off")
table_ax2.axis("off")
half = len(nodes_df)//2
left_nodes = nodes_df.iloc[:half]
right_nodes = nodes_df.iloc[half:]

table1_data = [(chr(65 + r["Node"]), r["Name"]) for _, r in left_nodes.iterrows()]
table2_data = [(chr(65 + r["Node"]), r["Name"]) for _, r in right_nodes.iterrows()]
colors1 = [["#cce5ff","#d4edda"]]*len(table1_data)
colors2 = [["#f8d7da","#fff3cd"]]*len(table2_data)

table1 = table_ax1.table(cellText=table1_data, colLabels=["Letter","Location"],
                         cellColours=colors1, cellLoc="center", loc="center")
table2 = table_ax2.table(cellText=table2_data, colLabels=["Letter","Location"],
                         cellColours=colors2, cellLoc="center", loc="center")
for table in [table1, table2]:
    table.auto_set_font_size(False)
    table.set_fontsize(13)
    for cell in table.get_celld().values():
        cell.set_height(0.25)
        cell.set_width(0.45)
        cell.set_linewidth(0.4)

# ---------------- GRAPH SUBPLOTS ----------------
plot_csvs = [key for key in files.keys() if key in data]

# Dynamically create only as many axes as needed
axes_positions = [(i,j) for i in range(1,5) for j in range(2)]  # max 8 positions
axes = [fig.add_subplot(gs[i,j]) for i,j in axes_positions[:len(plot_csvs)]]

# Now your existing plotting loop works exactly as before
for idx, key in enumerate(plot_csvs):
    df = data[key]
    ax = axes[idx]

    if key == "BFS":
        nodes = [node_names[n] for n in df["Node"]]
        ax.plot(nodes, df["Distance"], marker="o", linewidth=2)
        ax.set_title("BFS – Node vs Distance")
        ax.grid(True)

    elif key == "DFS":
        nodes = [node_names[n] for n in df["Node"]]
        ax.bar(range(len(nodes)), [1]*len(nodes), tick_label=nodes)
        ax.set_title("DFS Traversal Order")
        ax.grid(True)

    elif key == "Dijkstra":
        nodes = [node_names[n] for n in df["Node"]]
        ax.plot(nodes, df["Distance"], marker="s", linewidth=2)
        ax.set_title("Dijkstra – Node vs Distance")
        ax.grid(True)

    elif key == "Dynamic Routing":
        for node in df["Node"].unique():
            nd = df[df["Node"]==node]
            ax.plot(nd["Round"], nd["Distance"], marker="o", label=node_letters[node])
        ax.set_title("Dynamic Routing – Distance Over Rounds")
        ax.legend()
        ax.grid(True)

    elif key == "Vehicle Scheduling":
        tick_labels = [node_letters[n] for n in df["Assigned_Node"]]
        ax.bar(df["Vehicle"], df["Distance"], tick_label=tick_labels)
        ax.set_title("Vehicle Scheduling – Load Assignment")
        ax.grid(True)

    elif key == "TSP":
        nodes = [node_letters[n] for n in df["Node"]]
        ax.plot(range(len(nodes)), nodes, marker="o", linestyle="-")
        ax.set_title("TSP Tour Path")
        ax.grid(True)

# ---------------- QUETTA CITY GRAPH ----------------
G_ax = fig.add_subplot(gs[5,:])  # Full width row for Quetta map
edges_file = os.path.join(DATA_DIR,"edges.csv")
edges_df = pd.read_csv(edges_file)

# Create graph
G = nx.Graph()
for node in node_names: G.add_node(node)
for _, row in edges_df.iterrows(): G.add_edge(row['From'], row['To'], weight=row['Distance'])

# Node positions adjusted for Quetta map
pos = {
    0:(2,2),1:(4,3),2:(6,2),3:(8,4),4:(5,5),
    5:(1,3),6:(0,0),7:(3,0),8:(4,5),9:(7,6)
}

# Draw nodes
nx.draw_networkx_nodes(G,pos,node_color='skyblue',node_size=2000,ax=G_ax)

# Draw edges
nx.draw_networkx_edges(G,pos,width=3,ax=G_ax)

# Draw node labels with full names
labels = {n: node_names[n] for n in node_names}
nx.draw_networkx_labels(G,pos,labels=labels,font_size=11,font_weight='bold',ax=G_ax)

# Draw edge distances
edge_labels = nx.get_edge_attributes(G,'weight')
nx.draw_networkx_edge_labels(G,pos,edge_labels=edge_labels,font_color='red',font_size=10,ax=G_ax)

G_ax.set_title("Quetta City Transport Graph – Locations & Distances", fontsize=16)
G_ax.axis('off')

# ---------------- SAVE + SHOW ----------------
plt.tight_layout()
plt.savefig(OUTPUT_FILE,dpi=300)
plt.show()
print(f"\n✅ All charts saved at: {OUTPUT_FILE}")
