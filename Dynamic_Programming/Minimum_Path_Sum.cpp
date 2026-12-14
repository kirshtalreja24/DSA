/*
    Minimum Path Sum (LeetCode 64) and Triangle (LeetCode 120)

    Minimum Path Sum: moving only right or down, find the path from the top-left
    to the bottom-right of the grid with the smallest sum.
        Input:  grid = [[1, 3, 1], [1, 5, 1], [4, 2, 1]]
        Output: 7
        (1 -> 3 -> 1 -> 1 -> 1)

    Triangle: from the top, move to an adjacent number in the row below. Return
    the minimum path sum from top to bottom.
        Input:  triangle = [[2], [3, 4], [6, 5, 7], [4, 1, 8, 3]]
        Output: 11
        (2 -> 3 -> 5 -> 1)
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// dp[i][j] = grid[i][j] + min(from above, from the left), stored in the grid copy itself: O(m * n)
int minPathSum(vector<vector<int>> grid) {
    int m = grid.size(), n = grid[0].size();
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) continue;
            if (i == 0) grid[i][j] += grid[i][j - 1];
            else if (j == 0) grid[i][j] += grid[i - 1][j];
            else grid[i][j] += min(grid[i - 1][j], grid[i][j - 1]);
        }
    }
    return grid[m - 1][n - 1];
}

// Bottom-up: each cell becomes itself plus the cheaper of its two children below
int minimumTotal(const vector<vector<int>>& triangle) {
    vector<int> dp = triangle.back();
    for (int row = triangle.size() - 2; row >= 0; row--) {
        for (int j = 0; j <= row; j++) {
            dp[j] = triangle[row][j] + min(dp[j], dp[j + 1]);
        }
    }
    return dp[0];
}

int main() {
    cout << minPathSum({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}) << endl;
    cout << minimumTotal({{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}}) << endl;
    return 0;
}
