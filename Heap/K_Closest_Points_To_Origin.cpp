/*
    K Closest Points to Origin (LeetCode 973)

    Return the k points closest to the origin (0, 0) by Euclidean distance.
    The answer can be in any order.

    Input:  points = [[3, 3], [5, -1], [-2, 4]], k = 2
    Output: [[-2, 4], [3, 3]]
*/

#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

// A max-heap of size k on squared distance; a closer point replaces the farthest one kept: O(n log k)
vector<vector<int>> kClosest(const vector<vector<int>>& points, int k) {
    priority_queue<pair<int, int>> maxHeap;

    for (int i = 0; i < (int)points.size(); i++) {
        int dist = points[i][0] * points[i][0] + points[i][1] * points[i][1];
        maxHeap.push({dist, i});
        if ((int)maxHeap.size() > k) maxHeap.pop();
    }

    vector<vector<int>> result;
    while (!maxHeap.empty()) {
        result.push_back(points[maxHeap.top().second]);
        maxHeap.pop();
    }
    return result;
}

int main() {
    for (auto& p : kClosest({{3, 3}, {5, -1}, {-2, 4}}, 2)) {
        cout << "[" << p[0] << ", " << p[1] << "] ";
    }
    cout << endl;
    return 0;
}
