#include <iostream>    // For input/output (cout, cin)
#include <vector>      // For dynamic arrays (vector)
#include <algorithm>   // For functions like max_element()
using namespace std;

// ------------------------------------------------------------
// Function: greedyColoring
// Purpose: Assigns the minimum number of time slots (colors) 
//          to courses (vertices) so that no two connected 
//          courses share the same slot.
// ------------------------------------------------------------
void greedyColoring(vector<vector<int>>& graph, int V) {
    // result[i] = slot (color) assigned to course i
    vector<int> result(V, -1);

    // available[i] = true means slot i is already taken by an adjacent node
    vector<bool> available(V, false);

    // Assign the first course (vertex 0) the first slot (color 0)
    result[0] = 0;

    // ------------------------------------------------------------
    // Assign colors (slots) to remaining V-1 vertices one by one
    // ------------------------------------------------------------
    for (int u = 1; u < V; u++) {

        // Step 1: Mark all slots as available (none blocked yet)
        fill(available.begin(), available.end(), false);

        // Step 2: Check adjacent vertices of u
        // If an adjacent vertex has a color assigned, mark that color as unavailable
        for (int i = 0; i < V; i++) {
            if (graph[u][i] && result[i] != -1)
                available[result[i]] = true;
        }

        // Step 3: Find the first available slot (smallest color number not blocked)
        int cr;
        for (cr = 0; cr < V; cr++) {
            if (!available[cr]) // if this color is free
                break;
        }

        // Step 4: Assign the found slot to vertex u
        result[u] = cr;
    }

    // ------------------------------------------------------------
    // Display the result (Exam Schedule)
    // ------------------------------------------------------------
    cout << "\nExam Schedule (Course : Time Slot)\n";
    cout << "----------------------------------\n";
    for (int u = 0; u < V; u++)
        cout << "Course " << u + 1 << " --> Slot " << result[u] + 1 << endl;

    // Find total number of slots used (max color + 1)
    int totalSlots = *max_element(result.begin(), result.end()) + 1;
    cout << "\nMinimum number of time slots required: " << totalSlots << endl;
}

// ------------------------------------------------------------
// Main function
// ------------------------------------------------------------
int main() {

    int V = 6; // Number of courses (vertices)
    int E = 8; // Number of conflicts (edges)

    // Initialize adjacency matrix (V x V) with zeros
    vector<vector<int>> graph(V, vector<int>(V, 0));

    // ------------------------------------------------------------
    // Define edges (conflicts between courses)
    // If two courses share a student, they cannot have the same slot.
    // Example: (1,2) means Course 1 and Course 2 cannot be in same slot.
    // ------------------------------------------------------------
    vector<pair<int, int>> edges = {
        {1, 2}, {1, 3}, {2, 4}, {3, 4}, 
        {4, 5}, {5, 6}, {2, 6}, {3, 6}
    };

    // Fill adjacency matrix (since graph is undirected, mark both directions)
    for (auto& edge : edges) {
        int u = edge.first - 1;  // Convert to 0-based index
        int v = edge.second - 1;
        graph[u][v] = 1;         // Edge from u ? v
        graph[v][u] = 1;         // Edge from v ? u
    }

    // Call greedy coloring function to schedule exams
    greedyColoring(graph, V);

    return 0;
}

