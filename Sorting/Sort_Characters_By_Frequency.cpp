/*
    Sort Characters By Frequency (LeetCode 451)

    Given a string s, sort it in decreasing order based on the frequency of the
    characters. The frequency of a character is the number of times it appears
    in the string.

    Return the sorted string. If there are multiple answers, return any of them.
    All copies of the same character must stay together. Uppercase and lowercase
    letters are different characters. This program breaks ties by ASCII order,
    and the outputs below show exactly what it prints.

    Constraints:
    1 <= s.length <= 5 * 10^5
    s consists of uppercase and lowercase English letters and digits.

    Input:  s = "tree"
    Output: "eert"
    Explanation: 'e' appears twice, 'r' and 't' once each ("eetr" is also valid).

    Input:  s = "cccaaa"
    Output: "aaaccc"
    Explanation: both appear 3 times ("cccaaa" is also valid, "cacaca" is not).

    Input:  s = "Aabb"
    Output: "bbAa"
    Explanation: 'A' and 'a' are different characters ("bbaA" is also valid).

    Input:  s = "z"
    Output: "z"

    Input:  s = "2a554442"
    Output: "4442255a"
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Bucket sort: bucket[f] holds every character that appears exactly f times: O(n)
string frequencySort(const string& s) {
    int freq[256] = {0};
    for (unsigned char c : s) freq[c]++;

    vector<string> bucket(s.size() + 1);
    for (int c = 0; c < 256; c++) {
        if (freq[c] > 0) {
            bucket[freq[c]] += string(freq[c], (char)c);
        }
    }

    string result;
    for (int f = s.size(); f >= 1; f--) {
        result += bucket[f];
    }
    return result;
}

int main() {
    vector<string> tests = {"tree", "cccaaa", "Aabb", "z", "2a554442"};

    for (const string& s : tests) {
        cout << "\"" << frequencySort(s) << "\"" << endl;
    }
    return 0;
}
