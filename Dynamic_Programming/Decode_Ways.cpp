/*
    Decode Ways (LeetCode 91)

    A message of letters A-Z is encoded into digits with the mapping
    'A' -> "1", 'B' -> "2", ..., 'Z' -> "26".

    To decode an encoded message, all the digits must be grouped and mapped back
    into letters using the reverse of the mapping (there may be several ways).
    For example, "11106" can be decoded as "AAJF" with the grouping (1 1 10 6)
    or "KJF" with the grouping (11 10 6). The grouping (1 11 06) is invalid
    because "06" is not a valid code: only "6" maps to 'F', and a group may not
    have a leading zero.

    Given a string s containing only digits, return the number of ways to decode
    it. If the string cannot be decoded in any valid way, return 0. The answer
    is guaranteed to fit in a 32-bit integer.

    Constraints:
        1 <= s.length <= 100
        s contains only digits and may contain leading zero(s).

    Input:  s = "12"        Output: 2
    Explanation: "AB" (1 2) or "L" (12).

    Input:  s = "226"       Output: 3
    Explanation: "BZ" (2 26), "VF" (22 6) or "BBF" (2 2 6).

    Input:  s = "06"        Output: 0
    Explanation: "06" cannot be mapped because of the leading zero.

    Input:  s = "0"         Output: 0
    Explanation: no letter is encoded as "0".

    Input:  s = "11106"     Output: 2
    Explanation: "AAJF" (1 1 10 6) or "KJF" (11 10 6).

    Input:  s = "2101"      Output: 1
    Explanation: only "BJA" (2 10 1); every 0 must be part of "10" or "20".
*/

#include <iostream>
#include <string>
using namespace std;

// ways(i) = ways(i - 1) if s[i - 1] is a valid single digit, plus ways(i - 2) if the last two digits are 10..26
int numDecodings(const string& s) {
    int prev2 = 1, prev1 = (s[0] != '0') ? 1 : 0;
    for (int i = 2; i <= (int)s.size(); i++) {
        int curr = 0;
        if (s[i - 1] != '0') curr += prev1;

        int twoDigits = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (twoDigits >= 10 && twoDigits <= 26) curr += prev2;

        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int main() {
    cout << numDecodings("12") << endl;
    cout << numDecodings("226") << endl;
    cout << numDecodings("06") << endl;
    cout << numDecodings("0") << endl;
    cout << numDecodings("11106") << endl;
    cout << numDecodings("2101") << endl;
    return 0;
}
