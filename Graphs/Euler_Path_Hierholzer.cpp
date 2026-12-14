/*
    Eulerian Path / Circuit in a Directed Graph (Hierholzer's Algorithm)

    You are given a directed graph with n vertices numbered 0 to n - 1 and a
    list of m directed edges, where edges[i] = (u, v) is an edge from u to v.
    The same edge (u, v) may appear more than once; each copy is a separate edge.

    An Eulerian path is a walk that uses every edge exactly once (vertices may
    be visited many times). An Eulerian circuit is an Eulerian path that starts
    and ends at the same vertex. Find an Eulerian path and print its vertices in
    order, or print "No Eulerian path" if none exists.

    A directed graph has an Eulerian path if and only if:
        - at most one vertex has out - in = 1 (the path must start there),
        - at most one vertex has in - out = 1 (the path must end there),
        - every other vertex has in == out, and
        - all edges belong to one connected part of the graph (vertices with no
          edges do not matter).
    If every vertex has in == out, the path is a circuit and it may start at
    any vertex with edges; the program starts it at the tail of the first edge.
    Out of several valid paths, the program prints the one Hierholzer's
    algorithm builds when it follows each vertex's edges in input order.

    Constraints:
        1 <= n <= 10^5
        0 <= m <= 10^5
        0 <= u, v < n

    Input:  n = 5, directed edges = 0->1, 1->2, 2->0, 1->3, 3->4, 4->1
    Output: 0 1 3 4 1 2 0
    Explanation: Every vertex has in == out, so this is a circuit.

    Input:  n = 4, directed edges = 0->1, 1->2, 2->0, 0->3
    Output: 0 1 2 0 3
    Explanation: 0 has out - in = 1 (start), 3 has in - out = 1 (end).

    Input:  n = 3, directed edges = 0->1, 0->2
    Output: No Eulerian path
    Explanation: Vertex 0 has out - in = 2.

    Input:  n = 4, directed edges = 0->1, 1->0, 2->3, 3->2
    Output: No Eulerian path
    Explanation: The degrees are balanced, but the edges form two separate cycles.

    Input:  n = 1, directed edges = none
    Output: 0
    Explanation: With no edges, the path is just the single vertex.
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

void runExample(int n, const vector<pair<int, int>>& edges) {
    vector<int> path = eulerPath(n, edges);
    if (path.empty()) {
        cout << "No Eulerian path" << endl;
        return;
    }
    for (int i = 0; i < (int)path.size(); i++) cout << (i > 0 ? " " : "") << path[i];
    cout << endl;
}

int main() {
    runExample(5, {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 1}});
    runExample(4, {{0, 1}, {1, 2}, {2, 0}, {0, 3}});
    runExample(3, {{0, 1}, {0, 2}});
    runExample(4, {{0, 1}, {1, 0}, {2, 3}, {3, 2}});
    runExample(1, {});
    return 0;
}
