/*
    Boruvka's Algorithm (Minimum Spanning Tree)

    You are given an undirected, weighted graph with n vertices numbered 0 to
    n - 1 and a list of edges, where edges[i] = (u, v, w) is an edge between u
    and v with weight w. A spanning tree is a set of n - 1 edges that connects
    all n vertices without forming a cycle. A minimum spanning tree (MST) is a
    spanning tree whose total edge weight is as small as possible.

    Find the total weight of a minimum spanning tree and print the edges it
    uses (in the order Boruvka's algorithm adds them). If the graph is not
    connected, no spanning tree exists: report that the graph is disconnected.
    If several MSTs exist (equal weights), the weight is the same for all of
    them; the program prints the one it finds by always taking, among equal
    weights, the edge that comes first in the input.

    Boruvka's algorithm works in rounds: in each round every component picks
    the cheapest edge that leaves it, and all those edges are added at once.
    (Prim's algorithm is in Shortest_Path_and_MST.cpp and Kruskal's algorithm in
    Disjoint_Set_and_Kruskal.cpp.)

    Constraints:
        1 <= n <= 10^4
        0 <= edges.length <= 10^5
        0 <= u, v < n, u != v
        1 <= w <= 10^4

    Input:  n = 4, edges (u, v, w) = (0,1,10) (0,2,6) (0,3,5) (1,3,15) (2,3,4)
    Output: MST weight = 19
              0 - 3 (5)
              0 - 1 (10)
              2 - 3 (4)

    Input:  n = 1, edges = none
    Output: MST weight = 0
    Explanation: A single vertex is already a spanning tree with no edges.

    Input:  n = 4, edges (u, v, w) = (0,1,1) (2,3,2)
    Output: Graph is disconnected, no MST
    Explanation: Nothing connects {0, 1} to {2, 3}.

    Input:  n = 3, edges (u, v, w) = (0,1,1) (1,2,1) (0,2,1)
    Output: MST weight = 2
              0 - 1 (1)
              1 - 2 (1)
    Explanation: All weights are equal, so any two edges form an MST.

    Input:  n = 6, edges (u, v, w) =
            (0,1,1) (2,3,1) (4,5,1) (1,2,5) (3,4,6) (0,5,7) (1,4,8)
    Output: MST weight = 14
              0 - 1 (1)
              2 - 3 (1)
              4 - 5 (1)
              1 - 2 (5)
              3 - 4 (6)
    Explanation: Round 1 joins {0,1}, {2,3}, {4,5}; round 2 adds 1-2 and 3-4.
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int findRoot(vector<int>& parent, int x) {
    return parent[x] == x ? x : parent[x] = findRoot(parent, parent[x]);
}

// Each round, every component picks its cheapest outgoing edge and all of them are added.
// The number of components at least halves each round, so there are O(log V) rounds: O(E log V).
// Returns -1 if the graph is disconnected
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
        if (!merged) break;
    }
    return components == 1 ? total : -1;
}

void runExample(int n, const vector<vector<int>>& edges) {
    vector<vector<int>> mstEdges;
    int total = boruvkaMST(n, edges, mstEdges);
    if (total == -1) {
        cout << "Graph is disconnected, no MST" << endl;
        return;
    }
    cout << "MST weight = " << total << endl;
    for (auto& e : mstEdges) {
        cout << "  " << e[0] << " - " << e[1] << " (" << e[2] << ")" << endl;
    }
}

int main() {
    runExample(4, {{0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}});
    runExample(1, {});
    runExample(4, {{0, 1, 1}, {2, 3, 2}});
    runExample(3, {{0, 1, 1}, {1, 2, 1}, {0, 2, 1}});
    runExample(6, {{0, 1, 1}, {2, 3, 1}, {4, 5, 1}, {1, 2, 5}, {3, 4, 6}, {0, 5, 7}, {1, 4, 8}});
    return 0;
}
