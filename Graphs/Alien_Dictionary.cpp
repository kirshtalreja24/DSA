/*
    Alien Dictionary (LeetCode 269 / GeeksforGeeks)

    There is a new alien language that uses the English lowercase letters, but
    the order of the letters in its alphabet is unknown to you.

    You are given a list of strings words from the alien language's dictionary.
    It is claimed that the strings in words are sorted lexicographically by the
    rules of this new language (a word comes before another if, at the first
    position where they differ, its letter comes earlier in the alphabet; if one
    word is a prefix of the other, the shorter word comes first).

    If this claim is wrong, and the given arrangement of words cannot match any
    order of letters, return "". Otherwise, return a string made of the unique
    letters that appear in words, sorted in increasing order by the new
    language's rules. If there are several valid orders, return any of them.
    (This program returns the order produced by Kahn's algorithm, where ties are
    broken by taking letters in normal a-z order first.)

    Constraints:
        1 <= words.length <= 100
        1 <= words[i].length <= 100
        words[i] consists of only lowercase English letters.

    Input:  words = ["wrt", "wrf", "er", "ett", "rftt"]
    Output: "wertf"

    Input:  words = ["z", "x"]
    Output: "zx"

    Input:  words = ["z", "x", "z"]
    Output: ""
    Explanation: z < x and x < z at the same time is impossible.

    Input:  words = ["abc", "ab"]
    Output: ""
    Explanation: "ab" is a prefix of "abc", so it must come first.

    Input:  words = ["z", "z"]
    Output: "z"

    Input:  words = ["ab", "adc"]
    Output: "abcd"
    Explanation: The only rule is b < d; a and c can go anywhere.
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
    cout << "\"" << alienOrder({"z", "x"}) << "\"" << endl;
    cout << "\"" << alienOrder({"z", "x", "z"}) << "\"" << endl;
    cout << "\"" << alienOrder({"abc", "ab"}) << "\"" << endl;
    cout << "\"" << alienOrder({"z", "z"}) << "\"" << endl;
    cout << "\"" << alienOrder({"ab", "adc"}) << "\"" << endl;
    return 0;
}
