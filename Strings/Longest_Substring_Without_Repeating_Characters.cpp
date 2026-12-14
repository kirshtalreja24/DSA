/*
    Longest Substring Without Repeating Characters (LeetCode 3)

    Return the length of the longest substring that has no repeating characters.

    Input:  s = "abcabcbb"
    Output: 3
    ("abc")

    Input:  s = "pwwkew"
    Output: 3
    ("wke")
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Sliding window: when a character repeats, jump the left edge past its last position: O(n)
int lengthOfLongestSubstring(const string& s) {
    vector<int> lastSeen(256, -1);
    int left = 0, best = 0;

    for (int right = 0; right < (int)s.size(); right++) {
        unsigned char c = s[right];
        if (lastSeen[c] >= left) {
            left = lastSeen[c] + 1;
        }
        lastSeen[c] = right;
        best = max(best, right - left + 1);
    }
    return best;
}

int main() {
    cout << lengthOfLongestSubstring("abcabcbb") << endl;
    cout << lengthOfLongestSubstring("pwwkew") << endl;
    return 0;
}
