#include <iostream>     // For input/output (cout, cin)
#include <vector>       // For using dynamic arrays (vector)
#include <queue>        // For using priority_queue (min-heap)
#include <limits>       // For using numeric_limits to represent infinity
using namespace std;

// ----------------------------------------------------
// Structure: Edge
// Represents a connection (edge) between two nodes
// Each edge has a destination vertex 'to' and a weight (travel time)
// ----------------------------------------------------
struct Edge {
    int to;       // destination vertex
    int weight;   // weight or travel time of that edge
};

// ----------------------------------------------------
// Function: dijkstra
// Implements Dijkstra's shortest path algorithm
// Parameters:
//   start -> starting node (ambulance location)
//   graph -> adjacency list representation of graph
// Returns:
//   vector<int> -> shortest distances from start to all nodes
// ----------------------------------------------------
vector<int> dijkstra(int start, const vector<vector<Edge>>& graph) {
    // INF = a very large number representing "infinity"
    const int INF = numeric_limits<int>::max();

    // Create a distance array and initialize all nodes with infinity
    vector<int> dist(graph.size(), INF);

    // Distance from start node to itself is always 0
    dist[start] = 0;

    // Priority queue to always pick the node with smallest distance
    // Each element is a pair: (distance, node)
    // 'greater' makes it work as a min-heap (smallest distance first)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // Push the starting node with distance 0 into the queue
    pq.push({0, start});

    // Main loop — runs while there are nodes in the queue
    while (!pq.empty()) {
        // Get the node with the smallest current distance
        int currDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Skip this node if we already found a shorter path earlier
        if (currDist > dist[u]) continue;

        // Check all neighbors (connected edges) of this node
        for (auto edge : graph[u]) {
            int v = edge.to;       // neighbor node
            int w = edge.weight;   // weight of the edge (travel time)

            // If we found a shorter path to neighbor 'v', update it
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;     // update distance
                pq.push({dist[v], v});     // push new distance into queue
            }
        }
    }

    // Return the final array of shortest distances
    return dist;
}

// ----------------------------------------------------
// Main Function
// Demonstrates Dijkstra's algorithm using hardcoded graph data
// ----------------------------------------------------
int main() {
    // Number of nodes (places/intersections)
    int n = 6;

    // Number of edges (roads)
    int m = 7;

    // Create adjacency list graph with n nodes
    vector<vector<Edge>> graph(n);

    // ---------------- Hardcoded graph connections ----------------
    // Each push_back creates a bidirectional (two-way) road
    // Example: graph[0].push_back({1, 4}); means road between 0 and 1 with weight 4

    graph[0].push_back({1, 4});
    graph[1].push_back({0, 4});

    graph[0].push_back({2, 2});
    graph[2].push_back({0, 2});

    graph[1].push_back({2, 1});
    graph[2].push_back({1, 1});

    graph[1].push_back({3, 5});
    graph[3].push_back({1, 5});

    graph[2].push_back({3, 8});
    graph[3].push_back({2, 8});

    graph[2].push_back({4, 10});
    graph[4].push_back({2, 10});

    graph[3].push_back({5, 2});
    graph[5].push_back({3, 2});
    // ----------------------------------------------------------------

    // Define ambulance's starting position (node 0)
    int ambulance = 0;

    // Define hospital locations (we need shortest distance to these)
    vector<int> hospitals = {3, 5};

    // Call Dijkstra to find shortest paths from ambulance
    auto dist = dijkstra(ambulance, graph);

    // Display the results
    cout << "\n--- Shortest Distances from Ambulance to Hospitals ---\n";
    for (int hospital : hospitals) {
        cout << "Hospital " << hospital << " distance: " << dist[hospital] << endl;
    }

    cout << "\nSystem finished computing shortest routes.\n";
    return 0;
}

