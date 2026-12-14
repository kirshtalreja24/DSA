/*
    0-1 BFS (Shortest Path in a Binary Weight Graph)

    You are given an undirected graph with n vertices numbered 0 to n - 1 and a
    list of edges, where edges[i] = (u, v, w) is an edge between u and v whose
    weight w is either 0 or 1. You are also given a source vertex src.

    Find the shortest distance from src to every vertex, where the distance of
    a path is the sum of the weights of its edges. Print the n distances in
    vertex order (vertex 0 first). The distance of src to itself is 0; if a
    vertex cannot be reached from src, print -1 for it.

    Because every weight is 0 or 1, a deque can replace Dijkstra's priority
    queue, which gives O(V + E) instead of O(E log V).

    Constraints:
        1 <= n <= 10^5
        0 <= edges.length <= 10^5
        0 <= u, v, src < n
        w is 0 or 1

    Input:  n = 5, undirected edges (u, v, w) =
            (0,1,0) (0,2,1) (1,2,1) (1,3,1) (2,3,0) (3,4,1), src = 0
    Output: 0 0 1 1 2

    Input:  n = 4, undirected edges (u, v, w) = (0,1,1) (1,2,0), src = 0
    Output: 0 1 1 -1
    Explanation: Vertex 3 has no edges, so it cannot be reached.

    Input:  n = 1, edges = none, src = 0
    Output: 0

    Input:  n = 4, undirected edges (u, v, w) = (0,1,1) (0,2,0) (2,3,0) (3,1,0), src = 0
    Output: 0 0 0 0
    Explanation: 0 -> 2 -> 3 -> 1 uses three 0-edges and beats the direct 1-edge.

    Input:  n = 5, undirected edges (u, v, w) =
            (0,1,1) (1,2,1) (2,3,0) (3,4,1) (0,4,0), src = 2
    Output: 1 1 0 0 1
    Explanation: Vertex 0 is reached by 2 -> 3 -> 4 -> 0 with cost 0 + 1 + 0 = 1.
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

void runExample(int n, const vector<vector<int>>& edges, int src) {
    vector<int> dist = zeroOneBFS(n, edges, src);
    for (int i = 0; i < n; i++) cout << (i > 0 ? " " : "") << (dist[i] == INT_MAX ? -1 : dist[i]);
    cout << endl;
}

int main() {
    runExample(5, {{0, 1, 0}, {0, 2, 1}, {1, 2, 1}, {1, 3, 1}, {2, 3, 0}, {3, 4, 1}}, 0);
    runExample(4, {{0, 1, 1}, {1, 2, 0}}, 0);
    runExample(1, {}, 0);
    runExample(4, {{0, 1, 1}, {0, 2, 0}, {2, 3, 0}, {3, 1, 0}}, 0);
    runExample(5, {{0, 1, 1}, {1, 2, 1}, {2, 3, 0}, {3, 4, 1}, {0, 4, 0}}, 2);
    return 0;
}
