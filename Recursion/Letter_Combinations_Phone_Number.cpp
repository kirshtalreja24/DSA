/*
    Letter Combinations of a Phone Number (LeetCode 17)

    Given a string containing digits from 2 to 9 inclusive, return all possible
    letter combinations that the number could represent. Return the answer in
    any order; here the combinations are listed in keypad order.

    A mapping of digits to letters (just like on the telephone buttons) is
    given below. Note that 1 does not map to any letters.

        2: abc    3: def    4: ghi    5: jkl
        6: mno    7: pqrs   8: tuv    9: wxyz

    If the input string is empty, the answer is an empty list.

    Constraints:
        0 <= digits.length <= 4
        digits[i] is a digit in the range ['2', '9']

    Input:  digits = "23"
    Output: ["ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"]

    Input:  digits = ""
    Output: []

    Input:  digits = "2"
    Output: ["a", "b", "c"]

    Input:  digits = "79"
    Output: ["pw", "px", "py", "pz", "qw", "qx", "qy", "qz", "rw", "rx", "ry", "rz", "sw", "sx", "sy", "sz"]
    Explanation: 7 and 9 both have 4 letters, so there are 4 * 4 = 16 combinations.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

const string keypad[10] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

// Picks each letter of the current digit and recurses on the next digit
void combine(const string& digits, int index, string& current, vector<string>& result) {
    if (index == (int)digits.size()) {
        result.push_back(current);
        return;
    }

    for (char c : keypad[digits[index] - '0']) {
        current.push_back(c);
        combine(digits, index + 1, current, result);
        current.pop_back();
    }
}

vector<string> letterCombinations(const string& digits) {
    vector<string> result;
    if (digits.empty()) return result;

    string current;
    combine(digits, 0, current, result);
    return result;
}

// Prints the list as ["a", "b", ...]
void printList(const vector<string>& list) {
    cout << "[";
    for (int i = 0; i < (int)list.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "\"" << list[i] << "\"";
    }
    cout << "]" << endl;
}

int main() {
    printList(letterCombinations("23"));
    printList(letterCombinations(""));
    printList(letterCombinations("2"));
    printList(letterCombinations("79"));
    return 0;
}
