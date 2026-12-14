/*
    Unique Paths (LeetCode 62) and Unique Paths II (LeetCode 63)

    Unique Paths: there is a robot on an m x n grid. The robot starts at the
    top-left corner (grid[0][0]) and tries to move to the bottom-right corner
    (grid[m - 1][n - 1]). The robot can only move either down or right at any
    point in time. Given the two integers m and n, return the number of
    possible unique paths that the robot can take to reach the bottom-right
    corner. The answer is at most 2 * 10^9.

    Constraints:
        1 <= m, n <= 100

    Input:  m = 3, n = 7        Output: 28

    Input:  m = 3, n = 2        Output: 3
    Explanation: Right -> Down -> Down, Down -> Down -> Right, Down -> Right -> Down

    Input:  m = 1, n = 1        Output: 1
    Explanation: the robot already stands on the target.

    Input:  m = 1, n = 5        Output: 1
    Explanation: a single row allows only moving right.

    Input:  m = 10, n = 10      Output: 48620

    II: you are given an m x n integer array grid. The robot is again at
    grid[0][0], wants to reach grid[m - 1][n - 1] and can only move down or
    right. An obstacle and an empty space are marked as 1 and 0 in the grid. A
    path that the robot takes cannot include any square that is an obstacle
    (including the start and the target). Return the number of possible unique
    paths. The answer is at most 2 * 10^9.

    Constraints:
        m == grid.length
        n == grid[i].length
        1 <= m, n <= 100
        grid[i][j] is 0 or 1

    Input:  grid = [[0, 0, 0], [0, 1, 0], [0, 0, 0]]
    Output: 2
    Explanation: the obstacle is in the middle. Right -> Right -> Down -> Down,
                 or Down -> Down -> Right -> Right.

    Input:  grid = [[0, 1], [0, 0]]
    Output: 1

    Input:  grid = [[1]]
    Output: 0
    Explanation: the start cell itself is an obstacle.

    Input:  grid = [[0, 0], [0, 1]]
    Output: 0
    Explanation: the target cell is an obstacle.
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
    cout << uniquePaths(1, 1) << endl;
    cout << uniquePaths(1, 5) << endl;
    cout << uniquePaths(10, 10) << endl;
    cout << uniquePathsWithObstacles({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}) << endl;
    cout << uniquePathsWithObstacles({{0, 1}, {0, 0}}) << endl;
    cout << uniquePathsWithObstacles({{1}}) << endl;
    cout << uniquePathsWithObstacles({{0, 0}, {0, 1}}) << endl;
    return 0;
}
