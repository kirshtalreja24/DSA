/*
    Search a 2D Matrix (LeetCode 74)

    You are given an m x n integer matrix with the following two properties:
    - each row is sorted in non-decreasing order,
    - the first integer of each row is greater than the last integer of the
      previous row.

    Given an integer target, return true if target is in the matrix or false
    otherwise.

    You must write a solution in O(log(m * n)) time complexity.

    Constraints:
    m == matrix.length
    n == matrix[i].length
    1 <= m, n <= 100
    -10^4 <= matrix[i][j], target <= 10^4

    Input:  matrix = [[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]], target = 3
    Output: true

    Input:  same matrix, target = 13
    Output: false

    Input:  same matrix, target = 60
    Output: true
    Explanation: the target is the last element.

    Input:  same matrix, target = 0
    Output: false
    Explanation: the target is smaller than every element.

    Input:  matrix = [[1]], target = 1
    Output: true

    Input:  matrix = [[1, 3]], target = 3
    Output: true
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
    cout << searchMatrix(matrix, 60) << endl;
    cout << searchMatrix(matrix, 0) << endl;
    cout << searchMatrix({{1}}, 1) << endl;
    cout << searchMatrix({{1, 3}}, 3) << endl;
    return 0;
}
