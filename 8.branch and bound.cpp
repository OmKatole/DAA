#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9; // A large number used to represent "infinity" (no path)

// ---------------------------------------------------------
// Node structure used in the branch-and-bound search tree.
// Each Node stores:
//  - path: sequence of visited vertices so far
//  - reducedMatrix: the cost matrix after reductions & blocking
//  - cost: lower bound (cost so far + reduction costs)
//  - vertex: current vertex (last in path)
//  - level: how many edges have been fixed (depth in search tree)
// ---------------------------------------------------------
struct Node {
    vector<int> path; 
    vector<vector<int>> reducedMatrix;
    int cost;
    int vertex; 
    int level; 
};

// ---------------------------------------------------------
// reduceMatrix:
// Performs row and column reduction on matrix "mat" and
// returns the total amount subtracted (which is added to the cost).
//
// Reduction step:
//  - For each row, subtract the minimum value from that row (if not INF)
//  - For each column, subtract the minimum value from that column (if not INF)
// The returned "reduction" is the sum of all those minima and represents
// a lower bound improvement for the current partial solution.
// ---------------------------------------------------------
int reduceMatrix(vector<vector<int>>& mat) {
    int reduction = 0;
    int n = mat.size();

    // Row reduction
    for (int i = 0; i < n; i++) {
        int rowMin = INF;
        for (int j = 0; j < n; j++)
            rowMin = min(rowMin, mat[i][j]);

        if (rowMin != INF && rowMin != 0) {
            reduction += rowMin;
            for (int j = 0; j < n; j++)
                if (mat[i][j] != INF) mat[i][j] -= rowMin;
        }
    }

    // Column reduction
    for (int j = 0; j < n; j++) {
        int colMin = INF;
        for (int i = 0; i < n; i++)
            colMin = min(colMin, mat[i][j]);

        if (colMin != INF && colMin != 0) {
            reduction += colMin;
            for (int i = 0; i < n; i++)
                if (mat[i][j] != INF) mat[i][j] -= colMin;
        }
    }

    return reduction;
}

// ---------------------------------------------------------
// newNode:
// Create a child node from a parent matrix when we choose the
// edge (i -> j). The function blocks the row i and column j
// (because that row's source is used and that column's dest is used).
// It also sets the (j,0) entry to INF to prevent returning to start
// too early, forcing full tour completion.
// ---------------------------------------------------------
Node* newNode(vector<vector<int>> parentMatrix, vector<int> const &path, int level, int i, int j) {
    int n = parentMatrix.size();
    Node* node = new Node;
    node->path = path;
    node->level = level;
    node->reducedMatrix = parentMatrix;

    // Block out row i and column j so those moves cannot be used again
    for (int k = 0; k < n; k++) {
        node->reducedMatrix[i][k] = INF; // can't leave i again
        node->reducedMatrix[k][j] = INF; // can't enter j from others (except chosen edge)
    }
    // Prevent coming back to start too early (enforce full tour)
    node->reducedMatrix[j][0] = INF;

    return node;
}

// ---------------------------------------------------------
// CompareCost functor for priority_queue
// We want the node with the smallest lower-bound cost on top,
// so comparator returns true if a's cost is GREATER than b's cost.
// (priority_queue by default is max-heap, so we invert ordering).
// ---------------------------------------------------------
struct CompareCost {
    bool operator()(const Node* a, const Node* b) const {
        return a->cost > b->cost;
    }
};

// ---------------------------------------------------------
// tspLC (Least Cost Branch and Bound for TSP):
// Input: costMatrix (n x n) with INF representing no edge.
// Steps:
//  1. Create root node with reduced cost matrix and its reduction cost.
//  2. Push root into min-priority queue (by lower bound).
//  3. While queue not empty, pop best node (lowest bound).
//  4. If node is at level n-1, complete tour by adding cost back->start.
//     Update best solution if improved.
//  5. Otherwise, for each feasible child (i -> j) create child node,
//     compute its cost = parent.cost + edgeCost(i,j) + reduction(childMatrix),
//     then push child into queue.
//  6. Continue until queue empties (or optionally until a time limit).
// Returns minimum tour cost and prints best path.
// ---------------------------------------------------------
int tspLC(vector<vector<int>> costMatrix) {
    int n = costMatrix.size();
    priority_queue<Node*, vector<Node*>, CompareCost> pq;

    // root path starts at 0
    vector<int> path = {0};
    Node* root = new Node;
    root->path = path;
    root->reducedMatrix = costMatrix;
    root->level = 0;
    root->vertex = 0;

    // initial reduction on root matrix gives its lower bound
    root->cost = reduceMatrix(root->reducedMatrix);

    pq.push(root);

    int minCost = INF;
    vector<int> bestPath;

    // Branch-and-bound main loop
    while (!pq.empty()) {
        Node* minNode = pq.top();
        pq.pop();

        int i = minNode->vertex; // current vertex

        // If we fixed n-1 edges, we can complete the tour by returning to start
        if (minNode->level == n - 1) {
            int lastToFirst = costMatrix[i][0]; // cost to return to start
            if (lastToFirst != INF && minNode->cost + lastToFirst < minCost) {
                // Found a complete tour with better cost
                minCost = minNode->cost + lastToFirst;
                bestPath = minNode->path;
                bestPath.push_back(0); // close the tour
            }
            // We can delete the expanded node and continue
            delete minNode;
            continue;
        }

        // Expand current node: try all possible next vertices j
        for (int j = 0; j < n; j++) {
            if (minNode->reducedMatrix[i][j] != INF) { // feasible edge
                // create new path by appending j
                vector<int> newPath = minNode->path;
                newPath.push_back(j);

                // create child node with blocked row/column for chosen edge
                Node* child = newNode(minNode->reducedMatrix, newPath, minNode->level + 1, i, j);

                // cost so far = parent's cost + cost of choosing edge i->j
                int cost = minNode->cost + minNode->reducedMatrix[i][j];

                // plus the reduction cost of the child reduced matrix (improves bound)
                cost += reduceMatrix(child->reducedMatrix);

                child->cost = cost;
                child->vertex = j;

                // push child into priority queue to explore later
                pq.push(child);
            }
        }
        // delete node after expanding to free memory
        delete minNode;
    }

    // Print best found tour and cost
    cout << "\nOptimal Route: ";
    for (int city : bestPath) cout << city << " ";
    cout << "\nMinimum Cost: " << minCost << "\n";
    return minCost;
}

// ---------------------------------------------------------
// Example usage in main()
// The cost matrix is provided where diagonal entries are INF
// and other entries are travel costs between cities.
// ---------------------------------------------------------
int main() {
    // Example cost matrix (INF = no self-loop)
    vector<vector<int>> costMatrix = {
        {INF, 10, 15, 20},
        {10, INF, 35, 25},
        {15, 35, INF, 30},
        {20, 25, 30, INF}
    };

    // Run Branch-and-Bound TSP
    tspLC(costMatrix);
    return 0;
}

