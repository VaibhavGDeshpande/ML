#include <iostream>
#include <vector>
using namespace std;

// Function to solve 0/1 Knapsack using Dynamic Programming
int knapsack(int capacity, vector<int>& weights, vector<int>& values, int n) {
    // Create DP table
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    // Build table dp[][] in bottom-up manner
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= capacity; w++) {
            if (weights[i - 1] <= w) {
                // Option 1: Include the item
                int include = values[i - 1] + dp[i - 1][w - weights[i - 1]];
                // Option 2: Exclude the item
                int exclude = dp[i - 1][w];
                // Take the maximum of both
                dp[i][w] = max(include, exclude);
            } else {
                // Cannot include this item
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // The bottom-right cell will have the result
    return dp[n][capacity];
}

int main() {
    int n, capacity;

    cout << "Enter number of items: ";
    cin >> n;
    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    vector<int> values(n), weights(n);

    cout << "Enter values of items:\n";
    for (int i = 0; i < n; i++) {
        cin >> values[i];
    }

    cout << "Enter weights of items:\n";
    for (int i = 0; i < n; i++) {
        cin >> weights[i];
    }

    int maxProfit = knapsack(capacity, weights, values, n);
    cout << "\nMaximum profit using 0/1 Knapsack = " << maxProfit << endl;

    return 0;
}

// Enter number of items: 4
// Enter knapsack capacity: 8
// Enter values of items:
// 1
// 2
// 5
// 6
// Enter weights of items:
// 2
// 3
// 4
// 5

// Maximum profit using 0/1 Knapsack = 8

// i\w	0	1	2	3	4	5	6	7	8
// 0	0	0	0	0	0	0	0	0	0
// 1	0	0	1	1	1	1	1	1	1
// 2	0	0	1	2	2	3	3	3	3
// 3	0	0	1	2	5	5	6	7	7
// 4	0	0	1	2	5	6   6   7   8