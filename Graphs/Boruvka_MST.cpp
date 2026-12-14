/*
    Boruvka's Algorithm (Minimum Spanning Tree)

    Find a minimum spanning tree of a connected, undirected, weighted graph.
    (Prim's algorithm is in Shortest_Path_and_MST.cpp and Kruskal's algorithm in
    Disjoint_Set_and_Kruskal.cpp.)

    Input:  n = 4, edges (u, v, w) = (0,1,10) (0,2,6) (0,3,5) (1,3,15) (2,3,4)
    Output: MST weight = 19
            (edges 0-3, 0-1, 2-3)
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int findRoot(vector<int>& parent, int x) {
    return parent[x] == x ? x : parent[x] = findRoot(parent, parent[x]);
}

// Each round, every component picks its cheapest outgoing edge and all of them are added.
// The number of components at least halves each round, so there are O(log V) rounds: O(E log V)
int boruvkaMST(int n, const vector<vector<int>>& edges, vector<vector<int>>& mstEdges) {
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);

    int components = n, total = 0;
    while (components > 1) {
        vector<int> cheapest(n, -1);
        for (int i = 0; i < (int)edges.size(); i++) {
            int a = findRoot(parent, edges[i][0]);
            int b = findRoot(parent, edges[i][1]);
            if (a == b) continue;
            if (cheapest[a] == -1 || edges[i][2] < edges[cheapest[a]][2]) cheapest[a] = i;
            if (cheapest[b] == -1 || edges[i][2] < edges[cheapest[b]][2]) cheapest[b] = i;
        }

        bool merged = false;
        for (int c = 0; c < n; c++) {
            if (cheapest[c] == -1) continue;
            const vector<int>& e = edges[cheapest[c]];
            int a = findRoot(parent, e[0]);
            int b = findRoot(parent, e[1]);
            if (a == b) continue;

            parent[a] = b;
            total += e[2];
            mstEdges.push_back(e);
            components--;
            merged = true;
        }
        if (!merged) break;  // the graph is disconnected
    }
    return total;
}

int main() {
    vector<vector<int>> edges = {{0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}};
    vector<vector<int>> mstEdges;

    cout << "MST weight = " << boruvkaMST(4, edges, mstEdges) << endl;
    for (auto& e : mstEdges) {
        cout << "  " << e[0] << " - " << e[1] << " (" << e[2] << ")" << endl;
    }
    return 0;
}
