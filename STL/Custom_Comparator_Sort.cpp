#include <iostream>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

// Sorts characters by decreasing frequency, and by decreasing character when frequencies tie
string sortByFrequency(string s) {
    map<char, int> freq;
    for (char c : s) freq[c]++;

    sort(s.begin(), s.end(), [&](char a, char b) {
        if (freq[a] == freq[b]) return a > b;
        return freq[a] > freq[b];
    });
    return s;
}

int main() {
    cout << sortByFrequency("hellloooo geek") << endl;
    return 0;
}
