/*
    Factorial Trailing Zeroes (LeetCode 172)

    Return the number of trailing zeroes in n!.

    Input:  n = 5
    Output: 1
    (5! = 120)

    Input:  n = 100
    Output: 24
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
    return 0;
}
