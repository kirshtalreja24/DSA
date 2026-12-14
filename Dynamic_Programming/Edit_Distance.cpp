/*
    Edit Distance (LeetCode 72)

    Given two strings word1 and word2, return the minimum number of operations
    required to convert word1 to word2.

    You have the following three operations permitted on a word:
        - Insert a character
        - Delete a character
        - Replace a character

    Constraints:
        0 <= word1.length, word2.length <= 500
        word1 and word2 consist of lowercase English letters.

    Input:  word1 = "horse", word2 = "ros"
    Output: 3
    Explanation: horse -> rorse (replace 'h' with 'r')
                 rorse -> rose  (remove 'r')
                 rose  -> ros   (remove 'e')

    Input:  word1 = "intention", word2 = "execution"
    Output: 5
    Explanation: intention -> inention (remove 't')
                 inention  -> enention (replace 'i' with 'e')
                 enention  -> exention (replace 'n' with 'x')
                 exention  -> exection (replace 'n' with 'c')
                 exection  -> execution (insert 'u')

    Input:  word1 = "", word2 = "abc"
    Output: 3
    Explanation: insert 'a', 'b' and 'c'.

    Input:  word1 = "abc", word2 = "abc"
    Output: 0

    Input:  word1 = "", word2 = ""
    Output: 0

    Input:  word1 = "abc", word2 = "xyz"
    Output: 3
    Explanation: replace every character.
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// dp[i][j] = edits to turn the first i chars of a into the first j chars of b.
// Equal last characters cost nothing; otherwise 1 + best of insert, delete, replace: O(n * m)
int minDistance(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + min(dp[i - 1][j - 1], min(dp[i - 1][j], dp[i][j - 1]));
            }
        }
    }
    return dp[n][m];
}

int main() {
    cout << minDistance("horse", "ros") << endl;
    cout << minDistance("intention", "execution") << endl;
    cout << minDistance("", "abc") << endl;
    cout << minDistance("abc", "abc") << endl;
    cout << minDistance("", "") << endl;
    cout << minDistance("abc", "xyz") << endl;
    return 0;
}
