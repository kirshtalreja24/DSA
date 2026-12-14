/*
    Min Stack (LeetCode 155)

    Design a stack that supports push, pop, top, and retrieving the minimum
    element in constant time.

    Implement the MinStack class:
    - MinStack()       initializes the stack object.
    - void push(val)   pushes the element val onto the stack.
    - void pop()       removes the element on the top of the stack.
    - int top()        gets the top element of the stack.
    - int getMin()     retrieves the minimum element in the stack.

    Every function must run in O(1) time.

    Constraints:
    - -2^31 <= val <= 2^31 - 1
    - pop, top and getMin are always called on a non-empty stack
    - At most 3 * 10^4 calls are made to push, pop, top and getMin

    Input:  push(-2), push(0), push(-3), getMin(), pop(), top(), getMin()
    Output: -3 0 -2

    Input:  push(5), getMin(), push(3), getMin(), push(7), getMin(), top()
    Output: 5 3 3 7
    Explanation: Pushing 7 does not change the minimum 3.

    Input:  push(2), push(2), push(1), pop(), getMin(), pop(), getMin()
    Output: 2 2
    Explanation: Duplicate minimums stay correct after popping one of them.

    Input:  push(10), push(9), push(8), getMin(), pop(), getMin(), pop(), getMin()
    Output: 8 9 10
    Explanation: Decreasing pushes, so the minimum rises again after each pop.

    Input:  push(-2147483648), push(2147483647), getMin(), top(), pop(), top()
    Output: -2147483648 2147483647 -2147483648
    Explanation: Works at the limits of the 32-bit range.
*/

#include <iostream>
#include <stack>
#include <utility>
#include <algorithm>
#include <climits>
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

    MinStack s2;
    s2.push(5);
    cout << s2.getMin() << " ";
    s2.push(3);
    cout << s2.getMin() << " ";
    s2.push(7);
    cout << s2.getMin() << " ";
    cout << s2.top() << endl;

    MinStack s3;
    s3.push(2);
    s3.push(2);
    s3.push(1);
    s3.pop();
    cout << s3.getMin() << " ";
    s3.pop();
    cout << s3.getMin() << endl;

    MinStack s4;
    s4.push(10);
    s4.push(9);
    s4.push(8);
    cout << s4.getMin() << " ";
    s4.pop();
    cout << s4.getMin() << " ";
    s4.pop();
    cout << s4.getMin() << endl;

    MinStack s5;
    s5.push(INT_MIN);
    s5.push(INT_MAX);
    cout << s5.getMin() << " ";
    cout << s5.top() << " ";
    s5.pop();
    cout << s5.top() << endl;
    return 0;
}
