/*
    Kth Smallest Element in a Sorted Matrix (LeetCode 378)

    Given an n x n matrix where each of the rows and columns is sorted in
    ascending order, return the kth smallest element in the matrix.

    Note that it is the kth smallest element in the sorted order, not the kth
    distinct element. You must find a solution with a memory complexity better
    than O(n^2).

    Constraints:
    - n == matrix.length == matrix[i].length
    - 1 <= n <= 300
    - -10^9 <= matrix[i][j] <= 10^9
    - All the rows and columns of matrix are guaranteed to be sorted in
      non-decreasing order.
    - 1 <= k <= n^2

    Input:  matrix = [[1, 5, 9], [10, 11, 13], [12, 13, 15]], k = 8
    Output: 13
    Explanation: the elements in order are [1, 5, 9, 10, 11, 12, 13, 13, 15] and the 8th is 13.

    Input:  matrix = [[-5]], k = 1
    Output: -5

    Input:  matrix = [[1, 2], [1, 3]], k = 2
    Output: 1
    Explanation: the elements in order are [1, 1, 2, 3]; duplicates count separately.

    Input:  matrix = [[1, 2], [1, 3]], k = 4
    Output: 3

    Input:  matrix = [[-10, -5, 0], [-8, -3, 2], [-1, 4, 9]], k = 5
    Output: -1
    Explanation: the elements in order are [-10, -8, -5, -3, -1, 0, 2, 4, 9].
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <functional>
using namespace std;

// Like merging n sorted rows: the min-heap holds the next candidate from each row.
// Pop k - 1 times; the top is then the kth smallest: O(k log n)
int kthSmallest(const vector<vector<int>>& matrix, int k) {
    int n = matrix.size();
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> minHeap;
    for (int r = 0; r < n; r++) minHeap.push(make_tuple(matrix[r][0], r, 0));

    for (int i = 0; i < k - 1; i++) {
        int r = get<1>(minHeap.top());
        int c = get<2>(minHeap.top());
        minHeap.pop();
        if (c + 1 < n) minHeap.push(make_tuple(matrix[r][c + 1], r, c + 1));
    }
    return get<0>(minHeap.top());
}

int main() {
    cout << kthSmallest({{1, 5, 9}, {10, 11, 13}, {12, 13, 15}}, 8) << endl;
    cout << kthSmallest({{-5}}, 1) << endl;
    cout << kthSmallest({{1, 2}, {1, 3}}, 2) << endl;
    cout << kthSmallest({{1, 2}, {1, 3}}, 4) << endl;
    cout << kthSmallest({{-10, -5, 0}, {-8, -3, 2}, {-1, 4, 9}}, 5) << endl;
    return 0;
}
