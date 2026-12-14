/*
    Roman to Integer (LeetCode 13)

    Convert a Roman numeral to an integer.
    I = 1, V = 5, X = 10, L = 50, C = 100, D = 500, M = 1000.
    A smaller value before a larger one is subtracted (IV = 4, IX = 9, XC = 90).

    Input:  s = "LVIII"
    Output: 58

    Input:  s = "MCMXCIV"
    Output: 1994
*/

#include <iostream>
#include <string>
using namespace std;

int value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
    }
    return 0;
}

// Subtract a symbol when the next one is larger, otherwise add it: O(n)
int romanToInt(const string& s) {
    int total = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (i + 1 < (int)s.size() && value(s[i]) < value(s[i + 1])) {
            total -= value(s[i]);
        } else {
            total += value(s[i]);
        }
    }
    return total;
}

int main() {
    cout << romanToInt("LVIII") << endl;
    cout << romanToInt("MCMXCIV") << endl;
    return 0;
}
