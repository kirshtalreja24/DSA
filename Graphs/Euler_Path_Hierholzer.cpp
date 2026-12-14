/*
    Eulerian Path / Circuit (Hierholzer's Algorithm)

    An Eulerian path uses every edge exactly once. In a directed graph it exists
    when at most one node has out - in = 1 (the start), at most one has
    in - out = 1 (the end), every other node has in == out, and all edges are
    connected. If every node has in == out, the path is a circuit.

    Input:  n = 5, directed edges = 0->1, 1->2, 2->0, 1->3, 3->4, 4->1
    Output: 0 1 3 4 1 2 0
*/

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

// Walks unused edges until stuck, then backtracks; a node joins the path when it gets stuck,
// so the path is built in reverse: O(V + E). Returns an empty path if none exists
vector<int> eulerPath(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n);
    vector<int> in(n, 0), out(n, 0);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        out[e.first]++;
        in[e.second]++;
    }

    int start = edges.empty() ? 0 : edges[0].first;
    int startCount = 0, endCount = 0;
    for (int i = 0; i < n; i++) {
        if (out[i] - in[i] == 1) {
            start = i;
            startCount++;
        } else if (in[i] - out[i] == 1) {
            endCount++;
        } else if (in[i] != out[i]) {
            return {};
        }
    }
    if (startCount > 1 || endCount > 1) return {};

    vector<int> nextEdge(n, 0), path;
    stack<int> st;
    st.push(start);
    while (!st.empty()) {
        int node = st.top();
        if (nextEdge[node] < (int)adj[node].size()) {
            st.push(adj[node][nextEdge[node]++]);
        } else {
            path.push_back(node);
            st.pop();
        }
    }

    // Some edges were never reached, so the edges are not connected
    if (path.size() != edges.size() + 1) return {};
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 1}};
    for (int node : eulerPath(5, edges)) cout << node << " ";
    cout << endl;
    return 0;
}
