/*
    M-Coloring Problem (GeeksforGeeks)

    You are given an undirected graph with V vertices and E edges, given as a list
    of edges, along with an integer m. Determine whether it is possible to color
    the graph using at most m different colors so that no two adjacent vertices
    share the same color. Coloring the graph means assigning a color to every
    vertex. Return true if this is possible, otherwise return false.

    The vertices are numbered from 0 (0-based indexing).

    When a coloring exists, this program also prints the first valid coloring it
    finds, using colors numbered 1 to m.

    Constraints:
        1 <= V <= 10
        1 <= E <= V * (V - 1) / 2
        0 <= edges[i][0], edges[i][1] < V
        1 <= m <= V

    Input:  V = 4, m = 3
            edges = (0,1), (1,2), (2,3), (3,0), (0,2)
    Output: true
            Colors: 1 2 3 2

    Input:  same graph, m = 2
    Output: false
    Explanation: Vertices 0, 1 and 2 form a triangle, which needs 3 colors.

    Input:  V = 3, m = 3
            edges = (0,1), (1,2), (2,0)
    Output: true
            Colors: 1 2 3

    Input:  V = 2, m = 1
            edges = (0,1)
    Output: false

    Input:  V = 4, m = 3
            edges = (0,1), (0,2), (0,3), (1,2), (1,3), (2,3)
    Output: false
    Explanation: Every pair of vertices is connected, so 4 colors are needed.

    Input:  V = 5, m = 2
            edges = (0,1), (1,2), (2,3), (3,4)
    Output: true
            Colors: 1 2 1 2 1
*/

#include <iostream>
#include <vector>
using namespace std;

bool canColor(int node, int color, const vector<vector<int>>& adj, const vector<int>& colors) {
    for (int v : adj[node]) {
        if (colors[v] == color) return false;
    }
    return true;
}

// Assigns a color to each node in order, undoing the choice if the rest cannot be colored
bool solve(int node, int m, const vector<vector<int>>& adj, vector<int>& colors) {
    if (node == (int)adj.size()) return true;

    for (int c = 1; c <= m; c++) {
        if (canColor(node, c, adj, colors)) {
            colors[node] = c;
            if (solve(node + 1, m, adj, colors)) return true;
            colors[node] = 0;
        }
    }
    return false;
}

// Builds the graph, runs the check and prints the result and the coloring if one exists
void runExample(int n, int m, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    vector<int> colors(n, 0);
    bool possible = solve(0, m, adj, colors);
    cout << possible << endl;
    if (possible) {
        cout << "Colors:";
        for (int c : colors) cout << " " << c;
        cout << endl;
    }
}

int main() {
    cout << boolalpha;

    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}};
    runExample(4, 3, edges);
    runExample(4, 2, edges);
    runExample(3, 3, {{0, 1}, {1, 2}, {2, 0}});
    runExample(2, 1, {{0, 1}});
    runExample(4, 3, {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}});
    runExample(5, 2, {{0, 1}, {1, 2}, {2, 3}, {3, 4}});
    return 0;
}
