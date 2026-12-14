/*
    Path With Minimum Effort (LeetCode 1631)

    You are a hiker preparing for an upcoming hike. You are given heights, a 2D
    array of size rows x columns, where heights[row][col] represents the height
    of cell (row, col). You are situated in the top-left cell, (0, 0), and you
    hope to travel to the bottom-right cell, (rows - 1, columns - 1)
    (0-indexed). You can move up, down, left, or right, and you wish to find a
    route that requires the minimum effort.

    A route's effort is the maximum absolute difference in heights between two
    consecutive cells of the route.

    Return the minimum effort required to travel from the top-left cell to the
    bottom-right cell.

    Constraints:
        rows == heights.length
        columns == heights[i].length
        1 <= rows, columns <= 100
        1 <= heights[i][j] <= 10^6

    Input:  heights = [[1, 2, 2], [3, 8, 2], [5, 3, 5]]
    Output: 2
    Explanation: The route 1 -> 3 -> 5 -> 3 -> 5 has a maximum difference of 2.
                 This is better than 1 -> 2 -> 2 -> 2 -> 5, whose maximum is 3.

    Input:  heights = [[1, 2, 3], [3, 8, 4], [5, 3, 5]]
    Output: 1
    Explanation: The route 1 -> 2 -> 3 -> 4 -> 5 has a maximum difference of 1.

    Input:  heights = [[1, 2, 1, 1, 1], [1, 2, 1, 2, 1], [1, 2, 1, 2, 1],
                       [1, 2, 1, 2, 1], [1, 1, 1, 2, 1]]
    Output: 0
    Explanation: A route through only 1s exists, so no step changes the height.

    Input:  heights = [[5]]
    Output: 0
    Explanation: The start is already the destination.

    Input:  heights = [[1, 10, 6, 7, 9, 10, 4, 9]]
    Output: 9
    Explanation: One row, so every step must be taken; the largest is 1 -> 10.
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
    cout << minimumEffortPath({{1, 2, 1, 1, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1},
                               {1, 2, 1, 2, 1}, {1, 1, 1, 2, 1}}) << endl;
    cout << minimumEffortPath({{5}}) << endl;
    cout << minimumEffortPath({{1, 10, 6, 7, 9, 10, 4, 9}}) << endl;
    return 0;
}
