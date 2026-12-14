/*
    Number of Islands (LeetCode 200)

    Given an m x n 2D binary grid grid which represents a map of '1's (land) and
    '0's (water), return the number of islands.

    An island is surrounded by water and is formed by connecting adjacent lands
    horizontally or vertically (not diagonally). You may assume all four edges
    of the grid are surrounded by water.

    Constraints:
        m == grid.length
        n == grid[i].length
        1 <= m, n <= 300
        grid[i][j] is '0' or '1'.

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

    Input:  grid = 000
                   000
    Output: 0
    Explanation: The grid is all water.

    Input:  grid = 1
    Output: 1

    Input:  grid = 101
                   010
                   101
    Output: 5
    Explanation: The cells touch only diagonally, so each one is its own island.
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
    cout << numIslands({"000", "000"}) << endl;
    cout << numIslands({"1"}) << endl;
    cout << numIslands({"101", "010", "101"}) << endl;
    return 0;
}
