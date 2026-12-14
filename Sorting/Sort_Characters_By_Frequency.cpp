/*
    Sort Characters By Frequency (LeetCode 451)

    Sort a string in decreasing order of how often each character appears.
    Characters with the same frequency may appear in any order.

    Input:  s = "tree"
    Output: "eert"
    ("eetr" is also valid)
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
    cout << frequencySort("tree") << endl;
    return 0;
}
