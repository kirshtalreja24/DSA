/*
    String to Integer (atoi) (LeetCode 8)

    Convert a string to a 32-bit signed integer: skip leading spaces, read an
    optional sign, then read digits until a non-digit. Clamp the result to the
    32-bit range.

    Input:  s = "42"
    Output: 42

    Input:  s = "   -42"
    Output: -42

    Input:  s = "4193 with words"
    Output: 4193

    Input:  s = "-91283472332"
    Output: -2147483648
*/

#include <iostream>
#include <string>
#include <climits>
#include <cctype>
using namespace std;

int myAtoi(const string& s) {
    int i = 0, n = s.size();
    while (i < n && s[i] == ' ') i++;

    int sign = 1;
    if (i < n && (s[i] == '+' || s[i] == '-')) {
        sign = (s[i] == '-') ? -1 : 1;
        i++;
    }

    long long result = 0;
    while (i < n && isdigit((unsigned char)s[i])) {
        result = result * 10 + (s[i] - '0');
        if (sign * result > INT_MAX) return INT_MAX;
        if (sign * result < INT_MIN) return INT_MIN;
        i++;
    }
    return sign * result;
}

int main() {
    cout << myAtoi("42") << endl;
    cout << myAtoi("   -42") << endl;
    cout << myAtoi("4193 with words") << endl;
    cout << myAtoi("-91283472332") << endl;
    return 0;
}
