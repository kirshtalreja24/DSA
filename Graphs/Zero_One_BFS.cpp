/*
    0-1 BFS

    Shortest distances from a source in a graph whose edge weights are only 0 or 1,
    in O(V + E) instead of Dijkstra's O(E log V).

    Input:  n = 5, undirected edges (u, v, w) =
            (0,1,0) (0,2,1) (1,2,1) (1,3,1) (2,3,0) (3,4,1), src = 0
    Output: 0 0 1 1 2
*/

#include <iostream>
#include <vector>
#include <deque>
#include <climits>
using namespace std;

// A deque replaces the priority queue: a 0-edge neighbour goes to the front, a 1-edge neighbour to the back
vector<int> zeroOneBFS(int n, const vector<vector<int>>& edges, int src) {
    vector<vector<pair<int, int>>> adj(n);
    for (auto& e : edges) {
        adj[e[0]].push_back({e[1], e[2]});
        adj[e[1]].push_back({e[0], e[2]});
    }

    vector<int> dist(n, INT_MAX);
    deque<int> dq;
    dist[src] = 0;
    dq.push_back(src);

    while (!dq.empty()) {
        int node = dq.front();
        dq.pop_front();
        for (auto& edge : adj[node]) {
            int next = edge.first, w = edge.second;
            if (dist[node] + w < dist[next]) {
                dist[next] = dist[node] + w;
                if (w == 0) dq.push_front(next);
                else dq.push_back(next);
            }
        }
    }
    return dist;
}

int main() {
    vector<vector<int>> edges = {{0, 1, 0}, {0, 2, 1}, {1, 2, 1}, {1, 3, 1}, {2, 3, 0}, {3, 4, 1}};
    for (int d : zeroOneBFS(5, edges, 0)) cout << d << " ";
    cout << endl;
    return 0;
}
