/*
    Valid Palindrome (LeetCode 125)

    A phrase is a palindrome if, after converting all uppercase letters into
    lowercase letters and removing all non-alphanumeric characters, it reads
    the same forward and backward. Alphanumeric characters include letters and
    numbers.

    Given a string s, return true if it is a palindrome, or false otherwise.

    Constraints:
    1 <= s.length <= 2 * 10^5
    s consists only of printable ASCII characters.

    Input:  s = "A man, a plan, a canal: Panama"
    Output: true
    Explanation: "amanaplanacanalpanama" is a palindrome.

    Input:  s = "race a car"
    Output: false
    Explanation: "raceacar" is not a palindrome.

    Input:  s = " "
    Output: true
    Explanation: s is an empty string "" after removing non-alphanumeric
    characters. Since an empty string reads the same forward and backward, it
    is a palindrome.

    Input:  s = "0P"
    Output: false
    Explanation: Digits are kept, and '0' is not equal to 'p'.

    Input:  s = "a."
    Output: true
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Two pointers that skip characters which are not letters or digits: O(n)
bool isPalindrome(const string& s) {
    int left = 0, right = (int)s.size() - 1;

    while (left < right) {
        if (!isalnum((unsigned char)s[left])) {
            left++;
        } else if (!isalnum((unsigned char)s[right])) {
            right--;
        } else {
            if (tolower((unsigned char)s[left]) != tolower((unsigned char)s[right])) return false;
            left++;
            right--;
        }
    }
    return true;
}

int main() {
    cout << boolalpha;
    cout << isPalindrome("A man, a plan, a canal: Panama") << endl;
    cout << isPalindrome("race a car") << endl;
    cout << isPalindrome(" ") << endl;
    cout << isPalindrome("0P") << endl;
    cout << isPalindrome("a.") << endl;
    return 0;
}
