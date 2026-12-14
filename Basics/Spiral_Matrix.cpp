/*
    Spiral Matrix (LeetCode 54)

    Return all elements of an m x n matrix in spiral order (clockwise from the
    top-left corner).

    Input:  matrix = [[1, 2, 3],
                      [4, 5, 6],
                      [7, 8, 9]]
    Output: [1, 2, 3, 6, 9, 8, 7, 4, 5]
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
    vector<vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

    for (int x : spiralOrder(matrix)) cout << x << " ";
    cout << endl;
    return 0;
}
