/*
    01 Matrix (LeetCode 542)

    For each cell, return the distance to the nearest 0 (moving up, down, left,
    right).

    Input:  mat = [[0, 0, 0], [0, 1, 0], [1, 1, 1]]
    Output: [[0, 0, 0], [0, 1, 0], [1, 2, 1]]
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Multi-source BFS starting from every 0 at once; the first time a cell is reached gives its distance
vector<vector<int>> updateMatrix(const vector<vector<int>>& mat) {
    int rows = mat.size(), cols = mat[0].size();
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    queue<pair<int, int>> q;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] == 0) {
                dist[i][j] = 0;
                q.push({i, j});
            }
        }
    }

    int di[] = {1, -1, 0, 0};
    int dj[] = {0, 0, 1, -1};
    while (!q.empty()) {
        int i = q.front().first, j = q.front().second;
        q.pop();
        for (int d = 0; d < 4; d++) {
            int ni = i + di[d], nj = j + dj[d];
            if (ni >= 0 && nj >= 0 && ni < rows && nj < cols && dist[ni][nj] == -1) {
                dist[ni][nj] = dist[i][j] + 1;
                q.push({ni, nj});
            }
        }
    }
    return dist;
}

int main() {
    for (auto& row : updateMatrix({{0, 0, 0}, {0, 1, 0}, {1, 1, 1}})) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    return 0;
}
