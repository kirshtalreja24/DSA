/*
    Path With Minimum Effort (LeetCode 1631)

    Travel from the top-left to the bottom-right cell of heights, moving up, down,
    left or right. The effort of a route is the largest absolute height difference
    between two consecutive cells. Return the minimum effort.

    Input:  heights = [[1, 2, 2], [3, 8, 2], [5, 3, 5]]
    Output: 2

    Input:  heights = [[1, 2, 3], [3, 8, 4], [5, 3, 5]]
    Output: 1
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
#include <cstdlib>
#include <algorithm>
#include <functional>
using namespace std;

// Dijkstra where the cost of a path is its largest step instead of the sum of its steps
int minimumEffortPath(const vector<vector<int>>& heights) {
    int rows = heights.size(), cols = heights[0].size();
    vector<vector<int>> effort(rows, vector<int>(cols, INT_MAX));
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
    effort[0][0] = 0;
    pq.push(make_tuple(0, 0, 0));

    int di[] = {1, -1, 0, 0};
    int dj[] = {0, 0, 1, -1};
    while (!pq.empty()) {
        int e, i, j;
        tie(e, i, j) = pq.top();
        pq.pop();
        if (i == rows - 1 && j == cols - 1) return e;
        if (e > effort[i][j]) continue;

        for (int d = 0; d < 4; d++) {
            int ni = i + di[d], nj = j + dj[d];
            if (ni < 0 || nj < 0 || ni >= rows || nj >= cols) continue;

            int next = max(e, abs(heights[ni][nj] - heights[i][j]));
            if (next < effort[ni][nj]) {
                effort[ni][nj] = next;
                pq.push(make_tuple(next, ni, nj));
            }
        }
    }
    return 0;
}

int main() {
    cout << minimumEffortPath({{1, 2, 2}, {3, 8, 2}, {5, 3, 5}}) << endl;
    cout << minimumEffortPath({{1, 2, 3}, {3, 8, 4}, {5, 3, 5}}) << endl;
    return 0;
}
