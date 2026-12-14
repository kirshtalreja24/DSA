/*
    M-Coloring Problem (GeeksforGeeks)

    Given an undirected graph and m colors, check whether the vertices can be
    colored so that no two adjacent vertices share the same color.

    Input:  n = 4, m = 3
            edges = (0,1), (1,2), (2,3), (3,0), (0,2)
    Output: true
            Colors: 1 2 3 2

    Input:  same graph, m = 2
    Output: false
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

int main() {
    int n = 4;
    vector<vector<int>> adj(n);
    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}};
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    cout << boolalpha;

    vector<int> colors(n, 0);
    bool possible = solve(0, 3, adj, colors);
    cout << possible << endl;
    if (possible) {
        cout << "Colors: ";
        for (int c : colors) cout << c << " ";
        cout << endl;
    }

    vector<int> colors2(n, 0);
    cout << solve(0, 2, adj, colors2) << endl;
    return 0;
}
