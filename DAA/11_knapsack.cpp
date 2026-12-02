#include <iostream>
#include <vector>
using namespace std;

long long knapsack(const vector<int>& weight, const vector<int>& value, int capacity) {
    int items = static_cast<int>(weight.size());
    // dp[i][w] is the best value using the first i items at capacity w.
    vector<vector<long long>> dp(items + 1, vector<long long>(capacity + 1, 0));
    for (int i = 1; i <= items; i++) {
        for (int w = 0; w <= capacity; w++) {
            dp[i][w] = dp[i - 1][w];
            if (weight[i - 1] <= w) {
                long long withItem = value[i - 1] + dp[i - 1][w - weight[i - 1]];
                if (withItem > dp[i][w]) {
                    dp[i][w] = withItem;
                }
            }
        }
    }
    return dp[items][capacity];
}

int main() {
    int items, capacity;
    cout << "Enter the number of items and knapsack capacity: ";
    if (!(cin >> items >> capacity) || items < 0 || capacity < 0) {
        cerr << "Enter a nonnegative item count and capacity.\n";
        return 1;
    }

    vector<int> weight(items);
    vector<int> value(items);
    cout << "Enter each item as weight value:\n";
    for (int i = 0; i < items; i++) {
        if (!(cin >> weight[i] >> value[i]) || weight[i] < 0) {
            cerr << "Enter an integer value and a nonnegative weight.\n";
            return 1;
        }
    }
    cout << "Maximum value: " << knapsack(weight, value, capacity) << '\n';
}
