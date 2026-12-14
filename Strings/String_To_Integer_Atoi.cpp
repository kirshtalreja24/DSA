/*
    String to Integer (atoi) (LeetCode 8)

    Implement the myAtoi(string s) function, which converts a string to a
    32-bit signed integer.

    The algorithm for myAtoi(string s) is as follows:
    1. Whitespace: Ignore any leading whitespace (" ").
    2. Signedness: Determine the sign by checking if the next character is '-'
       or '+', assuming positivity if neither present.
    3. Conversion: Read the integer by skipping leading zeros until a non-digit
       character is encountered or the end of the string is reached. If no
       digits were read, then the result is 0.
    4. Rounding: If the integer is out of the 32-bit signed integer range
       [-2^31, 2^31 - 1], then round the integer to remain in the range.
       Specifically, integers less than -2^31 should be rounded to -2^31, and
       integers greater than 2^31 - 1 should be rounded to 2^31 - 1.

    Return the integer as the final result.

    Constraints:
    0 <= s.length <= 200
    s consists of English letters (lower-case and upper-case), digits (0-9),
    ' ', '+', '-', and '.'.

    Input:  s = "42"
    Output: 42

    Input:  s = "   -42"
    Output: -42
    Explanation: The leading whitespace is ignored and the '-' makes the result negative.

    Input:  s = "4193 with words"
    Output: 4193
    Explanation: Reading stops at the space after "4193".

    Input:  s = "-91283472332"
    Output: -2147483648
    Explanation: The value is below -2^31, so it is rounded to -2^31.

    Input:  s = "2147483648"
    Output: 2147483647
    Explanation: The value is above 2^31 - 1, so it is rounded to 2^31 - 1.

    Input:  s = "words and 987"
    Output: 0
    Explanation: Reading stops at the first character 'w', so no digits were read.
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
    cout << myAtoi("2147483648") << endl;
    cout << myAtoi("words and 987") << endl;
    return 0;
}
