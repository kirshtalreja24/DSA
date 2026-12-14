#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

// Undirected graph, BFS: a visited neighbour that is not the parent means a cycle
bool hasCycleUndirectedBFS(const vector<vector<int>>& adj, vector<bool>& visited, int src) {
    queue<pair<int, int>> q;
    q.push({src, -1});
    visited[src] = true;

    while (!q.empty()) {
        int node = q.front().first;
        int parent = q.front().second;
        q.pop();

        for (int v : adj[node]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push({v, node});
            } else if (v != parent) {
                return true;
            }
        }
    }
    return false;
}

// Undirected graph, DFS: same idea as BFS but recursive
bool hasCycleUndirectedDFS(const vector<vector<int>>& adj, vector<bool>& visited, int node, int parent) {
    visited[node] = true;

    for (int v : adj[node]) {
        if (!visited[v]) {
            if (hasCycleUndirectedDFS(adj, visited, v, node)) return true;
        } else if (v != parent) {
            return true;
        }
    }
    return false;
}

// Directed graph, DFS: reaching a node still on the current path means a cycle
bool hasCycleDirectedDFS(const vector<vector<int>>& adj, vector<bool>& visited, vector<bool>& onPath, int node) {
    visited[node] = true;
    onPath[node] = true;

    for (int v : adj[node]) {
        if (!visited[v]) {
            if (hasCycleDirectedDFS(adj, visited, onPath, v)) return true;
        } else if (onPath[v]) {
            return true;
        }
    }

    onPath[node] = false;
    return false;
}

// Pushes a node after all its descendants, so the stack holds the topological order
void topoSortDFS(const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st, int node) {
    visited[node] = true;
    for (int v : adj[node]) {
        if (!visited[v]) {
            topoSortDFS(adj, visited, st, v);
        }
    }
    st.push(node);
}

// Kahn's algorithm: repeatedly removes nodes with in-degree 0
vector<int> topoSortKahn(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) indegree[v]++;
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) q.push(i);
    }

    vector<int> order;
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        order.push_back(node);

        for (int v : adj[node]) {
            if (--indegree[v] == 0) q.push(v);
        }
    }
    return order;
}

// A directed graph has a cycle if Kahn's algorithm cannot order every node
bool hasCycleDirectedKahn(const vector<vector<int>>& adj) {
    return topoSortKahn(adj).size() != adj.size();
}

// Shortest path in an unweighted graph using BFS and a parent array
vector<int> shortestPathUnweighted(const vector<vector<int>>& adj, int src, int dst) {
    int n = adj.size();
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    queue<int> q;
    q.push(src);
    visited[src] = true;

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        for (int v : adj[node]) {
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = node;
                q.push(v);
            }
        }
    }

    if (!visited[dst]) return {};

    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());
    return path;
}

void printVector(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {
    int n = 9;
    vector<vector<int>> undirected(n);
    vector<pair<int, int>> edges = {{0, 2}, {0, 3}, {0, 4}, {2, 5}, {5, 8}, {3, 8}, {4, 6}, {6, 7}, {7, 8}};
    for (auto& e : edges) {
        undirected[e.first].push_back(e.second);
        undirected[e.second].push_back(e.first);
    }

    vector<bool> visited(n, false);
    cout << "Undirected cycle (BFS): " << (hasCycleUndirectedBFS(undirected, visited, 0) ? "Yes" : "No") << endl;

    visited.assign(n, false);
    cout << "Undirected cycle (DFS): " << (hasCycleUndirectedDFS(undirected, visited, 0, -1) ? "Yes" : "No") << endl;

    cout << "Shortest path 3 -> 6: ";
    printVector(shortestPathUnweighted(undirected, 3, 6));

    int m = 6;
    vector<vector<int>> dag(m);
    dag[5] = {2, 0};
    dag[4] = {0, 1};
    dag[2] = {3};
    dag[3] = {1};

    visited.assign(m, false);
    vector<bool> onPath(m, false);
    bool cycle = false;
    for (int i = 0; i < m && !cycle; i++) {
        if (!visited[i]) cycle = hasCycleDirectedDFS(dag, visited, onPath, i);
    }
    cout << "\nDirected cycle (DFS): " << (cycle ? "Yes" : "No") << endl;
    cout << "Directed cycle (Kahn): " << (hasCycleDirectedKahn(dag) ? "Yes" : "No") << endl;

    visited.assign(m, false);
    stack<int> st;
    for (int i = 0; i < m; i++) {
        if (!visited[i]) topoSortDFS(dag, visited, st, i);
    }
    cout << "Topological sort (DFS): ";
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;

    cout << "Topological sort (Kahn): ";
    printVector(topoSortKahn(dag));

    return 0;
}
