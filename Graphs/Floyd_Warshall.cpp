/*
    Floyd-Warshall Algorithm (All-Pairs Shortest Paths)

    You are given a weighted directed graph with n vertices numbered 0 to n - 1
    and a list of edges, where edges[i] = (u, v, w) is an edge from u to v with
    weight w. Weights may be negative.

    Find the shortest distance from every vertex i to every vertex j and print
    them as an n x n matrix, where row i, column j is the shortest distance
    from i to j. The distance from a vertex to itself is 0, and if j cannot be
    reached from i, print INF. After the matrix, print "Negative cycle: no".

    If the graph contains a negative cycle (a cycle whose total weight is less
    than 0), shortest distances are not defined, because going around the cycle
    again always makes a path shorter. In that case print only
    "Negative cycle: yes". After the algorithm runs, a negative cycle shows up
    as a negative value on the diagonal (dist[i][i] < 0).

    If there are several edges from u to v, only the cheapest one matters.

    Constraints:
        1 <= n <= 100
        0 <= edges.length <= n * n
        0 <= u, v < n
        -1000 <= w <= 1000

    Input:  n = 4, edges (u, v, w) =
            (0,1,3) (0,3,7) (1,0,8) (1,2,2) (2,0,5) (2,3,1) (3,0,2)
    Output:
            0 3 5 6
            5 0 2 3
            3 6 0 1
            2 5 7 0
            Negative cycle: no

    Input:  n = 3, edges (u, v, w) = (0,1,4) (0,2,5) (1,2,-3)
    Output:
            0 4 1
            INF 0 -3
            INF INF 0
            Negative cycle: no
    Explanation: 0 -> 1 -> 2 costs 4 - 3 = 1, cheaper than the direct edge 5.

    Input:  n = 3, edges (u, v, w) = (0,1,1) (1,2,-1) (2,1,-1)
    Output:
            Negative cycle: yes
    Explanation: 1 -> 2 -> 1 has total weight -2.

    Input:  n = 1, edges = none
    Output:
            0
            Negative cycle: no

    Input:  n = 3, edges (u, v, w) = (0,1,2)
    Output:
            0 2 INF
            INF 0 INF
            INF INF 0
            Negative cycle: no
    Explanation: Vertex 2 has no edges, so nothing reaches it and it reaches nothing.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int INF = 1e9;

// Tries every node k as an intermediate stop: dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]). O(V^3)
vector<vector<int>> floydWarshall(int n, const vector<vector<int>>& edges) {
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dist[i][i] = 0;
    for (auto& e : edges) dist[e[0]][e[1]] = min(dist[e[0]][e[1]], e[2]);

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    return dist;
}

bool hasNegativeCycle(const vector<vector<int>>& dist) {
    for (int i = 0; i < (int)dist.size(); i++) {
        if (dist[i][i] < 0) return true;
    }
    return false;
}

void runExample(int n, const vector<vector<int>>& edges) {
    vector<vector<int>> dist = floydWarshall(n, edges);
    if (hasNegativeCycle(dist)) {
        cout << "Negative cycle: yes" << endl;
        return;
    }
    for (auto& row : dist) {
        for (int j = 0; j < n; j++) {
            if (j > 0) cout << " ";
            if (row[j] == INF) cout << "INF";
            else cout << row[j];
        }
        cout << endl;
    }
    cout << "Negative cycle: no" << endl;
}

int main() {
    runExample(4, {{0, 1, 3}, {0, 3, 7}, {1, 0, 8}, {1, 2, 2}, {2, 0, 5}, {2, 3, 1}, {3, 0, 2}});
    runExample(3, {{0, 1, 4}, {0, 2, 5}, {1, 2, -3}});
    runExample(3, {{0, 1, 1}, {1, 2, -1}, {2, 1, -1}});
    runExample(1, {});
    runExample(3, {{0, 1, 2}});
    return 0;
}
