/*
    Minimum Window Substring (LeetCode 76)

    Return the smallest substring of s that contains every character of t
    (including duplicates), or "" if there is none.

    Input:  s = "ADOBECODEBANC", t = "ABC"
    Output: "BANC"
*/

#include <iostream>
#include <string>
#include <vector>
#include <climits>
using namespace std;

// Expand the right edge until the window has everything, then shrink the left edge as far as possible: O(n)
string minWindow(const string& s, const string& t) {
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
    cout << minWindow("ADOBECODEBANC", "ABC") << endl;
    return 0;
}
