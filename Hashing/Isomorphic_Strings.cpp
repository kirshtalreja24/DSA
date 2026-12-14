/*
    Isomorphic Strings (LeetCode 205)

    Two strings are isomorphic if the characters of s can be replaced to get t,
    where each character maps to exactly one character and no two characters map
    to the same one.

    Input:  s = "egg", t = "add"
    Output: true

    Input:  s = "foo", t = "bar"
    Output: false

    Input:  s = "paper", t = "title"
    Output: true
*/

#include <iostream>
#include <string>
using namespace std;

// Two maps check the mapping in both directions, so it stays one-to-one: O(n)
bool isIsomorphic(const string& s, const string& t) {
    if (s.size() != t.size()) return false;

    int sToT[256] = {0}, tToS[256] = {0};
    for (int i = 0; i < (int)s.size(); i++) {
        unsigned char a = s[i], b = t[i];
        if (sToT[a] == 0 && tToS[b] == 0) {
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
    return 0;
}
