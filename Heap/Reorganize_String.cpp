/*
    Reorganize String (LeetCode 767)

    Rearrange the characters so that no two adjacent characters are the same.
    Return any valid arrangement, or "" if it is impossible.

    Input:  s = "aab"
    Output: "aba"

    Input:  s = "aaab"
    Output: ""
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
    cout << "\"" << reorganizeString("aab") << "\"" << endl;
    cout << "\"" << reorganizeString("aaab") << "\"" << endl;
    return 0;
}
