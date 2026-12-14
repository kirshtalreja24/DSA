/*
    Min Cost to Connect All Points (LeetCode 1584)

    The cost to connect two points is their Manhattan distance
    |x1 - x2| + |y1 - y2|. Return the minimum cost to connect all points
    (the weight of a minimum spanning tree of the complete graph).

    Input:  points = [[0, 0], [2, 2], [3, 10], [5, 2], [7, 0]]
    Output: 20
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
    return 0;
}
