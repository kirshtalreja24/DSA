/*
    Rotate Image (LeetCode 48)

    Rotate an n x n matrix by 90 degrees clockwise, in place.

    Input:  matrix = [[1, 2, 3],
                      [4, 5, 6],
                      [7, 8, 9]]
    Output: [[7, 4, 1],
             [8, 5, 2],
             [9, 6, 3]]
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Transpose the matrix, then reverse each row: O(n^2), O(1) space
void rotate(vector<vector<int>>& matrix) {
    int n = matrix.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    for (auto& row : matrix) {
        reverse(row.begin(), row.end());
    }
}

int main() {
    vector<vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate(matrix);

    for (auto& row : matrix) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    return 0;
}
