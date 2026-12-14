/*
    Longest Palindromic Subsequence (LeetCode 516)

    Given a string s, find the length of the longest palindromic subsequence
    in s.

    A subsequence is a sequence that can be derived from another sequence by
    deleting some or no elements without changing the order of the remaining
    elements. A palindrome reads the same forwards and backwards.

    Constraints:
        1 <= s.length <= 1000
        s consists only of lowercase English letters.

    Input:  s = "bbbab"
    Output: 4
    Explanation: "bbbb"

    Input:  s = "cbbd"
    Output: 2
    Explanation: "bb"

    Input:  s = "a"
    Output: 1

    Input:  s = "abcd"
    Output: 1
    Explanation: all letters are different, so any single letter is the answer.

    Input:  s = "racecar"
    Output: 7
    Explanation: the whole string is already a palindrome.

    Input:  s = "agbdba"
    Output: 5
    Explanation: "abdba"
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
    if (n == 0) return 0;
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
    cout << longestPalindromeSubseq("a") << endl;
    cout << longestPalindromeSubseq("abcd") << endl;
    cout << longestPalindromeSubseq("racecar") << endl;
    cout << longestPalindromeSubseq("agbdba") << endl;
    return 0;
}
