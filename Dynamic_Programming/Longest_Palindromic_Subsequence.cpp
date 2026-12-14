/*
    Longest Palindromic Subsequence (LeetCode 516)

    Return the length of the longest subsequence of s that is a palindrome.

    Input:  s = "bbbab"
    Output: 4
    ("bbbb")

    Input:  s = "cbbd"
    Output: 2
    ("bb")
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// dp[i][j] = answer for s[i..j]. Equal ends add 2 to the inside; otherwise drop one end: O(n^2)
// (It is also the LCS of s and its reverse.)
int longestPalindromeSubseq(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = n - 1; i >= 0; i--) {
        dp[i][i] = 1;
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) dp[i][j] = 2 + dp[i + 1][j - 1];
            else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    return dp[0][n - 1];
}

int main() {
    cout << longestPalindromeSubseq("bbbab") << endl;
    cout << longestPalindromeSubseq("cbbd") << endl;
    return 0;
}
