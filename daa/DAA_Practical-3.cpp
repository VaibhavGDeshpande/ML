#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Item {
    int value, weight;
};

// Comparator: higher value/weight first.
// Handle weight == 0: items with zero weight go first (so we don't divide by zero).
bool compare(const Item& a, const Item& b) {
    if (a.weight == 0 && b.weight == 0) return a.value > b.value;
    if (a.weight == 0) return true;   // a has zero weight -> treat as highest ratio
    if (b.weight == 0) return false;
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;
    return r1 > r2;
}

double fractionalKnapsack(int capacity, vector<Item>& items) {
    // Validate capacity
    if (capacity <= 0) return 0.0;

    sort(items.begin(), items.end(), compare);

    double totalValue = 0.0;

    for (auto& item : items) {
        if (capacity == 0) break;

        if (item.weight == 0) {
            // Zero-weight item: add its value fully (doesn't consume capacity).
            // (If weight==0 and value>0 this is effectively free value.)
            totalValue += item.value;
            continue;
        }

        if (item.weight <= capacity) {
            totalValue += item.value;
            capacity -= item.weight;
        } else {
            double fraction = (double)capacity / item.weight;
            totalValue += item.value * fraction;
            capacity = 0;
        }
    }

    return totalValue;
}

int main() {
    int n, capacity;

    cout << "Enter number of items: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number of items.\n";
        return 0;
    }
    cout << "Enter knapsack capacity: ";
    if (!(cin >> capacity) || capacity < 0) {
        cout << "Invalid capacity.\n";
        return 0;
    }

    vector<Item> items(n);
    cout << "Enter value and weight of each item (value weight):\n";
    for (int i = 0; i < n; i++) {
        cin >> items[i].value >> items[i].weight;
        if (items[i].weight < 0 || items[i].value < 0) {
            cout << "Negative value/weight not allowed.\n";
            return 0;
        }
    }

    double maxValue = fractionalKnapsack(capacity, items);
    cout << fixed << setprecision(4);
    cout << "\nMaximum value in knapsack = " << maxValue << endl;

    return 0;
}

// Enter number of items: 7
// Enter knapsack capacity: 15
// Enter value and weight of each item (value weight):
// 10 2
// 5 3
// 15 5
// 7 7
// 6 1
// 18 4
// 3 1

// Maximum value in knapsack = 55.3333