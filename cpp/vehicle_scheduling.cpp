#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <queue>
#include <set>
using namespace std;

struct Edge{ int to; double weight; };

vector<double> dijkstra(int start, vector<vector<Edge>>& adj){
    vector<double> dist(adj.size(),1e9);
    dist[start]=0;
    using P=pair<double,int>;
    priority_queue<P,vector<P>,greater<P>> pq;
    pq.push({0,start});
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
    return dist;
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

    set<int> unassigned;
    for(int i=1;i<nodeNames.size();i++) unassigned.insert(i); // all except depot 0
    int numVehicles = 5;

    ofstream fout("../data/vehicle_scheduling.csv");
    fout << "Vehicle,Assigned_Node,Distance\n";

    for(int v=1;v<=numVehicles && !unassigned.empty();v++){
        vector<double> dist = dijkstra(0,adj);
        double minD=1e9; int assigned=-1;
        for(int u: unassigned){
            if(dist[u]<minD){ minD=dist[u]; assigned=u;}
        }
        if(assigned!=-1){
            unassigned.erase(assigned);
            fout << v << "," << assigned << "," << minD << "\n";
        }
    }
    fout.close();
    cout << "✅ Vehicle Scheduling complete. Output saved to vehicle_scheduling.csv\n";
}
