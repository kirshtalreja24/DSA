/*
    Valid Anagram (LeetCode 242)

    Given two strings s and t, return true if t is an anagram of s, and false
    otherwise.

    An anagram is a word or phrase formed by rearranging the letters of a
    different word or phrase, using all the original letters exactly once.
    So t is an anagram of s when both contain the same letters with the same
    counts.

    Constraints:
    1 <= s.length, t.length <= 5 * 10^4
    s and t consist of lowercase English letters.

    Input:  s = "anagram", t = "nagaram"
    Output: true

    Input:  s = "rat", t = "car"
    Output: false

    Input:  s = "a", t = "a"
    Output: true

    Input:  s = "ab", t = "a"
    Output: false
    Explanation: The lengths differ, so the letter counts cannot match.

    Input:  s = "aacc", t = "ccac"
    Output: false
    Explanation: s has two 'a's and two 'c's, t has one 'a' and three 'c's.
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
    cout << isAnagram("a", "a") << endl;
    cout << isAnagram("ab", "a") << endl;
    cout << isAnagram("aacc", "ccac") << endl;
    return 0;
}
