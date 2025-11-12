#include <iostream>        // For input/output (cout, cin)
#include <vector>         // For dynamic arrays (vector)
#include <algorithm>     // For ready made algo like sorting , reverse ,searching
using namespace std;

// -----------------------------------------------------------
// Class: Item
// Represents each item with its weight, value, and divisibility
// -----------------------------------------------------------
class Item {
public:
    double weight;   // weight of the item
    double value;    // value (profit or utility) of the item
    bool divisible;  // true = can take fraction (fractional knapsack)
                     // false = must take whole (0/1 knapsack)

    // Parameterized constructor to initialize values
    Item(double w, double v, bool d) {
        weight = w;
        value = v;
        divisible = d;
    }

    // Function to calculate value-to-weight ratio (value per unit weight)
    double ratio() const {
        return value / weight;
    }
};

// -----------------------------------------------------------
// Class: Knapsack
// Used to calculate the maximum total value that can be carried
// using Greedy approach (based on value/weight ratio)
// -----------------------------------------------------------
class Knapsack {
public:
    // Function to maximize the total value in the knapsack
    double maximizeValue(double W, vector<Item>& items) {

        // Sort all items in descending order of value/weight ratio
        sort(items.begin(), items.end(), [](Item& a, Item& b) {
            return a.ratio() > b.ratio();
        });

        double totalValue = 0.0;      // total profit/value collected
        double remainingWeight = W;   // how much capacity is left in knapsack

        // Loop through each item one by one
        for (auto& item : items) {

            // If no remaining space, stop
            if (remainingWeight == 0) break;

            // Case 1: item is divisible (Fractional Knapsack)
            if (item.divisible) {
                // Take as much as possible (can take part of item)
                double takeWeight = min(item.weight, remainingWeight);
                totalValue += takeWeight * item.ratio();  // add fractional value
                remainingWeight -= takeWeight;            // reduce capacity
            }
            // Case 2: item is not divisible (0/1 Knapsack)
            else {
                // Take the item only if it fully fits in remaining space
                if (item.weight <= remainingWeight) {
                    totalValue += item.value;             // add full value
                    remainingWeight -= item.weight;       // reduce capacity
                }
            }
        }

        // Return final maximum total value obtained
        return totalValue;
    }
};

// -----------------------------------------------------------
// Main function
// -----------------------------------------------------------
int main() {

    double W = 50; // Total weight capacity of knapsack (boat, bag, etc.)
    int n = 4;     // Number of items

    // Create a list of items (weight, value, divisible)
    vector<Item> items;
    items.push_back(Item(10, 60, true));   // weight=10, value=60, can take fraction
    items.push_back(Item(20, 100, true));  // weight=20, value=100, can take fraction
    items.push_back(Item(30, 120, false)); // weight=30, value=120, must take full
    items.push_back(Item(10, 80, false));  // weight=10, value=80, must take full

    // Create Knapsack object
    Knapsack k;

    // Call function to calculate maximum total value
    double maxValue = k.maximizeValue(W, items);

    // Print result
    cout << "\nMaximum utility value the boat can carry = " << maxValue << endl;
}

