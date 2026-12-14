/*
    0/1 Knapsack (GeeksforGeeks)

    You are given n items. Item i has a weight wt[i] and a value val[i]. You
    are also given a knapsack of capacity W. Put items into the knapsack so
    that the sum of their weights is at most W and the sum of their values is
    as large as possible. Return that maximum total value.

    Each item is either taken completely or not taken at all (it cannot be
    broken into parts), and each item can be taken at most once, hence "0/1".

    Constraints:
        2 <= val.size() = wt.size() <= 10^3
        1 <= W <= 10^3
        1 <= val[i] <= 10^3
        1 <= wt[i] <= 10^3

    The program prints the memoized answer followed by the tabulation and the
    1D answers in brackets; all three are always equal.

    Input:  values = [60, 100, 120], weights = [10, 20, 30], W = 50
    Output: 220
    Explanation: take items 2 and 3 (weight 20 + 30 = 50, value 100 + 120).

    Input:  values = [1, 2, 3], weights = [4, 5, 1], W = 4
    Output: 3
    Explanation: only item 1 (weight 4) or item 3 (weight 1) fits; item 3 is worth more.

    Input:  values = [1, 2, 3], weights = [4, 5, 6], W = 3
    Output: 0
    Explanation: every item is heavier than the knapsack.

    Input:  values = [10, 40, 30, 50], weights = [5, 4, 6, 3], W = 10
    Output: 90
    Explanation: take items 2 and 4 (weight 4 + 3 = 7, value 40 + 50).

    Input:  values = [5, 7], weights = [3, 3], W = 6
    Output: 12
    Explanation: both items fit exactly.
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
    vector<vector<int>> vals = {{60, 100, 120}, {1, 2, 3}, {1, 2, 3}, {10, 40, 30, 50}, {5, 7}};
    vector<vector<int>> wts = {{10, 20, 30}, {4, 5, 1}, {4, 5, 6}, {5, 4, 6, 3}, {3, 3}};
    vector<int> caps = {50, 4, 3, 10, 6};

    for (int t = 0; t < (int)caps.size(); t++) {
        vector<vector<int>> memo(vals[t].size(), vector<int>(caps[t] + 1, -1));
        cout << knapsackMemo(vals[t], wts[t], 0, caps[t], memo)
             << " (table: " << knapsackTable(vals[t], wts[t], caps[t])
             << ", 1D: " << knapsack1D(vals[t], wts[t], caps[t]) << ")" << endl;
    }
    return 0;
}
