#include <iostream>
#include <vector>
#include <stack>
#include <set>
#include <queue>
#include <climits>
using namespace std;

// adj[u] holds pairs of (neighbour, weight)
typedef vector<vector<pair<int, int>>> WeightedGraph;

void addEdge(WeightedGraph& adj, int u, int v, int w, bool undirected) {
    adj[u].push_back({v, w});
    if (undirected) adj[v].push_back({u, w});
}

void topoSort(const WeightedGraph& adj, vector<bool>& visited, stack<int>& st, int node) {
    visited[node] = true;
    for (auto& edge : adj[node]) {
        if (!visited[edge.first]) {
            topoSort(adj, visited, st, edge.first);
        }
    }
    st.push(node);
}

// Shortest distances in a DAG by relaxing edges in topological order
vector<int> shortestPathDAG(const WeightedGraph& adj, int src) {
    int n = adj.size();
    vector<bool> visited(n, false);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) topoSort(adj, visited, st, i);
    }

    vector<int> dist(n, INT_MAX);
    dist[src] = 0;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        if (dist[u] == INT_MAX) continue;

        for (auto& edge : adj[u]) {
            if (dist[u] + edge.second < dist[edge.first]) {
                dist[edge.first] = dist[u] + edge.second;
            }
        }
    }
    return dist;
}

// Dijkstra with a set: an outdated (distance, node) entry is erased before inserting the better one
vector<int> dijkstraSet(const WeightedGraph& adj, int src) {
    vector<int> dist(adj.size(), INT_MAX);
    set<pair<int, int>> st;

    dist[src] = 0;
    st.insert({0, src});

    while (!st.empty()) {
        int d = st.begin()->first;
        int u = st.begin()->second;
        st.erase(st.begin());

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (d + w < dist[v]) {
                if (dist[v] != INT_MAX) st.erase({dist[v], v});
                dist[v] = d + w;
                st.insert({dist[v], v});
            }
        }
    }
    return dist;
}

// Dijkstra with a min priority queue: outdated entries stay in the queue and are skipped
vector<int> dijkstraPQ(const WeightedGraph& adj, int src) {
    vector<int> dist(adj.size(), INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// Bellman-Ford: relaxes all edges V-1 times, works with negative weights
// Returns false if a negative cycle exists (an edge can still be relaxed after V-1 rounds)
bool bellmanFord(int V, const vector<vector<int>>& edges, int src, vector<int>& dist) {
    dist.assign(V, INT_MAX);
    dist[src] = 0;

    for (int i = 0; i < V - 1; i++) {
        for (auto& e : edges) {
            int u = e[0], v = e[1], w = e[2];
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    for (auto& e : edges) {
        int u = e[0], v = e[1], w = e[2];
        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            return false;
        }
    }
    return true;
}

// Prim's algorithm: grows the MST one cheapest edge at a time, returns the MST edges
vector<vector<int>> primMST(const WeightedGraph& adj) {
    int V = adj.size();
    vector<int> key(V, INT_MAX);
    vector<bool> inMST(V, false);
    vector<int> parent(V, -1);
    key[0] = 0;

    for (int i = 0; i < V; i++) {
        int u = -1;
        for (int j = 0; j < V; j++) {
            if (!inMST[j] && (u == -1 || key[j] < key[u])) u = j;
        }
        inMST[u] = true;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
            }
        }
    }

    vector<vector<int>> mst;
    for (int v = 1; v < V; v++) {
        mst.push_back({parent[v], v, key[v]});
    }
    return mst;
}

void printDistances(const vector<int>& dist) {
    for (int d : dist) {
        if (d == INT_MAX) cout << "INF ";
        else cout << d << " ";
    }
    cout << endl;
}

int main() {
    WeightedGraph dag(6);
    addEdge(dag, 0, 1, 2, false);
    addEdge(dag, 0, 4, 1, false);
    addEdge(dag, 1, 2, 3, false);
    addEdge(dag, 4, 2, 2, false);
    addEdge(dag, 4, 5, 4, false);
    addEdge(dag, 2, 3, 6, false);
    addEdge(dag, 5, 3, 1, false);
    cout << "DAG shortest path from 0: ";
    printDistances(shortestPathDAG(dag, 0));

    WeightedGraph g(5);
    addEdge(g, 0, 1, 2, true);
    addEdge(g, 0, 3, 6, true);
    addEdge(g, 1, 3, 8, true);
    addEdge(g, 1, 2, 3, true);
    addEdge(g, 1, 4, 5, true);
    addEdge(g, 2, 4, 7, true);

    cout << "Dijkstra (set) from 0: ";
    printDistances(dijkstraSet(g, 0));
    cout << "Dijkstra (priority queue) from 0: ";
    printDistances(dijkstraPQ(g, 0));

    cout << "Prim's MST edges:\n";
    for (auto& e : primMST(g)) {
        cout << "  " << e[0] << " - " << e[1] << " : " << e[2] << endl;
    }

    vector<vector<int>> edges = {{3, 2, 6}, {5, 3, 1}, {0, 1, 5}, {1, 5, -3}, {1, 2, -2}, {3, 4, -2}, {2, 4, 3}};
    vector<int> dist;
    if (bellmanFord(6, edges, 0, dist)) {
        cout << "Bellman-Ford from 0: ";
        printDistances(dist);
    } else {
        cout << "Negative cycle present" << endl;
    }

    return 0;
}
