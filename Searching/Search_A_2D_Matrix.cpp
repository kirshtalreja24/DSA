/*
    Search a 2D Matrix (LeetCode 74)

    Each row of the m x n matrix is sorted, and the first number of each row is
    greater than the last number of the previous row. Return true if target is in
    the matrix, in O(log(m * n)).

    Input:  matrix = [[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]], target = 3
    Output: true

    Input:  same matrix, target = 13
    Output: false
*/

#include <iostream>
#include <vector>
using namespace std;

// Treats the matrix as one sorted array of length m * n; index k is at row k / n, column k % n
bool searchMatrix(const vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int low = 0, high = m * n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int value = matrix[mid / n][mid % n];

        if (value == target) return true;
        if (value < target) low = mid + 1;
        else high = mid - 1;
    }
    return false;
}

int main() {
    vector<vector<int>> matrix = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};

    cout << boolalpha;
    cout << searchMatrix(matrix, 3) << endl;
    cout << searchMatrix(matrix, 13) << endl;
    return 0;
}
