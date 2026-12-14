/*
    Excel Sheet Column Number (LeetCode 171) and Excel Sheet Column Title (LeetCode 168)

    Convert an Excel column title to its number (A -> 1, Z -> 26, AA -> 27, ...)
    and convert a column number back to its title.

    Input:  columnTitle = "AB"
    Output: 28

    Input:  columnNumber = 701
    Output: "ZY"
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Reads the title as a base-26 number where the digits are 1..26
int titleToNumber(const string& title) {
    int result = 0;
    for (char c : title) {
        result = result * 26 + (c - 'A' + 1);
    }
    return result;
}

// Subtracts 1 before each step because there is no zero digit (Z is 26, not 0)
string numberToTitle(int n) {
    string title;
    while (n > 0) {
        n--;
        title += char('A' + n % 26);
        n /= 26;
    }
    reverse(title.begin(), title.end());
    return title;
}

int main() {
    cout << titleToNumber("AB") << endl;
    cout << numberToTitle(701) << endl;
    return 0;
}
