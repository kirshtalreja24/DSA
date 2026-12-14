/*
    Longest Common Prefix (LeetCode 14)

    Return the longest common prefix of an array of strings, or "" if there is none.

    Input:  strs = ["flower", "flow", "flight"]
    Output: "fl"

    Input:  strs = ["dog", "racecar", "car"]
    Output: ""
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Compares column by column until some string ends or differs from the first string
string longestCommonPrefix(const vector<string>& strs) {
    if (strs.empty()) return "";

    for (int i = 0; i < (int)strs[0].size(); i++) {
        for (const string& s : strs) {
            if (i == (int)s.size() || s[i] != strs[0][i]) {
                return strs[0].substr(0, i);
            }
        }
    }
    return strs[0];
}

int main() {
    cout << "\"" << longestCommonPrefix({"flower", "flow", "flight"}) << "\"" << endl;
    cout << "\"" << longestCommonPrefix({"dog", "racecar", "car"}) << "\"" << endl;
    return 0;
}
