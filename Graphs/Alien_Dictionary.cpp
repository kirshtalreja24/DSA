/*
    Alien Dictionary (LeetCode 269 / GeeksforGeeks)

    The words are sorted in the order of an unknown alphabet. Return the order of
    the letters in that alphabet, or "" if the order is invalid.

    Input:  words = ["wrt", "wrf", "er", "ett", "rftt"]
    Output: "wertf"
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
using namespace std;

// The first differing letter of two neighbouring words gives an edge (earlier -> later).
// A topological sort (Kahn) of those letters gives the alphabet; a cycle makes it invalid
string alienOrder(const vector<string>& words) {
    vector<vector<int>> adj(26);
    vector<int> indegree(26, 0);
    vector<bool> present(26, false);
    for (const string& w : words) {
        for (char c : w) present[c - 'a'] = true;
    }

    for (int i = 0; i + 1 < (int)words.size(); i++) {
        const string& a = words[i];
        const string& b = words[i + 1];
        int len = min(a.size(), b.size());
        int j = 0;
        while (j < len && a[j] == b[j]) j++;

        if (j == len) {
            if (a.size() > b.size()) return "";  // "abc" before "ab" is impossible
            continue;
        }
        adj[a[j] - 'a'].push_back(b[j] - 'a');
        indegree[b[j] - 'a']++;
    }

    queue<int> q;
    int letters = 0;
    for (int c = 0; c < 26; c++) {
        if (!present[c]) continue;
        letters++;
        if (indegree[c] == 0) q.push(c);
    }

    string order;
    while (!q.empty()) {
        int c = q.front();
        q.pop();
        order += (char)('a' + c);
        for (int next : adj[c]) {
            if (--indegree[next] == 0) q.push(next);
        }
    }
    return (int)order.size() == letters ? order : "";
}

int main() {
    cout << "\"" << alienOrder({"wrt", "wrf", "er", "ett", "rftt"}) << "\"" << endl;
    return 0;
}
