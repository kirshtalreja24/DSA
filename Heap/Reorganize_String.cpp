/*
    Reorganize String (LeetCode 767)

    Given a string s, rearrange the characters of s so that any two adjacent
    characters are not the same. Every character of s must be used exactly once.

    Return any possible rearrangement of s, or return "" if it is not possible.
    Several answers can be valid; the outputs below are the ones this program prints.

    Constraints:
    - 1 <= s.length <= 500
    - s consists of lowercase English letters.

    Input:  s = "aab"
    Output: "aba"

    Input:  s = "aaab"
    Output: ""
    Explanation: three 'a's need at least two other characters between them, but there is only one.

    Input:  s = "a"
    Output: "a"

    Input:  s = "aa"
    Output: ""

    Input:  s = "aabbcc"
    Output: "cbacba"

    Input:  s = "vvvlo"
    Output: "vovlv"
    Explanation: 'v' appears 3 times in 5 characters, so it must take positions 1, 3 and 5.
*/

#include <iostream>
#include <string>
#include <queue>
#include <utility>
using namespace std;

// Greedy with a max-heap by count: place the most frequent character, then hold it back
// for one step so it cannot be placed twice in a row: O(n log 26)
string reorganizeString(const string& s) {
    int count[26] = {0};
    for (char c : s) count[c - 'a']++;

    priority_queue<pair<int, char>> maxHeap;
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) maxHeap.push({count[i], (char)('a' + i)});
    }

    string result;
    pair<int, char> held = {0, ' '};
    while (!maxHeap.empty()) {
        pair<int, char> curr = maxHeap.top();
        maxHeap.pop();
        result += curr.second;
        curr.first--;

        if (held.first > 0) maxHeap.push(held);
        held = curr;
    }
    return result.size() == s.size() ? result : "";
}

int main() {
    for (string s : {"aab", "aaab", "a", "aa", "aabbcc", "vvvlo"}) {
        cout << "\"" << reorganizeString(s) << "\"" << endl;
    }
    return 0;
}
