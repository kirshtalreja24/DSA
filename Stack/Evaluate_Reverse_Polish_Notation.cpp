/*
    Evaluate Reverse Polish Notation (LeetCode 150)

    You are given an array of strings tokens that represents an arithmetic
    expression in Reverse Polish Notation (postfix notation), where every
    operator comes after its two operands.

    Evaluate the expression and return an integer that represents its value.

    Notes:
    - The valid operators are '+', '-', '*' and '/'.
    - Each operand may be an integer or another expression.
    - The division between two integers always truncates toward zero.
    - There will not be any division by zero.
    - The input always represents a valid expression in reverse polish notation.
    - The answer and all intermediate results fit in a 32-bit integer.

    Constraints:
    - 1 <= tokens.length <= 10^4
    - tokens[i] is either an operator ("+", "-", "*", "/") or an integer
      in the range [-200, 200]

    Input:  tokens = ["2", "1", "+", "3", "*"]
    Output: 9
    Explanation: ((2 + 1) * 3) = 9

    Input:  tokens = ["4", "13", "5", "/", "+"]
    Output: 6
    Explanation: (4 + (13 / 5)) = 4 + 2 = 6

    Input:  tokens = ["10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"]
    Output: 22
    Explanation: ((10 * (6 / ((9 + 3) * -11))) + 17) + 5 = (10 * 0) + 22 = 22

    Input:  tokens = ["7"]
    Output: 7
    Explanation: A single number is already the value.

    Input:  tokens = ["3", "-4", "-"]
    Output: 7
    Explanation: 3 - (-4) = 7

    Input:  tokens = ["-7", "2", "/"]
    Output: -3
    Explanation: -7 / 2 = -3.5, truncated toward zero gives -3.
*/

#include <iostream>
#include <vector>
#include <string>
#include <stack>
using namespace std;

// Numbers are pushed; an operator pops the top two, applies itself and pushes the result
int evalRPN(const vector<string>& tokens) {
    stack<long long> st;

    for (const string& t : tokens) {
        if (t == "+" || t == "-" || t == "*" || t == "/") {
            long long b = st.top();
            st.pop();
            long long a = st.top();
            st.pop();

            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else st.push(a / b);
        } else {
            st.push(stoll(t));
        }
    }
    return st.top();
}

int main() {
    cout << evalRPN({"2", "1", "+", "3", "*"}) << endl;
    cout << evalRPN({"4", "13", "5", "/", "+"}) << endl;
    cout << evalRPN({"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"}) << endl;
    cout << evalRPN({"7"}) << endl;
    cout << evalRPN({"3", "-4", "-"}) << endl;
    cout << evalRPN({"-7", "2", "/"}) << endl;
    return 0;
}
