/*
    Is Graph Bipartite? (LeetCode 785)

    A graph is bipartite if its nodes can be split into two groups so that every
    edge connects nodes from different groups (2-colorable, no odd cycle).
    graph[u] lists the neighbours of u.

    Input:  graph = [[1, 2, 3], [0, 2], [0, 1, 3], [0, 2]]
    Output: false

    Input:  graph = [[1, 3], [0, 2], [1, 3], [0, 2]]
    Output: true
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// BFS coloring: every neighbour must get the opposite color of its node
bool isBipartiteBFS(const vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> color(n, -1);

    for (int start = 0; start < n; start++) {
        if (color[start] != -1) continue;

        queue<int> q;
        q.push(start);
        color[start] = 0;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            for (int next : graph[node]) {
                if (color[next] == -1) {
                    color[next] = 1 - color[node];
                    q.push(next);
                } else if (color[next] == color[node]) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool dfsColor(const vector<vector<int>>& graph, vector<int>& color, int node, int c) {
    color[node] = c;
    for (int next : graph[node]) {
        if (color[next] == -1) {
            if (!dfsColor(graph, color, next, 1 - c)) return false;
        } else if (color[next] == c) {
            return false;
        }
    }
    return true;
}

// Same coloring idea with DFS
bool isBipartiteDFS(const vector<vector<int>>& graph) {
    vector<int> color(graph.size(), -1);
    for (int i = 0; i < (int)graph.size(); i++) {
        if (color[i] == -1 && !dfsColor(graph, color, i, 0)) return false;
    }
    return true;
}

int main() {
    vector<vector<int>> a = {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}};
    vector<vector<int>> b = {{1, 3}, {0, 2}, {1, 3}, {0, 2}};

    cout << boolalpha;
    cout << isBipartiteBFS(a) << " (DFS: " << isBipartiteDFS(a) << ")" << endl;
    cout << isBipartiteBFS(b) << " (DFS: " << isBipartiteDFS(b) << ")" << endl;
    return 0;
}
