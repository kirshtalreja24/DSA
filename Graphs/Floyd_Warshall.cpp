/*
    Floyd-Warshall Algorithm (All-Pairs Shortest Paths)

    Given a weighted directed graph, find the shortest distance between every pair
    of nodes. Works with negative edges; a negative value on the diagonal means a
    negative cycle.

    Input:  n = 4, edges (u, v, w) =
            (0,1,3) (0,3,7) (1,0,8) (1,2,2) (2,0,5) (2,3,1) (3,0,2)
    Output:
            0 3 5 6
            5 0 2 3
            3 6 0 1
            2 5 7 0
            Negative cycle: no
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

int main() {
    vector<vector<int>> edges = {{0, 1, 3}, {0, 3, 7}, {1, 0, 8}, {1, 2, 2}, {2, 0, 5}, {2, 3, 1}, {3, 0, 2}};
    vector<vector<int>> dist = floydWarshall(4, edges);

    for (auto& row : dist) {
        for (int d : row) {
            if (d == INF) cout << "INF ";
            else cout << d << " ";
        }
        cout << endl;
    }
    cout << "Negative cycle: " << (hasNegativeCycle(dist) ? "yes" : "no") << endl;
    return 0;
}
