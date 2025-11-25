#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <set>
#include <cmath>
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

    int n = nodeNames.size();
    vector<vector<double>> dist(n,vector<double>(n,1e9));

    ifstream ef(edges_file);
    getline(ef,line);
    while(getline(ef,line)){
        stringstream ss(line); int u,v; double w; string s;
        getline(ss,s,','); u=stoi(s);
        getline(ss,s,','); v=stoi(s);
        getline(ss,s,','); w=stod(s);
        dist[u][v]=w; dist[v][u]=w;
    }

    set<int> unvisited;
    for(int i=1;i<n;i++) unvisited.insert(i);

    vector<int> tour; tour.push_back(0); // start at node 0
    int current=0;
    double totalDist=0;

    while(!unvisited.empty()){
        double minD=1e9; int next=-1;
        for(int u: unvisited){
            if(dist[current][u]<minD){ minD=dist[current][u]; next=u;}
        }
        tour.push_back(next); totalDist+=minD;
        unvisited.erase(next);
        current=next;
    }
    totalDist+=dist[current][0]; // return to start
    tour.push_back(0);

    ofstream fout("../data/tsp_vrp.csv");
    fout << "Step,Node\n";
    for(int i=0;i<tour.size();i++)
        fout << i << "," << tour[i] << "\n";
    fout.close();

    cout << "✅ TSP/VRP complete. Output saved to tsp_vrp.csv\n";
    cout << "Total distance: " << totalDist << "\n";
}
