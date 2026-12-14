/*
    Spiral Matrix (LeetCode 54)

    Given an m x n matrix, return all elements of the matrix in spiral order.

    Spiral order starts at the top-left corner and goes clockwise: right along
    the top row, down the right column, left along the bottom row, up the left
    column, and then repeats on the remaining inner part of the matrix until
    every element has been visited exactly once. The matrix does not have to be
    square.

    Constraints:
        m == matrix.length
        n == matrix[i].length
        1 <= m, n <= 10
        -100 <= matrix[i][j] <= 100

    Input:  matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
    Output: [1, 2, 3, 6, 9, 8, 7, 4, 5]

    Input:  matrix = [[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]]
    Output: [1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7]

    Input:  matrix = [[7]]
    Output: [7]

    Input:  matrix = [[1, 2, 3]]
    Output: [1, 2, 3]
    Explanation: a single row is read left to right.

    Input:  matrix = [[1], [2], [3]]
    Output: [1, 2, 3]
    Explanation: a single column is read top to bottom.

    Input:  matrix = [[-1, -2], [-3, -4], [-5, -6]]
    Output: [-1, -2, -4, -6, -5, -3]
*/

#include <iostream>
#include <vector>
using namespace std;

// Walks the outer layer (top, right, bottom, left) and shrinks the boundaries: O(m * n)
vector<int> spiralOrder(const vector<vector<int>>& matrix) {
    vector<int> result;
    if (matrix.empty()) return result;

    int top = 0, bottom = matrix.size() - 1;
    int left = 0, right = matrix[0].size() - 1;

    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) result.push_back(matrix[top][j]);
        top++;

        for (int i = top; i <= bottom; i++) result.push_back(matrix[i][right]);
        right--;

        if (top <= bottom) {
            for (int j = right; j >= left; j--) result.push_back(matrix[bottom][j]);
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top; i--) result.push_back(matrix[i][left]);
            left++;
        }
    }
    return result;
}

int main() {
    vector<vector<vector<int>>> tests = {
        {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},
        {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}},
        {{7}},
        {{1, 2, 3}},
        {{1}, {2}, {3}},
        {{-1, -2}, {-3, -4}, {-5, -6}}
    };

    for (auto& matrix : tests) {
        vector<int> order = spiralOrder(matrix);
        cout << "[";
        for (int i = 0; i < (int)order.size(); i++) {
            if (i > 0) cout << ", ";
            cout << order[i];
        }
        cout << "]" << endl;
    }
    return 0;
}
