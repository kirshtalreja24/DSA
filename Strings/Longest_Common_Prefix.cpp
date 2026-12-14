/*
    Longest Common Prefix (LeetCode 14)

    Write a function to find the longest common prefix string amongst an array
    of strings. If there is no common prefix, return an empty string "".

    A prefix is a part at the start of a string. The answer is the longest
    string that every string in the array starts with.

    Constraints:
    1 <= strs.length <= 200
    0 <= strs[i].length <= 200
    strs[i] consists of only lowercase English letters if it is non-empty.

    Input:  strs = ["flower", "flow", "flight"]
    Output: "fl"

    Input:  strs = ["dog", "racecar", "car"]
    Output: ""
    Explanation: There is no common prefix among the input strings.

    Input:  strs = ["a"]
    Output: "a"
    Explanation: A single string is its own longest common prefix.

    Input:  strs = ["", "b"]
    Output: ""

    Input:  strs = ["ab", "ab", "ab"]
    Output: "ab"

    Input:  strs = ["interspecies", "interstellar", "interstate"]
    Output: "inters"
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
    cout << "\"" << longestCommonPrefix({"a"}) << "\"" << endl;
    cout << "\"" << longestCommonPrefix({"", "b"}) << "\"" << endl;
    cout << "\"" << longestCommonPrefix({"ab", "ab", "ab"}) << "\"" << endl;
    cout << "\"" << longestCommonPrefix({"interspecies", "interstellar", "interstate"}) << "\"" << endl;
    return 0;
}
