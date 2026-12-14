/*
    Pow(x, n) (LeetCode 50)

    Implement pow(x, n), which calculates x raised to the power n (that is, x^n).
    The exponent n can be negative, in which case x^n = 1 / x^(-n), and x^0 = 1.
    The answer is printed with 5 digits after the decimal point.

    Constraints:
        -100.0 < x < 100.0
        -2^31 <= n <= 2^31 - 1
        n is an integer.
        Either x is not zero or n > 0.
        -10^4 <= x^n <= 10^4

    Input:  x = 2.00000, n = 10
    Output: 1024.00000

    Input:  x = 2.00000, n = -2
    Output: 0.25000
    Explanation: 2^-2 = 1 / 2^2 = 1 / 4 = 0.25

    Input:  x = 2.10000, n = 3
    Output: 9.26100

    Input:  x = -2.00000, n = 3
    Output: -8.00000
    Explanation: an odd power keeps the negative sign

    Input:  x = 1.00000, n = -2147483648
    Output: 1.00000
    Explanation: n = INT_MIN cannot be negated in an int, so the exponent is kept as long long

    Input:  x = 2.00000, n = -2147483648
    Output: 0.00000
    Explanation: 1 / 2^2147483648 is far too small and rounds to 0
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
    cout << myPow(2.1, 3) << endl;
    cout << myPow(-2.0, 3) << endl;
    cout << myPow(1.0, -2147483648LL) << endl;
    cout << myPow(2.0, -2147483648LL) << endl;
    return 0;
}
