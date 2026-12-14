/*
    Implement Queue using Stacks (LeetCode 232)

    Implement a first-in-first-out (FIFO) queue using only two stacks. The
    queue should support all the functions of a normal queue. Implement the
    MyQueue class:

    - void push(int x): pushes element x to the back of the queue.
    - int pop(): removes the element from the front of the queue and returns it.
    - int peek(): returns the element at the front of the queue.
    - bool empty(): returns true if the queue is empty, false otherwise.

    Notes:
    - You must use only standard stack operations: push to top, peek/pop from
      top, size and is empty.
    - Follow-up: every operation should be O(1) amortized, so n operations take
      O(n) time in total, even if one of them takes longer.

    Constraints:
    - 1 <= x <= 9
    - At most 100 calls will be made to push, pop, peek and empty.
    - All calls to pop and peek are valid (the queue is not empty).

    Input:  push(1), push(2), peek(), pop(), empty()
    Output: 1 1 false

    Input:  empty()
    Output: true

    Input:  push(5), empty(), pop(), empty()
    Output: false 5 true

    Input:  push(1), push(2), push(3), pop(), pop(), pop(), empty()
    Output: 1 2 3 true
    Explanation: elements leave in the same order they were pushed.

    Input:  push(1), push(2), pop(), push(3), peek(), pop(), pop(), empty()
    Output: 1 2 2 3 true
    Explanation: 3 is pushed while 2 is still waiting, so 2 must come out first.
*/

#include <iostream>
#include <stack>
using namespace std;

// New elements go on the input stack; the output stack holds them in reversed (queue) order.
// Elements are moved only when the output stack is empty, so each operation is O(1) amortized
class MyQueue {
    stack<int> input, output;

    void moveIfNeeded() {
        if (output.empty()) {
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }
    }

public:
    void push(int x) {
        input.push(x);
    }

    int pop() {
        moveIfNeeded();
        int front = output.top();
        output.pop();
        return front;
    }

    int peek() {
        moveIfNeeded();
        return output.top();
    }

    bool empty() {
        return input.empty() && output.empty();
    }
};

int main() {
    cout << boolalpha;

    MyQueue q1;
    q1.push(1);
    q1.push(2);
    cout << q1.peek() << " ";
    cout << q1.pop() << " ";
    cout << q1.empty() << endl;

    MyQueue q2;
    cout << q2.empty() << endl;

    MyQueue q3;
    q3.push(5);
    cout << q3.empty() << " ";
    cout << q3.pop() << " ";
    cout << q3.empty() << endl;

    MyQueue q4;
    q4.push(1);
    q4.push(2);
    q4.push(3);
    cout << q4.pop() << " ";
    cout << q4.pop() << " ";
    cout << q4.pop() << " ";
    cout << q4.empty() << endl;

    MyQueue q5;
    q5.push(1);
    q5.push(2);
    cout << q5.pop() << " ";
    q5.push(3);
    cout << q5.peek() << " ";
    cout << q5.pop() << " ";
    cout << q5.pop() << " ";
    cout << q5.empty() << endl;
    return 0;
}
