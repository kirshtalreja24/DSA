#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

vector<vector<int>> buildUndirected(int V, const vector<vector<int>>& edges) {
    vector<vector<int>> adj(V);
    for (auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    return adj;
}

// tin = time a node is first visited, low = lowest tin reachable without using the parent edge
void dfsBridges(int node, int parent, const vector<vector<int>>& adj, vector<bool>& visited,
                vector<int>& tin, vector<int>& low, vector<vector<int>>& bridges, int& timer) {
    visited[node] = true;
    tin[node] = low[node] = timer++;

    for (int v : adj[node]) {
        if (v == parent) continue;

        if (!visited[v]) {
            dfsBridges(v, node, adj, visited, tin, low, bridges, timer);
            low[node] = min(low[node], low[v]);

            // v cannot reach node or above without this edge, so it is a bridge
            if (low[v] > tin[node]) {
                bridges.push_back({node, v});
            }
        } else {
            low[node] = min(low[node], tin[v]);
        }
    }
}

// Tarjan's algorithm for bridges
vector<vector<int>> findBridges(int V, const vector<vector<int>>& edges) {
    vector<vector<int>> adj = buildUndirected(V, edges);
    vector<bool> visited(V, false);
    vector<int> tin(V), low(V);
    vector<vector<int>> bridges;
    int timer = 0;

    for (int i = 0; i < V; i++) {
        if (!visited[i]) dfsBridges(i, -1, adj, visited, tin, low, bridges, timer);
    }
    return bridges;
}

void dfsArticulation(int node, int parent, const vector<vector<int>>& adj, vector<bool>& visited,
                     vector<int>& tin, vector<int>& low, vector<bool>& isArticulation, int& timer) {
    visited[node] = true;
    tin[node] = low[node] = timer++;
    int children = 0;

    for (int v : adj[node]) {
        if (v == parent) continue;

        if (!visited[v]) {
            dfsArticulation(v, node, adj, visited, tin, low, isArticulation, timer);
            low[node] = min(low[node], low[v]);

            if (low[v] >= tin[node] && parent != -1) {
                isArticulation[node] = true;
            }
            children++;
        } else {
            low[node] = min(low[node], tin[v]);
        }
    }

    // The DFS root is an articulation point only if it has more than one child
    if (parent == -1 && children > 1) {
        isArticulation[node] = true;
    }
}

// Returns the nodes whose removal disconnects the graph
vector<int> findArticulationPoints(int V, const vector<vector<int>>& edges) {
    vector<vector<int>> adj = buildUndirected(V, edges);
    vector<bool> visited(V, false), isArticulation(V, false);
    vector<int> tin(V), low(V);
    int timer = 0;

    for (int i = 0; i < V; i++) {
        if (!visited[i]) dfsArticulation(i, -1, adj, visited, tin, low, isArticulation, timer);
    }

    vector<int> points;
    for (int i = 0; i < V; i++) {
        if (isArticulation[i]) points.push_back(i);
    }
    return points;
}

void dfsFinishOrder(int node, vector<bool>& visited, const vector<vector<int>>& adj, stack<int>& st) {
    visited[node] = true;
    for (int v : adj[node]) {
        if (!visited[v]) dfsFinishOrder(v, visited, adj, st);
    }
    st.push(node);
}

void dfsCollect(int node, vector<bool>& visited, const vector<vector<int>>& adj, vector<int>& component) {
    visited[node] = true;
    component.push_back(node);
    for (int v : adj[node]) {
        if (!visited[v]) dfsCollect(v, visited, adj, component);
    }
}

// Kosaraju's algorithm: DFS for finish order, reverse the graph, DFS again in that order
vector<vector<int>> kosarajuSCC(int V, const vector<vector<int>>& edges) {
    vector<vector<int>> adj(V), reversed(V);
    for (auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        reversed[e[1]].push_back(e[0]);
    }

    vector<bool> visited(V, false);
    stack<int> st;
    for (int i = 0; i < V; i++) {
        if (!visited[i]) dfsFinishOrder(i, visited, adj, st);
    }

    visited.assign(V, false);
    vector<vector<int>> components;
    while (!st.empty()) {
        int node = st.top();
        st.pop();
        if (!visited[node]) {
            vector<int> component;
            dfsCollect(node, visited, reversed, component);
            components.push_back(component);
        }
    }
    return components;
}

int main() {
    int V = 7;
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {0, 3}, {2, 3}, {2, 4}, {2, 5}, {4, 6}, {5, 6}};

    cout << "Bridges:\n";
    for (auto& b : findBridges(V, edges)) {
        cout << "  " << b[0] << " --- " << b[1] << endl;
    }

    cout << "Articulation points: ";
    for (int p : findArticulationPoints(V, edges)) cout << p << " ";
    cout << endl;

    vector<vector<int>> directed = {{0, 2}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 7}, {4, 5}, {5, 6}, {6, 4}, {6, 7}};
    vector<vector<int>> scc = kosarajuSCC(8, directed);
    cout << "\nStrongly connected components: " << scc.size() << endl;
    for (auto& component : scc) {
        cout << "  ";
        for (int node : component) cout << node << " ";
        cout << endl;
    }

    return 0;
}
