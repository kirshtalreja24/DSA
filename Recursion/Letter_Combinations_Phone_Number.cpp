/*
    Letter Combinations of a Phone Number (LeetCode 17)

    Given a string of digits from 2 to 9, return all letter combinations the
    number could represent, using the letters on a phone keypad.

    Input:  digits = "23"
    Output: ["ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"]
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

int main() {
    for (const string& s : letterCombinations("23")) {
        cout << s << " ";
    }
    cout << endl;
    return 0;
}
