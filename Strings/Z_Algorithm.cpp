/*
    Z-Algorithm Pattern Searching

    Given two strings text and pattern, return every index i (0-based) such
    that the substring of text that starts at i and has the length of pattern
    is equal to pattern. Indices are returned in increasing order, and
    occurrences may overlap. If pattern does not occur, or is longer than
    text, return an empty list.

    The Z-array of a string s stores, for every position i, the length of the
    longest substring starting at i that is also a prefix of s. Building it for
    pattern + "$" + text finds every match in O(n + m) time.

    Constraints:
    1 <= text.length <= 10^5
    1 <= pattern.length <= 10^5
    text and pattern consist of ASCII characters other than '$'
    ('$' is used as the separator).

    Input:  text = "AABAACAADAABAABA", pattern = "AABA"
    Output: [0, 9, 12]

    Input:  text = "geeksforgeeks", pattern = "geek"
    Output: [0, 8]

    Input:  text = "AAAAA", pattern = "AA"
    Output: [0, 1, 2, 3]
    Explanation: Overlapping occurrences are all reported.

    Input:  text = "abc", pattern = "abc"
    Output: [0]

    Input:  text = "abcde", pattern = "xyz"
    Output: []
    Explanation: The pattern does not occur in the text.

    Input:  text = "ab", pattern = "abc"
    Output: []
    Explanation: The pattern is longer than the text.
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// z[i] = length of the longest substring starting at i that is also a prefix of s.
// [left, right] is the rightmost window that matches a prefix, reused to skip work
vector<int> buildZ(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    int left = 0, right = 0;

    for (int i = 1; i < n; i++) {
        if (i < right) {
            z[i] = min(right - i, z[i - left]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] > right) {
            left = i;
            right = i + z[i];
        }
    }
    return z;
}

// Searches "pattern$text": a z-value equal to the pattern length marks a match
vector<int> zSearch(const string& text, const string& pattern) {
    vector<int> result;
    int m = pattern.size();
    if (m == 0) return result;

    string combined = pattern + "$" + text;
    vector<int> z = buildZ(combined);

    for (int i = m + 1; i < (int)combined.size(); i++) {
        if (z[i] == m) result.push_back(i - m - 1);
    }
    return result;
}

// Prints the indices as [a, b, c]
void printIndices(const vector<int>& indices) {
    cout << "[";
    for (int i = 0; i < (int)indices.size(); i++) {
        if (i > 0) cout << ", ";
        cout << indices[i];
    }
    cout << "]" << endl;
}

int main() {
    printIndices(zSearch("AABAACAADAABAABA", "AABA"));
    printIndices(zSearch("geeksforgeeks", "geek"));
    printIndices(zSearch("AAAAA", "AA"));
    printIndices(zSearch("abc", "abc"));
    printIndices(zSearch("abcde", "xyz"));
    printIndices(zSearch("ab", "abc"));
    return 0;
}
