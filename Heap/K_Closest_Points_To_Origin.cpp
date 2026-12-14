/*
    K Closest Points to Origin (LeetCode 973)

    Given an array of points where points[i] = [xi, yi] represents a point on the
    X-Y plane and an integer k, return the k closest points to the origin (0, 0).

    The distance between two points on the X-Y plane is the Euclidean distance,
    sqrt((x1 - x2)^2 + (y1 - y2)^2).

    You may return the answer in any order. The answer is guaranteed to be unique
    (except for the order that it is in). This program prints the kept points from
    the farthest to the closest.

    Constraints:
    - 1 <= k <= points.length <= 10^4
    - -10^4 <= xi, yi <= 10^4

    Input:  points = [[3, 3], [5, -1], [-2, 4]], k = 2
    Output: [[-2, 4], [3, 3]]
    Explanation: the squared distances are 18, 26 and 20, so [3, 3] and [-2, 4] are kept.

    Input:  points = [[1, 3], [-2, 2]], k = 1
    Output: [[-2, 2]]
    Explanation: [1, 3] is at sqrt(10) and [-2, 2] is at sqrt(8), so [-2, 2] is closer.

    Input:  points = [[1, 1], [2, 2], [3, 3]], k = 3
    Output: [[3, 3], [2, 2], [1, 1]]

    Input:  points = [[-5, -5], [0, 0], [-1, -1], [4, -4]], k = 2
    Output: [[-1, -1], [0, 0]]

    Input:  points = [[10000, -10000]], k = 1
    Output: [[10000, -10000]]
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

void print(const vector<vector<int>>& points) {
    cout << "[";
    for (int i = 0; i < (int)points.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[" << points[i][0] << ", " << points[i][1] << "]";
    }
    cout << "]" << endl;
}

int main() {
    print(kClosest({{3, 3}, {5, -1}, {-2, 4}}, 2));
    print(kClosest({{1, 3}, {-2, 2}}, 1));
    print(kClosest({{1, 1}, {2, 2}, {3, 3}}, 3));
    print(kClosest({{-5, -5}, {0, 0}, {-1, -1}, {4, -4}}, 2));
    print(kClosest({{10000, -10000}}, 1));
    return 0;
}
