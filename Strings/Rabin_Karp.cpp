/*
    Rabin-Karp Pattern Searching

    Given two strings text and pattern, return every index i (0-based) such
    that the substring of text that starts at i and has the length of pattern
    is equal to pattern. Indices are returned in increasing order, and
    occurrences may overlap. If pattern does not occur, or is longer than
    text, return an empty list.

    Rabin-Karp keeps a rolling hash of the current window of text, so moving
    the window one step costs O(1). Only windows whose hash equals the hash of
    pattern are compared character by character.

    Constraints:
    1 <= text.length <= 10^5
    1 <= pattern.length <= 10^5
    text and pattern consist of ASCII characters.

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
using namespace std;

// Rolling hash: slide the window by removing the old first character and adding the new last one.
// When the hashes match, compare the characters to rule out a collision. O(n + m) on average
vector<int> rabinKarp(const string& text, const string& pattern) {
    const long long BASE = 256, MOD = 1000000007;
    int n = text.size(), m = pattern.size();
    vector<int> result;
    if (m == 0 || m > n) return result;

    long long highPower = 1;
    for (int i = 0; i < m - 1; i++) highPower = highPower * BASE % MOD;

    long long patternHash = 0, windowHash = 0;
    for (int i = 0; i < m; i++) {
        patternHash = (patternHash * BASE + pattern[i]) % MOD;
        windowHash = (windowHash * BASE + text[i]) % MOD;
    }

    for (int i = 0; i + m <= n; i++) {
        if (patternHash == windowHash && text.compare(i, m, pattern) == 0) {
            result.push_back(i);
        }
        if (i + m < n) {
            windowHash = (windowHash - text[i] * highPower % MOD + MOD) % MOD;
            windowHash = (windowHash * BASE + text[i + m]) % MOD;
        }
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
    printIndices(rabinKarp("AABAACAADAABAABA", "AABA"));
    printIndices(rabinKarp("geeksforgeeks", "geek"));
    printIndices(rabinKarp("AAAAA", "AA"));
    printIndices(rabinKarp("abc", "abc"));
    printIndices(rabinKarp("abcde", "xyz"));
    printIndices(rabinKarp("ab", "abc"));
    return 0;
}
