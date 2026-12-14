/*
    Kth Smallest Element in a Sorted Matrix (LeetCode 378)

    Each row and each column of the n x n matrix is sorted in ascending order.
    Return the kth smallest element.

    Input:  matrix = [[1, 5, 9], [10, 11, 13], [12, 13, 15]], k = 8
    Output: 13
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
    return 0;
}
