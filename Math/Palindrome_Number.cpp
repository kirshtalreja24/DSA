/*
    Palindrome Number (LeetCode 9)

    Given an integer x, return true if x is a palindrome, and false otherwise.
    An integer is a palindrome when it reads the same forward and backward, so a
    negative number is never a palindrome (the minus sign is only at the front).
    Try to solve it without converting the integer to a string.

    Constraints:
        -2^31 <= x <= 2^31 - 1

    Input:  x = 121
    Output: true
    Explanation: 121 reads as 121 from left to right and from right to left

    Input:  x = -121
    Output: false
    Explanation: from right to left it reads 121-

    Input:  x = 10
    Output: false
    Explanation: from right to left it reads 01

    Input:  x = 0
    Output: true

    Input:  x = 1234554321
    Output: true

    Input:  x = 2147483647
    Output: false
*/

#include <iostream>
using namespace std;

// Reverses only the second half of the number and compares it with the first half: O(digits)
bool isPalindrome(int x) {
    if (x < 0 || (x % 10 == 0 && x != 0)) return false;

    int reversedHalf = 0;
    while (x > reversedHalf) {
        reversedHalf = reversedHalf * 10 + x % 10;
        x /= 10;
    }

    // For an odd number of digits, the middle digit sits at the end of reversedHalf
    return x == reversedHalf || x == reversedHalf / 10;
}

int main() {
    cout << boolalpha;
    cout << isPalindrome(121) << endl;
    cout << isPalindrome(-121) << endl;
    cout << isPalindrome(10) << endl;
    cout << isPalindrome(0) << endl;
    cout << isPalindrome(1234554321) << endl;
    cout << isPalindrome(2147483647) << endl;
    return 0;
}
