/*
    Rotting Oranges (LeetCode 994)

    In the grid, 0 is empty, 1 is a fresh orange and 2 is a rotten orange. Every
    minute, each fresh orange next to a rotten one (up, down, left, right) becomes
    rotten. Return the minutes until no fresh orange is left, or -1 if that is
    impossible.

    Input:  grid = [[2, 1, 1], [1, 1, 0], [0, 1, 1]]
    Output: 4

    Input:  grid = [[2, 1, 1], [0, 1, 1], [1, 0, 1]]
    Output: -1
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
    return 0;
}
