/*
    Longest Common Subsequence (LeetCode 1143) and Longest Common Substring (GeeksforGeeks)

    LCS: given two strings text1 and text2, return the length of their longest
    common subsequence. If there is no common subsequence, return 0. This
    program also prints one such subsequence.

    A subsequence of a string is a new string generated from the original
    string by deleting some characters (possibly none) without changing the
    relative order of the remaining characters. For example, "ace" is a
    subsequence of "abcde". A common subsequence of two strings is a
    subsequence that is common to both strings.

    Constraints:
        1 <= text1.length, text2.length <= 1000
        text1 and text2 consist of only lowercase English characters.

        Input:  text1 = "abcde", text2 = "ace"
        Output: 3, "ace"

        Input:  text1 = "abc", text2 = "abc"
        Output: 3, "abc"

        Input:  text1 = "abc", text2 = "def"
        Output: 0, ""
        Explanation: the strings have no common characters.

        Input:  text1 = "bl", text2 = "yby"
        Output: 1, "b"

        Input:  text1 = "ezupkr", text2 = "ubmrapg"
        Output: 2, "up"
        Explanation: "ur" is another valid answer of the same length.

    Longest Common Substring: given two strings s1 and s2, find the length of
    the longest common substring. Unlike a subsequence, a substring must be a
    contiguous block of characters in both strings.

    Constraints:
        1 <= s1.size(), s2.size() <= 10^3
        Both strings may contain upper and lower case letters.

        Input:  s1 = "abcdxyz", s2 = "xyzabcd"
        Output: 4
        Explanation: "abcd"

        Input:  s1 = "ABCDGH", s2 = "ACDGHR"
        Output: 4
        Explanation: "CDGH"

        Input:  s1 = "abc", s2 = "acb"
        Output: 1
        Explanation: any single common letter, such as "a".

        Input:  s1 = "YZ", s2 = "yz"
        Output: 0
        Explanation: the comparison is case sensitive, so nothing is common.

        Input:  s1 = "a", s2 = "a"
        Output: 1
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// dp[i][j] = LCS of the first i chars of a and the first j chars of b: O(n * m)
vector<vector<int>> lcsTable(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = 1 + dp[i - 1][j - 1];
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp;
}

// Walks back from dp[n][m]: a match is part of the LCS, otherwise move toward the larger value
string buildLCS(const string& a, const string& b, const vector<vector<int>>& dp) {
    string result;
    int i = a.size(), j = b.size();
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            result += a[i - 1];
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(result.begin(), result.end());
    return result;
}

// dp[i][j] = length of the common substring ending at a[i - 1] and b[j - 1]; it resets to 0 on a mismatch
int longestCommonSubstring(const string& a, const string& b) {
    int n = a.size(), m = b.size(), best = 0;
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                best = max(best, dp[i][j]);
            }
        }
    }
    return best;
}

int main() {
    vector<pair<string, string>> lcsTests = {
        {"abcde", "ace"}, {"abc", "abc"}, {"abc", "def"}, {"bl", "yby"}, {"ezupkr", "ubmrapg"}};
    for (auto& t : lcsTests) {
        vector<vector<int>> dp = lcsTable(t.first, t.second);
        cout << dp[t.first.size()][t.second.size()] << ", \"" << buildLCS(t.first, t.second, dp) << "\"" << endl;
    }

    cout << longestCommonSubstring("abcdxyz", "xyzabcd") << endl;
    cout << longestCommonSubstring("ABCDGH", "ACDGHR") << endl;
    cout << longestCommonSubstring("abc", "acb") << endl;
    cout << longestCommonSubstring("YZ", "yz") << endl;
    cout << longestCommonSubstring("a", "a") << endl;
    return 0;
}
