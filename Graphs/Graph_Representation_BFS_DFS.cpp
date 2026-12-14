#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Builds and prints an adjacency matrix for n nodes (1-based)
void adjacencyMatrix(int n, const vector<pair<int, int>>& edges, bool undirected) {
    vector<vector<int>> adj(n + 1, vector<int>(n + 1, 0));

    for (auto& e : edges) {
        adj[e.first][e.second] = 1;
        if (undirected) adj[e.second][e.first] = 1;
    }

    cout << "  ";
    for (int i = 1; i <= n; i++) cout << i << " ";
    cout << endl;

    for (int i = 1; i <= n; i++) {
        cout << i << " ";
        for (int j = 1; j <= n; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
}

void addEdge(vector<vector<int>>& adj, int u, int v, bool undirected) {
    adj[u].push_back(v);
    if (undirected) adj[v].push_back(u);
}

void printAdjList(const vector<vector<int>>& adj) {
    for (int i = 0; i < (int)adj.size(); i++) {
        cout << i << " -> ";
        for (int v : adj[i]) cout << v << " ";
        cout << endl;
    }
}

// Breadth first search from start, visiting neighbours level by level
void BFS(const vector<vector<int>>& adj, vector<bool>& visited, int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        cout << node << " ";

        for (int v : adj[node]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

// Depth first search from node, going as deep as possible first
void DFS(const vector<vector<int>>& adj, vector<bool>& visited, int node) {
    visited[node] = true;
    cout << node << " ";

    for (int v : adj[node]) {
        if (!visited[v]) {
            DFS(adj, visited, v);
        }
    }
}

int main() {
    cout << "Adjacency matrix:\n";
    adjacencyMatrix(4, {{1, 2}, {2, 3}, {3, 4}, {4, 1}}, true);

    int n = 6;
    vector<vector<int>> adj(n);
    addEdge(adj, 0, 1, true);
    addEdge(adj, 0, 2, true);
    addEdge(adj, 1, 3, true);
    addEdge(adj, 2, 4, true);
    addEdge(adj, 3, 4, true);

    cout << "\nAdjacency list:\n";
    printAdjList(adj);

    // Loop over all nodes so disconnected components are also visited
    vector<bool> visited(n, false);
    cout << "\nBFS: ";
    for (int i = 0; i < n; i++) {
        if (!visited[i]) BFS(adj, visited, i);
    }

    visited.assign(n, false);
    cout << "\nDFS: ";
    for (int i = 0; i < n; i++) {
        if (!visited[i]) DFS(adj, visited, i);
    }
    cout << endl;

    return 0;
}
