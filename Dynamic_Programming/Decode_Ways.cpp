/*
    Decode Ways (LeetCode 91)

    Letters are encoded as 'A' -> "1", ..., 'Z' -> "26". Return the number of
    ways to decode a string of digits.

    Input:  s = "12"      Output: 2     ("AB" or "L")
    Input:  s = "226"     Output: 3     ("BZ", "VF" or "BBF")
    Input:  s = "06"      Output: 0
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
    return 0;
}
