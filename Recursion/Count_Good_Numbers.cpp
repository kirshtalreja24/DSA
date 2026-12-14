/*
    Count Good Numbers (LeetCode 1922)

    A digit string is good if digits at even indices are even (0, 2, 4, 6, 8) and
    digits at odd indices are prime (2, 3, 5, 7). Return the number of good digit
    strings of length n, modulo 1e9 + 7. n can be up to 10^15.

    Input:  n = 1
    Output: 5

    Input:  n = 4
    Output: 400

    Input:  n = 50
    Output: 564908303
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
    cout << countGoodNumbers(4) << endl;
    cout << countGoodNumbers(50) << endl;
    return 0;
}
