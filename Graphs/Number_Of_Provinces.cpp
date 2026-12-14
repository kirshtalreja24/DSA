/*
    Number of Provinces (LeetCode 547)

    There are n cities. Some of them are connected, while some are not. If city
    a is connected directly with city b, and city b is connected directly with
    city c, then city a is connected indirectly with city c.

    A province is a group of directly or indirectly connected cities and no
    other cities outside of the group.

    You are given an n x n matrix isConnected where isConnected[i][j] = 1 if
    the i-th city and the j-th city are directly connected, and
    isConnected[i][j] = 0 otherwise.

    Return the total number of provinces.

    Constraints:
        1 <= n <= 200
        n == isConnected.length
        n == isConnected[i].length
        isConnected[i][j] is 1 or 0.
        isConnected[i][i] == 1
        isConnected[i][j] == isConnected[j][i]

    Input:  isConnected = [[1, 1, 0], [1, 1, 0], [0, 0, 1]]
    Output: 2
    Explanation: Provinces {0, 1} and {2}.

    Input:  isConnected = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
    Output: 3
    Explanation: No two cities are connected.

    Input:  isConnected = [[1]]
    Output: 1

    Input:  isConnected = [[1, 1, 0, 0], [1, 1, 1, 0], [0, 1, 1, 0], [0, 0, 0, 1]]
    Output: 2
    Explanation: 0 and 2 are connected indirectly through 1; city 3 is alone.

    Input:  isConnected = [[1, 1, 1], [1, 1, 1], [1, 1, 1]]
    Output: 1
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

void dfs(const vector<vector<int>>& isConnected, vector<bool>& visited, int city) {
    visited[city] = true;
    for (int next = 0; next < (int)isConnected.size(); next++) {
        if (isConnected[city][next] && !visited[next]) dfs(isConnected, visited, next);
    }
}

// DFS: every unvisited city starts a new province
int provincesDFS(const vector<vector<int>>& isConnected) {
    int n = isConnected.size(), count = 0;
    vector<bool> visited(n, false);
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            dfs(isConnected, visited, i);
        }
    }
    return count;
}

int findRoot(vector<int>& parent, int x) {
    return parent[x] == x ? x : parent[x] = findRoot(parent, parent[x]);
}

// Disjoint set: start with n provinces; each union of two different sets removes one
int provincesDSU(const vector<vector<int>>& isConnected) {
    int n = isConnected.size(), count = n;
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (!isConnected[i][j]) continue;
            int a = findRoot(parent, i), b = findRoot(parent, j);
            if (a != b) {
                parent[a] = b;
                count--;
            }
        }
    }
    return count;
}

int main() {
    vector<vector<vector<int>>> examples = {
        {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}},
        {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}},
        {{1}},
        {{1, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 1}},
        {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}
    };

    for (auto& isConnected : examples) {
        int dfsCount = provincesDFS(isConnected);
        if (dfsCount == provincesDSU(isConnected)) cout << dfsCount << endl;
        else cout << "DFS and DSU disagree" << endl;
    }
    return 0;
}
