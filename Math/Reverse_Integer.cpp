/*
    Reverse Integer (LeetCode 7)

    Given a signed 32-bit integer x, return x with its digits reversed. If reversing
    x causes the value to go outside the signed 32-bit integer range [-2^31, 2^31 - 1],
    then return 0. The sign stays in front, and leading zeros of the result are dropped.
    Assume the environment does not allow you to store 64-bit integers (signed or
    unsigned), so the overflow must be detected before it happens.

    Constraints:
        -2^31 <= x <= 2^31 - 1

    Input:  x = 123
    Output: 321

    Input:  x = -120
    Output: -21
    Explanation: the reversed 021 loses its leading zero and keeps the sign

    Input:  x = 1534236469
    Output: 0
    Explanation: 9646324351 is larger than 2^31 - 1

    Input:  x = 0
    Output: 0

    Input:  x = -2147483648
    Output: 0
    Explanation: -8463847412 is smaller than -2^31

    Input:  x = -2147483412
    Output: -2143847412
    Explanation: the reversed value still fits, just above -2^31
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
    cout << reverse(0) << endl;
    cout << reverse(INT_MIN) << endl;
    cout << reverse(-2147483412) << endl;
    return 0;
}
