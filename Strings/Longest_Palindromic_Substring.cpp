/*
    Longest Palindromic Substring (LeetCode 5)

    Given a string s, return the longest palindromic substring in s.

    A substring is a contiguous non-empty sequence of characters within the
    string. A string is a palindrome when it reads the same forward and
    backward. If several palindromes share the longest length, any of them is
    accepted; this program returns the one that starts first.

    Constraints:
    1 <= s.length <= 1000
    s consists of only digits and English letters.

    Input:  s = "babad"
    Output: "bab"
    Explanation: "aba" is also a valid answer.

    Input:  s = "cbbd"
    Output: "bb"

    Input:  s = "a"
    Output: "a"

    Input:  s = "ac"
    Output: "a"
    Explanation: No palindrome is longer than one character, so the first one is returned.

    Input:  s = "aaaa"
    Output: "aaaa"

    Input:  s = "forgeeksskeegfor"
    Output: "geeksskeeg"
*/

#include <iostream>
#include <string>
using namespace std;

// Grows a palindrome outward from the center (left, right), returns its length
int expand(const string& s, int left, int right) {
    while (left >= 0 && right < (int)s.size() && s[left] == s[right]) {
        left--;
        right++;
    }
    return right - left - 1;
}

// Tries every center: a single character (odd length) and a gap between two characters (even length): O(n^2)
string longestPalindrome(const string& s) {
    int start = 0, bestLen = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        int len = max(expand(s, i, i), expand(s, i, i + 1));
        if (len > bestLen) {
            bestLen = len;
            start = i - (len - 1) / 2;
        }
    }
    return s.substr(start, bestLen);
}

int main() {
    cout << "\"" << longestPalindrome("babad") << "\"" << endl;
    cout << "\"" << longestPalindrome("cbbd") << "\"" << endl;
    cout << "\"" << longestPalindrome("a") << "\"" << endl;
    cout << "\"" << longestPalindrome("ac") << "\"" << endl;
    cout << "\"" << longestPalindrome("aaaa") << "\"" << endl;
    cout << "\"" << longestPalindrome("forgeeksskeegfor") << "\"" << endl;
    return 0;
}
