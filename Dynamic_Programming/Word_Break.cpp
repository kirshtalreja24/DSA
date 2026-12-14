/*
    Word Break (LeetCode 139)

    Return true if s can be split into a sequence of one or more dictionary words.
    A word can be used more than once.

    Input:  s = "leetcode", wordDict = ["leet", "code"]
    Output: true

    Input:  s = "catsandog", wordDict = ["cats", "dog", "sand", "and", "cat"]
    Output: false
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

// dp[i] = true if the first i characters can be split; try every last word s[j..i): O(n^2)
bool wordBreak(const string& s, const vector<string>& wordDict) {
    unordered_set<string> words(wordDict.begin(), wordDict.end());
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i && !dp[i]; j++) {
            if (dp[j] && words.count(s.substr(j, i - j))) dp[i] = true;
        }
    }
    return dp[n];
}

int main() {
    cout << boolalpha;
    cout << wordBreak("leetcode", {"leet", "code"}) << endl;
    cout << wordBreak("catsandog", {"cats", "dog", "sand", "and", "cat"}) << endl;
    return 0;
}
