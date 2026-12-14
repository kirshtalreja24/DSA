/*
    Clone Graph (LeetCode 133)

    Return a deep copy of a connected undirected graph. Each node has a value
    (1 to n) and a list of neighbours.

    Input:  adjList = [[2, 4], [1, 3], [2, 4], [1, 3]]
    Output: [[2, 4], [1, 3], [2, 4], [1, 3]]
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

int main() {
    vector<vector<int>> adjList = {{2, 4}, {1, 3}, {2, 4}, {1, 3}};
    int n = adjList.size();

    vector<Node*> original(n + 1);
    for (int i = 1; i <= n; i++) original[i] = new Node(i);
    for (int i = 1; i <= n; i++) {
        for (int v : adjList[i - 1]) original[i]->neighbors.push_back(original[v]);
    }

    vector<Node*> copy = collect(cloneGraph(original[1]), n);
    bool allNew = true;
    for (int i = 1; i <= n; i++) {
        cout << "[ ";
        for (Node* next : copy[i]->neighbors) cout << next->val << " ";
        cout << "] ";
        if (copy[i] == original[i]) allNew = false;
    }
    cout << endl;
    cout << "all nodes are new: " << (allNew ? "true" : "false") << endl;

    for (int i = 1; i <= n; i++) {
        delete original[i];
        delete copy[i];
    }
    return 0;
}
