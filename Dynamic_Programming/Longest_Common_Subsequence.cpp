/*
    Longest Common Subsequence (LeetCode 1143) and Longest Common Substring

    LCS: return the length of the longest subsequence common to both strings,
    and one such subsequence.
        Input:  text1 = "abcde", text2 = "ace"
        Output: 3, "ace"

    Longest Common Substring: the common part must be contiguous.
        Input:  s1 = "abcdxyz", s2 = "xyzabcd"
        Output: 4
        ("abcd")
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
    string a = "abcde", b = "ace";
    vector<vector<int>> dp = lcsTable(a, b);
    cout << dp[a.size()][b.size()] << ", \"" << buildLCS(a, b, dp) << "\"" << endl;

    cout << longestCommonSubstring("abcdxyz", "xyzabcd") << endl;
    return 0;
}
