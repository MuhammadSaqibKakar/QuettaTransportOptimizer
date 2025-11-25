#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <queue>
#include <cstdlib>
#include <ctime>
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
    srand(time(0));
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
    vector<vector<Edge>> baseAdj(nodeNames.size());
    getline(ef,line);
    while(getline(ef,line)){
        stringstream ss(line); int u,v; double w; string s;
        getline(ss,s,','); u=stoi(s);
        getline(ss,s,','); v=stoi(s);
        getline(ss,s,','); w=stod(s);
        baseAdj[u].push_back({v,w});
        baseAdj[v].push_back({u,w});
    }

    int rounds = 3;
    ofstream fout("../data/dynamic_routing.csv");
    fout << "Round,Node,Distance\n";

    for(int r=1;r<=rounds;r++){
        vector<vector<Edge>> adj = baseAdj;
        // simulate traffic: increase weight randomly
        for(int u=0;u<adj.size();u++){
            for(auto &e: adj[u]){
                e.weight += (rand()%5); // random traffic factor
            }
        }
        vector<double> dist = dijkstra(0,adj);
        for(int i=0;i<dist.size();i++)
            fout << r << "," << i << "," << dist[i] << "\n";
    }
    fout.close();
    cout << "✅ Dynamic Routing complete. Output saved to dynamic_routing.csv\n";
}
