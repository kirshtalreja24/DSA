/*
    Longest Substring Without Repeating Characters (LeetCode 3)

    Given a string s, find the length of the longest substring without
    duplicate characters.

    A substring is a contiguous sequence of characters within the string, so
    "pwke" in "pwwkew" does not count: it is a subsequence, not a substring.

    Constraints:
    0 <= s.length <= 5 * 10^4
    s consists of English letters, digits, symbols and spaces.

    Input:  s = "abcabcbb"
    Output: 3
    Explanation: The answer is "abc", with the length of 3.

    Input:  s = "pwwkew"
    Output: 3
    Explanation: The answer is "wke", with the length of 3.

    Input:  s = "bbbbb"
    Output: 1
    Explanation: The answer is "b", with the length of 1.

    Input:  s = ""
    Output: 0

    Input:  s = " "
    Output: 1
    Explanation: A space is a character too.

    Input:  s = "abba"
    Output: 2
    Explanation: "ab" or "ba"; the left edge must never move backward.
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
    cout << lengthOfLongestSubstring("bbbbb") << endl;
    cout << lengthOfLongestSubstring("") << endl;
    cout << lengthOfLongestSubstring(" ") << endl;
    cout << lengthOfLongestSubstring("abba") << endl;
    return 0;
}
