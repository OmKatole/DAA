#include <iostream>   // For input/output (cout)
#include <vector>     // For using dynamic arrays (vectors)
using namespace std;

// --------------------------------------------------------------
// Function: knapsack
// Purpose: To find the maximum total value that can be carried
// in a knapsack (bag/truck) of given capacity W
// --------------------------------------------------------------
// Parameters:
//   W   ? maximum capacity of the knapsack
//   wt  ? array (vector) of item weights
//   val ? array (vector) of item values
//   n   ? number of items
// --------------------------------------------------------------
int knapsack(int W, vector<int>& wt, vector<int>& val, int n) {

    // Create a 2D DP (Dynamic Programming) table of size (n+1) x (W+1)
    // dp[i][w] = maximum value that can be obtained using first i items and weight limit w
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // --------------------------------------------------------------
    // Fill the DP table row by row
    // --------------------------------------------------------------
    for (int i = 1; i <= n; i++) {      // Loop over all items
        for (int w = 1; w <= W; w++) {  // Loop over all weight capacities (1 to W)

            // Case 1: If the current item’s weight is less than or equal to current capacity
            if (wt[i - 1] <= w) {
                // Choose the better of:
                // (a) including the current item
                // (b) excluding the current item
                dp[i][w] = max(
                    val[i - 1] + dp[i - 1][w - wt[i - 1]], // include item
                    dp[i - 1][w]                           // exclude item
                );
            } 
            // Case 2: Item too heavy ? can’t include it
            else {
                dp[i][w] = dp[i - 1][w]; // copy the value from the previous row
            }
        }
    }

    // The last cell of the table contains the answer:
    // maximum value possible with all n items and capacity W
    return dp[n][W];
}

// --------------------------------------------------------------
// Main function
// --------------------------------------------------------------
int main() {

    // Number of items
    int n = 4;

    // Capacity of the knapsack (maximum weight that can be carried)
    int W = 50;

    // Array of item weights
    vector<int> wt = {10, 20, 30, 25};

    // Array of item values (profit or utility)
    vector<int> val = {60, 100, 120, 75};

    // Call the knapsack function to find the maximum total value
    int maxValue = knapsack(W, wt, val, n);

    // Display the result
    cout << "\nMaximum total utility value the truck can carry = " 
         << maxValue << endl;

    return 0;
}

