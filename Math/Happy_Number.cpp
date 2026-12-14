/*
    Happy Number (LeetCode 202)

    Replace a number by the sum of the squares of its digits, and repeat. A number
    is happy if this process ends at 1. Otherwise it loops forever in a cycle.

    Input:  n = 19
    Output: true
    (1^2 + 9^2 = 82, 8^2 + 2^2 = 68, 6^2 + 8^2 = 100, 1^2 + 0^2 + 0^2 = 1)

    Input:  n = 2
    Output: false
*/

#include <iostream>
using namespace std;

int digitSquareSum(int n) {
    int sum = 0;
    while (n > 0) {
        int d = n % 10;
        sum += d * d;
        n /= 10;
    }
    return sum;
}

// Floyd's cycle detection: the fast pointer reaches 1, or both pointers meet inside a cycle
bool isHappy(int n) {
    int slow = n;
    int fast = digitSquareSum(n);

    while (fast != 1 && slow != fast) {
        slow = digitSquareSum(slow);
        fast = digitSquareSum(digitSquareSum(fast));
    }
    return fast == 1;
}

int main() {
    cout << boolalpha;
    cout << isHappy(19) << endl;
    cout << isHappy(2) << endl;
    return 0;
}
