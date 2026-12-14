/*
    Minimum Window Substring (LeetCode 76)

    Given two strings s and t of lengths m and n respectively, return the
    minimum window substring of s such that every character in t (including
    duplicates) is included in the window. If there is no such substring,
    return the empty string "".

    A window is a contiguous part of s. Characters are case-sensitive, and if t
    has a character k times, the window must contain it at least k times. The
    test cases are generated so that the answer is unique.

    Constraints:
    m == s.length
    n == t.length
    1 <= m, n <= 10^5
    s and t consist of uppercase and lowercase English letters.

    Input:  s = "ADOBECODEBANC", t = "ABC"
    Output: "BANC"
    Explanation: The minimum window substring "BANC" includes 'A', 'B', and 'C' from string t.

    Input:  s = "a", t = "a"
    Output: "a"
    Explanation: The entire string s is the minimum window.

    Input:  s = "a", t = "aa"
    Output: ""
    Explanation: Both 'a's from t must be included in the window. Since the
    largest window of s only has one 'a', return the empty string.

    Input:  s = "ab", t = "b"
    Output: "b"

    Input:  s = "aaflslflsldkalskaaa", t = "aaa"
    Output: "aaa"

    Input:  s = "abc", t = "D"
    Output: ""
    Explanation: Characters are case-sensitive and 'D' never appears in s.
*/

#include <iostream>
#include <string>
#include <vector>
#include <climits>
using namespace std;

// Expand the right edge until the window has everything, then shrink the left edge as far as possible: O(n)
string minWindow(const string& s, const string& t) {
    if (t.empty()) return "";

    vector<int> need(256, 0);
    for (unsigned char c : t) need[c]++;

    int missing = t.size();
    int left = 0, bestStart = 0, bestLen = INT_MAX;

    for (int right = 0; right < (int)s.size(); right++) {
        if (need[(unsigned char)s[right]]-- > 0) missing--;

        while (missing == 0) {
            if (right - left + 1 < bestLen) {
                bestLen = right - left + 1;
                bestStart = left;
            }
            if (++need[(unsigned char)s[left]] > 0) missing++;
            left++;
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
}

int main() {
    cout << "\"" << minWindow("ADOBECODEBANC", "ABC") << "\"" << endl;
    cout << "\"" << minWindow("a", "a") << "\"" << endl;
    cout << "\"" << minWindow("a", "aa") << "\"" << endl;
    cout << "\"" << minWindow("ab", "b") << "\"" << endl;
    cout << "\"" << minWindow("aaflslflsldkalskaaa", "aaa") << "\"" << endl;
    cout << "\"" << minWindow("abc", "D") << "\"" << endl;
    return 0;
}
