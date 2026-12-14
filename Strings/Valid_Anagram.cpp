/*
    Valid Anagram (LeetCode 242)

    Return true if t is an anagram of s (same letters with the same counts).
    Both strings contain lowercase English letters.

    Input:  s = "anagram", t = "nagaram"
    Output: true

    Input:  s = "rat", t = "car"
    Output: false
*/

#include <iostream>
#include <string>
using namespace std;

// Counts letters up for s and down for t; an anagram leaves every count at zero: O(n)
bool isAnagram(const string& s, const string& t) {
    if (s.size() != t.size()) return false;

    int count[26] = {0};
    for (int i = 0; i < (int)s.size(); i++) {
        count[s[i] - 'a']++;
        count[t[i] - 'a']--;
    }

    for (int c : count) {
        if (c != 0) return false;
    }
    return true;
}

int main() {
    cout << boolalpha;
    cout << isAnagram("anagram", "nagaram") << endl;
    cout << isAnagram("rat", "car") << endl;
    return 0;
}
