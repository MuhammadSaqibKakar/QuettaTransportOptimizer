#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

struct Edge { int to; double weight; };
vector<int> dfsOrder;

void dfs(int u, vector<vector<Edge>>& adj, vector<bool>& visited){
    visited[u]=true;
    dfsOrder.push_back(u);
    for(auto e: adj[u]){
        if(!visited[e.to]) dfs(e.to,adj,visited);
    }
}

int main(){
    string nodes_file="../data/node_names.csv";
    string edges_file="../data/edges.csv";

    vector<string> nodeNames;
    ifstream nf(nodes_file); string line;
    getline(nf,line);
    while(getline(nf,line)){
        stringstream ss(line); int node; string name;
        getline(ss,line,','); node=stoi(line);
        getline(ss,name,','); nodeNames.push_back(name);
    }

    ifstream ef(edges_file);
    vector<vector<Edge>> adj(nodeNames.size());
    getline(ef,line);
    while(getline(ef,line)){
        stringstream ss(line); int u,v; double w; string s;
        getline(ss,s,','); u=stoi(s);
        getline(ss,s,','); v=stoi(s);
        getline(ss,s,','); w=stod(s);
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    vector<bool> visited(nodeNames.size(),false);
    dfs(0,adj,visited);

    ofstream fout("../data/dfs_output.csv");
    fout << "Visit_Order,Node\n";
    for(int i=0;i<dfsOrder.size();i++)
        fout << i << "," << dfsOrder[i] << "\n";
    fout.close();

    cout << "✅ DFS complete. Output saved to dfs_output.csv\n";
}
