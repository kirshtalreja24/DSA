/*
    Min Stack (LeetCode 155)

    Design a stack that supports push, pop, top and getMin, all in O(1) time.

    Input:  push(-2), push(0), push(-3), getMin(), pop(), top(), getMin()
    Output: -3 0 -2
*/

#include <iostream>
#include <stack>
#include <utility>
#include <algorithm>
using namespace std;

// Each entry stores its value and the minimum of the stack up to that entry
class MinStack {
    stack<pair<int, int>> st;

public:
    void push(int val) {
        int currentMin = st.empty() ? val : min(val, st.top().second);
        st.push({val, currentMin});
    }

    void pop() {
        st.pop();
    }

    int top() {
        return st.top().first;
    }

    int getMin() {
        return st.top().second;
    }
};

int main() {
    MinStack s;
    s.push(-2);
    s.push(0);
    s.push(-3);
    cout << s.getMin() << " ";
    s.pop();
    cout << s.top() << " ";
    cout << s.getMin() << endl;
    return 0;
}
