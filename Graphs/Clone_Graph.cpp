/*
    Clone Graph (LeetCode 133)

    Given a reference of a node in a connected undirected graph, return a deep
    copy (clone) of the graph. Each node in the graph contains a value (int)
    and a list (vector<Node*>) of its neighbors.

        struct Node {
            int val;
            vector<Node*> neighbors;
        };

    Test case format: for simplicity, each node's value is the same as the
    node's index (1-indexed). For example, the first node has val == 1, the
    second node has val == 2, and so on. The graph is represented in the test
    case using an adjacency list: adjList[i] is the list of neighbors of node
    i + 1. The given node is always the first node (val = 1), and you must
    return the copy of the given node as a reference to the cloned graph.

    A deep copy means every node of the result is a new node; no node of the
    original graph may be reused.

    Constraints:
        The number of nodes in the graph is in the range [0, 100].
        1 <= Node.val <= 100
        Node.val is unique for each node.
        There are no repeated edges and no self-loops in the graph.
        The graph is connected and all nodes can be visited starting from the
        given node.

    Input:  adjList = [[2, 4], [1, 3], [2, 4], [1, 3]]
    Output: [[2, 4], [1, 3], [2, 4], [1, 3]]
    Explanation: 4 nodes in a square: 1-2, 2-3, 3-4, 4-1.

    Input:  adjList = [[]]
    Output: [[]]
    Explanation: One node with no neighbors.

    Input:  adjList = []
    Output: []
    Explanation: An empty graph (the given node is null).

    Input:  adjList = [[2], [1]]
    Output: [[2], [1]]

    Input:  adjList = [[2, 3], [1, 3], [1, 2]]
    Output: [[2, 3], [1, 3], [1, 2]]
    Explanation: A triangle, so the copy must handle the cycle.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

struct Node {
    int val;
    vector<Node*> neighbors;
    Node(int x) : val(x) {}
};

// The map from original to copy doubles as the visited set, so cycles are handled: O(V + E)
Node* cloneNode(Node* node, unordered_map<Node*, Node*>& copies) {
    if (copies.count(node)) return copies[node];

    Node* copy = new Node(node->val);
    copies[node] = copy;
    for (Node* next : node->neighbors) {
        copy->neighbors.push_back(cloneNode(next, copies));
    }
    return copy;
}

Node* cloneGraph(Node* node) {
    if (node == nullptr) return nullptr;
    unordered_map<Node*, Node*> copies;
    return cloneNode(node, copies);
}

// Collects every node reachable from start, indexed by value
vector<Node*> collect(Node* start, int n) {
    vector<Node*> nodes(n + 1, nullptr);
    vector<Node*> pending = {start};
    while (!pending.empty()) {
        Node* node = pending.back();
        pending.pop_back();
        if (nodes[node->val]) continue;
        nodes[node->val] = node;
        for (Node* next : node->neighbors) pending.push_back(next);
    }
    return nodes;
}

// Builds the graph, clones it and prints the copy; any reused original node is reported
void runExample(const vector<vector<int>>& adjList) {
    int n = adjList.size();
    vector<Node*> original(n + 1, nullptr);
    for (int i = 1; i <= n; i++) original[i] = new Node(i);
    for (int i = 1; i <= n; i++) {
        for (int v : adjList[i - 1]) original[i]->neighbors.push_back(original[v]);
    }

    Node* cloned = cloneGraph(n > 0 ? original[1] : nullptr);
    vector<Node*> copy = cloned ? collect(cloned, n) : vector<Node*>(n + 1, nullptr);
    bool allNew = true;
    cout << "[";
    for (int i = 1; i <= n; i++) {
        cout << (i > 1 ? ", [" : "[");
        for (int k = 0; k < (int)copy[i]->neighbors.size(); k++) {
            cout << (k > 0 ? ", " : "") << copy[i]->neighbors[k]->val;
        }
        cout << "]";
        if (copy[i] == original[i]) allNew = false;
    }
    cout << "]";
    if (!allNew) cout << " (not a deep copy)";
    cout << endl;

    for (int i = 1; i <= n; i++) {
        delete original[i];
        delete copy[i];
    }
}

int main() {
    runExample({{2, 4}, {1, 3}, {2, 4}, {1, 3}});
    runExample({{}});
    runExample({});
    runExample({{2}, {1}});
    runExample({{2, 3}, {1, 3}, {1, 2}});
    return 0;
}
