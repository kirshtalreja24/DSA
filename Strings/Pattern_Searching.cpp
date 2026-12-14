#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Returns the first index where pattern occurs in text, or -1 (brute force)
int bruteForceSearch(const string& text, const string& pattern) {
    int n = text.length();
    int m = pattern.length();

    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) {
            j++;
        }
        if (j == m) return i;
    }
    return -1;
}

// Builds the longest proper prefix which is also a suffix (LPS) table for KMP
vector<int> buildLPS(const string& pattern) {
    int m = pattern.length();
    vector<int> lps(m, 0);
    int len = 0;

    for (int i = 1; i < m;) {
        if (pattern[i] == pattern[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    return lps;
}

// Returns the first index where pattern occurs in text, or -1 (Knuth-Morris-Pratt)
int kmpSearch(const string& text, const string& pattern) {
    int n = text.length();
    int m = pattern.length();
    if (m == 0) return 0;

    vector<int> lps = buildLPS(pattern);
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = lps[j - 1];
        }
        if (text[i] == pattern[j]) j++;
        if (j == m) return i - m + 1;
    }
    return -1;
}

int main() {
    string text = "NOBODY NOTICED HIM";
    string pattern = "NOT";

    cout << "Brute force: found at index " << bruteForceSearch(text, pattern) << endl;
    cout << "KMP: found at index " << kmpSearch(text, pattern) << endl;

    return 0;
}
