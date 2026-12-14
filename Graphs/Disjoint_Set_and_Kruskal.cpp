#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Disjoint Set Union with path compression, union by rank and union by size
class DisjointSet {
    vector<int> rank, parent, size;

public:
    // n + 1 slots so both 0-based and 1-based nodes work
    DisjointSet(int n) {
        rank.assign(n + 1, 0);
        size.assign(n + 1, 1);
        parent.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    // Returns the root of the node's set, flattening the path on the way
    int findParent(int node) {
        if (node == parent[node]) return node;
        return parent[node] = findParent(parent[node]);
    }

    // Attaches the root with the smaller rank under the other
    void unionByRank(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);
        if (pu == pv) return;

        if (rank[pu] < rank[pv]) {
            parent[pu] = pv;
        } else if (rank[pv] < rank[pu]) {
            parent[pv] = pu;
        } else {
            parent[pv] = pu;
            rank[pu]++;
        }
    }

    // Attaches the smaller set under the larger one
    void unionBySize(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);
        if (pu == pv) return;

        if (size[pu] < size[pv]) {
            parent[pu] = pv;
            size[pv] += size[pu];
        } else {
            parent[pv] = pu;
            size[pu] += size[pv];
        }
    }
};

// Kruskal's algorithm: takes edges by increasing weight, skipping those that form a cycle
// Each edge is {u, v, weight}
vector<vector<int>> kruskalMST(int n, vector<vector<int>> edges) {
    sort(edges.begin(), edges.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[2] < b[2];
    });

    DisjointSet ds(n);
    vector<vector<int>> mst;

    for (auto& e : edges) {
        if (ds.findParent(e[0]) != ds.findParent(e[1])) {
            mst.push_back(e);
            ds.unionByRank(e[0], e[1]);
        }
        if ((int)mst.size() == n - 1) break;
    }
    return mst;
}

int main() {
    int n = 6;
    vector<vector<int>> edges = {
        {1, 2, 2}, {1, 4, 1}, {1, 5, 4}, {4, 5, 9}, {4, 3, 5},
        {2, 4, 3}, {2, 3, 3}, {2, 6, 7}, {3, 6, 8}
    };

    int total = 0;
    cout << "Edges in the minimum spanning tree:\n";
    for (auto& e : kruskalMST(n, edges)) {
        cout << e[0] << " - " << e[1] << " : " << e[2] << endl;
        total += e[2];
    }
    cout << "Total weight: " << total << endl;

    DisjointSet ds(7);
    ds.unionBySize(1, 2);
    ds.unionBySize(2, 3);
    ds.unionBySize(4, 5);
    cout << "\n3 and 1 in same set? " << (ds.findParent(3) == ds.findParent(1) ? "Yes" : "No") << endl;
    cout << "3 and 5 in same set? " << (ds.findParent(3) == ds.findParent(5) ? "Yes" : "No") << endl;

    return 0;
}
