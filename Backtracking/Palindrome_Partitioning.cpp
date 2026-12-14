/*
    Palindrome Partitioning (LeetCode 131)

    Given a string s, partition s such that every substring of the partition is a
    palindrome. Return all possible palindrome partitionings of s.

    A partition splits s into one or more non-empty pieces that, joined in order,
    give back s. A palindrome is a string that reads the same forward and backward.

    Here the partitions are listed in the order the program finds them: shorter
    first pieces come first.

    Constraints:
        1 <= s.length <= 16
        s contains only lowercase English letters.

    Input:  s = "aab"
    Output: [["a", "a", "b"], ["aa", "b"]]

    Input:  s = "a"
    Output: [["a"]]

    Input:  s = "aaa"
    Output: [["a", "a", "a"], ["a", "aa"], ["aa", "a"], ["aaa"]]

    Input:  s = "abc"
    Output: [["a", "b", "c"]]
    Explanation: No piece longer than one letter is a palindrome.

    Input:  s = "abba"
    Output: [["a", "b", "b", "a"], ["a", "bb", "a"], ["abba"]]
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

// Prints the partitions as [["a", "b"], ["c"]]
void printPartitions(const vector<vector<string>>& partitions) {
    cout << "[";
    for (int i = 0; i < (int)partitions.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (int j = 0; j < (int)partitions[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << "\"" << partitions[i][j] << "\"";
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printPartitions(partition("aab"));
    printPartitions(partition("a"));
    printPartitions(partition("aaa"));
    printPartitions(partition("abc"));
    printPartitions(partition("abba"));
    return 0;
}
