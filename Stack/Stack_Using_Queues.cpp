/*
    Implement Stack using Queues (LeetCode 225)

    Implement a last-in-first-out (LIFO) stack using only queues. The
    implemented stack should support all the functions of a normal stack.

    Implement the MyStack class:
    - MyStack()          initializes the stack object.
    - void push(x)       pushes element x to the top of the stack.
    - int pop()          removes the element on the top of the stack and returns it.
    - int top()          returns the element on the top of the stack.
    - boolean empty()    returns true if the stack is empty, false otherwise.

    Notes:
    - You must use only standard queue operations: push to back, peek/pop from
      front, size and is empty.
    - If the language has no native queue, a list or deque may simulate one, as
      long as only standard queue operations are used.

    Constraints:
    - 1 <= x <= 9
    - At most 100 calls will be made to push, pop, top and empty
    - All calls to pop and top are valid (the stack is not empty)

    Follow-up: Can you implement the stack using only one queue?

    Input:  push(1), push(2), top(), pop(), empty()
    Output: 2 2 false

    Input:  push(5), empty(), pop(), empty()
    Output: false 5 true
    Explanation: The stack becomes empty after popping its only element.

    Input:  push(1), push(2), push(3), pop(), pop(), top()
    Output: 3 2 1
    Explanation: Elements come out in the reverse order they went in.

    Input:  push(4), push(7), pop(), push(9), top(), pop(), top()
    Output: 7 9 9 4
    Explanation: Pushes and pops mixed; 4 stays at the bottom the whole time.

    Input:  push(1), push(2), push(3), push(4), top(), pop(), pop(), pop(), pop(), empty()
    Output: 4 4 3 2 1 true
*/

#include <iostream>
#include <queue>
using namespace std;

// After each push, rotate the older elements behind the new one so the front is always the top
class MyStack {
    queue<int> q;

public:
    void push(int x) {
        q.push(x);
        for (int i = 0; i + 1 < (int)q.size(); i++) {
            q.push(q.front());
            q.pop();
        }
    }

    int pop() {
        int top = q.front();
        q.pop();
        return top;
    }

    int top() {
        return q.front();
    }

    bool empty() {
        return q.empty();
    }
};

int main() {
    cout << boolalpha;

    MyStack st;
    st.push(1);
    st.push(2);
    cout << st.top() << " ";
    cout << st.pop() << " ";
    cout << st.empty() << endl;

    MyStack st2;
    st2.push(5);
    cout << st2.empty() << " ";
    cout << st2.pop() << " ";
    cout << st2.empty() << endl;

    MyStack st3;
    st3.push(1);
    st3.push(2);
    st3.push(3);
    cout << st3.pop() << " ";
    cout << st3.pop() << " ";
    cout << st3.top() << endl;

    MyStack st4;
    st4.push(4);
    st4.push(7);
    cout << st4.pop() << " ";
    st4.push(9);
    cout << st4.top() << " ";
    cout << st4.pop() << " ";
    cout << st4.top() << endl;

    MyStack st5;
    st5.push(1);
    st5.push(2);
    st5.push(3);
    st5.push(4);
    cout << st5.top() << " ";
    cout << st5.pop() << " ";
    cout << st5.pop() << " ";
    cout << st5.pop() << " ";
    cout << st5.pop() << " ";
    cout << st5.empty() << endl;
    return 0;
}
