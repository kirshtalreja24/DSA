/*
    Happy Number (LeetCode 202)

    Write an algorithm to determine if a number n is happy. A happy number is defined
    by the following process:
        - Starting with any positive integer, replace the number by the sum of the
          squares of its digits.
        - Repeat the process until the number equals 1 (where it will stay), or it
          loops endlessly in a cycle which does not include 1.
        - Those numbers for which this process ends in 1 are happy.
    Return true if n is a happy number, and false if not.

    Constraints:
        1 <= n <= 2^31 - 1

    Input:  n = 19
    Output: true
    Explanation: 1^2 + 9^2 = 82, 8^2 + 2^2 = 68, 6^2 + 8^2 = 100, 1^2 + 0^2 + 0^2 = 1

    Input:  n = 2
    Output: false
    Explanation: 2 -> 4 -> 16 -> 37 -> 58 -> 89 -> 145 -> 42 -> 20 -> 4, a cycle without 1

    Input:  n = 1
    Output: true

    Input:  n = 7
    Output: true
    Explanation: 7 -> 49 -> 97 -> 130 -> 10 -> 1

    Input:  n = 2147483647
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
    cout << isHappy(1) << endl;
    cout << isHappy(7) << endl;
    cout << isHappy(2147483647) << endl;
    return 0;
}
