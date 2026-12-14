/*
    Rat in a Maze (GeeksforGeeks)

    A rat is placed at position (0, 0) in an n x n square matrix mat. Its goal is
    to reach the destination at position (n-1, n-1). The rat can move in four
    directions: 'U' (up), 'D' (down), 'L' (left) and 'R' (right).

    The matrix contains only two values:
        0: a blocked cell that the rat cannot travel through.
        1: a free cell that the rat can pass through.

    Find all possible paths the rat can take from (0, 0) to (n-1, n-1), where the
    rat cannot visit the same cell twice on one path and can only move to adjacent
    cells that are inside the matrix and not blocked. Each path is written as the
    string of moves. If no path exists, return an empty list. The paths must be
    returned in lexicographically sorted order.

    Constraints:
        2 <= n <= 5
        0 <= mat[i][j] <= 1

    Input:  mat = [[1, 0, 0, 0],
                   [1, 1, 0, 1],
                   [1, 1, 0, 0],
                   [0, 1, 1, 1]]
    Output: ["DDRDRR", "DRDDRR"]

    Input:  mat = [[1, 0],
                   [1, 0]]
    Output: []
    Explanation: The destination cell is blocked.

    Input:  mat = [[1, 1],
                   [1, 1]]
    Output: ["DR", "RD"]

    Input:  mat = [[1, 1, 1],
                   [1, 0, 1],
                   [1, 1, 1]]
    Output: ["DDRR", "RRDD"]
    Explanation: The center is blocked, so the rat goes around it on either side.

    Input:  mat = [[0, 1],
                   [1, 1]]
    Output: []
    Explanation: The starting cell is blocked.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Directions in lexicographic order so the paths come out sorted
const int di[] = {1, 0, 0, -1};
const int dj[] = {0, -1, 1, 0};
const char dirName[] = {'D', 'L', 'R', 'U'};

void solve(int i, int j, vector<vector<int>>& maze, string& path, vector<string>& result) {
    int n = maze.size();
    if (i == n - 1 && j == n - 1) {
        result.push_back(path);
        return;
    }

    maze[i][j] = 0;
    for (int d = 0; d < 4; d++) {
        int ni = i + di[d];
        int nj = j + dj[d];
        if (ni >= 0 && nj >= 0 && ni < n && nj < n && maze[ni][nj] == 1) {
            path.push_back(dirName[d]);
            solve(ni, nj, maze, path, result);
            path.pop_back();
        }
    }
    maze[i][j] = 1;
}

vector<string> findPaths(vector<vector<int>> maze) {
    vector<string> result;
    int n = maze.size();
    if (maze[0][0] == 0 || maze[n - 1][n - 1] == 0) return result;

    string path;
    solve(0, 0, maze, path, result);
    return result;
}

// Prints the paths as ["DR", "RD"]
void printPaths(const vector<string>& paths) {
    cout << "[";
    for (int i = 0; i < (int)paths.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "\"" << paths[i] << "\"";
    }
    cout << "]" << endl;
}

int main() {
    printPaths(findPaths({
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    }));
    printPaths(findPaths({{1, 0}, {1, 0}}));
    printPaths(findPaths({{1, 1}, {1, 1}}));
    printPaths(findPaths({{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}));
    printPaths(findPaths({{0, 1}, {1, 1}}));
    return 0;
}
