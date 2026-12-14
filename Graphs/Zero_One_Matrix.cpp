/*
    01 Matrix (LeetCode 542)

    Given an m x n binary matrix mat, return the distance of the nearest 0 for
    each cell.

    The distance between two cells sharing a common edge is 1. In other words,
    you may move up, down, left or right, and the distance is the number of
    moves. A cell that holds 0 has distance 0.

    Constraints:
        m == mat.length
        n == mat[i].length
        1 <= m, n <= 10^4
        1 <= m * n <= 10^4
        mat[i][j] is either 0 or 1.
        There is at least one 0 in mat.

    Input:  mat = [[0, 0, 0], [0, 1, 0], [0, 0, 0]]
    Output: [[0, 0, 0], [0, 1, 0], [0, 0, 0]]

    Input:  mat = [[0, 0, 0], [0, 1, 0], [1, 1, 1]]
    Output: [[0, 0, 0], [0, 1, 0], [1, 2, 1]]

    Input:  mat = [[0]]
    Output: [[0]]

    Input:  mat = [[1, 1, 1], [1, 1, 1], [1, 1, 0]]
    Output: [[4, 3, 2], [3, 2, 1], [2, 1, 0]]
    Explanation: The only 0 is in the corner, so each distance is the number of
                 row and column steps to it.

    Input:  mat = [[1, 0, 1, 1]]
    Output: [[1, 0, 1, 2]]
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

void printMatrix(const vector<vector<int>>& mat) {
    cout << "[";
    for (int i = 0; i < (int)mat.size(); i++) {
        cout << (i > 0 ? ", [" : "[");
        for (int j = 0; j < (int)mat[i].size(); j++) cout << (j > 0 ? ", " : "") << mat[i][j];
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printMatrix(updateMatrix({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}));
    printMatrix(updateMatrix({{0, 0, 0}, {0, 1, 0}, {1, 1, 1}}));
    printMatrix(updateMatrix({{0}}));
    printMatrix(updateMatrix({{1, 1, 1}, {1, 1, 1}, {1, 1, 0}}));
    printMatrix(updateMatrix({{1, 0, 1, 1}}));
    return 0;
}
