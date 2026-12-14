/*
    Sqrt(x) (LeetCode 69)

    Given a non-negative integer x, return the square root of x rounded down to the
    nearest integer. The returned integer should be non-negative as well.
    You must not use any built-in exponent function or operator, such as pow(x, 0.5)
    in C++ or x ** 0.5 in Python.

    Constraints:
        0 <= x <= 2^31 - 1

    Input:  x = 4
    Output: 2

    Input:  x = 8
    Output: 2
    Explanation: the square root of 8 is 2.828..., rounded down to 2

    Input:  x = 0
    Output: 0

    Input:  x = 1
    Output: 1

    Input:  x = 2147395600
    Output: 46340
    Explanation: 46340 * 46340 = 2147395600, a perfect square

    Input:  x = 2147483647
    Output: 46340
    Explanation: 46341 * 46341 = 2147488281 is already too large, and overflows a 32-bit int
*/

#include <iostream>
using namespace std;

// Binary search for the largest m with m * m <= x: O(log x)
int mySqrt(int x) {
    long long low = 0, high = x;
    long long ans = 0;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (mid * mid <= x) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

int main() {
    cout << mySqrt(4) << endl;
    cout << mySqrt(8) << endl;
    cout << mySqrt(0) << endl;
    cout << mySqrt(1) << endl;
    cout << mySqrt(2147395600) << endl;
    cout << mySqrt(2147483647) << endl;
    return 0;
}
