/*
    Word Break (LeetCode 139)

    Given a string s and a dictionary of strings wordDict, return true if s can
    be segmented into a space-separated sequence of one or more dictionary
    words, otherwise false.

    Note that the same word in the dictionary may be reused multiple times in
    the segmentation.

    Constraints:
        1 <= s.length <= 300
        1 <= wordDict.length <= 1000
        1 <= wordDict[i].length <= 20
        s and wordDict[i] consist of only lowercase English letters.
        All the strings of wordDict are unique.

    Input:  s = "leetcode", wordDict = ["leet", "code"]
    Output: true
    Explanation: "leetcode" can be segmented as "leet code".

    Input:  s = "applepenapple", wordDict = ["apple", "pen"]
    Output: true
    Explanation: "apple pen apple"; the word "apple" is reused.

    Input:  s = "catsandog", wordDict = ["cats", "dog", "sand", "and", "cat"]
    Output: false
    Explanation: "cats and" or "cat sand" always leaves "og", which is not a word.

    Input:  s = "a", wordDict = ["b"]
    Output: false

    Input:  s = "aaaaaaa", wordDict = ["aaaa", "aaa"]
    Output: true
    Explanation: "aaa aaaa" (3 + 4 = 7).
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
    cout << wordBreak("applepenapple", {"apple", "pen"}) << endl;
    cout << wordBreak("catsandog", {"cats", "dog", "sand", "and", "cat"}) << endl;
    cout << wordBreak("a", {"b"}) << endl;
    cout << wordBreak("aaaaaaa", {"aaaa", "aaa"}) << endl;
    return 0;
}
