/*
    Longest Palindromic Substring (LeetCode 5)

    Return the longest substring of s that is a palindrome.

    Input:  s = "babad"
    Output: "bab"
    ("aba" is also valid)

    Input:  s = "cbbd"
    Output: "bb"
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
    cout << longestPalindrome("babad") << endl;
    cout << longestPalindrome("cbbd") << endl;
    return 0;
}
