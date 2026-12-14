/*
    Min Cost to Connect All Points (LeetCode 1584)

    You are given an array points representing integer coordinates of some
    points on a 2D plane, where points[i] = [x_i, y_i].

    The cost of connecting two points [x_i, y_i] and [x_j, y_j] is the
    Manhattan distance between them: |x_i - x_j| + |y_i - y_j|, where |val|
    denotes the absolute value of val.

    Return the minimum cost to make all points connected. All points are
    connected if there is exactly one simple path between any two points
    (this is the weight of a minimum spanning tree of the complete graph).

    Constraints:
        1 <= points.length <= 1000
        -10^6 <= x_i, y_i <= 10^6
        All pairs (x_i, y_i) are distinct.

    Input:  points = [[0, 0], [2, 2], [3, 10], [5, 2], [7, 0]]
    Output: 20
    Explanation: Connect 0-1 (4), 1-3 (3), 3-4 (4) and 1-2 (9): 4 + 3 + 4 + 9 = 20.

    Input:  points = [[3, 12], [-2, 5], [-4, 1]]
    Output: 18
    Explanation: Connect (3,12)-(-2,5) (12) and (-2,5)-(-4,1) (6).

    Input:  points = [[0, 0]]
    Output: 0
    Explanation: A single point needs no connections.

    Input:  points = [[0, 0], [1, 1]]
    Output: 2

    Input:  points = [[-1000000, -1000000], [1000000, 1000000]]
    Output: 4000000
    Explanation: The largest possible distance between two points.
*/

#include <iostream>
#include <vector>
#include <climits>
#include <cstdlib>
using namespace std;

// Prim's algorithm with an array instead of a heap, the better choice for a dense (complete) graph: O(n^2)
int minCostConnectPoints(const vector<vector<int>>& points) {
    int n = points.size();
    vector<int> minDist(n, INT_MAX);
    vector<bool> inTree(n, false);
    minDist[0] = 0;
    int total = 0;

    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!inTree[i] && (u == -1 || minDist[i] < minDist[u])) u = i;
        }

        inTree[u] = true;
        total += minDist[u];
        for (int v = 0; v < n; v++) {
            int cost = abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]);
            if (!inTree[v] && cost < minDist[v]) minDist[v] = cost;
        }
    }
    return total;
}

int main() {
    cout << minCostConnectPoints({{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}) << endl;
    cout << minCostConnectPoints({{3, 12}, {-2, 5}, {-4, 1}}) << endl;
    cout << minCostConnectPoints({{0, 0}}) << endl;
    cout << minCostConnectPoints({{0, 0}, {1, 1}}) << endl;
    cout << minCostConnectPoints({{-1000000, -1000000}, {1000000, 1000000}}) << endl;
    return 0;
}
