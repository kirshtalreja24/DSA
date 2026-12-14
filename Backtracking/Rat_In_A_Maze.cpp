/*
    Rat in a Maze (GeeksforGeeks)

    A rat starts at (0, 0) in an n x n maze and must reach (n-1, n-1). A cell with
    1 is open and 0 is blocked. The rat can move Down (D), Left (L), Right (R) and
    Up (U), and cannot visit a cell twice. Return all paths in lexicographic order.

    Input:  maze = [[1, 0, 0, 0],
                    [1, 1, 0, 1],
                    [1, 1, 0, 0],
                    [0, 1, 1, 1]]
    Output: ["DDRDRR", "DRDDRR"]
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

int main() {
    vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    for (const string& p : findPaths(maze)) cout << p << " ";
    cout << endl;
    return 0;
}
