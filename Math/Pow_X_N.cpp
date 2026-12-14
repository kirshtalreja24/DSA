/*
    Pow(x, n) (LeetCode 50)

    Implement pow(x, n), which calculates x raised to the power n. n can be negative.

    Input:  x = 2.00000, n = 10
    Output: 1024.00000

    Input:  x = 2.00000, n = -2
    Output: 0.25000
*/

#include <iostream>
#include <iomanip>
using namespace std;

// Binary exponentiation: square the base and halve the exponent each step: O(log n)
double myPow(double x, long long n) {
    if (n < 0) {
        x = 1 / x;
        n = -n;
    }

    double result = 1;
    while (n > 0) {
        if (n & 1) result *= x;
        x *= x;
        n >>= 1;
    }
    return result;
}

int main() {
    cout << fixed << setprecision(5);
    cout << myPow(2.0, 10) << endl;
    cout << myPow(2.0, -2) << endl;
    return 0;
}
