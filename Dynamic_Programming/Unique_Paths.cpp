/*
    Unique Paths (LeetCode 62) and Unique Paths II (LeetCode 63)

    A robot starts at the top-left of an m x n grid and can only move right or
    down. Return the number of paths to the bottom-right corner. In Unique Paths
    II, cells with 1 are obstacles.

    Input:  m = 3, n = 7        Output: 28
    Input:  m = 3, n = 2        Output: 3

    II:
    Input:  grid = [[0, 0, 0], [0, 1, 0], [0, 0, 0]]
    Output: 2
*/

#include <iostream>
#include <vector>
using namespace std;

// paths(i, j) = paths from above + paths from the left, kept in one row: O(m * n)
int uniquePaths(int m, int n) {
    vector<int> dp(n, 1);
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] += dp[j - 1];
        }
    }
    return dp[n - 1];
}

// Same recurrence, but an obstacle cell has 0 paths
int uniquePathsWithObstacles(const vector<vector<int>>& grid) {
    int n = grid[0].size();
    vector<int> dp(n, 0);
    dp[0] = 1;
    for (auto& row : grid) {
        for (int j = 0; j < n; j++) {
            if (row[j] == 1) dp[j] = 0;
            else if (j > 0) dp[j] += dp[j - 1];
        }
    }
    return dp[n - 1];
}

int main() {
    cout << uniquePaths(3, 7) << endl;
    cout << uniquePaths(3, 2) << endl;
    cout << uniquePathsWithObstacles({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}) << endl;
    return 0;
}
