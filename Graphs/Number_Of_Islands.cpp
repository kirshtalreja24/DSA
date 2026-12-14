/*
    Number of Islands (LeetCode 200)

    In a grid of '1' (land) and '0' (water), return the number of islands. An
    island is land connected up, down, left or right.

    Input:  grid = 11110
                   11010
                   11000
                   00000
    Output: 1

    Input:  grid = 11000
                   11000
                   00100
                   00011
    Output: 3
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Sinks every land cell of the island, so it is not counted again
void sink(vector<string>& grid, int i, int j) {
    if (i < 0 || j < 0 || i >= (int)grid.size() || j >= (int)grid[0].size() || grid[i][j] != '1') return;

    grid[i][j] = '0';
    sink(grid, i + 1, j);
    sink(grid, i - 1, j);
    sink(grid, i, j + 1);
    sink(grid, i, j - 1);
}

// Each unvisited land cell starts a new island, then DFS removes the whole island: O(rows * cols)
int numIslands(vector<string> grid) {
    int count = 0;
    for (int i = 0; i < (int)grid.size(); i++) {
        for (int j = 0; j < (int)grid[0].size(); j++) {
            if (grid[i][j] == '1') {
                count++;
                sink(grid, i, j);
            }
        }
    }
    return count;
}

int main() {
    cout << numIslands({"11110", "11010", "11000", "00000"}) << endl;
    cout << numIslands({"11000", "11000", "00100", "00011"}) << endl;
    return 0;
}
