// SMART ROUTE FINDER (BEGINNER FRIENDLY)
// Language: C++
// Goal: Find shortest path between two locations using Graph + BFS/Dijkstra
// NOTE: This code is written assuming you are NEW to DSA.

#include <bits/stdc++.h>
using namespace std;

// We will store graph as: graph[node] = list of (neighbor, distance)
vector<pair<int,int>> graph[100];

int main() {
    int n, m;
    cout << "Enter number of locations (nodes): ";
    cin >> n;

    cout << "Enter number of roads (edges): ";
    cin >> m;

    // Taking road input
    cout << "Enter roads in format: u v distance" << endl;
    for(int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        // undirected graph (road works both ways)
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    int src, dest;
    cout << "Enter source and destination: ";
    cin >> src >> dest;

    // Dijkstra Algorithm
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);

    // Min heap: (distance, node)
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while(!pq.empty()) {
        int currDist = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        for(auto edge : graph[node]) {
            int neighbor = edge.first;
            int weight = edge.second;

            if(dist[node] + weight < dist[neighbor]) {
                dist[neighbor] = dist[node] + weight;
                parent[neighbor] = node;
                pq.push({dist[neighbor], neighbor});
            }
        }
    }

    if(dist[dest] == INT_MAX) {
        cout << "No path exists" << endl;
        return 0;
    }

    cout << "Shortest Distance: " << dist[dest] << endl;

    // Print path
    vector<int> path;
    int curr = dest;
    while(curr != -1) {
        path.push_back(curr);
        curr = parent[curr];
    }
    reverse(path.begin(), path.end());

    cout << "Path: ";
    for(int node : path) {
        cout << node << " ";
    }
    cout << endl;

    return 0;
}
