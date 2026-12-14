/*
    Group Anagrams (LeetCode 49)

    Given an array of strings strs, group the anagrams together. You can return
    the answer in any order.

    An anagram is a word or phrase formed by rearranging the letters of a
    different word or phrase, using all the original letters exactly once.
    So two strings are in the same group exactly when they contain the same
    letters with the same counts.

    This program returns the groups ordered by their sorted letters, and the
    strings inside a group in the order they appear in strs.

    Constraints:
    1 <= strs.length <= 10^4
    0 <= strs[i].length <= 100
    strs[i] consists of lowercase English letters.

    Input:  strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
    Output: [["bat"], ["eat", "tea", "ate"], ["tan", "nat"]]
    Explanation: "bat" has no anagram in the list; "nat" and "tan" are anagrams;
    "ate", "eat" and "tea" are anagrams.

    Input:  strs = [""]
    Output: [[""]]

    Input:  strs = ["a"]
    Output: [["a"]]

    Input:  strs = ["abc", "bca", "xyz", "cab", "zyx"]
    Output: [["abc", "bca", "cab"], ["xyz", "zyx"]]

    Input:  strs = ["ab", "ba", "ab", "a"]
    Output: [["a"], ["ab", "ba", "ab"]]
    Explanation: duplicate strings stay in the same group.
*/

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

// Anagrams share the same sorted string, so it works as the group key: O(n * k log k)
vector<vector<string>> groupAnagrams(const vector<string>& strs) {
    map<string, vector<string>> groups;

    for (const string& s : strs) {
        string key = s;
        sort(key.begin(), key.end());
        groups[key].push_back(s);
    }

    vector<vector<string>> result;
    for (auto& entry : groups) {
        result.push_back(entry.second);
    }
    return result;
}

// Prints the groups as [["a", "b"], ["c"]]
void printGroups(const vector<vector<string>>& groups) {
    cout << "[";
    for (int i = 0; i < (int)groups.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (int j = 0; j < (int)groups[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << "\"" << groups[i][j] << "\"";
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printGroups(groupAnagrams({"eat", "tea", "tan", "ate", "nat", "bat"}));
    printGroups(groupAnagrams({""}));
    printGroups(groupAnagrams({"a"}));
    printGroups(groupAnagrams({"abc", "bca", "xyz", "cab", "zyx"}));
    printGroups(groupAnagrams({"ab", "ba", "ab", "a"}));
    return 0;
}
