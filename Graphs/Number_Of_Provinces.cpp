/*
    Number of Provinces (LeetCode 547)

    isConnected[i][j] = 1 if cities i and j are directly connected. A province is
    a group of cities connected directly or indirectly. Return the number of
    provinces (connected components).

    Input:  isConnected = [[1, 1, 0], [1, 1, 0], [0, 0, 1]]
    Output: 2

    Input:  isConnected = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
    Output: 3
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
    vector<vector<int>> a = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}};
    vector<vector<int>> b = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};

    cout << provincesDFS(a) << " (DSU: " << provincesDSU(a) << ")" << endl;
    cout << provincesDFS(b) << " (DSU: " << provincesDSU(b) << ")" << endl;
    return 0;
}
