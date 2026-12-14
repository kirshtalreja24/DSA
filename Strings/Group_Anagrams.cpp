/*
    Group Anagrams (LeetCode 49)

    Group the strings that are anagrams of each other. The groups can be returned
    in any order.

    Input:  strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
    Output: [["bat"], ["eat", "tea", "ate"], ["tan", "nat"]]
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

int main() {
    for (auto& group : groupAnagrams({"eat", "tea", "tan", "ate", "nat", "bat"})) {
        for (const string& s : group) cout << s << " ";
        cout << endl;
    }
    return 0;
}
