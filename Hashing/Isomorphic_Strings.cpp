/*
    Isomorphic Strings (LeetCode 205)

    Given two strings s and t, determine if they are isomorphic.

    Two strings s and t are isomorphic if the characters in s can be replaced
    to get t. All occurrences of a character must be replaced with another
    character while preserving the order of characters. No two characters may
    map to the same character, but a character may map to itself.

    Constraints:
        1 <= s.length <= 5 * 10^4
        t.length == s.length
        s and t consist of any valid ascii character.

    Input:  s = "egg", t = "add"
    Output: true
    Explanation: 'e' -> 'a' and 'g' -> 'd'.

    Input:  s = "foo", t = "bar"
    Output: false
    Explanation: 'o' would have to map to both 'a' and 'r'.

    Input:  s = "paper", t = "title"
    Output: true

    Input:  s = "badc", t = "baba"
    Output: false
    Explanation: 'b' and 'd' would both map to 'b'.

    Input:  s = "a", t = "b"
    Output: true

    Input:  s = "13", t = "42"
    Output: true
*/

#include <iostream>
#include <string>
using namespace std;

// Two maps check the mapping in both directions, so it stays one-to-one: O(n)
bool isIsomorphic(const string& s, const string& t) {
    if (s.size() != t.size()) return false;

    int sToT[256], tToS[256];
    for (int c = 0; c < 256; c++) sToT[c] = tToS[c] = -1;
    for (int i = 0; i < (int)s.size(); i++) {
        unsigned char a = s[i], b = t[i];
        if (sToT[a] == -1 && tToS[b] == -1) {
            sToT[a] = b;
            tToS[b] = a;
        } else if (sToT[a] != b || tToS[b] != a) {
            return false;
        }
    }
    return true;
}

int main() {
    cout << boolalpha;
    cout << isIsomorphic("egg", "add") << endl;
    cout << isIsomorphic("foo", "bar") << endl;
    cout << isIsomorphic("paper", "title") << endl;
    cout << isIsomorphic("badc", "baba") << endl;
    cout << isIsomorphic("a", "b") << endl;
    cout << isIsomorphic("13", "42") << endl;
    return 0;
}
