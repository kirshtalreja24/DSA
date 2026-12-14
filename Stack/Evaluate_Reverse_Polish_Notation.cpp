/*
    Evaluate Reverse Polish Notation (LeetCode 150)

    Evaluate an arithmetic expression in postfix notation. The operators are
    +, -, * and /, and division truncates toward zero.

    Input:  tokens = ["2", "1", "+", "3", "*"]
    Output: 9
    ((2 + 1) * 3)

    Input:  tokens = ["4", "13", "5", "/", "+"]
    Output: 6
    (4 + (13 / 5))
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
    return 0;
}
