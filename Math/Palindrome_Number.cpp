/*
    Palindrome Number (LeetCode 9)

    Return true if the integer x reads the same backward as forward.

    Input:  x = 121
    Output: true

    Input:  x = -121
    Output: false

    Input:  x = 10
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
    return 0;
}
