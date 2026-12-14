/*
    Redundant Connection (LeetCode 684)

    In this problem, a tree is an undirected graph that is connected and has no
    cycles.

    You are given a graph that started as a tree with n nodes labeled from 1 to
    n, with one additional edge added. The added edge has two different
    vertices chosen from 1 to n, and was not an edge that already existed. The
    graph is represented as an array edges of length n where
    edges[i] = [a_i, b_i] indicates that there is an edge between nodes a_i and
    b_i in the graph.

    Return an edge that can be removed so that the resulting graph is a tree of
    n nodes. If there are multiple answers, return the answer that occurs last
    in the input.

    Constraints:
        n == edges.length
        3 <= n <= 1000
        edges[i].length == 2
        1 <= a_i < b_i <= edges.length
        a_i != b_i
        There are no repeated edges.
        The given graph is connected.

    Input:  edges = [[1, 2], [1, 3], [2, 3]]
    Output: [2, 3]

    Input:  edges = [[1, 2], [2, 3], [3, 4], [1, 4], [1, 5]]
    Output: [1, 4]
    Explanation: The cycle is 1-2-3-4-1; [1, 4] is its last edge in the input.

    Input:  edges = [[3, 4], [1, 2], [2, 4], [3, 5], [2, 5]]
    Output: [2, 5]
    Explanation: The cycle is 2-4-3-5-2, and [2, 5] comes last.

    Input:  edges = [[1, 4], [3, 4], [1, 3], [1, 2], [4, 5]]
    Output: [1, 3]
    Explanation: The cycle 1-4-3-1 closes early; the later edges are not on it.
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
    vector<vector<vector<int>>> examples = {
        {{1, 2}, {1, 3}, {2, 3}},
        {{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}},
        {{3, 4}, {1, 2}, {2, 4}, {3, 5}, {2, 5}},
        {{1, 4}, {3, 4}, {1, 3}, {1, 2}, {4, 5}}
    };

    for (auto& edges : examples) {
        vector<int> e = findRedundantConnection(edges);
        cout << "[" << e[0] << ", " << e[1] << "]" << endl;
    }
    return 0;
}
