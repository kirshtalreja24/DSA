/*
    Generate Parentheses (LeetCode 22)

    Given n pairs of parentheses, generate all combinations of well-formed
    parentheses.

    Input:  n = 3
    Output: ["((()))", "(()())", "(())()", "()(())", "()()()"]
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Adds '(' while some are left, and ')' only when it would close an open one
void generate(int open, int close, int n, string& current, vector<string>& result) {
    if ((int)current.size() == 2 * n) {
        result.push_back(current);
        return;
    }

    if (open < n) {
        current.push_back('(');
        generate(open + 1, close, n, current, result);
        current.pop_back();
    }

    if (close < open) {
        current.push_back(')');
        generate(open, close + 1, n, current, result);
        current.pop_back();
    }
}

vector<string> generateParenthesis(int n) {
    vector<string> result;
    string current;
    generate(0, 0, n, current, result);
    return result;
}

int main() {
    for (const string& s : generateParenthesis(3)) {
        cout << s << endl;
    }
    return 0;
}
