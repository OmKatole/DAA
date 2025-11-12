#include <iostream>        // For input/output (cout, cin)
#include <vector>         // For dynamic arrays (vector)
using namespace std;

// --------------------------------------------
// Class to represent a Customer Order
// Each order has a timestamp and a customer name
// --------------------------------------------
class CustomerOrder {
public:
    long long timestamp;     // stores the time when order was placed
    string customername;     // name of the customer

    // Default constructor (sets initial empty values)
    CustomerOrder() : timestamp(0), customername("") {}

    // Parameterized constructor to easily create a new order
    CustomerOrder(long long timestamp, string customername) {
        this->timestamp = timestamp;
        this->customername = customername;
    }
};

// --------------------------------------------
// Class implementing Merge Sort algorithm
// --------------------------------------------
class MergeSort {
public:
    // Public function to start sorting
    void sort(vector<CustomerOrder> &orders) {

        // If there is only 1 or no order, it's already sorted
        if (orders.size() <= 1) return;

        // Call recursive merge sort function
        mergesort(orders, 0, orders.size() - 1);
    }

private:
    // Recursive function that divides the array into halves
    void mergesort(vector<CustomerOrder> &orders, int left, int right) {

        // Base case: when left index >= right index, stop recursion
        if (left >= right) return;

        // Find middle index to divide the array
        int mid = left + (right - left) / 2;

        // Sort the left half
        mergesort(orders, left, mid);

        // Sort the right half
        mergesort(orders, mid + 1, right);

        // Merge both halves into a single sorted array
        merge(orders, left, mid, right);
    }

    // Function to merge two sorted parts
    void merge(vector<CustomerOrder> &orders, int left, int mid, int right) {

        // Find sizes of two subarrays to merge
        int n1 = mid - left + 1;  // left part size
        int n2 = right - mid;     // right part size

        // Create temporary arrays
        vector<CustomerOrder> L(n1), R(n2);

        // Copy data to temporary arrays
        for (int i = 0; i < n1; i++)
            L[i] = orders[left + i];
        for (int j = 0; j < n2; j++)
            R[j] = orders[mid + 1 + j];

        // Initial indexes for left, right, and merged subarrays
        int i = 0, j = 0, k = left;

        // Merge the temp arrays back into main array
        while (i < n1 && j < n2) {

            // Compare timestamps and choose smaller one
            if (L[i].timestamp <= R[j].timestamp) {
                orders[k++] = L[i++];
            } else {
                orders[k++] = R[j++];
            }
        }

        // Copy remaining elements from left array (if any)
        while (i < n1) {
            orders[k++] = L[i++];
        }

        // Copy remaining elements from right array (if any)
        while (j < n2) {
            orders[k++] = R[j++];
        }
    }
};

// --------------------------------------------
// Main function
// --------------------------------------------
int main() {
    // Hardcoded list of customer orders (timestamp, name)
    vector<CustomerOrder> orders = {
        CustomerOrder(1678901234, "A"),
        CustomerOrder(1678801111, "B"),
        CustomerOrder(1678956789, "C"),
        CustomerOrder(1678704321, "D")
    };

    // Create MergeSort object
    MergeSort s;

    // Sort the list of orders
    s.sort(orders);

    // Print sorted orders
    cout << "Sorted Orders by Timestamp:\n";
    for (int i = 0; i < orders.size(); i++) {
        cout << orders[i].timestamp << " - " << orders[i].customername << endl;
    }

    return 0;
}

