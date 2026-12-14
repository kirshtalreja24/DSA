/*
    0/1 Knapsack

    Each item has a weight and a value and can be taken at most once. Return the
    maximum total value that fits in a knapsack of capacity W.

    Input:  values = [60, 100, 120], weights = [10, 20, 30], W = 50
    Output: 220
    (items 2 and 3)
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Memoization: for item i and capacity w, either skip the item or take it
int knapsackMemo(const vector<int>& val, const vector<int>& wt, int i, int w, vector<vector<int>>& memo) {
    if (i == (int)val.size() || w == 0) return 0;
    if (memo[i][w] != -1) return memo[i][w];

    int best = knapsackMemo(val, wt, i + 1, w, memo);
    if (wt[i] <= w) best = max(best, val[i] + knapsackMemo(val, wt, i + 1, w - wt[i], memo));
    return memo[i][w] = best;
}

// Tabulation: dp[i][w] = best value using the first i items with capacity w: O(n * W)
int knapsackTable(const vector<int>& val, const vector<int>& wt, int W) {
    int n = val.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];
            if (wt[i - 1] <= w) dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
        }
    }
    return dp[n][W];
}

// Space optimized to one row: capacities go from high to low so each item is used once: O(W) space
int knapsack1D(const vector<int>& val, const vector<int>& wt, int W) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)val.size(); i++) {
        for (int w = W; w >= wt[i]; w--) {
            dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
        }
    }
    return dp[W];
}

int main() {
    vector<int> val = {60, 100, 120};
    vector<int> wt = {10, 20, 30};
    int W = 50;

    vector<vector<int>> memo(val.size(), vector<int>(W + 1, -1));
    cout << knapsackMemo(val, wt, 0, W, memo) << endl;
    cout << knapsackTable(val, wt, W) << endl;
    cout << knapsack1D(val, wt, W) << endl;
    return 0;
}
