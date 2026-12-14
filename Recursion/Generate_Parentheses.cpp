/*
    Generate Parentheses (LeetCode 22)

    Given n pairs of parentheses, write a function to generate all combinations
    of well-formed parentheses.

    A string of parentheses is well-formed when every opening bracket '(' has a
    matching closing bracket ')' that comes after it, and no closing bracket
    appears before its matching opening bracket. The answer may be returned in
    any order; here the combinations are listed in lexicographic order.

    Constraints:
        1 <= n <= 8

    Input:  n = 3
    Output: ["((()))", "(()())", "(())()", "()(())", "()()()"]

    Input:  n = 1
    Output: ["()"]

    Input:  n = 2
    Output: ["(())", "()()"]

    Input:  n = 4
    Output: ["(((())))", "((()()))", "((())())", "((()))()", "(()(()))",
             "(()()())", "(()())()", "(())(())", "(())()()", "()((()))",
             "()(()())", "()(())()", "()()(())", "()()()()"]
    Explanation: There are 14 well-formed strings, the 4th Catalan number.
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

// Prints the list as ["a", "b", ...], five strings per line
void printList(const vector<string>& list) {
    cout << "[";
    for (int i = 0; i < (int)list.size(); i++) {
        if (i > 0) cout << (i % 5 == 0 ? ",\n " : ", ");
        cout << "\"" << list[i] << "\"";
    }
    cout << "]" << endl;
}

int main() {
    printList(generateParenthesis(3));
    printList(generateParenthesis(1));
    printList(generateParenthesis(2));
    printList(generateParenthesis(4));
    return 0;
}
