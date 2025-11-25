#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
using namespace std;

struct Edge{ int to; double weight; };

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

    vector<double> dist(nodeNames.size(),1e9);
    dist[0]=0; // start node
    using P=pair<double,int>;
    priority_queue<P,vector<P>,greater<P>> pq;
    pq.push({0,0});

    while(!pq.empty()){
        auto [d,u]=pq.top(); pq.pop();
        if(d>dist[u]) continue;
        for(auto e: adj[u]){
            if(dist[e.to]>dist[u]+e.weight){
                dist[e.to]=dist[u]+e.weight;
                pq.push({dist[e.to],e.to});
            }
        }
    }

    ofstream fout("../data/dijkstra_output.csv");
    fout << "Node,Distance\n";
    for(int i=0;i<dist.size();i++)
        fout << i << "," << dist[i] << "\n";
    fout.close();

    cout << "✅ Dijkstra complete. Output saved to dijkstra_output.csv\n";
}
