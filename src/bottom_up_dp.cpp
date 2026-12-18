#include "knapsack.h"
#include <vector>
#include <algorithm>

using namespace std;

Result knapsackBottomUp(
    const vector<Item>& items,
    int capacity,
    vector<vector<int>>& dp
) {
    int n = static_cast<int>(items.size());

    Result result;
    result.numberOfItems = n;
    result.capacity = capacity;

    if (capacity < 0 ||
        static_cast<long long>(n + 1) * (capacity + 1) > 5000000) {

        result.status = "SKIPPED (DP table too large)";
        return result;
    }

    dp.assign(n + 1, vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; i++) {

        int wt = items[i - 1].weight;
        int val = items[i - 1].value;

        for (int w = 0; w <= capacity; w++) {

            dp[i][w] = dp[i - 1][w];

            if (wt <= w) {
                int withItem = dp[i - 1][w - wt] + val;
                dp[i][w] = max(dp[i][w], withItem);
            }
        }
    }

    result.maxValue = dp[n][capacity];

    int w = capacity;

    for (int i = n; i >= 1; i--) {

        if (dp[i][w] != dp[i - 1][w]) {

            result.selectedItems.push_back({
                items[i - 1].index,
                1.0,
                static_cast<double>(items[i - 1].value)
            });

            result.totalWeight += items[i - 1].weight;
            w -= items[i - 1].weight;
        }
    }

    reverse(result.selectedItems.begin(), result.selectedItems.end());

    result.status = "COMPLETED";
    result.optimality = "YES (dynamic programming)";

    return result;
}
