/*
    Z-Algorithm Pattern Searching

    Return every index where pattern occurs in text in O(n + m).

    Input:  text = "AABAACAADAABAABA", pattern = "AABA"
    Output: 0 9 12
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
    string combined = pattern + "$" + text;
    vector<int> z = buildZ(combined);
    int m = pattern.size();

    vector<int> result;
    for (int i = m + 1; i < (int)combined.size(); i++) {
        if (z[i] == m) result.push_back(i - m - 1);
    }
    return result;
}

int main() {
    for (int i : zSearch("AABAACAADAABAABA", "AABA")) cout << i << " ";
    cout << endl;
    return 0;
}
