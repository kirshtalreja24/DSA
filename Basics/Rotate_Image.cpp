/*
    Rotate Image (LeetCode 48)

    You are given an n x n 2D matrix representing an image. Rotate the image by
    90 degrees clockwise.

    You have to rotate the image in place, which means you modify the input
    matrix directly. Do not allocate another 2D matrix to do the rotation.
    After rotating, the first row becomes the last column, the second row
    becomes the second to last column, and so on.

    Constraints:
        n == matrix.length == matrix[i].length
        1 <= n <= 20
        -1000 <= matrix[i][j] <= 1000

    Input:  matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
    Output: [[7, 4, 1], [8, 5, 2], [9, 6, 3]]

    Input:  matrix = [[5, 1, 9, 11], [2, 4, 8, 10], [13, 3, 6, 7], [15, 14, 12, 16]]
    Output: [[15, 13, 2, 5], [14, 3, 4, 1], [12, 6, 8, 9], [16, 7, 10, 11]]

    Input:  matrix = [[1]]
    Output: [[1]]
    Explanation: a 1 x 1 matrix looks the same after any rotation.

    Input:  matrix = [[1, 2], [3, 4]]
    Output: [[3, 1], [4, 2]]

    Input:  matrix = [[-1, -2], [-3, -4]]
    Output: [[-3, -1], [-4, -2]]

    Input:  matrix = [[7, 7], [7, 7]]
    Output: [[7, 7], [7, 7]]
    Explanation: when all values are equal, the rotation does not change the matrix.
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

void print(const vector<vector<int>>& matrix) {
    cout << "[";
    for (int i = 0; i < (int)matrix.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (int j = 0; j < (int)matrix[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << matrix[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<vector<int>>> tests = {
        {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},
        {{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}},
        {{1}},
        {{1, 2}, {3, 4}},
        {{-1, -2}, {-3, -4}},
        {{7, 7}, {7, 7}}
    };

    for (auto& matrix : tests) {
        rotate(matrix);
        print(matrix);
    }
    return 0;
}
