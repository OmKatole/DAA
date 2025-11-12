#include <iostream>   // For input/output (cout, cin)
#include <vector>     // For dynamic arrays (vector)
#include <algorithm>  // For ready made algo like sorting , reverse ,searching

using namespace std;

// Define a large number to represent "infinity" (unreachable cost)
const int INF = 1e9;  // 1e9 = 1,000,000,000

int main() {

    // ---------------------------------------------------------
    // STEP 1: Define number of stages and number of nodes in each stage
    // ---------------------------------------------------------
    int stages = 3; // There are 3 stages (like levels)
    vector<int> nodesInStage = {2, 2, 2}; // Stage 0 has 2 nodes, Stage 1 has 2 nodes, Stage 2 has 2 nodes

    // Create a structure to store node IDs for each stage
    vector<vector<int>> stageNodes(stages);
    int id = 0;

    // Assign node IDs for each stage (0,1 in stage 0; 2,3 in stage 1; 4,5 in stage 2)
    for (int i = 0; i < stages; i++) {
        for (int j = 0; j < nodesInStage[i]; j++) {
            stageNodes[i].push_back(id++);
        }
    }

    // Total number of nodes in the graph
    int totalNodes = id;

    // ---------------------------------------------------------
    // STEP 2: Create and initialize a cost matrix
    // cost[u][v] = cost to go from node u to node v
    // Initially, all costs are set to infinity
    // ---------------------------------------------------------
    vector<vector<int>> cost(totalNodes, vector<int>(totalNodes, INF));

    // ---------------------------------------------------------
    // STEP 3: Define the cost of edges between consecutive stages
    // (We only have connections from one stage to the next)
    // ---------------------------------------------------------

    // Stage 0 ? Stage 1
    cost[0][2] = 1;  // cost from node 0 to node 2 is 1
    cost[0][3] = 3;  // cost from node 0 to node 3 is 3
    cost[1][2] = 2;  // cost from node 1 to node 2 is 2
    cost[1][3] = 4;  // cost from node 1 to node 3 is 4

    // Stage 1 ? Stage 2
    cost[2][4] = 2;  // cost from node 2 to node 4 is 2
    cost[2][5] = 1;  // cost from node 2 to node 5 is 1
    cost[3][4] = 4;  // cost from node 3 to node 4 is 4
    cost[3][5] = 5;  // cost from node 3 to node 5 is 5

    // ---------------------------------------------------------
    // STEP 4: Initialize minimum cost array and parent array
    // minCost[i] = minimum cost to reach node i
    // parent[i] = previous node before i on the shortest path
    // ---------------------------------------------------------
    vector<int> minCost(totalNodes, INF);

    // Starting stage (Stage 0) ? cost to reach nodes here = 0
    for (int u : stageNodes[0]) 
        minCost[u] = 0;

    // Parent of each node (used for reconstructing path later)
    vector<int> parent(totalNodes, -1);

    // ---------------------------------------------------------
    // STEP 5: Dynamic Programming step
    // For each stage, compute the minimum cost to reach nodes in the next stage
    // ---------------------------------------------------------
    for (int i = 1; i < stages; i++) {             // loop through each stage (starting from 1)
        for (int v : stageNodes[i]) {              // for each node in the current stage
            for (int u : stageNodes[i-1]) {        // for each node in the previous stage
                // If the path through 'u' gives a smaller cost, update
                if (minCost[u] + cost[u][v] < minCost[v]) {
                    minCost[v] = minCost[u] + cost[u][v];
                    parent[v] = u;                 // store the previous node
                }
            }
        }
    }

    // ---------------------------------------------------------
    // STEP 6: Find the best node (smallest cost) in the final stage
    // ---------------------------------------------------------
    int bestNode = -1;
    int bestCost = INF;
    for (int v : stageNodes[stages-1]) {           // loop through last stage
        if (minCost[v] < bestCost) {
            bestCost = minCost[v];
            bestNode = v;
        }
    }

    // ---------------------------------------------------------
    // STEP 7: Reconstruct the optimal path from start to end
    // (Trace back using parent[] array)
    // ---------------------------------------------------------
    vector<int> path;
    int cur = bestNode;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }

    // Reverse the path to show it from start ? end
    reverse(path.begin(), path.end());

    // ---------------------------------------------------------
    // STEP 8: Display the results
    // ---------------------------------------------------------
    cout << "\nOptimal path through stages: ";
    for (int x : path) cout << x << " ";           // print nodes in optimal path
    cout << "\nMinimum total cost: " << bestCost << endl;

    return 0;
}

