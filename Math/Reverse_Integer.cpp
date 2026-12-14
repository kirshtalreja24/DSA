/*
    Reverse Integer (LeetCode 7)

    Reverse the digits of a signed 32-bit integer x. If the result goes outside
    the 32-bit signed range, return 0.

    Input:  x = 123
    Output: 321

    Input:  x = -120
    Output: -21

    Input:  x = 1534236469
    Output: 0
*/

#include <iostream>
#include <climits>
using namespace std;

// Pops the last digit and pushes it onto the result, checking for overflow first: O(digits)
int reverse(int x) {
    int result = 0;

    while (x != 0) {
        int digit = x % 10;
        x /= 10;

        if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > 7)) return 0;
        if (result < INT_MIN / 10 || (result == INT_MIN / 10 && digit < -8)) return 0;

        result = result * 10 + digit;
    }
    return result;
}

int main() {
    cout << reverse(123) << endl;
    cout << reverse(-120) << endl;
    cout << reverse(1534236469) << endl;
    return 0;
}
