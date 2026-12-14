/*
    Sqrt(x) (LeetCode 69)

    Given a non-negative integer x, return the square root of x rounded down to
    the nearest integer, without using any built-in power or sqrt function.

    Input:  x = 4
    Output: 2

    Input:  x = 8
    Output: 2
    (the square root of 8 is 2.828..., rounded down to 2)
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
    return 0;
}
