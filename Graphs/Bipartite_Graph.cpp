/*
    Is Graph Bipartite? (LeetCode 785)

    There is an undirected graph with n nodes, where each node is numbered
    between 0 and n - 1. You are given a 2D array graph, where graph[u] is an
    array of nodes that node u is adjacent to. More formally, for each v in
    graph[u], there is an undirected edge between node u and node v. The graph
    has the following properties:
        - There are no self-edges (graph[u] does not contain u).
        - There are no parallel edges (graph[u] does not contain duplicate values).
        - If v is in graph[u], then u is in graph[v] (the graph is undirected).
        - The graph may not be connected, meaning there may be two nodes u and v
          such that there is no path between them.

    A graph is bipartite if the nodes can be partitioned into two independent
    sets A and B such that every edge in the graph connects a node in set A and
    a node in set B. In other words, the nodes can be colored with two colors so
    that no edge joins two nodes of the same color (the graph has no odd cycle).

    Return true if and only if the graph is bipartite.

    Constraints:
        graph.length == n
        1 <= n <= 100
        0 <= graph[u].length < n
        0 <= graph[u][i] <= n - 1
        graph[u] does not contain u.
        All the values of graph[u] are unique.
        If graph[u] contains v, then graph[v] contains u.

    Input:  graph = [[1, 2, 3], [0, 2], [0, 1, 3], [0, 2]]
    Output: false
    Explanation: 0, 1, 2 form a triangle (an odd cycle).

    Input:  graph = [[1, 3], [0, 2], [1, 3], [0, 2]]
    Output: true
    Explanation: The two sets are {0, 2} and {1, 3}.

    Input:  graph = [[]]
    Output: true
    Explanation: A single node with no edges.

    Input:  graph = [[1], [0], [3, 4], [2, 4], [2, 3]]
    Output: false
    Explanation: The first component is fine, but 2, 3, 4 form a triangle.

    Input:  graph = [[1], [0], [3], [2], []]
    Output: true
    Explanation: Three components (0-1, 2-3 and node 4), none with an odd cycle.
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
    vector<vector<vector<int>>> graphs = {
        {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}},
        {{1, 3}, {0, 2}, {1, 3}, {0, 2}},
        {{}},
        {{1}, {0}, {3, 4}, {2, 4}, {2, 3}},
        {{1}, {0}, {3}, {2}, {}}
    };

    cout << boolalpha;
    for (auto& g : graphs) {
        bool bfs = isBipartiteBFS(g);
        if (bfs == isBipartiteDFS(g)) cout << bfs << endl;
        else cout << "BFS and DFS disagree" << endl;
    }
    return 0;
}
