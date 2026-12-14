/*
    Rabin-Karp Pattern Searching

    Return every index where pattern occurs in text, using a rolling hash.

    Input:  text = "AABAACAADAABAABA", pattern = "AABA"
    Output: 0 9 12
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Rolling hash: slide the window by removing the old first character and adding the new last one.
// When the hashes match, compare the characters to rule out a collision. O(n + m) on average
vector<int> rabinKarp(const string& text, const string& pattern) {
    const long long BASE = 256, MOD = 1000000007;
    int n = text.size(), m = pattern.size();
    vector<int> result;
    if (m == 0 || m > n) return result;

    long long highPower = 1;
    for (int i = 0; i < m - 1; i++) highPower = highPower * BASE % MOD;

    long long patternHash = 0, windowHash = 0;
    for (int i = 0; i < m; i++) {
        patternHash = (patternHash * BASE + pattern[i]) % MOD;
        windowHash = (windowHash * BASE + text[i]) % MOD;
    }

    for (int i = 0; i + m <= n; i++) {
        if (patternHash == windowHash && text.compare(i, m, pattern) == 0) {
            result.push_back(i);
        }
        if (i + m < n) {
            windowHash = (windowHash - text[i] * highPower % MOD + MOD) % MOD;
            windowHash = (windowHash * BASE + text[i + m]) % MOD;
        }
    }
    return result;
}

int main() {
    for (int i : rabinKarp("AABAACAADAABAABA", "AABA")) cout << i << " ";
    cout << endl;
    return 0;
}
