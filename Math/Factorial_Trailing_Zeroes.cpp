/*
    Factorial Trailing Zeroes (LeetCode 172)

    Given an integer n, return the number of trailing zeroes in n!.
    Note that n! = n * (n - 1) * (n - 2) * ... * 3 * 2 * 1, and 0! = 1.
    Try to solve it in logarithmic time, without computing n! itself.

    Constraints:
        0 <= n <= 10^4

    Input:  n = 5
    Output: 1
    Explanation: 5! = 120, one trailing zero

    Input:  n = 100
    Output: 24

    Input:  n = 3
    Output: 0
    Explanation: 3! = 6, no trailing zero

    Input:  n = 0
    Output: 0
    Explanation: 0! = 1

    Input:  n = 10000
    Output: 2499
    Explanation: 2000 + 400 + 80 + 16 + 3 factors of 5
*/

#include <iostream>
using namespace std;

// Each trailing zero needs a factor 5 (2s are always more plentiful), so count the 5s: O(log n)
int trailingZeroes(int n) {
    int count = 0;
    while (n > 0) {
        n /= 5;
        count += n;
    }
    return count;
}

int main() {
    cout << trailingZeroes(5) << endl;
    cout << trailingZeroes(100) << endl;
    cout << trailingZeroes(3) << endl;
    cout << trailingZeroes(0) << endl;
    cout << trailingZeroes(10000) << endl;
    return 0;
}
