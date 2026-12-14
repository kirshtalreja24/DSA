/*
    Palindrome Partitioning (LeetCode 131)

    Partition the string so that every substring of the partition is a palindrome.
    Return all possible partitions.

    Input:  s = "aab"
    Output: [["a", "a", "b"], ["aa", "b"]]
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool isPalindrome(const string& s, int left, int right) {
    while (left < right) {
        if (s[left++] != s[right--]) return false;
    }
    return true;
}

// Tries every palindromic prefix of s[start..] and partitions the rest
void partition(const string& s, int start, vector<string>& current, vector<vector<string>>& result) {
    if (start == (int)s.size()) {
        result.push_back(current);
        return;
    }

    for (int end = start; end < (int)s.size(); end++) {
        if (isPalindrome(s, start, end)) {
            current.push_back(s.substr(start, end - start + 1));
            partition(s, end + 1, current, result);
            current.pop_back();
        }
    }
}

vector<vector<string>> partition(const string& s) {
    vector<vector<string>> result;
    vector<string> current;
    partition(s, 0, current, result);
    return result;
}

int main() {
    for (auto& parts : partition("aab")) {
        for (const string& p : parts) cout << p << " ";
        cout << endl;
    }
    return 0;
}
