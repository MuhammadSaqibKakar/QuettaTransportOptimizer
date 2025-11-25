#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
#include <unordered_map>
using namespace std;

struct Edge { int to; double weight; };

int main() {
    string nodes_file = "../data/node_names.csv";
    string edges_file = "../data/edges.csv";

    unordered_map<int,string> nodeNames;
    ifstream nf(nodes_file);
    string line;
    getline(nf,line); // skip header
    while(getline(nf,line)){
        stringstream ss(line); int node; string name;
        getline(ss,line,','); node = stoi(line);
        getline(ss,name,',');
        nodeNames[node]=name;
    }

    ifstream ef(edges_file);
    vector<vector<Edge>> adj(nodeNames.size());
    getline(ef,line);
    while(getline(ef,line)){
        stringstream ss(line);
        int u,v; double w;
        string s;
        getline(ss,s,','); u=stoi(s);
        getline(ss,s,','); v=stoi(s);
        getline(ss,s,','); w=stod(s);
        adj[u].push_back({v,w});
        adj[v].push_back({u,w}); // undirected
    }

    vector<bool> visited(nodeNames.size(),false);
    vector<int> bfsOrder;
    queue<int> q;
    q.push(0); visited[0]=true; // start from node 0 (Serena)
    while(!q.empty()){
        int u = q.front(); q.pop();
        bfsOrder.push_back(u);
        for(auto e: adj[u]){
            if(!visited[e.to]){ visited[e.to]=true; q.push(e.to);}
        }
    }

    // Save CSV
    ofstream fout("../data/bfs_output.csv");
    fout << "Node,Distance\n";
    for(int i=0;i<bfsOrder.size();i++){
        fout << bfsOrder[i] << "," << i << "\n"; // distance/order
    }
    fout.close();

    cout << "✅ BFS complete. Output saved to bfs_output.csv\n";
}
