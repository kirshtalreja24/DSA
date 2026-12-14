/*
    Valid Palindrome (LeetCode 125)

    After converting uppercase letters to lowercase and removing all
    non-alphanumeric characters, return true if the string reads the same
    forward and backward.

    Input:  s = "A man, a plan, a canal: Panama"
    Output: true

    Input:  s = "race a car"
    Output: false
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Two pointers that skip characters which are not letters or digits: O(n)
bool isPalindrome(const string& s) {
    int left = 0, right = s.size() - 1;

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
    return 0;
}
