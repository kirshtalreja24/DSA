/*
    Excel Sheet Column Number (LeetCode 171) and Excel Sheet Column Title (LeetCode 168)

    Excel labels its columns A, B, ..., Z, AA, AB, ..., AZ, BA, ..., ZZ, AAA, and so on:
        A -> 1, B -> 2, ..., Z -> 26, AA -> 27, AB -> 28, ...

    Column Number (LeetCode 171): given a string columnTitle that represents the
    column title as it appears in an Excel sheet, return its corresponding column number.

    Column Title (LeetCode 168): given an integer columnNumber, return its
    corresponding column title as it appears in an Excel sheet.

    Constraints:
        1 <= columnTitle.length <= 7
        columnTitle consists only of uppercase English letters.
        columnTitle is in the range ["A", "FXSHRXW"].
        1 <= columnNumber <= 2^31 - 1

    Input:  columnTitle = "AB"
    Output: 28

    Input:  columnTitle = "A"
    Output: 1

    Input:  columnTitle = "FXSHRXW"
    Output: 2147483647
    Explanation: the largest title, equal to 2^31 - 1

    Input:  columnNumber = 701
    Output: "ZY"
    Explanation: 26 * 26 + 25 = 701

    Input:  columnNumber = 52
    Output: "AZ"
    Explanation: Z has value 26, so there is no carry into the next letter

    Input:  columnNumber = 2147483647
    Output: "FXSHRXW"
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
    cout << titleToNumber("A") << endl;
    cout << titleToNumber("FXSHRXW") << endl;
    cout << "\"" << numberToTitle(701) << "\"" << endl;
    cout << "\"" << numberToTitle(52) << "\"" << endl;
    cout << "\"" << numberToTitle(2147483647) << "\"" << endl;
    return 0;
}
