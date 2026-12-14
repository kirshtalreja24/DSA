/*
    Rotting Oranges (LeetCode 994)

    You are given an m x n grid where each cell can have one of three values:
    - 0 representing an empty cell,
    - 1 representing a fresh orange, or
    - 2 representing a rotten orange.

    Every minute, any fresh orange that is 4-directionally adjacent (up, down,
    left or right) to a rotten orange becomes rotten.

    Return the minimum number of minutes that must pass until no cell has a
    fresh orange. If this is impossible, return -1.

    Constraints:
    - m == grid.length
    - n == grid[i].length
    - 1 <= m, n <= 10
    - grid[i][j] is 0, 1 or 2.

    Input:  grid = [[2, 1, 1], [1, 1, 0], [0, 1, 1]]
    Output: 4

    Input:  grid = [[2, 1, 1], [0, 1, 1], [1, 0, 1]]
    Output: -1
    Explanation: the orange in the bottom left corner is never next to a rotten
                 one, because rotting only spreads 4-directionally.

    Input:  grid = [[0, 2]]
    Output: 0
    Explanation: there are no fresh oranges at minute 0, so the answer is 0.

    Input:  grid = [[0, 0], [0, 0]]
    Output: 0
    Explanation: no oranges at all, so nothing has to rot.

    Input:  grid = [[1, 1]]
    Output: -1
    Explanation: there is no rotten orange to start the spread.

    Input:  grid = [[2, 1, 1, 1, 1]]
    Output: 4
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Multi-source BFS: start from every rotten orange at once; each BFS level is one minute
int orangesRotting(vector<vector<int>> grid) {
    int rows = grid.size(), cols = grid[0].size();
    queue<pair<int, int>> q;
    int fresh = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 2) q.push({i, j});
            else if (grid[i][j] == 1) fresh++;
        }
    }

    int minutes = 0;
    int di[] = {1, -1, 0, 0};
    int dj[] = {0, 0, 1, -1};

    while (!q.empty() && fresh > 0) {
        int levelSize = q.size();
        for (int k = 0; k < levelSize; k++) {
            int i = q.front().first;
            int j = q.front().second;
            q.pop();

            for (int d = 0; d < 4; d++) {
                int ni = i + di[d], nj = j + dj[d];
                if (ni >= 0 && nj >= 0 && ni < rows && nj < cols && grid[ni][nj] == 1) {
                    grid[ni][nj] = 2;
                    fresh--;
                    q.push({ni, nj});
                }
            }
        }
        minutes++;
    }
    return fresh == 0 ? minutes : -1;
}

int main() {
    cout << orangesRotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << endl;
    cout << orangesRotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) << endl;
    cout << orangesRotting({{0, 2}}) << endl;
    cout << orangesRotting({{0, 0}, {0, 0}}) << endl;
    cout << orangesRotting({{1, 1}}) << endl;
    cout << orangesRotting({{2, 1, 1, 1, 1}}) << endl;
    return 0;
}
