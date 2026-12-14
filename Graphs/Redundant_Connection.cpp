/*
    Redundant Connection (LeetCode 684)

    A tree with n nodes (1 to n) had one extra edge added. Return the edge that
    can be removed so the graph becomes a tree again. If there are several
    answers, return the one that appears last in the input.

    Input:  edges = [[1, 2], [1, 3], [2, 3]]
    Output: [2, 3]

    Input:  edges = [[1, 2], [2, 3], [3, 4], [1, 4], [1, 5]]
    Output: [1, 4]
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int findRoot(vector<int>& parent, int x) {
    return parent[x] == x ? x : parent[x] = findRoot(parent, parent[x]);
}

// Union the endpoints of each edge; the first edge whose endpoints are already connected closes a cycle
vector<int> findRedundantConnection(const vector<vector<int>>& edges) {
    vector<int> parent(edges.size() + 1);
    iota(parent.begin(), parent.end(), 0);

    for (auto& e : edges) {
        int a = findRoot(parent, e[0]), b = findRoot(parent, e[1]);
        if (a == b) return e;
        parent[a] = b;
    }
    return {};
}

int main() {
    vector<int> a = findRedundantConnection({{1, 2}, {1, 3}, {2, 3}});
    vector<int> b = findRedundantConnection({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}});

    cout << "[" << a[0] << ", " << a[1] << "]" << endl;
    cout << "[" << b[0] << ", " << b[1] << "]" << endl;
    return 0;
}
