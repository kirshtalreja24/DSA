/*
    Minimum Path Sum (LeetCode 64) and Triangle (LeetCode 120)

    Minimum Path Sum: given an m x n grid filled with non-negative numbers,
    find a path from the top-left cell to the bottom-right cell that minimizes
    the sum of all numbers along its path, and return that sum. You can only
    move either down or right at any point in time.

    Constraints:
        m == grid.length
        n == grid[i].length
        1 <= m, n <= 200
        0 <= grid[i][j] <= 200

        Input:  grid = [[1, 3, 1], [1, 5, 1], [4, 2, 1]]
        Output: 7
        Explanation: 1 -> 3 -> 1 -> 1 -> 1

        Input:  grid = [[1, 2, 3], [4, 5, 6]]
        Output: 12
        Explanation: 1 -> 2 -> 3 -> 6

        Input:  grid = [[5]]
        Output: 5
        Explanation: the start is also the end.

        Input:  grid = [[1, 2, 5]]
        Output: 8
        Explanation: a single row can only be walked to the right.

        Input:  grid = [[0], [0], [0]]
        Output: 0

    Triangle: given a triangle array, return the minimum path sum from top to
    bottom. For each step, you may move to an adjacent number of the row below:
    if you are on index i of the current row, you may move to either index i or
    index i + 1 of the next row.

    Follow-up: can you do this using only O(n) extra space, where n is the
    total number of rows in the triangle?

    Constraints:
        1 <= triangle.length <= 200
        triangle[0].length == 1
        triangle[i].length == triangle[i - 1].length + 1
        -10^4 <= triangle[i][j] <= 10^4

        Input:  triangle = [[2], [3, 4], [6, 5, 7], [4, 1, 8, 3]]
        Output: 11
        Explanation: 2 -> 3 -> 5 -> 1

        Input:  triangle = [[-10]]
        Output: -10

        Input:  triangle = [[1], [2, 3]]
        Output: 3
        Explanation: 1 -> 2

        Input:  triangle = [[-1], [2, 3], [1, -1, -3]]
        Output: -1
        Explanation: -1 -> 3 -> -3; negative numbers are allowed.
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
    cout << minPathSum({{1, 2, 3}, {4, 5, 6}}) << endl;
    cout << minPathSum({{5}}) << endl;
    cout << minPathSum({{1, 2, 5}}) << endl;
    cout << minPathSum({{0}, {0}, {0}}) << endl;
    cout << minimumTotal({{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}}) << endl;
    cout << minimumTotal({{-10}}) << endl;
    cout << minimumTotal({{1}, {2, 3}}) << endl;
    cout << minimumTotal({{-1}, {2, 3}, {1, -1, -3}}) << endl;
    return 0;
}
