/*
    Roman to Integer (LeetCode 13)

    Roman numerals are represented by seven different symbols:

    Symbol   Value
    I        1
    V        5
    X        10
    L        50
    C        100
    D        500
    M        1000

    For example, 2 is written as II in Roman numeral, just two ones added
    together. 12 is written as XII, which is simply X + II. The number 27 is
    written as XXVII, which is XX + V + II.

    Roman numerals are usually written largest to smallest from left to right.
    However, the numeral for four is not IIII. Instead, the number four is
    written as IV. Because the one is before the five we subtract it making
    four. The same principle applies to the number nine, which is written as
    IX. There are six instances where subtraction is used:
    - I can be placed before V (5) and X (10) to make 4 and 9.
    - X can be placed before L (50) and C (100) to make 40 and 90.
    - C can be placed before D (500) and M (1000) to make 400 and 900.

    Given a roman numeral, convert it to an integer.

    Constraints:
    1 <= s.length <= 15
    s contains only the characters ('I', 'V', 'X', 'L', 'C', 'D', 'M').
    It is guaranteed that s is a valid roman numeral in the range [1, 3999].

    Input:  s = "III"
    Output: 3
    Explanation: III = 3.

    Input:  s = "LVIII"
    Output: 58
    Explanation: L = 50, V = 5, III = 3.

    Input:  s = "MCMXCIV"
    Output: 1994
    Explanation: M = 1000, CM = 900, XC = 90 and IV = 4.

    Input:  s = "IX"
    Output: 9

    Input:  s = "MMMCMXCIX"
    Output: 3999
    Explanation: The largest valid value: MMM = 3000, CM = 900, XC = 90, IX = 9.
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
    cout << romanToInt("III") << endl;
    cout << romanToInt("LVIII") << endl;
    cout << romanToInt("MCMXCIV") << endl;
    cout << romanToInt("IX") << endl;
    cout << romanToInt("MMMCMXCIX") << endl;
    return 0;
}
