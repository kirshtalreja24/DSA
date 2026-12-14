/*
    Count Good Numbers (LeetCode 1922)

    A digit string is good if the digits (0-indexed) at even indices are even and
    the digits at odd indices are prime (2, 3, 5 or 7).

    For example, "2582" is good because the digits at even positions (2 and 8)
    are even and the digits at odd positions (5 and 2) are prime. However,
    "3245" is not good because 3 is at an even index but is not even.

    Given an integer n, return the total number of good digit strings of length
    n. Since the answer may be large, return it modulo 10^9 + 7.

    A digit string is a string consisting of digits 0 through 9 that may
    contain leading zeros.

    Constraints:
        1 <= n <= 10^15

    Input:  n = 1
    Output: 5
    Explanation: The good numbers of length 1 are "0", "2", "4", "6", "8".

    Input:  n = 2
    Output: 20
    Explanation: 5 choices for index 0 times 4 choices for index 1.

    Input:  n = 4
    Output: 400

    Input:  n = 50
    Output: 564908303

    Input:  n = 1000000000000000
    Output: 711414395
*/

#include <iostream>
using namespace std;

const long long MOD = 1000000007;

// Recursive fast power: x^n = (x^(n/2))^2, times x when n is odd
long long power(long long x, long long n) {
    if (n == 0) return 1;

    long long half = power(x, n / 2);
    long long result = half * half % MOD;
    if (n % 2 == 1) result = result * x % MOD;
    return result;
}

// There are ceil(n/2) even positions with 5 choices and floor(n/2) odd positions with 4 choices
int countGoodNumbers(long long n) {
    long long evenPositions = (n + 1) / 2;
    long long oddPositions = n / 2;
    return power(5, evenPositions) * power(4, oddPositions) % MOD;
}

int main() {
    cout << countGoodNumbers(1) << endl;
    cout << countGoodNumbers(2) << endl;
    cout << countGoodNumbers(4) << endl;
    cout << countGoodNumbers(50) << endl;
    cout << countGoodNumbers(1000000000000000LL) << endl;
    return 0;
}
